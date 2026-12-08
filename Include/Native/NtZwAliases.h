#pragma once

/// @file NtZwAliases.h
/// @brief All 490 exported `Zw*` syscall aliases from ntdll.dll matching `Nt*` prototypes 1-to-1.
/// @note In user mode (`ntdll.dll`), `Zw*` and `Nt*` exports share identical entry points.

#include "NtAlpc.h"
#include "NtBootFirmware.h"
#include "NtDebugTrace.h"
#include "NtEnclave.h"
#include "NtIo.h"
#include "NtJobSilo.h"
#include "NtMemory.h"
#include "NtMisc.h"
#include "NtObject.h"
#include "NtProcess.h"
#include "NtRegistry.h"
#include "NtSecurity.h"
#include "NtSync.h"
#include "NtSystemInfo.h"
#include "NtThread.h"
#include "NtTimePower.h"
#include "NtTransaction.h"

namespace CbNt::Native
{
/// @brief `Zw*` export alias of `NtAcceptConnectPort` (Build 10.0.26340.10032 ref SSN 0x2, ordinal 1856).
using TFnZwAcceptConnectPort = TFnNtAcceptConnectPort;
[[nodiscard]] inline std::expected<TFnZwAcceptConnectPort, NativeError> ResolveZwAcceptConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAcceptConnectPort>(s_cache, ModuleNames::NtDll, "ZwAcceptConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAcceptConnectPort(
    NtHandle* portHandle,
    void* portContext,
    PortMessage* connectionRequest,
    NtBoolean acceptConnection,
    void* serverView,
    void* clientView) noexcept
{
    const auto fn = ResolveZwAcceptConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portContext, connectionRequest, acceptConnection, serverView, clientView);
}

/// @brief `Zw*` export alias of `NtAccessCheck` (Build 10.0.26340.10032 ref SSN 0x0, ordinal 1857).
using TFnZwAccessCheck = TFnNtAccessCheck;
[[nodiscard]] inline std::expected<TFnZwAccessCheck, NativeError> ResolveZwAccessCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheck>(s_cache, ModuleNames::NtDll, "ZwAccessCheck");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheck(
    void* securityDescriptor,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus) noexcept
{
    const auto fn = ResolveZwAccessCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, clientToken, desiredAccess, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief `Zw*` export alias of `NtAccessCheckAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x29, ordinal 1858).
using TFnZwAccessCheckAndAuditAlarm = TFnNtAccessCheckAndAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwAccessCheckAndAuditAlarm, NativeError> ResolveZwAccessCheckAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckAndAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwAccessCheckAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckAndAuditAlarm(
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
    const auto fn = ResolveZwAccessCheckAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, desiredAccess, genericMapping, objectCreation, grantedAccess, accessStatus, generateOnClose);
}

/// @brief `Zw*` export alias of `NtAccessCheckByType` (Build 10.0.26340.10032 ref SSN 0x63, ordinal 1859).
using TFnZwAccessCheckByType = TFnNtAccessCheckByType;
[[nodiscard]] inline std::expected<TFnZwAccessCheckByType, NativeError> ResolveZwAccessCheckByType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckByType>(s_cache, ModuleNames::NtDll, "ZwAccessCheckByType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckByType(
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
    const auto fn = ResolveZwAccessCheckByType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief `Zw*` export alias of `NtAccessCheckByTypeAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x59, ordinal 1860).
using TFnZwAccessCheckByTypeAndAuditAlarm = TFnNtAccessCheckByTypeAndAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwAccessCheckByTypeAndAuditAlarm, NativeError> ResolveZwAccessCheckByTypeAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckByTypeAndAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwAccessCheckByTypeAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckByTypeAndAuditAlarm(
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
    const auto fn = ResolveZwAccessCheckByTypeAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatus, generateOnClose);
}

/// @brief `Zw*` export alias of `NtAccessCheckByTypeResultList` (Build 10.0.26340.10032 ref SSN 0x64, ordinal 1861).
using TFnZwAccessCheckByTypeResultList = TFnNtAccessCheckByTypeResultList;
[[nodiscard]] inline std::expected<TFnZwAccessCheckByTypeResultList, NativeError> ResolveZwAccessCheckByTypeResultList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckByTypeResultList>(s_cache, ModuleNames::NtDll, "ZwAccessCheckByTypeResultList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckByTypeResultList(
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
    const auto fn = ResolveZwAccessCheckByTypeResultList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief `Zw*` export alias of `NtAccessCheckByTypeResultListAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x65, ordinal 1862).
using TFnZwAccessCheckByTypeResultListAndAuditAlarm = TFnNtAccessCheckByTypeResultListAndAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwAccessCheckByTypeResultListAndAuditAlarm, NativeError> ResolveZwAccessCheckByTypeResultListAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckByTypeResultListAndAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwAccessCheckByTypeResultListAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckByTypeResultListAndAuditAlarm(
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
    const auto fn = ResolveZwAccessCheckByTypeResultListAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, generateOnClose);
}

/// @brief `Zw*` export alias of `NtAccessCheckByTypeResultListAndAuditAlarmByHandle` (Build 10.0.26340.10032 ref SSN 0x66, ordinal 1863).
using TFnZwAccessCheckByTypeResultListAndAuditAlarmByHandle = TFnNtAccessCheckByTypeResultListAndAuditAlarmByHandle;
[[nodiscard]] inline std::expected<TFnZwAccessCheckByTypeResultListAndAuditAlarmByHandle, NativeError> ResolveZwAccessCheckByTypeResultListAndAuditAlarmByHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAccessCheckByTypeResultListAndAuditAlarmByHandle>(s_cache, ModuleNames::NtDll, "ZwAccessCheckByTypeResultListAndAuditAlarmByHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAccessCheckByTypeResultListAndAuditAlarmByHandle(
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
    const auto fn = ResolveZwAccessCheckByTypeResultListAndAuditAlarmByHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, generateOnClose);
}

/// @brief `Zw*` export alias of `NtAcquireCrossVmMutant` (Build 10.0.26340.10032 ref SSN 0x67, ordinal 1864).
using TFnZwAcquireCrossVmMutant = TFnNtAcquireCrossVmMutant;
[[nodiscard]] inline std::expected<TFnZwAcquireCrossVmMutant, NativeError> ResolveZwAcquireCrossVmMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAcquireCrossVmMutant>(s_cache, ModuleNames::NtDll, "ZwAcquireCrossVmMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAcquireCrossVmMutant(NtHandle crossVmMutantHandle, void* userBuffer) noexcept
{
    const auto fn = ResolveZwAcquireCrossVmMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, userBuffer);
}

/// @brief `Zw*` export alias of `NtAcquireProcessActivityReference` (Build 10.0.26340.10032 ref SSN 0x68, ordinal 1865).
using TFnZwAcquireProcessActivityReference = TFnNtAcquireProcessActivityReference;
[[nodiscard]] inline std::expected<TFnZwAcquireProcessActivityReference, NativeError> ResolveZwAcquireProcessActivityReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAcquireProcessActivityReference>(s_cache, ModuleNames::NtDll, "ZwAcquireProcessActivityReference");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAcquireProcessActivityReference(
    NtHandle* activityReferenceHandle,
    NtHandle parentProcessHandle,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveZwAcquireProcessActivityReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activityReferenceHandle, parentProcessHandle, reserved);
}

/// @brief `Zw*` export alias of `NtAddAtom` (Build 10.0.26340.10032 ref SSN 0x47, ordinal 1866).
using TFnZwAddAtom = TFnNtAddAtom;
[[nodiscard]] inline std::expected<TFnZwAddAtom, NativeError> ResolveZwAddAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAddAtom>(s_cache, ModuleNames::NtDll, "ZwAddAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAddAtom(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom) noexcept
{
    const auto fn = ResolveZwAddAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atomName, length, atom);
}

/// @brief `Zw*` export alias of `NtAddAtomEx` (Build 10.0.26340.10032 ref SSN 0x69, ordinal 1867).
using TFnZwAddAtomEx = TFnNtAddAtomEx;
[[nodiscard]] inline std::expected<TFnZwAddAtomEx, NativeError> ResolveZwAddAtomEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAddAtomEx>(s_cache, ModuleNames::NtDll, "ZwAddAtomEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAddAtomEx(const void* source, SizeT length, wchar_t* string, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwAddAtomEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, length, string, flags);
}

/// @brief `Zw*` export alias of `NtAddBootEntry` (Build 10.0.26340.10032 ref SSN 0x6A, ordinal 1868).
using TFnZwAddBootEntry = TFnNtAddBootEntry;
[[nodiscard]] inline std::expected<TFnZwAddBootEntry, NativeError> ResolveZwAddBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAddBootEntry>(s_cache, ModuleNames::NtDll, "ZwAddBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAddBootEntry(const void* source, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwAddBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, outputValue);
}

/// @brief `Zw*` export alias of `NtAddDriverEntry` (Build 10.0.26340.10032 ref SSN 0x6B, ordinal 1869).
using TFnZwAddDriverEntry = TFnNtAddDriverEntry;
[[nodiscard]] inline std::expected<TFnZwAddDriverEntry, NativeError> ResolveZwAddDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAddDriverEntry>(s_cache, ModuleNames::NtDll, "ZwAddDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAddDriverEntry(const void* source, void* userBuffer) noexcept
{
    const auto fn = ResolveZwAddDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, userBuffer);
}

/// @brief `Zw*` export alias of `NtAdjustGroupsToken` (Build 10.0.26340.10032 ref SSN 0x6C, ordinal 1870).
using TFnZwAdjustGroupsToken = TFnNtAdjustGroupsToken;
[[nodiscard]] inline std::expected<TFnZwAdjustGroupsToken, NativeError> ResolveZwAdjustGroupsToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAdjustGroupsToken>(s_cache, ModuleNames::NtDll, "ZwAdjustGroupsToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAdjustGroupsToken(
    NtHandle tokenHandle,
    NtBoolean resetToDefault,
    void* newState,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwAdjustGroupsToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, resetToDefault, newState, outputBufferLength, outputBuffer, returnLength);
}

/// @brief `Zw*` export alias of `NtAdjustPrivilegesToken` (Build 10.0.26340.10032 ref SSN 0x41, ordinal 1871).
using TFnZwAdjustPrivilegesToken = TFnNtAdjustPrivilegesToken;
[[nodiscard]] inline std::expected<TFnZwAdjustPrivilegesToken, NativeError> ResolveZwAdjustPrivilegesToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAdjustPrivilegesToken>(s_cache, ModuleNames::NtDll, "ZwAdjustPrivilegesToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAdjustPrivilegesToken(
    NtHandle tokenHandle,
    NtBoolean disableAllPrivileges,
    void* newState,
    std::uint32_t bufferLength,
    void* previousState,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwAdjustPrivilegesToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, disableAllPrivileges, newState, bufferLength, previousState, returnLength);
}

/// @brief `Zw*` export alias of `NtAdjustTokenClaimsAndDeviceGroups` (Build 10.0.26340.10032 ref SSN 0x6D, ordinal 1872).
using TFnZwAdjustTokenClaimsAndDeviceGroups = TFnNtAdjustTokenClaimsAndDeviceGroups;
[[nodiscard]] inline std::expected<TFnZwAdjustTokenClaimsAndDeviceGroups, NativeError> ResolveZwAdjustTokenClaimsAndDeviceGroups() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAdjustTokenClaimsAndDeviceGroups>(s_cache, ModuleNames::NtDll, "ZwAdjustTokenClaimsAndDeviceGroups");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAdjustTokenClaimsAndDeviceGroups(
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
    const auto fn = ResolveZwAdjustTokenClaimsAndDeviceGroups();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, flag, flag2, flag3, reserved5, reserved6, reserved7, reserved8, reserved9, reserved10, reserved11, reserved12, reserved13, reserved14, reserved15, reserved16);
}

/// @brief `Zw*` export alias of `NtAlertMultipleThreadByThreadId` (Build 10.0.26340.10032 ref SSN 0x6E, ordinal 1873).
using TFnZwAlertMultipleThreadByThreadId = TFnNtAlertMultipleThreadByThreadId;
[[nodiscard]] inline std::expected<TFnZwAlertMultipleThreadByThreadId, NativeError> ResolveZwAlertMultipleThreadByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlertMultipleThreadByThreadId>(s_cache, ModuleNames::NtDll, "ZwAlertMultipleThreadByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlertMultipleThreadByThreadId(
    NtHandle* multipleThreadId,
    std::uint32_t count,
    void* information,
    std::uint32_t informationLength) noexcept
{
    const auto fn = ResolveZwAlertMultipleThreadByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multipleThreadId, count, information, informationLength);
}

/// @brief `Zw*` export alias of `NtAlertResumeThread` (Build 10.0.26340.10032 ref SSN 0x6F, ordinal 1874).
using TFnZwAlertResumeThread = TFnNtAlertResumeThread;
[[nodiscard]] inline std::expected<TFnZwAlertResumeThread, NativeError> ResolveZwAlertResumeThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlertResumeThread>(s_cache, ModuleNames::NtDll, "ZwAlertResumeThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlertResumeThread(NtHandle threadHandle, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwAlertResumeThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, outputValue);
}

/// @brief `Zw*` export alias of `NtAlertThread` (Build 10.0.26340.10032 ref SSN 0x70, ordinal 1875).
using TFnZwAlertThread = TFnNtAlertThread;
[[nodiscard]] inline std::expected<TFnZwAlertThread, NativeError> ResolveZwAlertThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlertThread>(s_cache, ModuleNames::NtDll, "ZwAlertThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlertThread(NtHandle threadHandle) noexcept
{
    const auto fn = ResolveZwAlertThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle);
}

/// @brief `Zw*` export alias of `NtAlertThreadByThreadId` (Build 10.0.26340.10032 ref SSN 0x71, ordinal 1876).
using TFnZwAlertThreadByThreadId = TFnNtAlertThreadByThreadId;
[[nodiscard]] inline std::expected<TFnZwAlertThreadByThreadId, NativeError> ResolveZwAlertThreadByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlertThreadByThreadId>(s_cache, ModuleNames::NtDll, "ZwAlertThreadByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlertThreadByThreadId(NtHandle threadId) noexcept
{
    const auto fn = ResolveZwAlertThreadByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId);
}

/// @brief `Zw*` export alias of `NtAlertThreadByThreadIdEx` (Build 10.0.26340.10032 ref SSN 0x72, ordinal 1877).
using TFnZwAlertThreadByThreadIdEx = TFnNtAlertThreadByThreadIdEx;
[[nodiscard]] inline std::expected<TFnZwAlertThreadByThreadIdEx, NativeError> ResolveZwAlertThreadByThreadIdEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlertThreadByThreadIdEx>(s_cache, ModuleNames::NtDll, "ZwAlertThreadByThreadIdEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlertThreadByThreadIdEx(NtHandle threadId, RtlSrwLock* lock) noexcept
{
    const auto fn = ResolveZwAlertThreadByThreadIdEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId, lock);
}

/// @brief `Zw*` export alias of `NtAllocateLocallyUniqueId` (Build 10.0.26340.10032 ref SSN 0x73, ordinal 1878).
using TFnZwAllocateLocallyUniqueId = TFnNtAllocateLocallyUniqueId;
[[nodiscard]] inline std::expected<TFnZwAllocateLocallyUniqueId, NativeError> ResolveZwAllocateLocallyUniqueId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateLocallyUniqueId>(s_cache, ModuleNames::NtDll, "ZwAllocateLocallyUniqueId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateLocallyUniqueId(LUID* luid) noexcept
{
    const auto fn = ResolveZwAllocateLocallyUniqueId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(luid);
}

/// @brief `Zw*` export alias of `NtAllocateReserveObject` (Build 10.0.26340.10032 ref SSN 0x74, ordinal 1879).
using TFnZwAllocateReserveObject = TFnNtAllocateReserveObject;
[[nodiscard]] inline std::expected<TFnZwAllocateReserveObject, NativeError> ResolveZwAllocateReserveObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateReserveObject>(s_cache, ModuleNames::NtDll, "ZwAllocateReserveObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateReserveObject(
    NtHandle* memoryReserveHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t type) noexcept
{
    const auto fn = ResolveZwAllocateReserveObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryReserveHandle, objectAttributes, type);
}

/// @brief `Zw*` export alias of `NtAllocateUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0x75, ordinal 1880).
using TFnZwAllocateUserPhysicalPages = TFnNtAllocateUserPhysicalPages;
[[nodiscard]] inline std::expected<TFnZwAllocateUserPhysicalPages, NativeError> ResolveZwAllocateUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateUserPhysicalPages>(s_cache, ModuleNames::NtDll, "ZwAllocateUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateUserPhysicalPages(NtHandle processHandle, ULongPtr* numberOfPages, ULongPtr* userPfnArray) noexcept
{
    const auto fn = ResolveZwAllocateUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, numberOfPages, userPfnArray);
}

/// @brief `Zw*` export alias of `NtAllocateUserPhysicalPagesEx` (Build 10.0.26340.10032 ref SSN 0x76, ordinal 1881).
using TFnZwAllocateUserPhysicalPagesEx = TFnNtAllocateUserPhysicalPagesEx;
[[nodiscard]] inline std::expected<TFnZwAllocateUserPhysicalPagesEx, NativeError> ResolveZwAllocateUserPhysicalPagesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateUserPhysicalPagesEx>(s_cache, ModuleNames::NtDll, "ZwAllocateUserPhysicalPagesEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateUserPhysicalPagesEx(
    NtHandle sectionHandle,
    std::uint64_t* outputValue64,
    void** outPointer2,
    std::uint64_t* outputBuffer,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveZwAllocateUserPhysicalPagesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, outputValue64, outPointer2, outputBuffer, optionValue);
}

/// @brief `Zw*` export alias of `NtAllocateUuids` (Build 10.0.26340.10032 ref SSN 0x77, ordinal 1882).
using TFnZwAllocateUuids = TFnNtAllocateUuids;
[[nodiscard]] inline std::expected<TFnZwAllocateUuids, NativeError> ResolveZwAllocateUuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateUuids>(s_cache, ModuleNames::NtDll, "ZwAllocateUuids");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateUuids(
    ULARGE_INTEGER* time,
    std::uint32_t* range,
    std::uint32_t* sequence,
    std::uint8_t* seed) noexcept
{
    const auto fn = ResolveZwAllocateUuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(time, range, sequence, seed);
}

/// @brief `Zw*` export alias of `NtAllocateVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x18, ordinal 1883).
using TFnZwAllocateVirtualMemory = TFnNtAllocateVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwAllocateVirtualMemory, NativeError> ResolveZwAllocateVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwAllocateVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT* regionSize,
    std::uint32_t allocationType,
    std::uint32_t pageProtection) noexcept
{
    const auto fn = ResolveZwAllocateVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, zeroBits, regionSize, allocationType, pageProtection);
}

/// @brief `Zw*` export alias of `NtAllocateVirtualMemoryEx` (Build 10.0.26340.10032 ref SSN 0x78, ordinal 1884).
using TFnZwAllocateVirtualMemoryEx = TFnNtAllocateVirtualMemoryEx;
[[nodiscard]] inline std::expected<TFnZwAllocateVirtualMemoryEx, NativeError> ResolveZwAllocateVirtualMemoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAllocateVirtualMemoryEx>(s_cache, ModuleNames::NtDll, "ZwAllocateVirtualMemoryEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAllocateVirtualMemoryEx(
    NtHandle objectHandle,
    void* baseAddress,
    void** size,
    std::uint32_t allocationType,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveZwAllocateVirtualMemoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, baseAddress, size, allocationType, pageProtection, extendedParameters, parameterCount);
}

/// @brief `Zw*` export alias of `NtAlpcAcceptConnectPort` (Build 10.0.26340.10032 ref SSN 0x79, ordinal 1885).
using TFnZwAlpcAcceptConnectPort = TFnNtAlpcAcceptConnectPort;
[[nodiscard]] inline std::expected<TFnZwAlpcAcceptConnectPort, NativeError> ResolveZwAlpcAcceptConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcAcceptConnectPort>(s_cache, ModuleNames::NtDll, "ZwAlpcAcceptConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcAcceptConnectPort(
    NtHandle* portHandle,
    NtHandle connectionPortHandle,
    std::uint32_t flags,
    ObjectAttributes* objectAttributes,
    void* portAttributes,
    void* portContext,
    PortMessage* connectionRequest,
    void* connectionMessageAttributes,
    NtBoolean acceptConnection) noexcept
{
    const auto fn = ResolveZwAlpcAcceptConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, connectionPortHandle, flags, objectAttributes, portAttributes, portContext, connectionRequest, connectionMessageAttributes, acceptConnection);
}

/// @brief `Zw*` export alias of `NtAlpcCancelMessage` (Build 10.0.26340.10032 ref SSN 0x7A, ordinal 1886).
using TFnZwAlpcCancelMessage = TFnNtAlpcCancelMessage;
[[nodiscard]] inline std::expected<TFnZwAlpcCancelMessage, NativeError> ResolveZwAlpcCancelMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCancelMessage>(s_cache, ModuleNames::NtDll, "ZwAlpcCancelMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCancelMessage(NtHandle portHandle, std::uint32_t flags, void* messageContext) noexcept
{
    const auto fn = ResolveZwAlpcCancelMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, messageContext);
}

/// @brief `Zw*` export alias of `NtAlpcConnectPort` (Build 10.0.26340.10032 ref SSN 0x7B, ordinal 1887).
using TFnZwAlpcConnectPort = TFnNtAlpcConnectPort;
[[nodiscard]] inline std::expected<TFnZwAlpcConnectPort, NativeError> ResolveZwAlpcConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcConnectPort>(s_cache, ModuleNames::NtDll, "ZwAlpcConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcConnectPort(
    NtHandle* portHandle,
    UnicodeString* portName,
    ObjectAttributes* objectAttributes,
    void* portAttributes,
    std::uint32_t flags,
    void* requiredServerSid,
    PortMessage* connectionMessage,
    SizeT* bufferLength,
    void* outMessageAttributes,
    void* inMessageAttributes,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwAlpcConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, objectAttributes, portAttributes, flags, requiredServerSid, connectionMessage, bufferLength, outMessageAttributes, inMessageAttributes, timeout);
}

/// @brief `Zw*` export alias of `NtAlpcConnectPortEx` (Build 10.0.26340.10032 ref SSN 0x7C, ordinal 1888).
using TFnZwAlpcConnectPortEx = TFnNtAlpcConnectPortEx;
[[nodiscard]] inline std::expected<TFnZwAlpcConnectPortEx, NativeError> ResolveZwAlpcConnectPortEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcConnectPortEx>(s_cache, ModuleNames::NtDll, "ZwAlpcConnectPortEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcConnectPortEx(
    NtHandle* portHandle,
    ObjectAttributes* connectionPortObjectAttributes,
    ObjectAttributes* clientPortObjectAttributes,
    void* portAttributes,
    std::uint32_t flags,
    void* serverSecurityRequirements,
    PortMessage* connectionMessage,
    SizeT* bufferLength,
    void* outMessageAttributes,
    void* inMessageAttributes,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwAlpcConnectPortEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, connectionPortObjectAttributes, clientPortObjectAttributes, portAttributes, flags, serverSecurityRequirements, connectionMessage, bufferLength, outMessageAttributes, inMessageAttributes, timeout);
}

/// @brief `Zw*` export alias of `NtAlpcCreatePort` (Build 10.0.26340.10032 ref SSN 0x7D, ordinal 1889).
using TFnZwAlpcCreatePort = TFnNtAlpcCreatePort;
[[nodiscard]] inline std::expected<TFnZwAlpcCreatePort, NativeError> ResolveZwAlpcCreatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCreatePort>(s_cache, ModuleNames::NtDll, "ZwAlpcCreatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCreatePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    void* portAttributes) noexcept
{
    const auto fn = ResolveZwAlpcCreatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, portAttributes);
}

/// @brief `Zw*` export alias of `NtAlpcCreatePortSection` (Build 10.0.26340.10032 ref SSN 0x7E, ordinal 1890).
using TFnZwAlpcCreatePortSection = TFnNtAlpcCreatePortSection;
[[nodiscard]] inline std::expected<TFnZwAlpcCreatePortSection, NativeError> ResolveZwAlpcCreatePortSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCreatePortSection>(s_cache, ModuleNames::NtDll, "ZwAlpcCreatePortSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCreatePortSection(
    NtHandle portHandle,
    std::uint32_t flags,
    NtHandle sectionHandle,
    void* outputBuffer,
    std::uint64_t* outputValue64,
    SizeT* size) noexcept
{
    const auto fn = ResolveZwAlpcCreatePortSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, sectionHandle, outputBuffer, outputValue64, size);
}

/// @brief `Zw*` export alias of `NtAlpcCreateResourceReserve` (Build 10.0.26340.10032 ref SSN 0x7F, ordinal 1891).
using TFnZwAlpcCreateResourceReserve = TFnNtAlpcCreateResourceReserve;
[[nodiscard]] inline std::expected<TFnZwAlpcCreateResourceReserve, NativeError> ResolveZwAlpcCreateResourceReserve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCreateResourceReserve>(s_cache, ModuleNames::NtDll, "ZwAlpcCreateResourceReserve");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCreateResourceReserve(
    NtHandle portHandle,
    char character,
    SizeT length,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwAlpcCreateResourceReserve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, character, length, outputValue);
}

/// @brief `Zw*` export alias of `NtAlpcCreateSectionView` (Build 10.0.26340.10032 ref SSN 0x80, ordinal 1892).
using TFnZwAlpcCreateSectionView = TFnNtAlpcCreateSectionView;
[[nodiscard]] inline std::expected<TFnZwAlpcCreateSectionView, NativeError> ResolveZwAlpcCreateSectionView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCreateSectionView>(s_cache, ModuleNames::NtDll, "ZwAlpcCreateSectionView");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCreateSectionView(NtHandle portHandle, std::uint32_t flags, void* viewAttributes) noexcept
{
    const auto fn = ResolveZwAlpcCreateSectionView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, viewAttributes);
}

/// @brief `Zw*` export alias of `NtAlpcCreateSecurityContext` (Build 10.0.26340.10032 ref SSN 0x81, ordinal 1893).
using TFnZwAlpcCreateSecurityContext = TFnNtAlpcCreateSecurityContext;
[[nodiscard]] inline std::expected<TFnZwAlpcCreateSecurityContext, NativeError> ResolveZwAlpcCreateSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcCreateSecurityContext>(s_cache, ModuleNames::NtDll, "ZwAlpcCreateSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcCreateSecurityContext(NtHandle portHandle, std::uint32_t flags, void* securityAttribute) noexcept
{
    const auto fn = ResolveZwAlpcCreateSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, securityAttribute);
}

/// @brief `Zw*` export alias of `NtAlpcDeletePortSection` (Build 10.0.26340.10032 ref SSN 0x82, ordinal 1894).
using TFnZwAlpcDeletePortSection = TFnNtAlpcDeletePortSection;
[[nodiscard]] inline std::expected<TFnZwAlpcDeletePortSection, NativeError> ResolveZwAlpcDeletePortSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcDeletePortSection>(s_cache, ModuleNames::NtDll, "ZwAlpcDeletePortSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcDeletePortSection(NtHandle portHandle, std::uint32_t flags, NtHandle sectionHandle) noexcept
{
    const auto fn = ResolveZwAlpcDeletePortSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, sectionHandle);
}

/// @brief `Zw*` export alias of `NtAlpcDeleteResourceReserve` (Build 10.0.26340.10032 ref SSN 0x83, ordinal 1895).
using TFnZwAlpcDeleteResourceReserve = TFnNtAlpcDeleteResourceReserve;
[[nodiscard]] inline std::expected<TFnZwAlpcDeleteResourceReserve, NativeError> ResolveZwAlpcDeleteResourceReserve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcDeleteResourceReserve>(s_cache, ModuleNames::NtDll, "ZwAlpcDeleteResourceReserve");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcDeleteResourceReserve(NtHandle portHandle, std::uint32_t flags, NtHandle resourceId) noexcept
{
    const auto fn = ResolveZwAlpcDeleteResourceReserve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, resourceId);
}

/// @brief `Zw*` export alias of `NtAlpcDeleteSectionView` (Build 10.0.26340.10032 ref SSN 0x84, ordinal 1896).
using TFnZwAlpcDeleteSectionView = TFnNtAlpcDeleteSectionView;
[[nodiscard]] inline std::expected<TFnZwAlpcDeleteSectionView, NativeError> ResolveZwAlpcDeleteSectionView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcDeleteSectionView>(s_cache, ModuleNames::NtDll, "ZwAlpcDeleteSectionView");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcDeleteSectionView(NtHandle portHandle, std::uint32_t flags, void* viewBase) noexcept
{
    const auto fn = ResolveZwAlpcDeleteSectionView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, viewBase);
}

/// @brief `Zw*` export alias of `NtAlpcDeleteSecurityContext` (Build 10.0.26340.10032 ref SSN 0x85, ordinal 1897).
using TFnZwAlpcDeleteSecurityContext = TFnNtAlpcDeleteSecurityContext;
[[nodiscard]] inline std::expected<TFnZwAlpcDeleteSecurityContext, NativeError> ResolveZwAlpcDeleteSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcDeleteSecurityContext>(s_cache, ModuleNames::NtDll, "ZwAlpcDeleteSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcDeleteSecurityContext(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle) noexcept
{
    const auto fn = ResolveZwAlpcDeleteSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, contextHandle);
}

/// @brief `Zw*` export alias of `NtAlpcDisconnectPort` (Build 10.0.26340.10032 ref SSN 0x86, ordinal 1898).
using TFnZwAlpcDisconnectPort = TFnNtAlpcDisconnectPort;
[[nodiscard]] inline std::expected<TFnZwAlpcDisconnectPort, NativeError> ResolveZwAlpcDisconnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcDisconnectPort>(s_cache, ModuleNames::NtDll, "ZwAlpcDisconnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcDisconnectPort(NtHandle portHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwAlpcDisconnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags);
}

/// @brief `Zw*` export alias of `NtAlpcImpersonateClientContainerOfPort` (Build 10.0.26340.10032 ref SSN 0x87, ordinal 1899).
using TFnZwAlpcImpersonateClientContainerOfPort = TFnNtAlpcImpersonateClientContainerOfPort;
[[nodiscard]] inline std::expected<TFnZwAlpcImpersonateClientContainerOfPort, NativeError> ResolveZwAlpcImpersonateClientContainerOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcImpersonateClientContainerOfPort>(s_cache, ModuleNames::NtDll, "ZwAlpcImpersonateClientContainerOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcImpersonateClientContainerOfPort(NtHandle portHandle, void* portMessage, char character) noexcept
{
    const auto fn = ResolveZwAlpcImpersonateClientContainerOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, character);
}

/// @brief `Zw*` export alias of `NtAlpcImpersonateClientOfPort` (Build 10.0.26340.10032 ref SSN 0x88, ordinal 1900).
using TFnZwAlpcImpersonateClientOfPort = TFnNtAlpcImpersonateClientOfPort;
[[nodiscard]] inline std::expected<TFnZwAlpcImpersonateClientOfPort, NativeError> ResolveZwAlpcImpersonateClientOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcImpersonateClientOfPort>(s_cache, ModuleNames::NtDll, "ZwAlpcImpersonateClientOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcImpersonateClientOfPort(NtHandle portHandle, PortMessage* message, void* flags) noexcept
{
    const auto fn = ResolveZwAlpcImpersonateClientOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, flags);
}

/// @brief `Zw*` export alias of `NtAlpcOpenSenderProcess` (Build 10.0.26340.10032 ref SSN 0x89, ordinal 1901).
using TFnZwAlpcOpenSenderProcess = TFnNtAlpcOpenSenderProcess;
[[nodiscard]] inline std::expected<TFnZwAlpcOpenSenderProcess, NativeError> ResolveZwAlpcOpenSenderProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcOpenSenderProcess>(s_cache, ModuleNames::NtDll, "ZwAlpcOpenSenderProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcOpenSenderProcess(
    NtHandle* senderProcessHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    ULongPtr desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwAlpcOpenSenderProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(senderProcessHandle, portHandle, inputBuffer, flags, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtAlpcOpenSenderThread` (Build 10.0.26340.10032 ref SSN 0x8A, ordinal 1902).
using TFnZwAlpcOpenSenderThread = TFnNtAlpcOpenSenderThread;
[[nodiscard]] inline std::expected<TFnZwAlpcOpenSenderThread, NativeError> ResolveZwAlpcOpenSenderThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcOpenSenderThread>(s_cache, ModuleNames::NtDll, "ZwAlpcOpenSenderThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcOpenSenderThread(
    NtHandle* senderThreadHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    std::uint32_t flags2,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwAlpcOpenSenderThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(senderThreadHandle, portHandle, inputBuffer, flags, flags2, objectAttributes);
}

/// @brief `Zw*` export alias of `NtAlpcQueryInformation` (Build 10.0.26340.10032 ref SSN 0x8B, ordinal 1903).
using TFnZwAlpcQueryInformation = TFnNtAlpcQueryInformation;
[[nodiscard]] inline std::expected<TFnZwAlpcQueryInformation, NativeError> ResolveZwAlpcQueryInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcQueryInformation>(s_cache, ModuleNames::NtDll, "ZwAlpcQueryInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcQueryInformation(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwAlpcQueryInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, length, returnLength);
}

/// @brief `Zw*` export alias of `NtAlpcQueryInformationMessage` (Build 10.0.26340.10032 ref SSN 0x8C, ordinal 1904).
using TFnZwAlpcQueryInformationMessage = TFnNtAlpcQueryInformationMessage;
[[nodiscard]] inline std::expected<TFnZwAlpcQueryInformationMessage, NativeError> ResolveZwAlpcQueryInformationMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcQueryInformationMessage>(s_cache, ModuleNames::NtDll, "ZwAlpcQueryInformationMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcQueryInformationMessage(
    NtHandle portHandle,
    PortMessage* portMessage,
    AlpcMessageInformationClass messageInformationClass,
    void* messageInformation,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwAlpcQueryInformationMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, messageInformationClass, messageInformation, length, returnLength);
}

/// @brief `Zw*` export alias of `NtAlpcRevokeSecurityContext` (Build 10.0.26340.10032 ref SSN 0x8D, ordinal 1905).
using TFnZwAlpcRevokeSecurityContext = TFnNtAlpcRevokeSecurityContext;
[[nodiscard]] inline std::expected<TFnZwAlpcRevokeSecurityContext, NativeError> ResolveZwAlpcRevokeSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcRevokeSecurityContext>(s_cache, ModuleNames::NtDll, "ZwAlpcRevokeSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcRevokeSecurityContext(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle) noexcept
{
    const auto fn = ResolveZwAlpcRevokeSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, contextHandle);
}

/// @brief `Zw*` export alias of `NtAlpcSendWaitReceivePort` (Build 10.0.26340.10032 ref SSN 0x8E, ordinal 1906).
using TFnZwAlpcSendWaitReceivePort = TFnNtAlpcSendWaitReceivePort;
[[nodiscard]] inline std::expected<TFnZwAlpcSendWaitReceivePort, NativeError> ResolveZwAlpcSendWaitReceivePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcSendWaitReceivePort>(s_cache, ModuleNames::NtDll, "ZwAlpcSendWaitReceivePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcSendWaitReceivePort(
    NtHandle portHandle,
    void* kevent,
    void* portMessage,
    void* alpcMessageAttributes,
    void* portMessage2,
    std::uint64_t* outputValue64,
    void* alpcMessageAttributes2,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwAlpcSendWaitReceivePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, kevent, portMessage, alpcMessageAttributes, portMessage2, outputValue64, alpcMessageAttributes2, timeout);
}

/// @brief `Zw*` export alias of `NtAlpcSetInformation` (Build 10.0.26340.10032 ref SSN 0x8F, ordinal 1907).
using TFnZwAlpcSetInformation = TFnNtAlpcSetInformation;
[[nodiscard]] inline std::expected<TFnZwAlpcSetInformation, NativeError> ResolveZwAlpcSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAlpcSetInformation>(s_cache, ModuleNames::NtDll, "ZwAlpcSetInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAlpcSetInformation(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length) noexcept
{
    const auto fn = ResolveZwAlpcSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, length);
}

/// @brief `Zw*` export alias of `NtApphelpCacheControl` (Build 10.0.26340.10032 ref SSN 0x4C, ordinal 1908).
using TFnZwApphelpCacheControl = TFnNtApphelpCacheControl;
[[nodiscard]] inline std::expected<TFnZwApphelpCacheControl, NativeError> ResolveZwApphelpCacheControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwApphelpCacheControl>(s_cache, ModuleNames::NtDll, "ZwApphelpCacheControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwApphelpCacheControl(LockOperation lockOperation, const void* inputBuffer) noexcept
{
    const auto fn = ResolveZwApphelpCacheControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lockOperation, inputBuffer);
}

/// @brief `Zw*` export alias of `NtAreMappedFilesTheSame` (Build 10.0.26340.10032 ref SSN 0x90, ordinal 1909).
using TFnZwAreMappedFilesTheSame = TFnNtAreMappedFilesTheSame;
[[nodiscard]] inline std::expected<TFnZwAreMappedFilesTheSame, NativeError> ResolveZwAreMappedFilesTheSame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAreMappedFilesTheSame>(s_cache, ModuleNames::NtDll, "ZwAreMappedFilesTheSame");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAreMappedFilesTheSame(void* file1MappedAsAnImage, void* file2MappedAsFile) noexcept
{
    const auto fn = ResolveZwAreMappedFilesTheSame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file1MappedAsAnImage, file2MappedAsFile);
}

/// @brief `Zw*` export alias of `NtAssignProcessToJobObject` (Build 10.0.26340.10032 ref SSN 0x91, ordinal 1910).
using TFnZwAssignProcessToJobObject = TFnNtAssignProcessToJobObject;
[[nodiscard]] inline std::expected<TFnZwAssignProcessToJobObject, NativeError> ResolveZwAssignProcessToJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAssignProcessToJobObject>(s_cache, ModuleNames::NtDll, "ZwAssignProcessToJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAssignProcessToJobObject(NtHandle jobHandle, NtHandle processHandle) noexcept
{
    const auto fn = ResolveZwAssignProcessToJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, processHandle);
}

/// @brief `Zw*` export alias of `NtAssociateWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0x92, ordinal 1911).
using TFnZwAssociateWaitCompletionPacket = TFnNtAssociateWaitCompletionPacket;
[[nodiscard]] inline std::expected<TFnZwAssociateWaitCompletionPacket, NativeError> ResolveZwAssociateWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwAssociateWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "ZwAssociateWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwAssociateWaitCompletionPacket(
    NtHandle waitCompletionPacketHandle,
    NtHandle ioCompletionHandle,
    NtHandle targetObjectHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation,
    NtBoolean* alreadySignaled) noexcept
{
    const auto fn = ResolveZwAssociateWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, ioCompletionHandle, targetObjectHandle, keyContext, apcContext, ioStatus, ioStatusInformation, alreadySignaled);
}

/// @brief `Zw*` export alias of `NtCallEnclave` (Build 10.0.26340.10032 ref SSN 0x93, ordinal 1912).
using TFnZwCallEnclave = TFnNtCallEnclave;
[[nodiscard]] inline std::expected<TFnZwCallEnclave, NativeError> ResolveZwCallEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCallEnclave>(s_cache, ModuleNames::NtDll, "ZwCallEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCallEnclave(
    void* routine,
    void* parameter,
    NtBoolean waitForThread,
    void** returnValue) noexcept
{
    const auto fn = ResolveZwCallEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(routine, parameter, waitForThread, returnValue);
}

/// @brief `Zw*` export alias of `NtCallbackReturn` (Build 10.0.26340.10032 ref SSN 0x5, ordinal 1913).
using TFnZwCallbackReturn = TFnNtCallbackReturn;
[[nodiscard]] inline std::expected<TFnZwCallbackReturn, NativeError> ResolveZwCallbackReturn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCallbackReturn>(s_cache, ModuleNames::NtDll, "ZwCallbackReturn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCallbackReturn(void* outputBuffer, std::uint32_t outputLength, NtStatus status) noexcept
{
    const auto fn = ResolveZwCallbackReturn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputLength, status);
}

/// @brief `Zw*` export alias of `NtCancelIoFile` (Build 10.0.26340.10032 ref SSN 0x5D, ordinal 1914).
using TFnZwCancelIoFile = TFnNtCancelIoFile;
[[nodiscard]] inline std::expected<TFnZwCancelIoFile, NativeError> ResolveZwCancelIoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelIoFile>(s_cache, ModuleNames::NtDll, "ZwCancelIoFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelIoFile(NtHandle fileHandle, IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveZwCancelIoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock);
}

/// @brief `Zw*` export alias of `NtCancelIoFileEx` (Build 10.0.26340.10032 ref SSN 0x94, ordinal 1915).
using TFnZwCancelIoFileEx = TFnNtCancelIoFileEx;
[[nodiscard]] inline std::expected<TFnZwCancelIoFileEx, NativeError> ResolveZwCancelIoFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelIoFileEx>(s_cache, ModuleNames::NtDll, "ZwCancelIoFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelIoFileEx(
    NtHandle fileHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveZwCancelIoFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioRequestToCancel, ioStatusBlock);
}

/// @brief `Zw*` export alias of `NtCancelSynchronousIoFile` (Build 10.0.26340.10032 ref SSN 0x95, ordinal 1916).
using TFnZwCancelSynchronousIoFile = TFnNtCancelSynchronousIoFile;
[[nodiscard]] inline std::expected<TFnZwCancelSynchronousIoFile, NativeError> ResolveZwCancelSynchronousIoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelSynchronousIoFile>(s_cache, ModuleNames::NtDll, "ZwCancelSynchronousIoFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelSynchronousIoFile(
    NtHandle threadHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveZwCancelSynchronousIoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, ioRequestToCancel, ioStatusBlock);
}

/// @brief `Zw*` export alias of `NtCancelTimer` (Build 10.0.26340.10032 ref SSN 0x61, ordinal 1917).
using TFnZwCancelTimer = TFnNtCancelTimer;
[[nodiscard]] inline std::expected<TFnZwCancelTimer, NativeError> ResolveZwCancelTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelTimer>(s_cache, ModuleNames::NtDll, "ZwCancelTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelTimer(NtHandle timerHandle, NtBoolean* currentState) noexcept
{
    const auto fn = ResolveZwCancelTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, currentState);
}

/// @brief `Zw*` export alias of `NtCancelTimer2` (Build 10.0.26340.10032 ref SSN 0x96, ordinal 1918).
using TFnZwCancelTimer2 = TFnNtCancelTimer2;
[[nodiscard]] inline std::expected<TFnZwCancelTimer2, NativeError> ResolveZwCancelTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelTimer2>(s_cache, ModuleNames::NtDll, "ZwCancelTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelTimer2(NtHandle timerHandle, void* parameters) noexcept
{
    const auto fn = ResolveZwCancelTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, parameters);
}

/// @brief `Zw*` export alias of `NtCancelWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0x97, ordinal 1919).
using TFnZwCancelWaitCompletionPacket = TFnNtCancelWaitCompletionPacket;
[[nodiscard]] inline std::expected<TFnZwCancelWaitCompletionPacket, NativeError> ResolveZwCancelWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCancelWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "ZwCancelWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCancelWaitCompletionPacket(NtHandle waitCompletionPacketHandle, NtBoolean removeSignaledPacket) noexcept
{
    const auto fn = ResolveZwCancelWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, removeSignaledPacket);
}

/// @brief `Zw*` export alias of `NtChangeProcessState` (Build 10.0.26340.10032 ref SSN 0x98, ordinal 1920).
using TFnZwChangeProcessState = TFnNtChangeProcessState;
[[nodiscard]] inline std::expected<TFnZwChangeProcessState, NativeError> ResolveZwChangeProcessState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwChangeProcessState>(s_cache, ModuleNames::NtDll, "ZwChangeProcessState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwChangeProcessState(
    NtHandle processStateChangeHandle,
    NtHandle processHandle,
    ProcessStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveZwChangeProcessState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processStateChangeHandle, processHandle, stateChangeType, extendedInformation, extendedInformationLength, reserved);
}

/// @brief `Zw*` export alias of `NtChangeThreadState` (Build 10.0.26340.10032 ref SSN 0x99, ordinal 1921).
using TFnZwChangeThreadState = TFnNtChangeThreadState;
[[nodiscard]] inline std::expected<TFnZwChangeThreadState, NativeError> ResolveZwChangeThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwChangeThreadState>(s_cache, ModuleNames::NtDll, "ZwChangeThreadState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwChangeThreadState(
    NtHandle threadStateChangeHandle,
    NtHandle threadHandle,
    ThreadStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveZwChangeThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStateChangeHandle, threadHandle, stateChangeType, extendedInformation, extendedInformationLength, reserved);
}

/// @brief `Zw*` export alias of `NtClearEvent` (Build 10.0.26340.10032 ref SSN 0x3E, ordinal 1922).
using TFnZwClearEvent = TFnNtClearEvent;
[[nodiscard]] inline std::expected<TFnZwClearEvent, NativeError> ResolveZwClearEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwClearEvent>(s_cache, ModuleNames::NtDll, "ZwClearEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwClearEvent(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveZwClearEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief `Zw*` export alias of `NtClose` (Build 10.0.26340.10032 ref SSN 0xF, ordinal 1923).
using TFnZwClose = TFnNtClose;
[[nodiscard]] inline std::expected<TFnZwClose, NativeError> ResolveZwClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwClose>(s_cache, ModuleNames::NtDll, "ZwClose");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwClose(NtHandle handle) noexcept
{
    const auto fn = ResolveZwClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief `Zw*` export alias of `NtCloseObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x3B, ordinal 1924).
using TFnZwCloseObjectAuditAlarm = TFnNtCloseObjectAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwCloseObjectAuditAlarm, NativeError> ResolveZwCloseObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCloseObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwCloseObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCloseObjectAuditAlarm(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose) noexcept
{
    const auto fn = ResolveZwCloseObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}

/// @brief `Zw*` export alias of `NtCommitComplete` (Build 10.0.26340.10032 ref SSN 0x9A, ordinal 1925).
using TFnZwCommitComplete = TFnNtCommitComplete;
[[nodiscard]] inline std::expected<TFnZwCommitComplete, NativeError> ResolveZwCommitComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCommitComplete>(s_cache, ModuleNames::NtDll, "ZwCommitComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCommitComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwCommitComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtCommitEnlistment` (Build 10.0.26340.10032 ref SSN 0x9B, ordinal 1926).
using TFnZwCommitEnlistment = TFnNtCommitEnlistment;
[[nodiscard]] inline std::expected<TFnZwCommitEnlistment, NativeError> ResolveZwCommitEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCommitEnlistment>(s_cache, ModuleNames::NtDll, "ZwCommitEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCommitEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwCommitEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtCommitRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x9C, ordinal 1927).
using TFnZwCommitRegistryTransaction = TFnNtCommitRegistryTransaction;
[[nodiscard]] inline std::expected<TFnZwCommitRegistryTransaction, NativeError> ResolveZwCommitRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCommitRegistryTransaction>(s_cache, ModuleNames::NtDll, "ZwCommitRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCommitRegistryTransaction(NtHandle registryTransactionHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCommitRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, flags);
}

/// @brief `Zw*` export alias of `NtCommitTransaction` (Build 10.0.26340.10032 ref SSN 0x9D, ordinal 1928).
using TFnZwCommitTransaction = TFnNtCommitTransaction;
[[nodiscard]] inline std::expected<TFnZwCommitTransaction, NativeError> ResolveZwCommitTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCommitTransaction>(s_cache, ModuleNames::NtDll, "ZwCommitTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCommitTransaction(NtHandle transactionHandle, NtBoolean wait) noexcept
{
    const auto fn = ResolveZwCommitTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, wait);
}

/// @brief `Zw*` export alias of `NtCompactKeys` (Build 10.0.26340.10032 ref SSN 0x9E, ordinal 1929).
using TFnZwCompactKeys = TFnNtCompactKeys;
[[nodiscard]] inline std::expected<TFnZwCompactKeys, NativeError> ResolveZwCompactKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompactKeys>(s_cache, ModuleNames::NtDll, "ZwCompactKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompactKeys(SizeT length, const void* source) noexcept
{
    const auto fn = ResolveZwCompactKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, source);
}

/// @brief `Zw*` export alias of `NtCompareObjects` (Build 10.0.26340.10032 ref SSN 0x9F, ordinal 1930).
using TFnZwCompareObjects = TFnNtCompareObjects;
[[nodiscard]] inline std::expected<TFnZwCompareObjects, NativeError> ResolveZwCompareObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompareObjects>(s_cache, ModuleNames::NtDll, "ZwCompareObjects");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompareObjects(NtHandle firstObjectHandle, NtHandle secondObjectHandle) noexcept
{
    const auto fn = ResolveZwCompareObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstObjectHandle, secondObjectHandle);
}

/// @brief `Zw*` export alias of `NtCompareSigningLevels` (Build 10.0.26340.10032 ref SSN 0xA0, ordinal 1931).
using TFnZwCompareSigningLevels = TFnNtCompareSigningLevels;
[[nodiscard]] inline std::expected<TFnZwCompareSigningLevels, NativeError> ResolveZwCompareSigningLevels() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompareSigningLevels>(s_cache, ModuleNames::NtDll, "ZwCompareSigningLevels");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompareSigningLevels(std::uint8_t firstSigningLevel, std::uint8_t secondSigningLevel) noexcept
{
    const auto fn = ResolveZwCompareSigningLevels();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstSigningLevel, secondSigningLevel);
}

/// @brief `Zw*` export alias of `NtCompareTokens` (Build 10.0.26340.10032 ref SSN 0xA1, ordinal 1932).
using TFnZwCompareTokens = TFnNtCompareTokens;
[[nodiscard]] inline std::expected<TFnZwCompareTokens, NativeError> ResolveZwCompareTokens() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompareTokens>(s_cache, ModuleNames::NtDll, "ZwCompareTokens");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompareTokens(NtHandle firstTokenHandle, NtHandle secondTokenHandle, NtBoolean* equal) noexcept
{
    const auto fn = ResolveZwCompareTokens();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstTokenHandle, secondTokenHandle, equal);
}

/// @brief `Zw*` export alias of `NtCompleteConnectPort` (Build 10.0.26340.10032 ref SSN 0xA2, ordinal 1933).
using TFnZwCompleteConnectPort = TFnNtCompleteConnectPort;
[[nodiscard]] inline std::expected<TFnZwCompleteConnectPort, NativeError> ResolveZwCompleteConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompleteConnectPort>(s_cache, ModuleNames::NtDll, "ZwCompleteConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompleteConnectPort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveZwCompleteConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief `Zw*` export alias of `NtCompressKey` (Build 10.0.26340.10032 ref SSN 0xA3, ordinal 1934).
using TFnZwCompressKey = TFnNtCompressKey;
[[nodiscard]] inline std::expected<TFnZwCompressKey, NativeError> ResolveZwCompressKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCompressKey>(s_cache, ModuleNames::NtDll, "ZwCompressKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCompressKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveZwCompressKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief `Zw*` export alias of `NtConnectPort` (Build 10.0.26340.10032 ref SSN 0xA4, ordinal 1935).
using TFnZwConnectPort = TFnNtConnectPort;
[[nodiscard]] inline std::expected<TFnZwConnectPort, NativeError> ResolveZwConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwConnectPort>(s_cache, ModuleNames::NtDll, "ZwConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwConnectPort(
    NtHandle* portHandle,
    UnicodeString* portName,
    void* securityQos,
    void* clientView,
    void* serverView,
    std::uint32_t* maxMessageLength,
    void* connectionInformation,
    std::uint32_t* connectionInformationLength) noexcept
{
    const auto fn = ResolveZwConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, securityQos, clientView, serverView, maxMessageLength, connectionInformation, connectionInformationLength);
}

/// @brief `Zw*` export alias of `NtContinue` (Build 10.0.26340.10032 ref SSN 0x43, ordinal 1936).
using TFnZwContinue = TFnNtContinue;
[[nodiscard]] inline std::expected<TFnZwContinue, NativeError> ResolveZwContinue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwContinue>(s_cache, ModuleNames::NtDll, "ZwContinue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwContinue(void* contextRecord, NtBoolean testAlert) noexcept
{
    const auto fn = ResolveZwContinue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextRecord, testAlert);
}

/// @brief `Zw*` export alias of `NtContinueEx` (Build 10.0.26340.10032 ref SSN 0xA5, ordinal 1937).
using TFnZwContinueEx = TFnNtContinueEx;
[[nodiscard]] inline std::expected<TFnZwContinueEx, NativeError> ResolveZwContinueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwContinueEx>(s_cache, ModuleNames::NtDll, "ZwContinueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwContinueEx(void* contextRecord, void* continueArgument) noexcept
{
    const auto fn = ResolveZwContinueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextRecord, continueArgument);
}

/// @brief `Zw*` export alias of `NtConvertBetweenAuxiliaryCounterAndPerformanceCounter` (Build 10.0.26340.10032 ref SSN 0xA6, ordinal 1938).
using TFnZwConvertBetweenAuxiliaryCounterAndPerformanceCounter = TFnNtConvertBetweenAuxiliaryCounterAndPerformanceCounter;
[[nodiscard]] inline std::expected<TFnZwConvertBetweenAuxiliaryCounterAndPerformanceCounter, NativeError> ResolveZwConvertBetweenAuxiliaryCounterAndPerformanceCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwConvertBetweenAuxiliaryCounterAndPerformanceCounter>(s_cache, ModuleNames::NtDll, "ZwConvertBetweenAuxiliaryCounterAndPerformanceCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwConvertBetweenAuxiliaryCounterAndPerformanceCounter(
    NtBoolean convertAuxiliaryToPerformanceCounter,
    LARGE_INTEGER* performanceOrAuxiliaryCounterValue,
    LARGE_INTEGER* convertedValue,
    LARGE_INTEGER* conversionError) noexcept
{
    const auto fn = ResolveZwConvertBetweenAuxiliaryCounterAndPerformanceCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(convertAuxiliaryToPerformanceCounter, performanceOrAuxiliaryCounterValue, convertedValue, conversionError);
}

/// @brief `Zw*` export alias of `NtCopyFileChunk` (Build 10.0.26340.10032 ref SSN 0xA7, ordinal 1939).
using TFnZwCopyFileChunk = TFnNtCopyFileChunk;
[[nodiscard]] inline std::expected<TFnZwCopyFileChunk, NativeError> ResolveZwCopyFileChunk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCopyFileChunk>(s_cache, ModuleNames::NtDll, "ZwCopyFileChunk");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCopyFileChunk(
    NtHandle fileHandle,
    NtHandle fileHandle2,
    NtHandle eventHandle,
    IoStatusBlock* ioStatusBlock,
    SizeT numberOfBytes,
    const wchar_t* newFileName,
    const wchar_t* existingFileName,
    void* userBuffer,
    void* userBuffer2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCopyFileChunk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, fileHandle2, eventHandle, ioStatusBlock, numberOfBytes, newFileName, existingFileName, userBuffer, userBuffer2, flags);
}

/// @brief `Zw*` export alias of `NtCreateCpuPartition` (Build 10.0.26340.10032 ref SSN 0xA8, ordinal 1940).
using TFnZwCreateCpuPartition = TFnNtCreateCpuPartition;
[[nodiscard]] inline std::expected<TFnZwCreateCpuPartition, NativeError> ResolveZwCreateCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateCpuPartition>(s_cache, ModuleNames::NtDll, "ZwCreateCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateCpuPartition(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    CpuPartitionExtendedParameter* extendedParameters,
    std::uint32_t extendedParameterCount) noexcept
{
    const auto fn = ResolveZwCreateCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, desiredAccess, objectAttributes, extendedParameters, extendedParameterCount);
}

/// @brief `Zw*` export alias of `NtCreateCrossVmEvent` (Build 10.0.26340.10032 ref SSN 0xA9, ordinal 1941).
using TFnZwCreateCrossVmEvent = TFnNtCreateCrossVmEvent;
[[nodiscard]] inline std::expected<TFnZwCreateCrossVmEvent, NativeError> ResolveZwCreateCrossVmEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateCrossVmEvent>(s_cache, ModuleNames::NtDll, "ZwCreateCrossVmEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateCrossVmEvent(
    NtHandle* crossVmEvent,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmEventFlags,
    const GUID* vmId,
    const GUID* serviceId) noexcept
{
    const auto fn = ResolveZwCreateCrossVmEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEvent, desiredAccess, objectAttributes, crossVmEventFlags, vmId, serviceId);
}

/// @brief `Zw*` export alias of `NtCreateCrossVmMutant` (Build 10.0.26340.10032 ref SSN 0xAA, ordinal 1942).
using TFnZwCreateCrossVmMutant = TFnNtCreateCrossVmMutant;
[[nodiscard]] inline std::expected<TFnZwCreateCrossVmMutant, NativeError> ResolveZwCreateCrossVmMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateCrossVmMutant>(s_cache, ModuleNames::NtDll, "ZwCreateCrossVmMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateCrossVmMutant(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmMutantFlags,
    const GUID* vmId,
    const GUID* serviceId) noexcept
{
    const auto fn = ResolveZwCreateCrossVmMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, desiredAccess, objectAttributes, crossVmMutantFlags, vmId, serviceId);
}

/// @brief `Zw*` export alias of `NtCreateDebugObject` (Build 10.0.26340.10032 ref SSN 0xAB, ordinal 1943).
using TFnZwCreateDebugObject = TFnNtCreateDebugObject;
[[nodiscard]] inline std::expected<TFnZwCreateDebugObject, NativeError> ResolveZwCreateDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateDebugObject>(s_cache, ModuleNames::NtDll, "ZwCreateDebugObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateDebugObject(
    NtHandle* debugObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, desiredAccess, objectAttributes, flags);
}

/// @brief `Zw*` export alias of `NtCreateDirectoryObject` (Build 10.0.26340.10032 ref SSN 0xAC, ordinal 1944).
using TFnZwCreateDirectoryObject = TFnNtCreateDirectoryObject;
[[nodiscard]] inline std::expected<TFnZwCreateDirectoryObject, NativeError> ResolveZwCreateDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateDirectoryObject>(s_cache, ModuleNames::NtDll, "ZwCreateDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateDirectoryObject(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwCreateDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtCreateDirectoryObjectEx` (Build 10.0.26340.10032 ref SSN 0xAD, ordinal 1945).
using TFnZwCreateDirectoryObjectEx = TFnNtCreateDirectoryObjectEx;
[[nodiscard]] inline std::expected<TFnZwCreateDirectoryObjectEx, NativeError> ResolveZwCreateDirectoryObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateDirectoryObjectEx>(s_cache, ModuleNames::NtDll, "ZwCreateDirectoryObjectEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateDirectoryObjectEx(
    NtHandle* directoryObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle directoryHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateDirectoryObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryObjectHandle, desiredAccess, objectAttributes, directoryHandle, flags);
}

/// @brief `Zw*` export alias of `NtCreateEnclave` (Build 10.0.26340.10032 ref SSN 0xAE, ordinal 1946).
using TFnZwCreateEnclave = TFnNtCreateEnclave;
[[nodiscard]] inline std::expected<TFnZwCreateEnclave, NativeError> ResolveZwCreateEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateEnclave>(s_cache, ModuleNames::NtDll, "ZwCreateEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateEnclave(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT size,
    SizeT initialCommitment,
    std::uint32_t enclaveType,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveZwCreateEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, zeroBits, size, initialCommitment, enclaveType, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief `Zw*` export alias of `NtCreateEnlistment` (Build 10.0.26340.10032 ref SSN 0xAF, ordinal 1947).
using TFnZwCreateEnlistment = TFnNtCreateEnlistment;
[[nodiscard]] inline std::expected<TFnZwCreateEnlistment, NativeError> ResolveZwCreateEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateEnlistment>(s_cache, ModuleNames::NtDll, "ZwCreateEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateEnlistment(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    NtHandle transactionHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    std::uint32_t notificationMask,
    void* enlistmentKey) noexcept
{
    const auto fn = ResolveZwCreateEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, desiredAccess, resourceManagerHandle, transactionHandle, objectAttributes, createOptions, notificationMask, enlistmentKey);
}

/// @brief `Zw*` export alias of `NtCreateEvent` (Build 10.0.26340.10032 ref SSN 0x48, ordinal 1948).
using TFnZwCreateEvent = TFnNtCreateEvent;
[[nodiscard]] inline std::expected<TFnZwCreateEvent, NativeError> ResolveZwCreateEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateEvent>(s_cache, ModuleNames::NtDll, "ZwCreateEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateEvent(
    NtHandle* eventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    EventType eventType,
    NtBoolean initialState) noexcept
{
    const auto fn = ResolveZwCreateEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, desiredAccess, objectAttributes, eventType, initialState);
}

/// @brief `Zw*` export alias of `NtCreateEventPair` (Build 10.0.26340.10032 ref SSN 0xB0, ordinal 1949).
using TFnZwCreateEventPair = TFnNtCreateEventPair;
[[nodiscard]] inline std::expected<TFnZwCreateEventPair, NativeError> ResolveZwCreateEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateEventPair>(s_cache, ModuleNames::NtDll, "ZwCreateEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateEventPair(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwCreateEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtCreateFile` (Build 10.0.26340.10032 ref SSN 0x55, ordinal 1950).
using TFnZwCreateFile = TFnNtCreateFile;
[[nodiscard]] inline std::expected<TFnZwCreateFile, NativeError> ResolveZwCreateFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateFile>(s_cache, ModuleNames::NtDll, "ZwCreateFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* allocationSize,
    std::uint32_t fileAttributes,
    std::uint32_t shareAccess,
    std::uint32_t createDisposition,
    std::uint32_t createOptions,
    void* eaBuffer,
    std::uint32_t eaLength) noexcept
{
    const auto fn = ResolveZwCreateFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, allocationSize, fileAttributes, shareAccess, createDisposition, createOptions, eaBuffer, eaLength);
}

/// @brief `Zw*` export alias of `NtCreateIRTimer` (Build 10.0.26340.10032 ref SSN 0xB1, ordinal 1951).
using TFnZwCreateIRTimer = TFnNtCreateIRTimer;
[[nodiscard]] inline std::expected<TFnZwCreateIRTimer, NativeError> ResolveZwCreateIRTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateIRTimer>(s_cache, ModuleNames::NtDll, "ZwCreateIRTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateIRTimer(
    NtHandle* irTimerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwCreateIRTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(irTimerHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtCreateIoCompletion` (Build 10.0.26340.10032 ref SSN 0xB2, ordinal 1952).
using TFnZwCreateIoCompletion = TFnNtCreateIoCompletion;
[[nodiscard]] inline std::expected<TFnZwCreateIoCompletion, NativeError> ResolveZwCreateIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateIoCompletion>(s_cache, ModuleNames::NtDll, "ZwCreateIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateIoCompletion(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t numberOfConcurrentThreads) noexcept
{
    const auto fn = ResolveZwCreateIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, desiredAccess, objectAttributes, numberOfConcurrentThreads);
}

/// @brief `Zw*` export alias of `NtCreateIoRing` (Build 10.0.26340.10032 ref SSN 0xB3, ordinal 1953).
using TFnZwCreateIoRing = TFnNtCreateIoRing;
[[nodiscard]] inline std::expected<TFnZwCreateIoRing, NativeError> ResolveZwCreateIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateIoRing>(s_cache, ModuleNames::NtDll, "ZwCreateIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateIoRing(
    NtHandle* ioRingHandle,
    AccessMask desiredAccess,
    const void* inputBlock16,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveZwCreateIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, desiredAccess, inputBlock16, outputBufferLength, outputBuffer);
}

/// @brief `Zw*` export alias of `NtCreateJobObject` (Build 10.0.26340.10032 ref SSN 0xB4, ordinal 1954).
using TFnZwCreateJobObject = TFnNtCreateJobObject;
[[nodiscard]] inline std::expected<TFnZwCreateJobObject, NativeError> ResolveZwCreateJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateJobObject>(s_cache, ModuleNames::NtDll, "ZwCreateJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateJobObject(
    NtHandle* jobHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwCreateJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtCreateJobSet` (Build 10.0.26340.10032 ref SSN 0xB5, ordinal 1955).
using TFnZwCreateJobSet = TFnNtCreateJobSet;
[[nodiscard]] inline std::expected<TFnZwCreateJobSet, NativeError> ResolveZwCreateJobSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateJobSet>(s_cache, ModuleNames::NtDll, "ZwCreateJobSet");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateJobSet(std::uint32_t numJob, void* userJobSet, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateJobSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numJob, userJobSet, flags);
}

/// @brief `Zw*` export alias of `NtCreateKey` (Build 10.0.26340.10032 ref SSN 0x1D, ordinal 1956).
using TFnZwCreateKey = TFnNtCreateKey;
[[nodiscard]] inline std::expected<TFnZwCreateKey, NativeError> ResolveZwCreateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateKey>(s_cache, ModuleNames::NtDll, "ZwCreateKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateKey(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveZwCreateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, titleIndex, classValue, createOptions, disposition);
}

/// @brief `Zw*` export alias of `NtCreateKeyTransacted` (Build 10.0.26340.10032 ref SSN 0xB6, ordinal 1957).
using TFnZwCreateKeyTransacted = TFnNtCreateKeyTransacted;
[[nodiscard]] inline std::expected<TFnZwCreateKeyTransacted, NativeError> ResolveZwCreateKeyTransacted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateKeyTransacted>(s_cache, ModuleNames::NtDll, "ZwCreateKeyTransacted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateKeyTransacted(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    NtHandle transactionHandle,
    std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveZwCreateKeyTransacted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, titleIndex, classValue, createOptions, transactionHandle, disposition);
}

/// @brief `Zw*` export alias of `NtCreateKeyedEvent` (Build 10.0.26340.10032 ref SSN 0xB7, ordinal 1958).
using TFnZwCreateKeyedEvent = TFnNtCreateKeyedEvent;
[[nodiscard]] inline std::expected<TFnZwCreateKeyedEvent, NativeError> ResolveZwCreateKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateKeyedEvent>(s_cache, ModuleNames::NtDll, "ZwCreateKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateKeyedEvent(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, desiredAccess, objectAttributes, flags);
}

/// @brief `Zw*` export alias of `NtCreateLowBoxToken` (Build 10.0.26340.10032 ref SSN 0xB8, ordinal 1959).
using TFnZwCreateLowBoxToken = TFnNtCreateLowBoxToken;
[[nodiscard]] inline std::expected<TFnZwCreateLowBoxToken, NativeError> ResolveZwCreateLowBoxToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateLowBoxToken>(s_cache, ModuleNames::NtDll, "ZwCreateLowBoxToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateLowBoxToken(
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
    const auto fn = ResolveZwCreateLowBoxToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, existingTokenHandle, desiredAccess, objectAttributes, packageSid, capabilityCount, capabilities, handleCount, handles);
}

/// @brief `Zw*` export alias of `NtCreateMailslotFile` (Build 10.0.26340.10032 ref SSN 0xB9, ordinal 1960).
using TFnZwCreateMailslotFile = TFnNtCreateMailslotFile;
[[nodiscard]] inline std::expected<TFnZwCreateMailslotFile, NativeError> ResolveZwCreateMailslotFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateMailslotFile>(s_cache, ModuleNames::NtDll, "ZwCreateMailslotFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateMailslotFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t createOptions,
    std::uint32_t mailslotQuota,
    std::uint32_t maximumMessageSize,
    LARGE_INTEGER* readTimeout) noexcept
{
    const auto fn = ResolveZwCreateMailslotFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, createOptions, mailslotQuota, maximumMessageSize, readTimeout);
}

/// @brief `Zw*` export alias of `NtCreateMutant` (Build 10.0.26340.10032 ref SSN 0xBA, ordinal 1961).
using TFnZwCreateMutant = TFnNtCreateMutant;
[[nodiscard]] inline std::expected<TFnZwCreateMutant, NativeError> ResolveZwCreateMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateMutant>(s_cache, ModuleNames::NtDll, "ZwCreateMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateMutant(
    NtHandle* mutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean initialOwner) noexcept
{
    const auto fn = ResolveZwCreateMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, desiredAccess, objectAttributes, initialOwner);
}

/// @brief `Zw*` export alias of `NtCreateNamedPipeFile` (Build 10.0.26340.10032 ref SSN 0xBB, ordinal 1962).
using TFnZwCreateNamedPipeFile = TFnNtCreateNamedPipeFile;
[[nodiscard]] inline std::expected<TFnZwCreateNamedPipeFile, NativeError> ResolveZwCreateNamedPipeFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateNamedPipeFile>(s_cache, ModuleNames::NtDll, "ZwCreateNamedPipeFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateNamedPipeFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void** ioStatusBlock,
    ULongPtr shareAccess,
    ULongPtr createDisposition,
    ULongPtr createOptions,
    ULongPtr namedPipeType,
    ULongPtr readMode,
    ULongPtr completionMode,
    ULongPtr maximumInstances,
    ULongPtr inboundQuota,
    ULongPtr outboundQuota,
    LARGE_INTEGER* defaultTimeout) noexcept
{
    const auto fn = ResolveZwCreateNamedPipeFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, shareAccess, createDisposition, createOptions, namedPipeType, readMode, completionMode, maximumInstances, inboundQuota, outboundQuota, defaultTimeout);
}

/// @brief `Zw*` export alias of `NtCreatePagingFile` (Build 10.0.26340.10032 ref SSN 0xBC, ordinal 1963).
using TFnZwCreatePagingFile = TFnNtCreatePagingFile;
[[nodiscard]] inline std::expected<TFnZwCreatePagingFile, NativeError> ResolveZwCreatePagingFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreatePagingFile>(s_cache, ModuleNames::NtDll, "ZwCreatePagingFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreatePagingFile(
    UnicodeString* pageFileName,
    LARGE_INTEGER* minimumSize,
    LARGE_INTEGER* maximumSize,
    std::uint32_t priority) noexcept
{
    const auto fn = ResolveZwCreatePagingFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pageFileName, minimumSize, maximumSize, priority);
}

/// @brief `Zw*` export alias of `NtCreatePartition` (Build 10.0.26340.10032 ref SSN 0xBD, ordinal 1964).
using TFnZwCreatePartition = TFnNtCreatePartition;
[[nodiscard]] inline std::expected<TFnZwCreatePartition, NativeError> ResolveZwCreatePartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreatePartition>(s_cache, ModuleNames::NtDll, "ZwCreatePartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreatePartition(
    NtHandle* partitionHandle,
    std::uint64_t* outputValue64,
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveZwCreatePartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(partitionHandle, outputValue64, objectAttributes, objectAttributes2);
}

/// @brief `Zw*` export alias of `NtCreatePort` (Build 10.0.26340.10032 ref SSN 0xBE, ordinal 1965).
using TFnZwCreatePort = TFnNtCreatePort;
[[nodiscard]] inline std::expected<TFnZwCreatePort, NativeError> ResolveZwCreatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreatePort>(s_cache, ModuleNames::NtDll, "ZwCreatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreatePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage) noexcept
{
    const auto fn = ResolveZwCreatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, maxConnectionInfoLength, maxMessageLength, maxPoolUsage);
}

/// @brief `Zw*` export alias of `NtCreatePrivateNamespace` (Build 10.0.26340.10032 ref SSN 0xBF, ordinal 1966).
using TFnZwCreatePrivateNamespace = TFnNtCreatePrivateNamespace;
[[nodiscard]] inline std::expected<TFnZwCreatePrivateNamespace, NativeError> ResolveZwCreatePrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreatePrivateNamespace>(s_cache, ModuleNames::NtDll, "ZwCreatePrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreatePrivateNamespace(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor) noexcept
{
    const auto fn = ResolveZwCreatePrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateNamespaceHandle, desiredAccess, objectAttributes, boundaryDescriptor);
}

/// @brief `Zw*` export alias of `NtCreateProcess` (Build 10.0.26340.10032 ref SSN 0xC0, ordinal 1967).
using TFnZwCreateProcess = TFnNtCreateProcess;
[[nodiscard]] inline std::expected<TFnZwCreateProcess, NativeError> ResolveZwCreateProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateProcess>(s_cache, ModuleNames::NtDll, "ZwCreateProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateProcess(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    NtBoolean flag,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle) noexcept
{
    const auto fn = ResolveZwCreateProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, processHandle2, flag, sectionHandle, debugObjectHandle, tokenHandle);
}

/// @brief `Zw*` export alias of `NtCreateProcessEx` (Build 10.0.26340.10032 ref SSN 0x4D, ordinal 1968).
using TFnZwCreateProcessEx = TFnNtCreateProcessEx;
[[nodiscard]] inline std::expected<TFnZwCreateProcessEx, NativeError> ResolveZwCreateProcessEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateProcessEx>(s_cache, ModuleNames::NtDll, "ZwCreateProcessEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateProcessEx(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    std::uint32_t flags,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle,
    ULongPtr unusedArg9) noexcept
{
    const auto fn = ResolveZwCreateProcessEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, processHandle2, flags, sectionHandle, debugObjectHandle, tokenHandle, unusedArg9);
}

/// @brief `Zw*` export alias of `NtCreateProcessStateChange` (Build 10.0.26340.10032 ref SSN 0xC1, ordinal 1969).
using TFnZwCreateProcessStateChange = TFnNtCreateProcessStateChange;
[[nodiscard]] inline std::expected<TFnZwCreateProcessStateChange, NativeError> ResolveZwCreateProcessStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateProcessStateChange>(s_cache, ModuleNames::NtDll, "ZwCreateProcessStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateProcessStateChange(
    NtHandle* processStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateProcessStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processStateChangeHandle, desiredAccess, objectAttributes, processHandle, flags);
}

/// @brief `Zw*` export alias of `NtCreateProfile` (Build 10.0.26340.10032 ref SSN 0xC2, ordinal 1970).
using TFnZwCreateProfile = TFnNtCreateProfile;
[[nodiscard]] inline std::expected<TFnZwCreateProfile, NativeError> ResolveZwCreateProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateProfile>(s_cache, ModuleNames::NtDll, "ZwCreateProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateProfile(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    ULongPtr affinity) noexcept
{
    const auto fn = ResolveZwCreateProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle, process, profileBase, profileSize, bucketSize, buffer, bufferSize, profileSource, affinity);
}

/// @brief `Zw*` export alias of `NtCreateProfileEx` (Build 10.0.26340.10032 ref SSN 0xC3, ordinal 1971).
using TFnZwCreateProfileEx = TFnNtCreateProfileEx;
[[nodiscard]] inline std::expected<TFnZwCreateProfileEx, NativeError> ResolveZwCreateProfileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateProfileEx>(s_cache, ModuleNames::NtDll, "ZwCreateProfileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateProfileEx(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    std::uint16_t groupCount,
    void* groupAffinity) noexcept
{
    const auto fn = ResolveZwCreateProfileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle, process, profileBase, profileSize, bucketSize, buffer, bufferSize, profileSource, groupCount, groupAffinity);
}

/// @brief `Zw*` export alias of `NtCreateRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0xC4, ordinal 1972).
using TFnZwCreateRegistryTransaction = TFnNtCreateRegistryTransaction;
[[nodiscard]] inline std::expected<TFnZwCreateRegistryTransaction, NativeError> ResolveZwCreateRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateRegistryTransaction>(s_cache, ModuleNames::NtDll, "ZwCreateRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateRegistryTransaction(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions) noexcept
{
    const auto fn = ResolveZwCreateRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, desiredAccess, objectAttributes, createOptions);
}

/// @brief `Zw*` export alias of `NtCreateResourceManager` (Build 10.0.26340.10032 ref SSN 0xC5, ordinal 1973).
using TFnZwCreateResourceManager = TFnNtCreateResourceManager;
[[nodiscard]] inline std::expected<TFnZwCreateResourceManager, NativeError> ResolveZwCreateResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateResourceManager>(s_cache, ModuleNames::NtDll, "ZwCreateResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateResourceManager(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* rmGuid,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    UnicodeString* description) noexcept
{
    const auto fn = ResolveZwCreateResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, desiredAccess, tmHandle, rmGuid, objectAttributes, createOptions, description);
}

/// @brief `Zw*` export alias of `NtCreateSection` (Build 10.0.26340.10032 ref SSN 0x4A, ordinal 1974).
using TFnZwCreateSection = TFnNtCreateSection;
[[nodiscard]] inline std::expected<TFnZwCreateSection, NativeError> ResolveZwCreateSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateSection>(s_cache, ModuleNames::NtDll, "ZwCreateSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateSection(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    LARGE_INTEGER* maximumSize,
    std::uint32_t sectionPageProtection,
    std::uint32_t allocationAttributes,
    NtHandle fileHandle) noexcept
{
    const auto fn = ResolveZwCreateSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes, maximumSize, sectionPageProtection, allocationAttributes, fileHandle);
}

/// @brief `Zw*` export alias of `NtCreateSectionEx` (Build 10.0.26340.10032 ref SSN 0xC6, ordinal 1975).
using TFnZwCreateSectionEx = TFnNtCreateSectionEx;
[[nodiscard]] inline std::expected<TFnZwCreateSectionEx, NativeError> ResolveZwCreateSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateSectionEx>(s_cache, ModuleNames::NtDll, "ZwCreateSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateSectionEx(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    const void* maximumSize,
    std::uint32_t pageProtection,
    std::uint32_t allocationAttributes,
    NtHandle file,
    void** extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveZwCreateSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes, maximumSize, pageProtection, allocationAttributes, file, extendedParameters, parameterCount);
}

/// @brief `Zw*` export alias of `NtCreateSemaphore` (Build 10.0.26340.10032 ref SSN 0xC7, ordinal 1976).
using TFnZwCreateSemaphore = TFnNtCreateSemaphore;
[[nodiscard]] inline std::expected<TFnZwCreateSemaphore, NativeError> ResolveZwCreateSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateSemaphore>(s_cache, ModuleNames::NtDll, "ZwCreateSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateSemaphore(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::int32_t initialCount,
    std::int32_t maximumCount) noexcept
{
    const auto fn = ResolveZwCreateSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, desiredAccess, objectAttributes, initialCount, maximumCount);
}

/// @brief `Zw*` export alias of `NtCreateSymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0xC8, ordinal 1977).
using TFnZwCreateSymbolicLinkObject = TFnNtCreateSymbolicLinkObject;
[[nodiscard]] inline std::expected<TFnZwCreateSymbolicLinkObject, NativeError> ResolveZwCreateSymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateSymbolicLinkObject>(s_cache, ModuleNames::NtDll, "ZwCreateSymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateSymbolicLinkObject(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* linkTarget) noexcept
{
    const auto fn = ResolveZwCreateSymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, desiredAccess, objectAttributes, linkTarget);
}

/// @brief `Zw*` export alias of `NtCreateThread` (Build 10.0.26340.10032 ref SSN 0x4E, ordinal 1978).
using TFnZwCreateThread = TFnNtCreateThread;
[[nodiscard]] inline std::expected<TFnZwCreateThread, NativeError> ResolveZwCreateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateThread>(s_cache, ModuleNames::NtDll, "ZwCreateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateThread(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    ClientId* clientId,
    void* threadContext,
    void* initialTeb,
    NtBoolean createSuspended) noexcept
{
    const auto fn = ResolveZwCreateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, processHandle, clientId, threadContext, initialTeb, createSuspended);
}

/// @brief `Zw*` export alias of `NtCreateThreadEx` (Build 10.0.26340.10032 ref SSN 0xC9, ordinal 1979).
using TFnZwCreateThreadEx = TFnNtCreateThreadEx;
[[nodiscard]] inline std::expected<TFnZwCreateThreadEx, NativeError> ResolveZwCreateThreadEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateThreadEx>(s_cache, ModuleNames::NtDll, "ZwCreateThreadEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateThreadEx(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    void* startRoutine,
    void* argument,
    std::uint32_t createFlags,
    SizeT zeroBits,
    SizeT stackSize,
    SizeT maximumStackSize,
    void* attributeList) noexcept
{
    const auto fn = ResolveZwCreateThreadEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, processHandle, startRoutine, argument, createFlags, zeroBits, stackSize, maximumStackSize, attributeList);
}

/// @brief `Zw*` export alias of `NtCreateThreadStateChange` (Build 10.0.26340.10032 ref SSN 0xCA, ordinal 1980).
using TFnZwCreateThreadStateChange = TFnNtCreateThreadStateChange;
[[nodiscard]] inline std::expected<TFnZwCreateThreadStateChange, NativeError> ResolveZwCreateThreadStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateThreadStateChange>(s_cache, ModuleNames::NtDll, "ZwCreateThreadStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateThreadStateChange(
    NtHandle* threadStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle threadHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwCreateThreadStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStateChangeHandle, desiredAccess, objectAttributes, threadHandle, flags);
}

/// @brief `Zw*` export alias of `NtCreateTimer` (Build 10.0.26340.10032 ref SSN 0xCB, ordinal 1981).
using TFnZwCreateTimer = TFnNtCreateTimer;
[[nodiscard]] inline std::expected<TFnZwCreateTimer, NativeError> ResolveZwCreateTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateTimer>(s_cache, ModuleNames::NtDll, "ZwCreateTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateTimer(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TimerType timerType) noexcept
{
    const auto fn = ResolveZwCreateTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, desiredAccess, objectAttributes, timerType);
}

/// @brief `Zw*` export alias of `NtCreateTimer2` (Build 10.0.26340.10032 ref SSN 0xCC, ordinal 1982).
using TFnZwCreateTimer2 = TFnNtCreateTimer2;
[[nodiscard]] inline std::expected<TFnZwCreateTimer2, NativeError> ResolveZwCreateTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateTimer2>(s_cache, ModuleNames::NtDll, "ZwCreateTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateTimer2(
    NtHandle* timerHandle,
    std::uint32_t* reserved1,
    ObjectAttributes* objectAttributes,
    std::uint32_t attributes,
    AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveZwCreateTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, reserved1, objectAttributes, attributes, desiredAccess);
}

/// @brief `Zw*` export alias of `NtCreateToken` (Build 10.0.26340.10032 ref SSN 0xCD, ordinal 1983).
using TFnZwCreateToken = TFnNtCreateToken;
[[nodiscard]] inline std::expected<TFnZwCreateToken, NativeError> ResolveZwCreateToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateToken>(s_cache, ModuleNames::NtDll, "ZwCreateToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateToken(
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
    const auto fn = ResolveZwCreateToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, desiredAccess, objectAttributes, type, authenticationId, expirationTime, user, groups, privileges, owner, primaryGroup, defaultDacl, source);
}

/// @brief `Zw*` export alias of `NtCreateTokenEx` (Build 10.0.26340.10032 ref SSN 0xCE, ordinal 1984).
using TFnZwCreateTokenEx = TFnNtCreateTokenEx;
[[nodiscard]] inline std::expected<TFnZwCreateTokenEx, NativeError> ResolveZwCreateTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateTokenEx>(s_cache, ModuleNames::NtDll, "ZwCreateTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateTokenEx(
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
    const auto fn = ResolveZwCreateTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, desiredAccess, objectAttributes, type, authenticationId, expirationTime, user, groups, privileges, userAttributes, deviceAttributes, deviceGroups, mandatoryPolicy, owner, primaryGroup, defaultDacl, source);
}

/// @brief `Zw*` export alias of `NtCreateTransaction` (Build 10.0.26340.10032 ref SSN 0xCF, ordinal 1985).
using TFnZwCreateTransaction = TFnNtCreateTransaction;
[[nodiscard]] inline std::expected<TFnZwCreateTransaction, NativeError> ResolveZwCreateTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateTransaction>(s_cache, ModuleNames::NtDll, "ZwCreateTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateTransaction(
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
    const auto fn = ResolveZwCreateTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, desiredAccess, objectAttributes, uow, tmHandle, createOptions, isolationLevel, isolationFlags, timeout, description);
}

/// @brief `Zw*` export alias of `NtCreateTransactionManager` (Build 10.0.26340.10032 ref SSN 0xD0, ordinal 1986).
using TFnZwCreateTransactionManager = TFnNtCreateTransactionManager;
[[nodiscard]] inline std::expected<TFnZwCreateTransactionManager, NativeError> ResolveZwCreateTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateTransactionManager>(s_cache, ModuleNames::NtDll, "ZwCreateTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateTransactionManager(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    std::uint32_t createOptions,
    std::uint32_t commitStrength) noexcept
{
    const auto fn = ResolveZwCreateTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tmHandle, desiredAccess, objectAttributes, logFileName, createOptions, commitStrength);
}

/// @brief `Zw*` export alias of `NtCreateUserProcess` (Build 10.0.26340.10032 ref SSN 0xD1, ordinal 1987).
using TFnZwCreateUserProcess = TFnNtCreateUserProcess;
[[nodiscard]] inline std::expected<TFnZwCreateUserProcess, NativeError> ResolveZwCreateUserProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateUserProcess>(s_cache, ModuleNames::NtDll, "ZwCreateUserProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateUserProcess(
    NtHandle* processHandle,
    NtHandle* threadHandle,
    AccessMask processDesiredAccess,
    AccessMask threadDesiredAccess,
    ObjectAttributes* processObjectAttributes,
    ObjectAttributes* threadObjectAttributes,
    std::uint32_t processFlags,
    std::uint32_t threadFlags,
    void* processParameters,
    void* createInfo,
    void* attributeList) noexcept
{
    const auto fn = ResolveZwCreateUserProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, threadHandle, processDesiredAccess, threadDesiredAccess, processObjectAttributes, threadObjectAttributes, processFlags, threadFlags, processParameters, createInfo, attributeList);
}

/// @brief `Zw*` export alias of `NtCreateWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0xD2, ordinal 1988).
using TFnZwCreateWaitCompletionPacket = TFnNtCreateWaitCompletionPacket;
[[nodiscard]] inline std::expected<TFnZwCreateWaitCompletionPacket, NativeError> ResolveZwCreateWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "ZwCreateWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateWaitCompletionPacket(
    NtHandle* waitCompletionPacketHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwCreateWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtCreateWaitablePort` (Build 10.0.26340.10032 ref SSN 0xD3, ordinal 1989).
using TFnZwCreateWaitablePort = TFnNtCreateWaitablePort;
[[nodiscard]] inline std::expected<TFnZwCreateWaitablePort, NativeError> ResolveZwCreateWaitablePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateWaitablePort>(s_cache, ModuleNames::NtDll, "ZwCreateWaitablePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateWaitablePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage) noexcept
{
    const auto fn = ResolveZwCreateWaitablePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, maxConnectionInfoLength, maxMessageLength, maxPoolUsage);
}

/// @brief `Zw*` export alias of `NtCreateWnfStateName` (Build 10.0.26340.10032 ref SSN 0xD4, ordinal 1990).
using TFnZwCreateWnfStateName = TFnNtCreateWnfStateName;
[[nodiscard]] inline std::expected<TFnZwCreateWnfStateName, NativeError> ResolveZwCreateWnfStateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateWnfStateName>(s_cache, ModuleNames::NtDll, "ZwCreateWnfStateName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateWnfStateName(
    void* stateName,
    WnfStateNameLifetime nameLifetime,
    WnfDataScope dataScope,
    NtBoolean persistData,
    const void* typeIdValue,
    std::uint32_t maximumStateSize,
    void* securityDescriptor) noexcept
{
    const auto fn = ResolveZwCreateWnfStateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, nameLifetime, dataScope, persistData, typeIdValue, maximumStateSize, securityDescriptor);
}

/// @brief `Zw*` export alias of `NtCreateWorkerFactory` (Build 10.0.26340.10032 ref SSN 0xD5, ordinal 1991).
using TFnZwCreateWorkerFactory = TFnNtCreateWorkerFactory;
[[nodiscard]] inline std::expected<TFnZwCreateWorkerFactory, NativeError> ResolveZwCreateWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwCreateWorkerFactory>(s_cache, ModuleNames::NtDll, "ZwCreateWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwCreateWorkerFactory(
    NtHandle* workerFactoryHandleReturn,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle completionPortHandle,
    NtHandle workerProcessHandle,
    void* startRoutine,
    void* startParameter,
    std::uint32_t maxThreadCount,
    SizeT stackReserve,
    SizeT stackCommit) noexcept
{
    const auto fn = ResolveZwCreateWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandleReturn, desiredAccess, objectAttributes, completionPortHandle, workerProcessHandle, startRoutine, startParameter, maxThreadCount, stackReserve, stackCommit);
}

/// @brief `Zw*` export alias of `NtDebugActiveProcess` (Build 10.0.26340.10032 ref SSN 0xD6, ordinal 1992).
using TFnZwDebugActiveProcess = TFnNtDebugActiveProcess;
[[nodiscard]] inline std::expected<TFnZwDebugActiveProcess, NativeError> ResolveZwDebugActiveProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDebugActiveProcess>(s_cache, ModuleNames::NtDll, "ZwDebugActiveProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDebugActiveProcess(NtHandle processHandle, NtHandle debugObjectHandle) noexcept
{
    const auto fn = ResolveZwDebugActiveProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, debugObjectHandle);
}

/// @brief `Zw*` export alias of `NtDebugContinue` (Build 10.0.26340.10032 ref SSN 0xD7, ordinal 1993).
using TFnZwDebugContinue = TFnNtDebugContinue;
[[nodiscard]] inline std::expected<TFnZwDebugContinue, NativeError> ResolveZwDebugContinue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDebugContinue>(s_cache, ModuleNames::NtDll, "ZwDebugContinue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDebugContinue(NtHandle debugObjectHandle, ClientId* clientId, NtStatus continueStatus) noexcept
{
    const auto fn = ResolveZwDebugContinue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, clientId, continueStatus);
}

/// @brief `Zw*` export alias of `NtDelayExecution` (Build 10.0.26340.10032 ref SSN 0x34, ordinal 1994).
using TFnZwDelayExecution = TFnNtDelayExecution;
[[nodiscard]] inline std::expected<TFnZwDelayExecution, NativeError> ResolveZwDelayExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDelayExecution>(s_cache, ModuleNames::NtDll, "ZwDelayExecution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDelayExecution(NtBoolean alertable, LARGE_INTEGER* delayInterval) noexcept
{
    const auto fn = ResolveZwDelayExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(alertable, delayInterval);
}

/// @brief `Zw*` export alias of `NtDeleteAtom` (Build 10.0.26340.10032 ref SSN 0xD8, ordinal 1995).
using TFnZwDeleteAtom = TFnNtDeleteAtom;
[[nodiscard]] inline std::expected<TFnZwDeleteAtom, NativeError> ResolveZwDeleteAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteAtom>(s_cache, ModuleNames::NtDll, "ZwDeleteAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteAtom(std::uint16_t atom) noexcept
{
    const auto fn = ResolveZwDeleteAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atom);
}

/// @brief `Zw*` export alias of `NtDeleteBootEntry` (Build 10.0.26340.10032 ref SSN 0xD9, ordinal 1996).
using TFnZwDeleteBootEntry = TFnNtDeleteBootEntry;
[[nodiscard]] inline std::expected<TFnZwDeleteBootEntry, NativeError> ResolveZwDeleteBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteBootEntry>(s_cache, ModuleNames::NtDll, "ZwDeleteBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteBootEntry(std::uint32_t id) noexcept
{
    const auto fn = ResolveZwDeleteBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(id);
}

/// @brief `Zw*` export alias of `NtDeleteDriverEntry` (Build 10.0.26340.10032 ref SSN 0xDA, ordinal 1997).
using TFnZwDeleteDriverEntry = TFnNtDeleteDriverEntry;
[[nodiscard]] inline std::expected<TFnZwDeleteDriverEntry, NativeError> ResolveZwDeleteDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteDriverEntry>(s_cache, ModuleNames::NtDll, "ZwDeleteDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteDriverEntry(std::uint32_t id) noexcept
{
    const auto fn = ResolveZwDeleteDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(id);
}

/// @brief `Zw*` export alias of `NtDeleteFile` (Build 10.0.26340.10032 ref SSN 0xDB, ordinal 1998).
using TFnZwDeleteFile = TFnNtDeleteFile;
[[nodiscard]] inline std::expected<TFnZwDeleteFile, NativeError> ResolveZwDeleteFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteFile>(s_cache, ModuleNames::NtDll, "ZwDeleteFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteFile(ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwDeleteFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes);
}

/// @brief `Zw*` export alias of `NtDeleteKey` (Build 10.0.26340.10032 ref SSN 0xDC, ordinal 1999).
using TFnZwDeleteKey = TFnNtDeleteKey;
[[nodiscard]] inline std::expected<TFnZwDeleteKey, NativeError> ResolveZwDeleteKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteKey>(s_cache, ModuleNames::NtDll, "ZwDeleteKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveZwDeleteKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief `Zw*` export alias of `NtDeleteObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0xDD, ordinal 2000).
using TFnZwDeleteObjectAuditAlarm = TFnNtDeleteObjectAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwDeleteObjectAuditAlarm, NativeError> ResolveZwDeleteObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwDeleteObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteObjectAuditAlarm(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose) noexcept
{
    const auto fn = ResolveZwDeleteObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}

/// @brief `Zw*` export alias of `NtDeletePrivateNamespace` (Build 10.0.26340.10032 ref SSN 0xDE, ordinal 2001).
using TFnZwDeletePrivateNamespace = TFnNtDeletePrivateNamespace;
[[nodiscard]] inline std::expected<TFnZwDeletePrivateNamespace, NativeError> ResolveZwDeletePrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeletePrivateNamespace>(s_cache, ModuleNames::NtDll, "ZwDeletePrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeletePrivateNamespace(NtHandle directoryHandle) noexcept
{
    const auto fn = ResolveZwDeletePrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle);
}

/// @brief `Zw*` export alias of `NtDeleteValueKey` (Build 10.0.26340.10032 ref SSN 0xDF, ordinal 2002).
using TFnZwDeleteValueKey = TFnNtDeleteValueKey;
[[nodiscard]] inline std::expected<TFnZwDeleteValueKey, NativeError> ResolveZwDeleteValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteValueKey>(s_cache, ModuleNames::NtDll, "ZwDeleteValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteValueKey(NtHandle keyHandle, UnicodeString* valueName) noexcept
{
    const auto fn = ResolveZwDeleteValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName);
}

/// @brief `Zw*` export alias of `NtDeleteWnfStateData` (Build 10.0.26340.10032 ref SSN 0xE0, ordinal 2003).
using TFnZwDeleteWnfStateData = TFnNtDeleteWnfStateData;
[[nodiscard]] inline std::expected<TFnZwDeleteWnfStateData, NativeError> ResolveZwDeleteWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteWnfStateData>(s_cache, ModuleNames::NtDll, "ZwDeleteWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteWnfStateData(const void* inputBuffer, void* inputSid) noexcept
{
    const auto fn = ResolveZwDeleteWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputSid);
}

/// @brief `Zw*` export alias of `NtDeleteWnfStateName` (Build 10.0.26340.10032 ref SSN 0xE1, ordinal 2004).
using TFnZwDeleteWnfStateName = TFnNtDeleteWnfStateName;
[[nodiscard]] inline std::expected<TFnZwDeleteWnfStateName, NativeError> ResolveZwDeleteWnfStateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeleteWnfStateName>(s_cache, ModuleNames::NtDll, "ZwDeleteWnfStateName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeleteWnfStateName(const void* inputBuffer) noexcept
{
    const auto fn = ResolveZwDeleteWnfStateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief `Zw*` export alias of `NtDeviceIoControlFile` (Build 10.0.26340.10032 ref SSN 0x7, ordinal 2005).
using TFnZwDeviceIoControlFile = TFnNtDeviceIoControlFile;
[[nodiscard]] inline std::expected<TFnZwDeviceIoControlFile, NativeError> ResolveZwDeviceIoControlFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDeviceIoControlFile>(s_cache, ModuleNames::NtDll, "ZwDeviceIoControlFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDeviceIoControlFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t ioControlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveZwDeviceIoControlFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, ioControlCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief `Zw*` export alias of `NtDirectGraphicsCall` (Build 10.0.26340.10032 ref SSN 0xE2, ordinal 2006).
using TFnZwDirectGraphicsCall = TFnNtDirectGraphicsCall;
[[nodiscard]] inline std::expected<TFnZwDirectGraphicsCall, NativeError> ResolveZwDirectGraphicsCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDirectGraphicsCall>(s_cache, ModuleNames::NtDll, "ZwDirectGraphicsCall");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDirectGraphicsCall(
    std::uint32_t inputBufferLength,
    void* inputBuffer,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwDirectGraphicsCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBufferLength, inputBuffer, outputBufferLength, outputBuffer, returnLength);
}

/// @brief `Zw*` export alias of `NtDisableLastKnownGood` (Build 10.0.26340.10032 ref SSN 0xE3, ordinal 2007).
using TFnZwDisableLastKnownGood = TFnNtDisableLastKnownGood;
[[nodiscard]] inline std::expected<TFnZwDisableLastKnownGood, NativeError> ResolveZwDisableLastKnownGood() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDisableLastKnownGood>(s_cache, ModuleNames::NtDll, "ZwDisableLastKnownGood");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDisableLastKnownGood() noexcept
{
    const auto fn = ResolveZwDisableLastKnownGood();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtDisplayString` (Build 10.0.26340.10032 ref SSN 0xE4, ordinal 2008).
using TFnZwDisplayString = TFnNtDisplayString;
[[nodiscard]] inline std::expected<TFnZwDisplayString, NativeError> ResolveZwDisplayString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDisplayString>(s_cache, ModuleNames::NtDll, "ZwDisplayString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDisplayString(void* userBuffer) noexcept
{
    const auto fn = ResolveZwDisplayString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief `Zw*` export alias of `NtDrawText` (Build 10.0.26340.10032 ref SSN 0xE5, ordinal 2009).
using TFnZwDrawText = TFnNtDrawText;
[[nodiscard]] inline std::expected<TFnZwDrawText, NativeError> ResolveZwDrawText() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDrawText>(s_cache, ModuleNames::NtDll, "ZwDrawText");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDrawText(void* userBuffer) noexcept
{
    const auto fn = ResolveZwDrawText();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief `Zw*` export alias of `NtDuplicateObject` (Build 10.0.26340.10032 ref SSN 0x3C, ordinal 2010).
using TFnZwDuplicateObject = TFnNtDuplicateObject;
[[nodiscard]] inline std::expected<TFnZwDuplicateObject, NativeError> ResolveZwDuplicateObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDuplicateObject>(s_cache, ModuleNames::NtDll, "ZwDuplicateObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDuplicateObject(
    NtHandle sourceProcessHandle,
    NtHandle sourceHandle,
    NtHandle targetProcessHandle,
    NtHandle* targetHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t options) noexcept
{
    const auto fn = ResolveZwDuplicateObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceProcessHandle, sourceHandle, targetProcessHandle, targetHandle, desiredAccess, handleAttributes, options);
}

/// @brief `Zw*` export alias of `NtDuplicateToken` (Build 10.0.26340.10032 ref SSN 0x42, ordinal 2011).
using TFnZwDuplicateToken = TFnNtDuplicateToken;
[[nodiscard]] inline std::expected<TFnZwDuplicateToken, NativeError> ResolveZwDuplicateToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwDuplicateToken>(s_cache, ModuleNames::NtDll, "ZwDuplicateToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwDuplicateToken(
    NtHandle existingTokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean effectiveOnly,
    TokenType type,
    NtHandle* newTokenHandle) noexcept
{
    const auto fn = ResolveZwDuplicateToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, desiredAccess, objectAttributes, effectiveOnly, type, newTokenHandle);
}

/// @brief `Zw*` export alias of `NtEnableLastKnownGood` (Build 10.0.26340.10032 ref SSN 0xE6, ordinal 2012).
using TFnZwEnableLastKnownGood = TFnNtEnableLastKnownGood;
[[nodiscard]] inline std::expected<TFnZwEnableLastKnownGood, NativeError> ResolveZwEnableLastKnownGood() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnableLastKnownGood>(s_cache, ModuleNames::NtDll, "ZwEnableLastKnownGood");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnableLastKnownGood() noexcept
{
    const auto fn = ResolveZwEnableLastKnownGood();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtEnumerateBootEntries` (Build 10.0.26340.10032 ref SSN 0xE7, ordinal 2013).
using TFnZwEnumerateBootEntries = TFnNtEnumerateBootEntries;
[[nodiscard]] inline std::expected<TFnZwEnumerateBootEntries, NativeError> ResolveZwEnumerateBootEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateBootEntries>(s_cache, ModuleNames::NtDll, "ZwEnumerateBootEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateBootEntries(void* numberOfBytes, void* userBuffer) noexcept
{
    const auto fn = ResolveZwEnumerateBootEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numberOfBytes, userBuffer);
}

/// @brief `Zw*` export alias of `NtEnumerateDriverEntries` (Build 10.0.26340.10032 ref SSN 0xE8, ordinal 2014).
using TFnZwEnumerateDriverEntries = TFnNtEnumerateDriverEntries;
[[nodiscard]] inline std::expected<TFnZwEnumerateDriverEntries, NativeError> ResolveZwEnumerateDriverEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateDriverEntries>(s_cache, ModuleNames::NtDll, "ZwEnumerateDriverEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateDriverEntries(void* destination, void* userBuffer) noexcept
{
    const auto fn = ResolveZwEnumerateDriverEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, userBuffer);
}

/// @brief `Zw*` export alias of `NtEnumerateKey` (Build 10.0.26340.10032 ref SSN 0x32, ordinal 2015).
using TFnZwEnumerateKey = TFnNtEnumerateKey;
[[nodiscard]] inline std::expected<TFnZwEnumerateKey, NativeError> ResolveZwEnumerateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateKey>(s_cache, ModuleNames::NtDll, "ZwEnumerateKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateKey(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveZwEnumerateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, index, keyInformationClass, keyInformation, length, resultLength);
}

/// @brief `Zw*` export alias of `NtEnumerateSystemEnvironmentValuesEx` (Build 10.0.26340.10032 ref SSN 0xE9, ordinal 2016).
using TFnZwEnumerateSystemEnvironmentValuesEx = TFnNtEnumerateSystemEnvironmentValuesEx;
[[nodiscard]] inline std::expected<TFnZwEnumerateSystemEnvironmentValuesEx, NativeError> ResolveZwEnumerateSystemEnvironmentValuesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateSystemEnvironmentValuesEx>(s_cache, ModuleNames::NtDll, "ZwEnumerateSystemEnvironmentValuesEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateSystemEnvironmentValuesEx(
    std::uint32_t informationClass,
    void* buffer,
    std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveZwEnumerateSystemEnvironmentValuesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(informationClass, buffer, bufferLength);
}

/// @brief `Zw*` export alias of `NtEnumerateTransactionObject` (Build 10.0.26340.10032 ref SSN 0xEA, ordinal 2017).
using TFnZwEnumerateTransactionObject = TFnNtEnumerateTransactionObject;
[[nodiscard]] inline std::expected<TFnZwEnumerateTransactionObject, NativeError> ResolveZwEnumerateTransactionObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateTransactionObject>(s_cache, ModuleNames::NtDll, "ZwEnumerateTransactionObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateTransactionObject(
    NtHandle rootObjectHandle,
    std::uint32_t queryType,
    void* objectCursor,
    std::uint32_t objectCursorLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwEnumerateTransactionObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rootObjectHandle, queryType, objectCursor, objectCursorLength, returnLength);
}

/// @brief `Zw*` export alias of `NtEnumerateValueKey` (Build 10.0.26340.10032 ref SSN 0x13, ordinal 2018).
using TFnZwEnumerateValueKey = TFnNtEnumerateValueKey;
[[nodiscard]] inline std::expected<TFnZwEnumerateValueKey, NativeError> ResolveZwEnumerateValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwEnumerateValueKey>(s_cache, ModuleNames::NtDll, "ZwEnumerateValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwEnumerateValueKey(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveZwEnumerateValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, index, keyValueInformationClass, keyValueInformation, length, resultLength);
}

/// @brief `Zw*` export alias of `NtExtendSection` (Build 10.0.26340.10032 ref SSN 0xEB, ordinal 2019).
using TFnZwExtendSection = TFnNtExtendSection;
[[nodiscard]] inline std::expected<TFnZwExtendSection, NativeError> ResolveZwExtendSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwExtendSection>(s_cache, ModuleNames::NtDll, "ZwExtendSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwExtendSection(NtHandle sectionHandle, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwExtendSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, outputFlag);
}

/// @brief `Zw*` export alias of `NtFilterBootOption` (Build 10.0.26340.10032 ref SSN 0xEC, ordinal 2020).
using TFnZwFilterBootOption = TFnNtFilterBootOption;
[[nodiscard]] inline std::expected<TFnZwFilterBootOption, NativeError> ResolveZwFilterBootOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFilterBootOption>(s_cache, ModuleNames::NtDll, "ZwFilterBootOption");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFilterBootOption(
    FilterBootOptionOperation filterOperation,
    std::uint32_t objectType,
    std::uint32_t elementType,
    void* data,
    std::uint32_t dataSize) noexcept
{
    const auto fn = ResolveZwFilterBootOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filterOperation, objectType, elementType, data, dataSize);
}

/// @brief `Zw*` export alias of `NtFilterToken` (Build 10.0.26340.10032 ref SSN 0xED, ordinal 2021).
using TFnZwFilterToken = TFnNtFilterToken;
[[nodiscard]] inline std::expected<TFnZwFilterToken, NativeError> ResolveZwFilterToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFilterToken>(s_cache, ModuleNames::NtDll, "ZwFilterToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFilterToken(
    NtHandle existingTokenHandle,
    std::uint32_t flags,
    void* sidsToDisable,
    void* privilegesToDelete,
    void* restrictedSids,
    NtHandle* newTokenHandle) noexcept
{
    const auto fn = ResolveZwFilterToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, flags, sidsToDisable, privilegesToDelete, restrictedSids, newTokenHandle);
}

/// @brief `Zw*` export alias of `NtFilterTokenEx` (Build 10.0.26340.10032 ref SSN 0xEE, ordinal 2022).
using TFnZwFilterTokenEx = TFnNtFilterTokenEx;
[[nodiscard]] inline std::expected<TFnZwFilterTokenEx, NativeError> ResolveZwFilterTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFilterTokenEx>(s_cache, ModuleNames::NtDll, "ZwFilterTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFilterTokenEx(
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
    const auto fn = ResolveZwFilterTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, flags, sidsToDisable, privilegesToDelete, restrictedSids, disableUserClaimsCount, userClaimsToDisable, disableDeviceClaimsCount, deviceClaimsToDisable, deviceGroupsToDisable, restrictedUserAttributes, restrictedDeviceAttributes, restrictedDeviceGroups, newTokenHandle);
}

/// @brief `Zw*` export alias of `NtFindAtom` (Build 10.0.26340.10032 ref SSN 0x14, ordinal 2023).
using TFnZwFindAtom = TFnNtFindAtom;
[[nodiscard]] inline std::expected<TFnZwFindAtom, NativeError> ResolveZwFindAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFindAtom>(s_cache, ModuleNames::NtDll, "ZwFindAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFindAtom(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom) noexcept
{
    const auto fn = ResolveZwFindAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atomName, length, atom);
}

/// @brief `Zw*` export alias of `NtFlushBuffersFile` (Build 10.0.26340.10032 ref SSN 0x4B, ordinal 2024).
using TFnZwFlushBuffersFile = TFnNtFlushBuffersFile;
[[nodiscard]] inline std::expected<TFnZwFlushBuffersFile, NativeError> ResolveZwFlushBuffersFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushBuffersFile>(s_cache, ModuleNames::NtDll, "ZwFlushBuffersFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushBuffersFile(NtHandle fileHandle, IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveZwFlushBuffersFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock);
}

/// @brief `Zw*` export alias of `NtFlushBuffersFileEx` (Build 10.0.26340.10032 ref SSN 0xEF, ordinal 2025).
using TFnZwFlushBuffersFileEx = TFnNtFlushBuffersFileEx;
[[nodiscard]] inline std::expected<TFnZwFlushBuffersFileEx, NativeError> ResolveZwFlushBuffersFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushBuffersFileEx>(s_cache, ModuleNames::NtDll, "ZwFlushBuffersFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushBuffersFileEx(
    NtHandle fileHandle,
    std::uint32_t flags,
    void* parameters,
    std::uint32_t parametersSize,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveZwFlushBuffersFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, flags, parameters, parametersSize, ioStatusBlock);
}

/// @brief `Zw*` export alias of `NtFlushInstallUILanguage` (Build 10.0.26340.10032 ref SSN 0xF0, ordinal 2026).
using TFnZwFlushInstallUILanguage = TFnNtFlushInstallUILanguage;
[[nodiscard]] inline std::expected<TFnZwFlushInstallUILanguage, NativeError> ResolveZwFlushInstallUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushInstallUILanguage>(s_cache, ModuleNames::NtDll, "ZwFlushInstallUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushInstallUILanguage(std::uint16_t installUILanguage, std::uint32_t setComittedFlag) noexcept
{
    const auto fn = ResolveZwFlushInstallUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(installUILanguage, setComittedFlag);
}

/// @brief `Zw*` export alias of `NtFlushInstructionCache` (Build 10.0.26340.10032 ref SSN 0xF1, ordinal 2027).
using TFnZwFlushInstructionCache = TFnNtFlushInstructionCache;
[[nodiscard]] inline std::expected<TFnZwFlushInstructionCache, NativeError> ResolveZwFlushInstructionCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushInstructionCache>(s_cache, ModuleNames::NtDll, "ZwFlushInstructionCache");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushInstructionCache(NtHandle processHandle, void* baseAddress, SizeT numberOfBytesToFlush) noexcept
{
    const auto fn = ResolveZwFlushInstructionCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, numberOfBytesToFlush);
}

/// @brief `Zw*` export alias of `NtFlushKey` (Build 10.0.26340.10032 ref SSN 0xF2, ordinal 2028).
using TFnZwFlushKey = TFnNtFlushKey;
[[nodiscard]] inline std::expected<TFnZwFlushKey, NativeError> ResolveZwFlushKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushKey>(s_cache, ModuleNames::NtDll, "ZwFlushKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveZwFlushKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief `Zw*` export alias of `NtFlushProcessWriteBuffers` (Build 10.0.26340.10032 ref SSN 0xF3, ordinal 2029).
using TFnZwFlushProcessWriteBuffers = TFnNtFlushProcessWriteBuffers;
[[nodiscard]] inline std::expected<TFnZwFlushProcessWriteBuffers, NativeError> ResolveZwFlushProcessWriteBuffers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushProcessWriteBuffers>(s_cache, ModuleNames::NtDll, "ZwFlushProcessWriteBuffers");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushProcessWriteBuffers() noexcept
{
    const auto fn = ResolveZwFlushProcessWriteBuffers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtFlushVirtualMemory` (Build 10.0.26340.10032 ref SSN 0xF4, ordinal 2030).
using TFnZwFlushVirtualMemory = TFnNtFlushVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwFlushVirtualMemory, NativeError> ResolveZwFlushVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwFlushVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushVirtualMemory(
    NtHandle objectHandle,
    std::uint64_t* baseAddress,
    SizeT* size,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwFlushVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, baseAddress, size, outputValue);
}

/// @brief `Zw*` export alias of `NtFlushWriteBuffer` (Build 10.0.26340.10032 ref SSN 0xF5, ordinal 2031).
using TFnZwFlushWriteBuffer = TFnNtFlushWriteBuffer;
[[nodiscard]] inline std::expected<TFnZwFlushWriteBuffer, NativeError> ResolveZwFlushWriteBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFlushWriteBuffer>(s_cache, ModuleNames::NtDll, "ZwFlushWriteBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFlushWriteBuffer() noexcept
{
    const auto fn = ResolveZwFlushWriteBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtFreeUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0xF6, ordinal 2032).
using TFnZwFreeUserPhysicalPages = TFnNtFreeUserPhysicalPages;
[[nodiscard]] inline std::expected<TFnZwFreeUserPhysicalPages, NativeError> ResolveZwFreeUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFreeUserPhysicalPages>(s_cache, ModuleNames::NtDll, "ZwFreeUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFreeUserPhysicalPages(NtHandle sectionHandle, void** userBuffer, const void* source) noexcept
{
    const auto fn = ResolveZwFreeUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, userBuffer, source);
}

/// @brief `Zw*` export alias of `NtFreeVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1E, ordinal 2033).
using TFnZwFreeVirtualMemory = TFnNtFreeVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwFreeVirtualMemory, NativeError> ResolveZwFreeVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFreeVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwFreeVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFreeVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t freeType) noexcept
{
    const auto fn = ResolveZwFreeVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize, freeType);
}

/// @brief `Zw*` export alias of `NtFreezeRegistry` (Build 10.0.26340.10032 ref SSN 0xF7, ordinal 2034).
using TFnZwFreezeRegistry = TFnNtFreezeRegistry;
[[nodiscard]] inline std::expected<TFnZwFreezeRegistry, NativeError> ResolveZwFreezeRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFreezeRegistry>(s_cache, ModuleNames::NtDll, "ZwFreezeRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFreezeRegistry(std::uint32_t timeOutInSeconds) noexcept
{
    const auto fn = ResolveZwFreezeRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeOutInSeconds);
}

/// @brief `Zw*` export alias of `NtFreezeTransactions` (Build 10.0.26340.10032 ref SSN 0xF8, ordinal 2035).
using TFnZwFreezeTransactions = TFnNtFreezeTransactions;
[[nodiscard]] inline std::expected<TFnZwFreezeTransactions, NativeError> ResolveZwFreezeTransactions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFreezeTransactions>(s_cache, ModuleNames::NtDll, "ZwFreezeTransactions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFreezeTransactions(LARGE_INTEGER* freezeTimeout, LARGE_INTEGER* thawTimeout) noexcept
{
    const auto fn = ResolveZwFreezeTransactions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(freezeTimeout, thawTimeout);
}

/// @brief `Zw*` export alias of `NtFsControlFile` (Build 10.0.26340.10032 ref SSN 0x39, ordinal 2036).
using TFnZwFsControlFile = TFnNtFsControlFile;
[[nodiscard]] inline std::expected<TFnZwFsControlFile, NativeError> ResolveZwFsControlFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwFsControlFile>(s_cache, ModuleNames::NtDll, "ZwFsControlFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwFsControlFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t fsControlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveZwFsControlFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fsControlCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief `Zw*` export alias of `NtGetCachedSigningLevel` (Build 10.0.26340.10032 ref SSN 0xF9, ordinal 2037).
using TFnZwGetCachedSigningLevel = TFnNtGetCachedSigningLevel;
[[nodiscard]] inline std::expected<TFnZwGetCachedSigningLevel, NativeError> ResolveZwGetCachedSigningLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetCachedSigningLevel>(s_cache, ModuleNames::NtDll, "ZwGetCachedSigningLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetCachedSigningLevel(
    NtHandle file,
    std::uint32_t* flags,
    std::uint8_t* signingLevel,
    std::uint8_t* thumbprint,
    std::uint32_t* thumbprintSize,
    std::uint32_t* thumbprintAlgorithm) noexcept
{
    const auto fn = ResolveZwGetCachedSigningLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, flags, signingLevel, thumbprint, thumbprintSize, thumbprintAlgorithm);
}

/// @brief `Zw*` export alias of `NtGetCompleteWnfStateSubscription` (Build 10.0.26340.10032 ref SSN 0xFA, ordinal 2038).
using TFnZwGetCompleteWnfStateSubscription = TFnNtGetCompleteWnfStateSubscription;
[[nodiscard]] inline std::expected<TFnZwGetCompleteWnfStateSubscription, NativeError> ResolveZwGetCompleteWnfStateSubscription() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetCompleteWnfStateSubscription>(s_cache, ModuleNames::NtDll, "ZwGetCompleteWnfStateSubscription");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetCompleteWnfStateSubscription(
    const void* oldDescriptorStateName,
    std::uint64_t* oldSubscriptionId,
    std::uint32_t oldDescriptorEventMask,
    std::uint32_t oldDescriptorStatus,
    void* newDeliveryDescriptor,
    std::uint32_t descriptorSize) noexcept
{
    const auto fn = ResolveZwGetCompleteWnfStateSubscription();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldDescriptorStateName, oldSubscriptionId, oldDescriptorEventMask, oldDescriptorStatus, newDeliveryDescriptor, descriptorSize);
}

/// @brief `Zw*` export alias of `NtGetContextThread` (Build 10.0.26340.10032 ref SSN 0xFB, ordinal 2039).
using TFnZwGetContextThread = TFnNtGetContextThread;
[[nodiscard]] inline std::expected<TFnZwGetContextThread, NativeError> ResolveZwGetContextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetContextThread>(s_cache, ModuleNames::NtDll, "ZwGetContextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetContextThread(NtHandle threadHandle, const void* context) noexcept
{
    const auto fn = ResolveZwGetContextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, context);
}

/// @brief `Zw*` export alias of `NtGetCurrentProcessorNumber` (Build 10.0.26340.10032 ref SSN 0xFC, ordinal 2040).
using TFnZwGetCurrentProcessorNumber = TFnNtGetCurrentProcessorNumber;
[[nodiscard]] inline std::expected<TFnZwGetCurrentProcessorNumber, NativeError> ResolveZwGetCurrentProcessorNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetCurrentProcessorNumber>(s_cache, ModuleNames::NtDll, "ZwGetCurrentProcessorNumber");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeZwGetCurrentProcessorNumber() noexcept
{
    const auto fn = ResolveZwGetCurrentProcessorNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtGetCurrentProcessorNumberEx` (Build 10.0.26340.10032 ref SSN 0xFD, ordinal 2041).
using TFnZwGetCurrentProcessorNumberEx = TFnNtGetCurrentProcessorNumberEx;
[[nodiscard]] inline std::expected<TFnZwGetCurrentProcessorNumberEx, NativeError> ResolveZwGetCurrentProcessorNumberEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetCurrentProcessorNumberEx>(s_cache, ModuleNames::NtDll, "ZwGetCurrentProcessorNumberEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeZwGetCurrentProcessorNumberEx(void* processorNumber) noexcept
{
    const auto fn = ResolveZwGetCurrentProcessorNumberEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processorNumber);
}

/// @brief `Zw*` export alias of `NtGetDevicePowerState` (Build 10.0.26340.10032 ref SSN 0xFE, ordinal 2042).
using TFnZwGetDevicePowerState = TFnNtGetDevicePowerState;
[[nodiscard]] inline std::expected<TFnZwGetDevicePowerState, NativeError> ResolveZwGetDevicePowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetDevicePowerState>(s_cache, ModuleNames::NtDll, "ZwGetDevicePowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetDevicePowerState(NtHandle fileHandle, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwGetDevicePowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, returnLength);
}

/// @brief `Zw*` export alias of `NtGetMUIRegistryInfo` (Build 10.0.26340.10032 ref SSN 0xFF, ordinal 2043).
using TFnZwGetMUIRegistryInfo = TFnNtGetMUIRegistryInfo;
[[nodiscard]] inline std::expected<TFnZwGetMUIRegistryInfo, NativeError> ResolveZwGetMUIRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetMUIRegistryInfo>(s_cache, ModuleNames::NtDll, "ZwGetMUIRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetMUIRegistryInfo(std::uint32_t flags, std::uint32_t* outputValue, void* destination) noexcept
{
    const auto fn = ResolveZwGetMUIRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputValue, destination);
}

/// @brief `Zw*` export alias of `NtGetNextProcess` (Build 10.0.26340.10032 ref SSN 0x100, ordinal 2044).
using TFnZwGetNextProcess = TFnNtGetNextProcess;
[[nodiscard]] inline std::expected<TFnZwGetNextProcess, NativeError> ResolveZwGetNextProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetNextProcess>(s_cache, ModuleNames::NtDll, "ZwGetNextProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetNextProcess(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newProcessHandle) noexcept
{
    const auto fn = ResolveZwGetNextProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, handleAttributes, flags, newProcessHandle);
}

/// @brief `Zw*` export alias of `NtGetNextThread` (Build 10.0.26340.10032 ref SSN 0x101, ordinal 2045).
using TFnZwGetNextThread = TFnNtGetNextThread;
[[nodiscard]] inline std::expected<TFnZwGetNextThread, NativeError> ResolveZwGetNextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetNextThread>(s_cache, ModuleNames::NtDll, "ZwGetNextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetNextThread(
    NtHandle processHandle,
    NtHandle threadHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newThreadHandle) noexcept
{
    const auto fn = ResolveZwGetNextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, threadHandle, desiredAccess, handleAttributes, flags, newThreadHandle);
}

/// @brief `Zw*` export alias of `NtGetNlsSectionPtr` (Build 10.0.26340.10032 ref SSN 0x102, ordinal 2046).
using TFnZwGetNlsSectionPtr = TFnNtGetNlsSectionPtr;
[[nodiscard]] inline std::expected<TFnZwGetNlsSectionPtr, NativeError> ResolveZwGetNlsSectionPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetNlsSectionPtr>(s_cache, ModuleNames::NtDll, "ZwGetNlsSectionPtr");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetNlsSectionPtr(
    std::uint32_t sectionType,
    std::uint32_t sectionData,
    void** contextData,
    void** sectionPointer,
    SizeT* sectionSize) noexcept
{
    const auto fn = ResolveZwGetNlsSectionPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionType, sectionData, contextData, sectionPointer, sectionSize);
}

/// @brief `Zw*` export alias of `NtGetNotificationResourceManager` (Build 10.0.26340.10032 ref SSN 0x103, ordinal 2047).
using TFnZwGetNotificationResourceManager = TFnNtGetNotificationResourceManager;
[[nodiscard]] inline std::expected<TFnZwGetNotificationResourceManager, NativeError> ResolveZwGetNotificationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetNotificationResourceManager>(s_cache, ModuleNames::NtDll, "ZwGetNotificationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetNotificationResourceManager(
    NtHandle resourceManagerHandle,
    void* transactionNotification,
    std::uint32_t notificationLength,
    LARGE_INTEGER* timeout,
    std::uint32_t* returnLength,
    std::uint32_t asynchronous,
    ULongPtr asynchronousContext) noexcept
{
    const auto fn = ResolveZwGetNotificationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, transactionNotification, notificationLength, timeout, returnLength, asynchronous, asynchronousContext);
}

/// @brief `Zw*` export alias of `NtGetWriteWatch` (Build 10.0.26340.10032 ref SSN 0x104, ordinal 2048).
using TFnZwGetWriteWatch = TFnNtGetWriteWatch;
[[nodiscard]] inline std::expected<TFnZwGetWriteWatch, NativeError> ResolveZwGetWriteWatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwGetWriteWatch>(s_cache, ModuleNames::NtDll, "ZwGetWriteWatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwGetWriteWatch(
    NtHandle processHandle,
    std::uint32_t flags,
    const void* source,
    const void* source2,
    void* destination,
    std::uint64_t* outputValue64,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwGetWriteWatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, flags, source, source2, destination, outputValue64, returnLength);
}

/// @brief `Zw*` export alias of `NtImpersonateAnonymousToken` (Build 10.0.26340.10032 ref SSN 0x105, ordinal 2049).
using TFnZwImpersonateAnonymousToken = TFnNtImpersonateAnonymousToken;
[[nodiscard]] inline std::expected<TFnZwImpersonateAnonymousToken, NativeError> ResolveZwImpersonateAnonymousToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwImpersonateAnonymousToken>(s_cache, ModuleNames::NtDll, "ZwImpersonateAnonymousToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwImpersonateAnonymousToken(NtHandle threadHandle) noexcept
{
    const auto fn = ResolveZwImpersonateAnonymousToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle);
}

/// @brief `Zw*` export alias of `NtImpersonateClientOfPort` (Build 10.0.26340.10032 ref SSN 0x1F, ordinal 2050).
using TFnZwImpersonateClientOfPort = TFnNtImpersonateClientOfPort;
[[nodiscard]] inline std::expected<TFnZwImpersonateClientOfPort, NativeError> ResolveZwImpersonateClientOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwImpersonateClientOfPort>(s_cache, ModuleNames::NtDll, "ZwImpersonateClientOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwImpersonateClientOfPort(NtHandle portHandle, NtBoolean enabled) noexcept
{
    const auto fn = ResolveZwImpersonateClientOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, enabled);
}

/// @brief `Zw*` export alias of `NtImpersonateThread` (Build 10.0.26340.10032 ref SSN 0x106, ordinal 2051).
using TFnZwImpersonateThread = TFnNtImpersonateThread;
[[nodiscard]] inline std::expected<TFnZwImpersonateThread, NativeError> ResolveZwImpersonateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwImpersonateThread>(s_cache, ModuleNames::NtDll, "ZwImpersonateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwImpersonateThread(NtHandle threadHandle, NtHandle threadHandle2, void* securityQos) noexcept
{
    const auto fn = ResolveZwImpersonateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadHandle2, securityQos);
}

/// @brief `Zw*` export alias of `NtInitializeEnclave` (Build 10.0.26340.10032 ref SSN 0x107, ordinal 2052).
using TFnZwInitializeEnclave = TFnNtInitializeEnclave;
[[nodiscard]] inline std::expected<TFnZwInitializeEnclave, NativeError> ResolveZwInitializeEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwInitializeEnclave>(s_cache, ModuleNames::NtDll, "ZwInitializeEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwInitializeEnclave(
    NtHandle processHandle,
    void* baseAddress,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveZwInitializeEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief `Zw*` export alias of `NtInitializeNlsFiles` (Build 10.0.26340.10032 ref SSN 0x108, ordinal 2053).
using TFnZwInitializeNlsFiles = TFnNtInitializeNlsFiles;
[[nodiscard]] inline std::expected<TFnZwInitializeNlsFiles, NativeError> ResolveZwInitializeNlsFiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwInitializeNlsFiles>(s_cache, ModuleNames::NtDll, "ZwInitializeNlsFiles");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwInitializeNlsFiles(
    void** baseAddress,
    LocaleId* defaultLocaleId,
    LARGE_INTEGER* defaultCasingTableSize) noexcept
{
    const auto fn = ResolveZwInitializeNlsFiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, defaultLocaleId, defaultCasingTableSize);
}

/// @brief `Zw*` export alias of `NtInitializeRegistry` (Build 10.0.26340.10032 ref SSN 0x109, ordinal 2054).
using TFnZwInitializeRegistry = TFnNtInitializeRegistry;
[[nodiscard]] inline std::expected<TFnZwInitializeRegistry, NativeError> ResolveZwInitializeRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwInitializeRegistry>(s_cache, ModuleNames::NtDll, "ZwInitializeRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwInitializeRegistry(std::uint16_t bootCondition) noexcept
{
    const auto fn = ResolveZwInitializeRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootCondition);
}

/// @brief `Zw*` export alias of `NtInitiatePowerAction` (Build 10.0.26340.10032 ref SSN 0x10A, ordinal 2055).
using TFnZwInitiatePowerAction = TFnNtInitiatePowerAction;
[[nodiscard]] inline std::expected<TFnZwInitiatePowerAction, NativeError> ResolveZwInitiatePowerAction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwInitiatePowerAction>(s_cache, ModuleNames::NtDll, "ZwInitiatePowerAction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwInitiatePowerAction(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveZwInitiatePowerAction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemAction, lightestSystemState, flags, asynchronous);
}

/// @brief `Zw*` export alias of `NtIsProcessInJob` (Build 10.0.26340.10032 ref SSN 0x4F, ordinal 2056).
using TFnZwIsProcessInJob = TFnNtIsProcessInJob;
[[nodiscard]] inline std::expected<TFnZwIsProcessInJob, NativeError> ResolveZwIsProcessInJob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwIsProcessInJob>(s_cache, ModuleNames::NtDll, "ZwIsProcessInJob");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwIsProcessInJob(NtHandle processHandle, NtHandle jobHandle) noexcept
{
    const auto fn = ResolveZwIsProcessInJob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, jobHandle);
}

/// @brief `Zw*` export alias of `NtIsSystemResumeAutomatic` (Build 10.0.26340.10032 ref SSN 0x10B, ordinal 2057).
using TFnZwIsSystemResumeAutomatic = TFnNtIsSystemResumeAutomatic;
[[nodiscard]] inline std::expected<TFnZwIsSystemResumeAutomatic, NativeError> ResolveZwIsSystemResumeAutomatic() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwIsSystemResumeAutomatic>(s_cache, ModuleNames::NtDll, "ZwIsSystemResumeAutomatic");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwIsSystemResumeAutomatic() noexcept
{
    const auto fn = ResolveZwIsSystemResumeAutomatic();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtIsUILanguageComitted` (Build 10.0.26340.10032 ref SSN 0x10C, ordinal 2058).
using TFnZwIsUILanguageComitted = TFnNtIsUILanguageComitted;
[[nodiscard]] inline std::expected<TFnZwIsUILanguageComitted, NativeError> ResolveZwIsUILanguageComitted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwIsUILanguageComitted>(s_cache, ModuleNames::NtDll, "ZwIsUILanguageComitted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwIsUILanguageComitted() noexcept
{
    const auto fn = ResolveZwIsUILanguageComitted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtListenPort` (Build 10.0.26340.10032 ref SSN 0x10D, ordinal 2059).
using TFnZwListenPort = TFnNtListenPort;
[[nodiscard]] inline std::expected<TFnZwListenPort, NativeError> ResolveZwListenPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwListenPort>(s_cache, ModuleNames::NtDll, "ZwListenPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwListenPort(NtHandle portHandle, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwListenPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputFlag);
}

/// @brief `Zw*` export alias of `NtLoadDriver` (Build 10.0.26340.10032 ref SSN 0x10E, ordinal 2060).
using TFnZwLoadDriver = TFnNtLoadDriver;
[[nodiscard]] inline std::expected<TFnZwLoadDriver, NativeError> ResolveZwLoadDriver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadDriver>(s_cache, ModuleNames::NtDll, "ZwLoadDriver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadDriver(void* userBuffer) noexcept
{
    const auto fn = ResolveZwLoadDriver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief `Zw*` export alias of `NtLoadEnclaveData` (Build 10.0.26340.10032 ref SSN 0x10F, ordinal 2061).
using TFnZwLoadEnclaveData = TFnNtLoadEnclaveData;
[[nodiscard]] inline std::expected<TFnZwLoadEnclaveData, NativeError> ResolveZwLoadEnclaveData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadEnclaveData>(s_cache, ModuleNames::NtDll, "ZwLoadEnclaveData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadEnclaveData(
    NtHandle objectHandle,
    void* address,
    const void* buffer,
    SizeT size,
    std::uint32_t protect,
    const void* pageInformation,
    std::uint32_t infoLength,
    SizeT* size2,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveZwLoadEnclaveData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, buffer, size, protect, pageInformation, infoLength, size2, enclaveError);
}

/// @brief `Zw*` export alias of `NtLoadKey` (Build 10.0.26340.10032 ref SSN 0x110, ordinal 2062).
using TFnZwLoadKey = TFnNtLoadKey;
[[nodiscard]] inline std::expected<TFnZwLoadKey, NativeError> ResolveZwLoadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadKey>(s_cache, ModuleNames::NtDll, "ZwLoadKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadKey(ObjectAttributes* objectAttributes, ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveZwLoadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, objectAttributes2);
}

/// @brief `Zw*` export alias of `NtLoadKey2` (Build 10.0.26340.10032 ref SSN 0x111, ordinal 2063).
using TFnZwLoadKey2 = TFnNtLoadKey2;
[[nodiscard]] inline std::expected<TFnZwLoadKey2, NativeError> ResolveZwLoadKey2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadKey2>(s_cache, ModuleNames::NtDll, "ZwLoadKey2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadKey2(
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwLoadKey2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, objectAttributes2, flags);
}

/// @brief `Zw*` export alias of `NtLoadKey3` (Build 10.0.26340.10032 ref SSN 0x112, ordinal 2064).
using TFnZwLoadKey3 = TFnNtLoadKey3;
[[nodiscard]] inline std::expected<TFnZwLoadKey3, NativeError> ResolveZwLoadKey3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadKey3>(s_cache, ModuleNames::NtDll, "ZwLoadKey3");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadKey3(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    void* loadArguments,
    std::uint32_t loadArgumentCount,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveZwLoadKey3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, sourceFile, flags, loadArguments, loadArgumentCount, desiredAccess, rootHandle, reserved);
}

/// @brief `Zw*` export alias of `NtLoadKeyEx` (Build 10.0.26340.10032 ref SSN 0x113, ordinal 2065).
using TFnZwLoadKeyEx = TFnNtLoadKeyEx;
[[nodiscard]] inline std::expected<TFnZwLoadKeyEx, NativeError> ResolveZwLoadKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLoadKeyEx>(s_cache, ModuleNames::NtDll, "ZwLoadKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLoadKeyEx(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    NtHandle trustClassKey,
    NtHandle event,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    void* reserved) noexcept
{
    const auto fn = ResolveZwLoadKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, sourceFile, flags, trustClassKey, event, desiredAccess, rootHandle, reserved);
}

/// @brief `Zw*` export alias of `NtLockFile` (Build 10.0.26340.10032 ref SSN 0x114, ordinal 2066).
using TFnZwLockFile = TFnNtLockFile;
[[nodiscard]] inline std::expected<TFnZwLockFile, NativeError> ResolveZwLockFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLockFile>(s_cache, ModuleNames::NtDll, "ZwLockFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLockFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* byteOffset,
    LARGE_INTEGER* length,
    std::uint32_t key,
    NtBoolean failImmediately,
    NtBoolean exclusiveLock) noexcept
{
    const auto fn = ResolveZwLockFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, byteOffset, length, key, failImmediately, exclusiveLock);
}

/// @brief `Zw*` export alias of `NtLockProductActivationKeys` (Build 10.0.26340.10032 ref SSN 0x115, ordinal 2067).
using TFnZwLockProductActivationKeys = TFnNtLockProductActivationKeys;
[[nodiscard]] inline std::expected<TFnZwLockProductActivationKeys, NativeError> ResolveZwLockProductActivationKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLockProductActivationKeys>(s_cache, ModuleNames::NtDll, "ZwLockProductActivationKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLockProductActivationKeys(ULongPtr unusedArg1, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwLockProductActivationKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, outputValue);
}

/// @brief `Zw*` export alias of `NtLockRegistryKey` (Build 10.0.26340.10032 ref SSN 0x116, ordinal 2068).
using TFnZwLockRegistryKey = TFnNtLockRegistryKey;
[[nodiscard]] inline std::expected<TFnZwLockRegistryKey, NativeError> ResolveZwLockRegistryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLockRegistryKey>(s_cache, ModuleNames::NtDll, "ZwLockRegistryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLockRegistryKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveZwLockRegistryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief `Zw*` export alias of `NtLockVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x117, ordinal 2069).
using TFnZwLockVirtualMemory = TFnNtLockVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwLockVirtualMemory, NativeError> ResolveZwLockVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwLockVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwLockVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwLockVirtualMemory(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwLockVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, size, flags);
}

/// @brief `Zw*` export alias of `NtMakePermanentObject` (Build 10.0.26340.10032 ref SSN 0x118, ordinal 2070).
using TFnZwMakePermanentObject = TFnNtMakePermanentObject;
[[nodiscard]] inline std::expected<TFnZwMakePermanentObject, NativeError> ResolveZwMakePermanentObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMakePermanentObject>(s_cache, ModuleNames::NtDll, "ZwMakePermanentObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMakePermanentObject(NtHandle permanentObjectHandle) noexcept
{
    const auto fn = ResolveZwMakePermanentObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(permanentObjectHandle);
}

/// @brief `Zw*` export alias of `NtMakeTemporaryObject` (Build 10.0.26340.10032 ref SSN 0x119, ordinal 2071).
using TFnZwMakeTemporaryObject = TFnNtMakeTemporaryObject;
[[nodiscard]] inline std::expected<TFnZwMakeTemporaryObject, NativeError> ResolveZwMakeTemporaryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMakeTemporaryObject>(s_cache, ModuleNames::NtDll, "ZwMakeTemporaryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMakeTemporaryObject(NtHandle temporaryObjectHandle) noexcept
{
    const auto fn = ResolveZwMakeTemporaryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(temporaryObjectHandle);
}

/// @brief `Zw*` export alias of `NtManageHotPatch` (Build 10.0.26340.10032 ref SSN 0x11A, ordinal 2072).
using TFnZwManageHotPatch = TFnNtManageHotPatch;
[[nodiscard]] inline std::expected<TFnZwManageHotPatch, NativeError> ResolveZwManageHotPatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwManageHotPatch>(s_cache, ModuleNames::NtDll, "ZwManageHotPatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwManageHotPatch(
    HotPatchInformationClass hotPatchInformationClass,
    void* hotPatchInformation,
    std::uint32_t hotPatchInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwManageHotPatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hotPatchInformationClass, hotPatchInformation, hotPatchInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtManagePartition` (Build 10.0.26340.10032 ref SSN 0x11B, ordinal 2073).
using TFnZwManagePartition = TFnNtManagePartition;
[[nodiscard]] inline std::expected<TFnZwManagePartition, NativeError> ResolveZwManagePartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwManagePartition>(s_cache, ModuleNames::NtDll, "ZwManagePartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwManagePartition(
    NtHandle targetHandle,
    NtHandle sourceHandle,
    PartitionInformationClass partitionInformationClass,
    void* partitionInformation,
    std::uint32_t partitionInformationLength) noexcept
{
    const auto fn = ResolveZwManagePartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetHandle, sourceHandle, partitionInformationClass, partitionInformation, partitionInformationLength);
}

/// @brief `Zw*` export alias of `NtManageWobTicket` (Build 10.0.26340.10032 ref SSN 0x11C, ordinal 2074).
using TFnZwManageWobTicket = TFnNtManageWobTicket;
[[nodiscard]] inline std::expected<TFnZwManageWobTicket, NativeError> ResolveZwManageWobTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwManageWobTicket>(s_cache, ModuleNames::NtDll, "ZwManageWobTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwManageWobTicket(
    WobInformationClass ticketInformationClass,
    void* ticketInformation,
    std::uint32_t ticketInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwManageWobTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ticketInformationClass, ticketInformation, ticketInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtMapCMFModule` (Build 10.0.26340.10032 ref SSN 0x11D, ordinal 2075).
using TFnZwMapCMFModule = TFnNtMapCMFModule;
[[nodiscard]] inline std::expected<TFnZwMapCMFModule, NativeError> ResolveZwMapCMFModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMapCMFModule>(s_cache, ModuleNames::NtDll, "ZwMapCMFModule");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMapCMFModule(
    std::uint32_t what,
    std::uint32_t index,
    std::uint32_t* cacheIndexOut,
    std::uint32_t* cacheFlagsOut,
    std::uint32_t* viewSizeOut,
    void** baseAddress) noexcept
{
    const auto fn = ResolveZwMapCMFModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(what, index, cacheIndexOut, cacheFlagsOut, viewSizeOut, baseAddress);
}

/// @brief `Zw*` export alias of `NtMapUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0x11E, ordinal 2076).
using TFnZwMapUserPhysicalPages = TFnNtMapUserPhysicalPages;
[[nodiscard]] inline std::expected<TFnZwMapUserPhysicalPages, NativeError> ResolveZwMapUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMapUserPhysicalPages>(s_cache, ModuleNames::NtDll, "ZwMapUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMapUserPhysicalPages(void* virtualAddress, ULongPtr numberOfPages, ULongPtr* pageArray) noexcept
{
    const auto fn = ResolveZwMapUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtualAddress, numberOfPages, pageArray);
}

/// @brief `Zw*` export alias of `NtMapUserPhysicalPagesScatter` (Build 10.0.26340.10032 ref SSN 0x3, ordinal 2077).
using TFnZwMapUserPhysicalPagesScatter = TFnNtMapUserPhysicalPagesScatter;
[[nodiscard]] inline std::expected<TFnZwMapUserPhysicalPagesScatter, NativeError> ResolveZwMapUserPhysicalPagesScatter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMapUserPhysicalPagesScatter>(s_cache, ModuleNames::NtDll, "ZwMapUserPhysicalPagesScatter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMapUserPhysicalPagesScatter(void* virtualAddresses, ULongPtr numberOfPages, ULongPtr* pageArray) noexcept
{
    const auto fn = ResolveZwMapUserPhysicalPagesScatter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtualAddresses, numberOfPages, pageArray);
}

/// @brief `Zw*` export alias of `NtMapViewOfSection` (Build 10.0.26340.10032 ref SSN 0x28, ordinal 2078).
using TFnZwMapViewOfSection = TFnNtMapViewOfSection;
[[nodiscard]] inline std::expected<TFnZwMapViewOfSection, NativeError> ResolveZwMapViewOfSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMapViewOfSection>(s_cache, ModuleNames::NtDll, "ZwMapViewOfSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMapViewOfSection(
    NtHandle sectionHandle,
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT commitSize,
    LARGE_INTEGER* sectionOffset,
    SizeT* viewSize,
    SectionInherit inheritDisposition,
    std::uint32_t allocationType,
    std::uint32_t win32Protect) noexcept
{
    const auto fn = ResolveZwMapViewOfSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, processHandle, baseAddress, zeroBits, commitSize, sectionOffset, viewSize, inheritDisposition, allocationType, win32Protect);
}

/// @brief `Zw*` export alias of `NtMapViewOfSectionEx` (Build 10.0.26340.10032 ref SSN 0x11F, ordinal 2079).
using TFnZwMapViewOfSectionEx = TFnNtMapViewOfSectionEx;
[[nodiscard]] inline std::expected<TFnZwMapViewOfSectionEx, NativeError> ResolveZwMapViewOfSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwMapViewOfSectionEx>(s_cache, ModuleNames::NtDll, "ZwMapViewOfSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwMapViewOfSectionEx(
    NtHandle sectionHandle,
    std::uint32_t allocationType,
    void** baseAddress,
    LARGE_INTEGER* offset,
    SizeT* size,
    std::uint32_t allocationType2,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveZwMapViewOfSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, allocationType, baseAddress, offset, size, allocationType2, pageProtection, extendedParameters, parameterCount);
}

/// @brief `Zw*` export alias of `NtModifyBootEntry` (Build 10.0.26340.10032 ref SSN 0x120, ordinal 2080).
using TFnZwModifyBootEntry = TFnNtModifyBootEntry;
[[nodiscard]] inline std::expected<TFnZwModifyBootEntry, NativeError> ResolveZwModifyBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwModifyBootEntry>(s_cache, ModuleNames::NtDll, "ZwModifyBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwModifyBootEntry(const void* source) noexcept
{
    const auto fn = ResolveZwModifyBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief `Zw*` export alias of `NtModifyDriverEntry` (Build 10.0.26340.10032 ref SSN 0x121, ordinal 2081).
using TFnZwModifyDriverEntry = TFnNtModifyDriverEntry;
[[nodiscard]] inline std::expected<TFnZwModifyDriverEntry, NativeError> ResolveZwModifyDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwModifyDriverEntry>(s_cache, ModuleNames::NtDll, "ZwModifyDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwModifyDriverEntry(const void* source) noexcept
{
    const auto fn = ResolveZwModifyDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief `Zw*` export alias of `NtNotifyChangeDirectoryFile` (Build 10.0.26340.10032 ref SSN 0x122, ordinal 2082).
using TFnZwNotifyChangeDirectoryFile = TFnNtNotifyChangeDirectoryFile;
[[nodiscard]] inline std::expected<TFnZwNotifyChangeDirectoryFile, NativeError> ResolveZwNotifyChangeDirectoryFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwNotifyChangeDirectoryFile>(s_cache, ModuleNames::NtDll, "ZwNotifyChangeDirectoryFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwNotifyChangeDirectoryFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    std::uint32_t completionFilter,
    NtBoolean watchTree) noexcept
{
    const auto fn = ResolveZwNotifyChangeDirectoryFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, completionFilter, watchTree);
}

/// @brief `Zw*` export alias of `NtNotifyChangeDirectoryFileEx` (Build 10.0.26340.10032 ref SSN 0x123, ordinal 2083).
using TFnZwNotifyChangeDirectoryFileEx = TFnNtNotifyChangeDirectoryFileEx;
[[nodiscard]] inline std::expected<TFnZwNotifyChangeDirectoryFileEx, NativeError> ResolveZwNotifyChangeDirectoryFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwNotifyChangeDirectoryFileEx>(s_cache, ModuleNames::NtDll, "ZwNotifyChangeDirectoryFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwNotifyChangeDirectoryFileEx(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    std::uint32_t completionFilter,
    NtBoolean watchTree,
    DirectoryNotifyInformationClass directoryNotifyInformationClass) noexcept
{
    const auto fn = ResolveZwNotifyChangeDirectoryFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, completionFilter, watchTree, directoryNotifyInformationClass);
}

/// @brief `Zw*` export alias of `NtNotifyChangeKey` (Build 10.0.26340.10032 ref SSN 0x124, ordinal 2084).
using TFnZwNotifyChangeKey = TFnNtNotifyChangeKey;
[[nodiscard]] inline std::expected<TFnZwNotifyChangeKey, NativeError> ResolveZwNotifyChangeKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwNotifyChangeKey>(s_cache, ModuleNames::NtDll, "ZwNotifyChangeKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwNotifyChangeKey(
    ULongPtr locale,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t notifyFilter,
    NtBoolean watchSubtree,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveZwNotifyChangeKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, event, apcRoutine, apcContext, ioStatusBlock, notifyFilter, watchSubtree, outputBuffer, outputBufferLength, asynchronous);
}

/// @brief `Zw*` export alias of `NtNotifyChangeMultipleKeys` (Build 10.0.26340.10032 ref SSN 0x125, ordinal 2085).
using TFnZwNotifyChangeMultipleKeys = TFnNtNotifyChangeMultipleKeys;
[[nodiscard]] inline std::expected<TFnZwNotifyChangeMultipleKeys, NativeError> ResolveZwNotifyChangeMultipleKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwNotifyChangeMultipleKeys>(s_cache, ModuleNames::NtDll, "ZwNotifyChangeMultipleKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwNotifyChangeMultipleKeys(
    NtHandle masterKeyHandle,
    std::uint32_t count,
    void* subordinateObjects,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t completionFilter,
    NtBoolean watchTree,
    void* buffer,
    std::uint32_t bufferSize,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveZwNotifyChangeMultipleKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(masterKeyHandle, count, subordinateObjects, event, apcRoutine, apcContext, ioStatusBlock, completionFilter, watchTree, buffer, bufferSize, asynchronous);
}

/// @brief `Zw*` export alias of `NtNotifyChangeSession` (Build 10.0.26340.10032 ref SSN 0x126, ordinal 2086).
using TFnZwNotifyChangeSession = TFnNtNotifyChangeSession;
[[nodiscard]] inline std::expected<TFnZwNotifyChangeSession, NativeError> ResolveZwNotifyChangeSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwNotifyChangeSession>(s_cache, ModuleNames::NtDll, "ZwNotifyChangeSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwNotifyChangeSession(
    NtHandle sessionHandle,
    std::uint32_t changeSequenceNumber,
    LARGE_INTEGER* changeTimeStamp,
    std::uint32_t event,
    std::uint32_t newState,
    std::uint32_t previousState,
    void* payload,
    std::uint32_t payloadSize) noexcept
{
    const auto fn = ResolveZwNotifyChangeSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, changeSequenceNumber, changeTimeStamp, event, newState, previousState, payload, payloadSize);
}

/// @brief `Zw*` export alias of `NtOpenCpuPartition` (Build 10.0.26340.10032 ref SSN 0x127, ordinal 2087).
using TFnZwOpenCpuPartition = TFnNtOpenCpuPartition;
[[nodiscard]] inline std::expected<TFnZwOpenCpuPartition, NativeError> ResolveZwOpenCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenCpuPartition>(s_cache, ModuleNames::NtDll, "ZwOpenCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenCpuPartition(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenDirectoryObject` (Build 10.0.26340.10032 ref SSN 0x58, ordinal 2088).
using TFnZwOpenDirectoryObject = TFnNtOpenDirectoryObject;
[[nodiscard]] inline std::expected<TFnZwOpenDirectoryObject, NativeError> ResolveZwOpenDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenDirectoryObject>(s_cache, ModuleNames::NtDll, "ZwOpenDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenDirectoryObject(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenEnlistment` (Build 10.0.26340.10032 ref SSN 0x128, ordinal 2089).
using TFnZwOpenEnlistment = TFnNtOpenEnlistment;
[[nodiscard]] inline std::expected<TFnZwOpenEnlistment, NativeError> ResolveZwOpenEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenEnlistment>(s_cache, ModuleNames::NtDll, "ZwOpenEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenEnlistment(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    GUID* enlistmentGuid,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, desiredAccess, resourceManagerHandle, enlistmentGuid, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenEvent` (Build 10.0.26340.10032 ref SSN 0x40, ordinal 2090).
using TFnZwOpenEvent = TFnNtOpenEvent;
[[nodiscard]] inline std::expected<TFnZwOpenEvent, NativeError> ResolveZwOpenEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenEvent>(s_cache, ModuleNames::NtDll, "ZwOpenEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenEvent(
    NtHandle* crossVmEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEventHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenEventPair` (Build 10.0.26340.10032 ref SSN 0x129, ordinal 2091).
using TFnZwOpenEventPair = TFnNtOpenEventPair;
[[nodiscard]] inline std::expected<TFnZwOpenEventPair, NativeError> ResolveZwOpenEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenEventPair>(s_cache, ModuleNames::NtDll, "ZwOpenEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenEventPair(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenFile` (Build 10.0.26340.10032 ref SSN 0x33, ordinal 2092).
using TFnZwOpenFile = TFnNtOpenFile;
[[nodiscard]] inline std::expected<TFnZwOpenFile, NativeError> ResolveZwOpenFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenFile>(s_cache, ModuleNames::NtDll, "ZwOpenFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t shareAccess,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveZwOpenFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, shareAccess, openOptions);
}

/// @brief `Zw*` export alias of `NtOpenIoCompletion` (Build 10.0.26340.10032 ref SSN 0x12A, ordinal 2093).
using TFnZwOpenIoCompletion = TFnNtOpenIoCompletion;
[[nodiscard]] inline std::expected<TFnZwOpenIoCompletion, NativeError> ResolveZwOpenIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenIoCompletion>(s_cache, ModuleNames::NtDll, "ZwOpenIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenIoCompletion(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenJobObject` (Build 10.0.26340.10032 ref SSN 0x12B, ordinal 2094).
using TFnZwOpenJobObject = TFnNtOpenJobObject;
[[nodiscard]] inline std::expected<TFnZwOpenJobObject, NativeError> ResolveZwOpenJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenJobObject>(s_cache, ModuleNames::NtDll, "ZwOpenJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenJobObject(
    NtHandle* jobObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenKey` (Build 10.0.26340.10032 ref SSN 0x12, ordinal 2095).
using TFnZwOpenKey = TFnNtOpenKey;
[[nodiscard]] inline std::expected<TFnZwOpenKey, NativeError> ResolveZwOpenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenKey>(s_cache, ModuleNames::NtDll, "ZwOpenKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenKey(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenKeyEx` (Build 10.0.26340.10032 ref SSN 0x12C, ordinal 2096).
using TFnZwOpenKeyEx = TFnNtOpenKeyEx;
[[nodiscard]] inline std::expected<TFnZwOpenKeyEx, NativeError> ResolveZwOpenKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenKeyEx>(s_cache, ModuleNames::NtDll, "ZwOpenKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenKeyEx(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveZwOpenKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, openOptions);
}

/// @brief `Zw*` export alias of `NtOpenKeyTransacted` (Build 10.0.26340.10032 ref SSN 0x12D, ordinal 2097).
using TFnZwOpenKeyTransacted = TFnNtOpenKeyTransacted;
[[nodiscard]] inline std::expected<TFnZwOpenKeyTransacted, NativeError> ResolveZwOpenKeyTransacted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenKeyTransacted>(s_cache, ModuleNames::NtDll, "ZwOpenKeyTransacted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenKeyTransacted(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle registryTransactionHandle) noexcept
{
    const auto fn = ResolveZwOpenKeyTransacted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyTransactedHandle, desiredAccess, objectAttributes, registryTransactionHandle);
}

/// @brief `Zw*` export alias of `NtOpenKeyTransactedEx` (Build 10.0.26340.10032 ref SSN 0x12E, ordinal 2098).
using TFnZwOpenKeyTransactedEx = TFnNtOpenKeyTransactedEx;
[[nodiscard]] inline std::expected<TFnZwOpenKeyTransactedEx, NativeError> ResolveZwOpenKeyTransactedEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenKeyTransactedEx>(s_cache, ModuleNames::NtDll, "ZwOpenKeyTransactedEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenKeyTransactedEx(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t options,
    NtHandle registryTransactionHandle) noexcept
{
    const auto fn = ResolveZwOpenKeyTransactedEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyTransactedHandle, desiredAccess, objectAttributes, options, registryTransactionHandle);
}

/// @brief `Zw*` export alias of `NtOpenKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x12F, ordinal 2099).
using TFnZwOpenKeyedEvent = TFnNtOpenKeyedEvent;
[[nodiscard]] inline std::expected<TFnZwOpenKeyedEvent, NativeError> ResolveZwOpenKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenKeyedEvent>(s_cache, ModuleNames::NtDll, "ZwOpenKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenKeyedEvent(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenMutant` (Build 10.0.26340.10032 ref SSN 0x130, ordinal 2100).
using TFnZwOpenMutant = TFnNtOpenMutant;
[[nodiscard]] inline std::expected<TFnZwOpenMutant, NativeError> ResolveZwOpenMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenMutant>(s_cache, ModuleNames::NtDll, "ZwOpenMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenMutant(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x131, ordinal 2101).
using TFnZwOpenObjectAuditAlarm = TFnNtOpenObjectAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwOpenObjectAuditAlarm, NativeError> ResolveZwOpenObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwOpenObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenObjectAuditAlarm(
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
    const auto fn = ResolveZwOpenObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAuditAlarmHandle, desiredAccess, objectAttributes, objectName, securityDescriptor, tokenHandle, desiredAccess2, grantedAccess, privileges, objectCreation, accessGranted, generateOnClose);
}

/// @brief `Zw*` export alias of `NtOpenPartition` (Build 10.0.26340.10032 ref SSN 0x132, ordinal 2102).
using TFnZwOpenPartition = TFnNtOpenPartition;
[[nodiscard]] inline std::expected<TFnZwOpenPartition, NativeError> ResolveZwOpenPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenPartition>(s_cache, ModuleNames::NtDll, "ZwOpenPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenPartition(
    NtHandle* partitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(partitionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenPrivateNamespace` (Build 10.0.26340.10032 ref SSN 0x133, ordinal 2103).
using TFnZwOpenPrivateNamespace = TFnNtOpenPrivateNamespace;
[[nodiscard]] inline std::expected<TFnZwOpenPrivateNamespace, NativeError> ResolveZwOpenPrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenPrivateNamespace>(s_cache, ModuleNames::NtDll, "ZwOpenPrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenPrivateNamespace(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor) noexcept
{
    const auto fn = ResolveZwOpenPrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateNamespaceHandle, desiredAccess, objectAttributes, boundaryDescriptor);
}

/// @brief `Zw*` export alias of `NtOpenProcess` (Build 10.0.26340.10032 ref SSN 0x26, ordinal 2104).
using TFnZwOpenProcess = TFnNtOpenProcess;
[[nodiscard]] inline std::expected<TFnZwOpenProcess, NativeError> ResolveZwOpenProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenProcess>(s_cache, ModuleNames::NtDll, "ZwOpenProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenProcess(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId) noexcept
{
    const auto fn = ResolveZwOpenProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, clientId);
}

/// @brief `Zw*` export alias of `NtOpenProcessToken` (Build 10.0.26340.10032 ref SSN 0x134, ordinal 2105).
using TFnZwOpenProcessToken = TFnNtOpenProcessToken;
[[nodiscard]] inline std::expected<TFnZwOpenProcessToken, NativeError> ResolveZwOpenProcessToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenProcessToken>(s_cache, ModuleNames::NtDll, "ZwOpenProcessToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenProcessToken(NtHandle processHandle, AccessMask desiredAccess, NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveZwOpenProcessToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, tokenHandle);
}

/// @brief `Zw*` export alias of `NtOpenProcessTokenEx` (Build 10.0.26340.10032 ref SSN 0x30, ordinal 2106).
using TFnZwOpenProcessTokenEx = TFnNtOpenProcessTokenEx;
[[nodiscard]] inline std::expected<TFnZwOpenProcessTokenEx, NativeError> ResolveZwOpenProcessTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenProcessTokenEx>(s_cache, ModuleNames::NtDll, "ZwOpenProcessTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenProcessTokenEx(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveZwOpenProcessTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, handleAttributes, tokenHandle);
}

/// @brief `Zw*` export alias of `NtOpenRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x135, ordinal 2107).
using TFnZwOpenRegistryTransaction = TFnNtOpenRegistryTransaction;
[[nodiscard]] inline std::expected<TFnZwOpenRegistryTransaction, NativeError> ResolveZwOpenRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenRegistryTransaction>(s_cache, ModuleNames::NtDll, "ZwOpenRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenRegistryTransaction(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenResourceManager` (Build 10.0.26340.10032 ref SSN 0x136, ordinal 2108).
using TFnZwOpenResourceManager = TFnNtOpenResourceManager;
[[nodiscard]] inline std::expected<TFnZwOpenResourceManager, NativeError> ResolveZwOpenResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenResourceManager>(s_cache, ModuleNames::NtDll, "ZwOpenResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenResourceManager(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* resourceManagerGuid,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, desiredAccess, tmHandle, resourceManagerGuid, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenSection` (Build 10.0.26340.10032 ref SSN 0x37, ordinal 2109).
using TFnZwOpenSection = TFnNtOpenSection;
[[nodiscard]] inline std::expected<TFnZwOpenSection, NativeError> ResolveZwOpenSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenSection>(s_cache, ModuleNames::NtDll, "ZwOpenSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenSection(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenSemaphore` (Build 10.0.26340.10032 ref SSN 0x137, ordinal 2110).
using TFnZwOpenSemaphore = TFnNtOpenSemaphore;
[[nodiscard]] inline std::expected<TFnZwOpenSemaphore, NativeError> ResolveZwOpenSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenSemaphore>(s_cache, ModuleNames::NtDll, "ZwOpenSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenSemaphore(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenSession` (Build 10.0.26340.10032 ref SSN 0x138, ordinal 2111).
using TFnZwOpenSession = TFnNtOpenSession;
[[nodiscard]] inline std::expected<TFnZwOpenSession, NativeError> ResolveZwOpenSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenSession>(s_cache, ModuleNames::NtDll, "ZwOpenSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenSession(
    NtHandle* sessionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenSymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0x139, ordinal 2112).
using TFnZwOpenSymbolicLinkObject = TFnNtOpenSymbolicLinkObject;
[[nodiscard]] inline std::expected<TFnZwOpenSymbolicLinkObject, NativeError> ResolveZwOpenSymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenSymbolicLinkObject>(s_cache, ModuleNames::NtDll, "ZwOpenSymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenSymbolicLinkObject(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenSymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenThread` (Build 10.0.26340.10032 ref SSN 0x13A, ordinal 2113).
using TFnZwOpenThread = TFnNtOpenThread;
[[nodiscard]] inline std::expected<TFnZwOpenThread, NativeError> ResolveZwOpenThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenThread>(s_cache, ModuleNames::NtDll, "ZwOpenThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenThread(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId) noexcept
{
    const auto fn = ResolveZwOpenThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, clientId);
}

/// @brief `Zw*` export alias of `NtOpenThreadToken` (Build 10.0.26340.10032 ref SSN 0x24, ordinal 2114).
using TFnZwOpenThreadToken = TFnNtOpenThreadToken;
[[nodiscard]] inline std::expected<TFnZwOpenThreadToken, NativeError> ResolveZwOpenThreadToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenThreadToken>(s_cache, ModuleNames::NtDll, "ZwOpenThreadToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenThreadToken(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveZwOpenThreadToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, openAsSelf, tokenHandle);
}

/// @brief `Zw*` export alias of `NtOpenThreadTokenEx` (Build 10.0.26340.10032 ref SSN 0x2F, ordinal 2115).
using TFnZwOpenThreadTokenEx = TFnNtOpenThreadTokenEx;
[[nodiscard]] inline std::expected<TFnZwOpenThreadTokenEx, NativeError> ResolveZwOpenThreadTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenThreadTokenEx>(s_cache, ModuleNames::NtDll, "ZwOpenThreadTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenThreadTokenEx(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveZwOpenThreadTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, openAsSelf, handleAttributes, tokenHandle);
}

/// @brief `Zw*` export alias of `NtOpenTimer` (Build 10.0.26340.10032 ref SSN 0x13B, ordinal 2116).
using TFnZwOpenTimer = TFnNtOpenTimer;
[[nodiscard]] inline std::expected<TFnZwOpenTimer, NativeError> ResolveZwOpenTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenTimer>(s_cache, ModuleNames::NtDll, "ZwOpenTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenTimer(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwOpenTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, desiredAccess, objectAttributes);
}

/// @brief `Zw*` export alias of `NtOpenTransaction` (Build 10.0.26340.10032 ref SSN 0x13C, ordinal 2117).
using TFnZwOpenTransaction = TFnNtOpenTransaction;
[[nodiscard]] inline std::expected<TFnZwOpenTransaction, NativeError> ResolveZwOpenTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenTransaction>(s_cache, ModuleNames::NtDll, "ZwOpenTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenTransaction(
    NtHandle* transactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    GUID* uow,
    NtHandle tmHandle) noexcept
{
    const auto fn = ResolveZwOpenTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, desiredAccess, objectAttributes, uow, tmHandle);
}

/// @brief `Zw*` export alias of `NtOpenTransactionManager` (Build 10.0.26340.10032 ref SSN 0x13D, ordinal 2118).
using TFnZwOpenTransactionManager = TFnNtOpenTransactionManager;
[[nodiscard]] inline std::expected<TFnZwOpenTransactionManager, NativeError> ResolveZwOpenTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwOpenTransactionManager>(s_cache, ModuleNames::NtDll, "ZwOpenTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwOpenTransactionManager(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    GUID* tmIdentity,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveZwOpenTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tmHandle, desiredAccess, objectAttributes, logFileName, tmIdentity, openOptions);
}

/// @brief `Zw*` export alias of `NtPlugPlayControl` (Build 10.0.26340.10032 ref SSN 0x13E, ordinal 2119).
using TFnZwPlugPlayControl = TFnNtPlugPlayControl;
[[nodiscard]] inline std::expected<TFnZwPlugPlayControl, NativeError> ResolveZwPlugPlayControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPlugPlayControl>(s_cache, ModuleNames::NtDll, "ZwPlugPlayControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPlugPlayControl(
    std::uint32_t pnPControlClass,
    void* pnPControlData,
    std::uint32_t pnPControlDataLength) noexcept
{
    const auto fn = ResolveZwPlugPlayControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pnPControlClass, pnPControlData, pnPControlDataLength);
}

/// @brief `Zw*` export alias of `NtPowerInformation` (Build 10.0.26340.10032 ref SSN 0x5F, ordinal 2120).
using TFnZwPowerInformation = TFnNtPowerInformation;
[[nodiscard]] inline std::expected<TFnZwPowerInformation, NativeError> ResolveZwPowerInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPowerInformation>(s_cache, ModuleNames::NtDll, "ZwPowerInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPowerInformation(
    std::uint32_t informationLevel,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveZwPowerInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(informationLevel, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief `Zw*` export alias of `NtPrePrepareComplete` (Build 10.0.26340.10032 ref SSN 0x13F, ordinal 2121).
using TFnZwPrePrepareComplete = TFnNtPrePrepareComplete;
[[nodiscard]] inline std::expected<TFnZwPrePrepareComplete, NativeError> ResolveZwPrePrepareComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrePrepareComplete>(s_cache, ModuleNames::NtDll, "ZwPrePrepareComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrePrepareComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwPrePrepareComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtPrePrepareEnlistment` (Build 10.0.26340.10032 ref SSN 0x140, ordinal 2122).
using TFnZwPrePrepareEnlistment = TFnNtPrePrepareEnlistment;
[[nodiscard]] inline std::expected<TFnZwPrePrepareEnlistment, NativeError> ResolveZwPrePrepareEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrePrepareEnlistment>(s_cache, ModuleNames::NtDll, "ZwPrePrepareEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrePrepareEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwPrePrepareEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtPrepareComplete` (Build 10.0.26340.10032 ref SSN 0x141, ordinal 2123).
using TFnZwPrepareComplete = TFnNtPrepareComplete;
[[nodiscard]] inline std::expected<TFnZwPrepareComplete, NativeError> ResolveZwPrepareComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrepareComplete>(s_cache, ModuleNames::NtDll, "ZwPrepareComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrepareComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwPrepareComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtPrepareEnlistment` (Build 10.0.26340.10032 ref SSN 0x142, ordinal 2124).
using TFnZwPrepareEnlistment = TFnNtPrepareEnlistment;
[[nodiscard]] inline std::expected<TFnZwPrepareEnlistment, NativeError> ResolveZwPrepareEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrepareEnlistment>(s_cache, ModuleNames::NtDll, "ZwPrepareEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrepareEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwPrepareEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtPrivilegeCheck` (Build 10.0.26340.10032 ref SSN 0x143, ordinal 2125).
using TFnZwPrivilegeCheck = TFnNtPrivilegeCheck;
[[nodiscard]] inline std::expected<TFnZwPrivilegeCheck, NativeError> ResolveZwPrivilegeCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrivilegeCheck>(s_cache, ModuleNames::NtDll, "ZwPrivilegeCheck");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrivilegeCheck(NtHandle clientToken, void* requiredPrivileges, NtBoolean* result) noexcept
{
    const auto fn = ResolveZwPrivilegeCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientToken, requiredPrivileges, result);
}

/// @brief `Zw*` export alias of `NtPrivilegeObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x144, ordinal 2126).
using TFnZwPrivilegeObjectAuditAlarm = TFnNtPrivilegeObjectAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwPrivilegeObjectAuditAlarm, NativeError> ResolveZwPrivilegeObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrivilegeObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwPrivilegeObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrivilegeObjectAuditAlarm(
    UnicodeString* subsystemName,
    void* handleId,
    NtHandle tokenHandle,
    std::uint32_t desiredAccess,
    void* privileges,
    NtBoolean accessGranted) noexcept
{
    const auto fn = ResolveZwPrivilegeObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, tokenHandle, desiredAccess, privileges, accessGranted);
}

/// @brief `Zw*` export alias of `NtPrivilegedServiceAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x145, ordinal 2127).
using TFnZwPrivilegedServiceAuditAlarm = TFnNtPrivilegedServiceAuditAlarm;
[[nodiscard]] inline std::expected<TFnZwPrivilegedServiceAuditAlarm, NativeError> ResolveZwPrivilegedServiceAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPrivilegedServiceAuditAlarm>(s_cache, ModuleNames::NtDll, "ZwPrivilegedServiceAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPrivilegedServiceAuditAlarm(
    UnicodeString* subsystemName,
    UnicodeString* serviceName,
    NtHandle tokenHandle,
    void* privileges,
    NtBoolean accessGranted) noexcept
{
    const auto fn = ResolveZwPrivilegedServiceAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, serviceName, tokenHandle, privileges, accessGranted);
}

/// @brief `Zw*` export alias of `NtPropagationComplete` (Build 10.0.26340.10032 ref SSN 0x146, ordinal 2128).
using TFnZwPropagationComplete = TFnNtPropagationComplete;
[[nodiscard]] inline std::expected<TFnZwPropagationComplete, NativeError> ResolveZwPropagationComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPropagationComplete>(s_cache, ModuleNames::NtDll, "ZwPropagationComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPropagationComplete(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    std::uint32_t bufferLength,
    void* buffer) noexcept
{
    const auto fn = ResolveZwPropagationComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, requestCookie, bufferLength, buffer);
}

/// @brief `Zw*` export alias of `NtPropagationFailed` (Build 10.0.26340.10032 ref SSN 0x147, ordinal 2129).
using TFnZwPropagationFailed = TFnNtPropagationFailed;
[[nodiscard]] inline std::expected<TFnZwPropagationFailed, NativeError> ResolveZwPropagationFailed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPropagationFailed>(s_cache, ModuleNames::NtDll, "ZwPropagationFailed");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPropagationFailed(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    NtStatus propStatus) noexcept
{
    const auto fn = ResolveZwPropagationFailed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, requestCookie, propStatus);
}

/// @brief `Zw*` export alias of `NtProtectVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x50, ordinal 2130).
using TFnZwProtectVirtualMemory = TFnNtProtectVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwProtectVirtualMemory, NativeError> ResolveZwProtectVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwProtectVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwProtectVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwProtectVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t newProtection,
    std::uint32_t* oldProtection) noexcept
{
    const auto fn = ResolveZwProtectVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize, newProtection, oldProtection);
}

/// @brief `Zw*` export alias of `NtPssCaptureVaSpaceBulk` (Build 10.0.26340.10032 ref SSN 0x148, ordinal 2131).
using TFnZwPssCaptureVaSpaceBulk = TFnNtPssCaptureVaSpaceBulk;
[[nodiscard]] inline std::expected<TFnZwPssCaptureVaSpaceBulk, NativeError> ResolveZwPssCaptureVaSpaceBulk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPssCaptureVaSpaceBulk>(s_cache, ModuleNames::NtDll, "ZwPssCaptureVaSpaceBulk");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPssCaptureVaSpaceBulk(
    NtHandle processHandle,
    void* baseAddress,
    void* bulkInformation,
    SizeT bulkInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveZwPssCaptureVaSpaceBulk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, bulkInformation, bulkInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtPulseEvent` (Build 10.0.26340.10032 ref SSN 0x149, ordinal 2132).
using TFnZwPulseEvent = TFnNtPulseEvent;
[[nodiscard]] inline std::expected<TFnZwPulseEvent, NativeError> ResolveZwPulseEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwPulseEvent>(s_cache, ModuleNames::NtDll, "ZwPulseEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwPulseEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveZwPulseEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief `Zw*` export alias of `NtQueryAttributesFile` (Build 10.0.26340.10032 ref SSN 0x3D, ordinal 2133).
using TFnZwQueryAttributesFile = TFnNtQueryAttributesFile;
[[nodiscard]] inline std::expected<TFnZwQueryAttributesFile, NativeError> ResolveZwQueryAttributesFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryAttributesFile>(s_cache, ModuleNames::NtDll, "ZwQueryAttributesFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryAttributesFile(ObjectAttributes* objectAttributes, void* fileInformation) noexcept
{
    const auto fn = ResolveZwQueryAttributesFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, fileInformation);
}

/// @brief `Zw*` export alias of `NtQueryAuxiliaryCounterFrequency` (Build 10.0.26340.10032 ref SSN 0x14A, ordinal 2134).
using TFnZwQueryAuxiliaryCounterFrequency = TFnNtQueryAuxiliaryCounterFrequency;
[[nodiscard]] inline std::expected<TFnZwQueryAuxiliaryCounterFrequency, NativeError> ResolveZwQueryAuxiliaryCounterFrequency() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryAuxiliaryCounterFrequency>(s_cache, ModuleNames::NtDll, "ZwQueryAuxiliaryCounterFrequency");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryAuxiliaryCounterFrequency(std::uint64_t* auxiliaryCounterFrequency) noexcept
{
    const auto fn = ResolveZwQueryAuxiliaryCounterFrequency();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(auxiliaryCounterFrequency);
}

/// @brief `Zw*` export alias of `NtQueryBootEntryOrder` (Build 10.0.26340.10032 ref SSN 0x14B, ordinal 2135).
using TFnZwQueryBootEntryOrder = TFnNtQueryBootEntryOrder;
[[nodiscard]] inline std::expected<TFnZwQueryBootEntryOrder, NativeError> ResolveZwQueryBootEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryBootEntryOrder>(s_cache, ModuleNames::NtDll, "ZwQueryBootEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryBootEntryOrder(std::uint32_t* ids, std::uint32_t* count) noexcept
{
    const auto fn = ResolveZwQueryBootEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief `Zw*` export alias of `NtQueryBootOptions` (Build 10.0.26340.10032 ref SSN 0x14C, ordinal 2136).
using TFnZwQueryBootOptions = TFnNtQueryBootOptions;
[[nodiscard]] inline std::expected<TFnZwQueryBootOptions, NativeError> ResolveZwQueryBootOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryBootOptions>(s_cache, ModuleNames::NtDll, "ZwQueryBootOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryBootOptions(void* bootOptions, std::uint32_t* bootOptionsLength) noexcept
{
    const auto fn = ResolveZwQueryBootOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootOptions, bootOptionsLength);
}

/// @brief `Zw*` export alias of `NtQueryDebugFilterState` (Build 10.0.26340.10032 ref SSN 0x14D, ordinal 2137).
using TFnZwQueryDebugFilterState = TFnNtQueryDebugFilterState;
[[nodiscard]] inline std::expected<TFnZwQueryDebugFilterState, NativeError> ResolveZwQueryDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDebugFilterState>(s_cache, ModuleNames::NtDll, "ZwQueryDebugFilterState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDebugFilterState(std::uint32_t componentId, std::uint32_t level) noexcept
{
    const auto fn = ResolveZwQueryDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level);
}

/// @brief `Zw*` export alias of `NtQueryDefaultLocale` (Build 10.0.26340.10032 ref SSN 0x15, ordinal 2138).
using TFnZwQueryDefaultLocale = TFnNtQueryDefaultLocale;
[[nodiscard]] inline std::expected<TFnZwQueryDefaultLocale, NativeError> ResolveZwQueryDefaultLocale() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDefaultLocale>(s_cache, ModuleNames::NtDll, "ZwQueryDefaultLocale");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDefaultLocale(NtBoolean userProfile, std::uint32_t* defaultLocaleId) noexcept
{
    const auto fn = ResolveZwQueryDefaultLocale();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userProfile, defaultLocaleId);
}

/// @brief `Zw*` export alias of `NtQueryDefaultUILanguage` (Build 10.0.26340.10032 ref SSN 0x44, ordinal 2139).
using TFnZwQueryDefaultUILanguage = TFnNtQueryDefaultUILanguage;
[[nodiscard]] inline std::expected<TFnZwQueryDefaultUILanguage, NativeError> ResolveZwQueryDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDefaultUILanguage>(s_cache, ModuleNames::NtDll, "ZwQueryDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDefaultUILanguage(std::uint16_t* defaultUILanguageId) noexcept
{
    const auto fn = ResolveZwQueryDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultUILanguageId);
}

/// @brief `Zw*` export alias of `NtQueryDirectoryFile` (Build 10.0.26340.10032 ref SSN 0x35, ordinal 2140).
using TFnZwQueryDirectoryFile = TFnNtQueryDirectoryFile;
[[nodiscard]] inline std::expected<TFnZwQueryDirectoryFile, NativeError> ResolveZwQueryDirectoryFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDirectoryFile>(s_cache, ModuleNames::NtDll, "ZwQueryDirectoryFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDirectoryFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass,
    NtBoolean returnSingleEntry,
    UnicodeString* fileName,
    NtBoolean restartScan) noexcept
{
    const auto fn = ResolveZwQueryDirectoryFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInformation, length, fileInformationClass, returnSingleEntry, fileName, restartScan);
}

/// @brief `Zw*` export alias of `NtQueryDirectoryFileEx` (Build 10.0.26340.10032 ref SSN 0x14E, ordinal 2141).
using TFnZwQueryDirectoryFileEx = TFnNtQueryDirectoryFileEx;
[[nodiscard]] inline std::expected<TFnZwQueryDirectoryFileEx, NativeError> ResolveZwQueryDirectoryFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDirectoryFileEx>(s_cache, ModuleNames::NtDll, "ZwQueryDirectoryFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDirectoryFileEx(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass,
    std::uint32_t queryFlags,
    UnicodeString* fileName) noexcept
{
    const auto fn = ResolveZwQueryDirectoryFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInformation, length, fileInformationClass, queryFlags, fileName);
}

/// @brief `Zw*` export alias of `NtQueryDirectoryObject` (Build 10.0.26340.10032 ref SSN 0x14F, ordinal 2142).
using TFnZwQueryDirectoryObject = TFnNtQueryDirectoryObject;
[[nodiscard]] inline std::expected<TFnZwQueryDirectoryObject, NativeError> ResolveZwQueryDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDirectoryObject>(s_cache, ModuleNames::NtDll, "ZwQueryDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDirectoryObject(
    NtHandle directoryHandle,
    wchar_t* deviceName,
    std::uint32_t length,
    NtBoolean returnSingleEntry,
    NtBoolean restartScan,
    std::uint32_t* context,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, deviceName, length, returnSingleEntry, restartScan, context, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryDriverEntryOrder` (Build 10.0.26340.10032 ref SSN 0x150, ordinal 2143).
using TFnZwQueryDriverEntryOrder = TFnNtQueryDriverEntryOrder;
[[nodiscard]] inline std::expected<TFnZwQueryDriverEntryOrder, NativeError> ResolveZwQueryDriverEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryDriverEntryOrder>(s_cache, ModuleNames::NtDll, "ZwQueryDriverEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryDriverEntryOrder(void* outputBuffer, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryDriverEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryEaFile` (Build 10.0.26340.10032 ref SSN 0x151, ordinal 2144).
using TFnZwQueryEaFile = TFnNtQueryEaFile;
[[nodiscard]] inline std::expected<TFnZwQueryEaFile, NativeError> ResolveZwQueryEaFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryEaFile>(s_cache, ModuleNames::NtDll, "ZwQueryEaFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryEaFile(
    NtHandle file,
    std::uint32_t* outputValue,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    NtBoolean flag,
    const void* source,
    SizeT numberOfBytes,
    void* userBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryEaFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, outputValue, outputBuffer, outputBufferLength, flag, source, numberOfBytes, userBuffer, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryEvent` (Build 10.0.26340.10032 ref SSN 0x56, ordinal 2145).
using TFnZwQueryEvent = TFnNtQueryEvent;
[[nodiscard]] inline std::expected<TFnZwQueryEvent, NativeError> ResolveZwQueryEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryEvent>(s_cache, ModuleNames::NtDll, "ZwQueryEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryEvent(
    NtHandle crossVmEventHandle,
    EventInformationClass eventInformationClass,
    void* eventInformation,
    std::uint32_t eventInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEventHandle, eventInformationClass, eventInformation, eventInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryFullAttributesFile` (Build 10.0.26340.10032 ref SSN 0x152, ordinal 2146).
using TFnZwQueryFullAttributesFile = TFnNtQueryFullAttributesFile;
[[nodiscard]] inline std::expected<TFnZwQueryFullAttributesFile, NativeError> ResolveZwQueryFullAttributesFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryFullAttributesFile>(s_cache, ModuleNames::NtDll, "ZwQueryFullAttributesFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryFullAttributesFile(ObjectAttributes* objectAttributes, void* fileInformation) noexcept
{
    const auto fn = ResolveZwQueryFullAttributesFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, fileInformation);
}

/// @brief `Zw*` export alias of `NtQueryInformationAtom` (Build 10.0.26340.10032 ref SSN 0x153, ordinal 2147).
using TFnZwQueryInformationAtom = TFnNtQueryInformationAtom;
[[nodiscard]] inline std::expected<TFnZwQueryInformationAtom, NativeError> ResolveZwQueryInformationAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationAtom>(s_cache, ModuleNames::NtDll, "ZwQueryInformationAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationAtom(
    std::uint16_t atom,
    AtomInformationClass atomInformationClass,
    void* atomInformation,
    std::uint32_t atomInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atom, atomInformationClass, atomInformation, atomInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationByName` (Build 10.0.26340.10032 ref SSN 0x154, ordinal 2148).
using TFnZwQueryInformationByName = TFnNtQueryInformationByName;
[[nodiscard]] inline std::expected<TFnZwQueryInformationByName, NativeError> ResolveZwQueryInformationByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationByName>(s_cache, ModuleNames::NtDll, "ZwQueryInformationByName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationByName(
    ObjectAttributes* objectAttributes,
    std::uint32_t* outputValue,
    void* fileInfoBuffer,
    std::uint32_t fileInfoBufferSize,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveZwQueryInformationByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, outputValue, fileInfoBuffer, fileInfoBufferSize, fileInformationClass);
}

/// @brief `Zw*` export alias of `NtQueryInformationCpuPartition` (Build 10.0.26340.10032 ref SSN 0x155, ordinal 2149).
using TFnZwQueryInformationCpuPartition = TFnNtQueryInformationCpuPartition;
[[nodiscard]] inline std::expected<TFnZwQueryInformationCpuPartition, NativeError> ResolveZwQueryInformationCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationCpuPartition>(s_cache, ModuleNames::NtDll, "ZwQueryInformationCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationCpuPartition(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, cpuPartitionInformationClass, cpuPartitionInformation, cpuPartitionInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationEnlistment` (Build 10.0.26340.10032 ref SSN 0x156, ordinal 2150).
using TFnZwQueryInformationEnlistment = TFnNtQueryInformationEnlistment;
[[nodiscard]] inline std::expected<TFnZwQueryInformationEnlistment, NativeError> ResolveZwQueryInformationEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationEnlistment>(s_cache, ModuleNames::NtDll, "ZwQueryInformationEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationEnlistment(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentInformationClass, enlistmentInformation, enlistmentInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationFile` (Build 10.0.26340.10032 ref SSN 0x11, ordinal 2151).
using TFnZwQueryInformationFile = TFnNtQueryInformationFile;
[[nodiscard]] inline std::expected<TFnZwQueryInformationFile, NativeError> ResolveZwQueryInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationFile>(s_cache, ModuleNames::NtDll, "ZwQueryInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveZwQueryInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fileInformationClass);
}

/// @brief `Zw*` export alias of `NtQueryInformationJobObject` (Build 10.0.26340.10032 ref SSN 0x157, ordinal 2152).
using TFnZwQueryInformationJobObject = TFnNtQueryInformationJobObject;
[[nodiscard]] inline std::expected<TFnZwQueryInformationJobObject, NativeError> ResolveZwQueryInformationJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationJobObject>(s_cache, ModuleNames::NtDll, "ZwQueryInformationJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationJobObject(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, jobObjectInformationClass, jobObjectInformation, jobObjectInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationPort` (Build 10.0.26340.10032 ref SSN 0x158, ordinal 2153).
using TFnZwQueryInformationPort = TFnNtQueryInformationPort;
[[nodiscard]] inline std::expected<TFnZwQueryInformationPort, NativeError> ResolveZwQueryInformationPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationPort>(s_cache, ModuleNames::NtDll, "ZwQueryInformationPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationPort(
    NtHandle portHandle,
    PortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t portInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, portInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationProcess` (Build 10.0.26340.10032 ref SSN 0x19, ordinal 2154).
using TFnZwQueryInformationProcess = TFnNtQueryInformationProcess;
[[nodiscard]] inline std::expected<TFnZwQueryInformationProcess, NativeError> ResolveZwQueryInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationProcess>(s_cache, ModuleNames::NtDll, "ZwQueryInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationProcess(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, processInformationClass, processInformation, processInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationResourceManager` (Build 10.0.26340.10032 ref SSN 0x159, ordinal 2155).
using TFnZwQueryInformationResourceManager = TFnNtQueryInformationResourceManager;
[[nodiscard]] inline std::expected<TFnZwQueryInformationResourceManager, NativeError> ResolveZwQueryInformationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationResourceManager>(s_cache, ModuleNames::NtDll, "ZwQueryInformationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationResourceManager(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, resourceManagerInformationClass, resourceManagerInformation, resourceManagerInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationThread` (Build 10.0.26340.10032 ref SSN 0x25, ordinal 2156).
using TFnZwQueryInformationThread = TFnNtQueryInformationThread;
[[nodiscard]] inline std::expected<TFnZwQueryInformationThread, NativeError> ResolveZwQueryInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationThread>(s_cache, ModuleNames::NtDll, "ZwQueryInformationThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationThread(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadInformationClass, threadInformation, threadInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationToken` (Build 10.0.26340.10032 ref SSN 0x21, ordinal 2157).
using TFnZwQueryInformationToken = TFnNtQueryInformationToken;
[[nodiscard]] inline std::expected<TFnZwQueryInformationToken, NativeError> ResolveZwQueryInformationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationToken>(s_cache, ModuleNames::NtDll, "ZwQueryInformationToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationToken(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationTransaction` (Build 10.0.26340.10032 ref SSN 0x15A, ordinal 2158).
using TFnZwQueryInformationTransaction = TFnNtQueryInformationTransaction;
[[nodiscard]] inline std::expected<TFnZwQueryInformationTransaction, NativeError> ResolveZwQueryInformationTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationTransaction>(s_cache, ModuleNames::NtDll, "ZwQueryInformationTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationTransaction(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, transactionInformationClass, transactionInformation, transactionInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationTransactionManager` (Build 10.0.26340.10032 ref SSN 0x15B, ordinal 2159).
using TFnZwQueryInformationTransactionManager = TFnNtQueryInformationTransactionManager;
[[nodiscard]] inline std::expected<TFnZwQueryInformationTransactionManager, NativeError> ResolveZwQueryInformationTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationTransactionManager>(s_cache, ModuleNames::NtDll, "ZwQueryInformationTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationTransactionManager(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, transactionManagerInformationClass, transactionManagerInformation, transactionManagerInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInformationWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x15C, ordinal 2160).
using TFnZwQueryInformationWorkerFactory = TFnNtQueryInformationWorkerFactory;
[[nodiscard]] inline std::expected<TFnZwQueryInformationWorkerFactory, NativeError> ResolveZwQueryInformationWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInformationWorkerFactory>(s_cache, ModuleNames::NtDll, "ZwQueryInformationWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInformationWorkerFactory(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryInformationWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, workerFactoryInformationClass, workerFactoryInformation, workerFactoryInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryInstallUILanguage` (Build 10.0.26340.10032 ref SSN 0x15D, ordinal 2161).
using TFnZwQueryInstallUILanguage = TFnNtQueryInstallUILanguage;
[[nodiscard]] inline std::expected<TFnZwQueryInstallUILanguage, NativeError> ResolveZwQueryInstallUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryInstallUILanguage>(s_cache, ModuleNames::NtDll, "ZwQueryInstallUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryInstallUILanguage(std::uint16_t* installUILanguageId) noexcept
{
    const auto fn = ResolveZwQueryInstallUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(installUILanguageId);
}

/// @brief `Zw*` export alias of `NtQueryIntervalProfile` (Build 10.0.26340.10032 ref SSN 0x15E, ordinal 2162).
using TFnZwQueryIntervalProfile = TFnNtQueryIntervalProfile;
[[nodiscard]] inline std::expected<TFnZwQueryIntervalProfile, NativeError> ResolveZwQueryIntervalProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryIntervalProfile>(s_cache, ModuleNames::NtDll, "ZwQueryIntervalProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryIntervalProfile(KProfileSource profileSource, std::uint32_t* interval) noexcept
{
    const auto fn = ResolveZwQueryIntervalProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileSource, interval);
}

/// @brief `Zw*` export alias of `NtQueryIoCompletion` (Build 10.0.26340.10032 ref SSN 0x15F, ordinal 2163).
using TFnZwQueryIoCompletion = TFnNtQueryIoCompletion;
[[nodiscard]] inline std::expected<TFnZwQueryIoCompletion, NativeError> ResolveZwQueryIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryIoCompletion>(s_cache, ModuleNames::NtDll, "ZwQueryIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryIoCompletion(
    NtHandle ioCompletionHandle,
    IoCompletionInformationClass ioCompletionInformationClass,
    void* ioCompletionInformation,
    std::uint32_t ioCompletionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, ioCompletionInformationClass, ioCompletionInformation, ioCompletionInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryIoRingCapabilities` (Build 10.0.26340.10032 ref SSN 0x160, ordinal 2164).
using TFnZwQueryIoRingCapabilities = TFnNtQueryIoRingCapabilities;
[[nodiscard]] inline std::expected<TFnZwQueryIoRingCapabilities, NativeError> ResolveZwQueryIoRingCapabilities() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryIoRingCapabilities>(s_cache, ModuleNames::NtDll, "ZwQueryIoRingCapabilities");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryIoRingCapabilities(std::uint32_t outputBufferLength, void* outputBuffer) noexcept
{
    const auto fn = ResolveZwQueryIoRingCapabilities();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBufferLength, outputBuffer);
}

/// @brief `Zw*` export alias of `NtQueryKey` (Build 10.0.26340.10032 ref SSN 0x16, ordinal 2165).
using TFnZwQueryKey = TFnNtQueryKey;
[[nodiscard]] inline std::expected<TFnZwQueryKey, NativeError> ResolveZwQueryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryKey>(s_cache, ModuleNames::NtDll, "ZwQueryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryKey(
    NtHandle keyHandle,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t keyInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keyInformationClass, keyInformation, keyInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryLicenseValue` (Build 10.0.26340.10032 ref SSN 0x161, ordinal 2166).
using TFnZwQueryLicenseValue = TFnNtQueryLicenseValue;
[[nodiscard]] inline std::expected<TFnZwQueryLicenseValue, NativeError> ResolveZwQueryLicenseValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryLicenseValue>(s_cache, ModuleNames::NtDll, "ZwQueryLicenseValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryLicenseValue(
    UnicodeString* valueName,
    std::uint32_t* type,
    void* data,
    std::uint32_t dataSize,
    std::uint32_t* resultDataSize) noexcept
{
    const auto fn = ResolveZwQueryLicenseValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(valueName, type, data, dataSize, resultDataSize);
}

/// @brief `Zw*` export alias of `NtQueryMultipleValueKey` (Build 10.0.26340.10032 ref SSN 0x162, ordinal 2167).
using TFnZwQueryMultipleValueKey = TFnNtQueryMultipleValueKey;
[[nodiscard]] inline std::expected<TFnZwQueryMultipleValueKey, NativeError> ResolveZwQueryMultipleValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryMultipleValueKey>(s_cache, ModuleNames::NtDll, "ZwQueryMultipleValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryMultipleValueKey(
    NtHandle keyHandle,
    void* valueEntries,
    std::uint32_t entryCount,
    void* valueBuffer,
    std::uint32_t* bufferLength,
    std::uint32_t* requiredBufferLength) noexcept
{
    const auto fn = ResolveZwQueryMultipleValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueEntries, entryCount, valueBuffer, bufferLength, requiredBufferLength);
}

/// @brief `Zw*` export alias of `NtQueryMutant` (Build 10.0.26340.10032 ref SSN 0x163, ordinal 2168).
using TFnZwQueryMutant = TFnNtQueryMutant;
[[nodiscard]] inline std::expected<TFnZwQueryMutant, NativeError> ResolveZwQueryMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryMutant>(s_cache, ModuleNames::NtDll, "ZwQueryMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryMutant(
    NtHandle mutantHandle,
    MutantInformationClass mutantInformationClass,
    void* mutantInformation,
    std::uint32_t mutantInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, mutantInformationClass, mutantInformation, mutantInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryObject` (Build 10.0.26340.10032 ref SSN 0x10, ordinal 2169).
using TFnZwQueryObject = TFnNtQueryObject;
[[nodiscard]] inline std::expected<TFnZwQueryObject, NativeError> ResolveZwQueryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryObject>(s_cache, ModuleNames::NtDll, "ZwQueryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryObject(
    NtHandle handle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, objectInformationClass, objectInformation, objectInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryOpenSubKeys` (Build 10.0.26340.10032 ref SSN 0x164, ordinal 2170).
using TFnZwQueryOpenSubKeys = TFnNtQueryOpenSubKeys;
[[nodiscard]] inline std::expected<TFnZwQueryOpenSubKeys, NativeError> ResolveZwQueryOpenSubKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryOpenSubKeys>(s_cache, ModuleNames::NtDll, "ZwQueryOpenSubKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryOpenSubKeys(ObjectAttributes* objectAttributes, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryOpenSubKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryOpenSubKeysEx` (Build 10.0.26340.10032 ref SSN 0x165, ordinal 2171).
using TFnZwQueryOpenSubKeysEx = TFnNtQueryOpenSubKeysEx;
[[nodiscard]] inline std::expected<TFnZwQueryOpenSubKeysEx, NativeError> ResolveZwQueryOpenSubKeysEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryOpenSubKeysEx>(s_cache, ModuleNames::NtDll, "ZwQueryOpenSubKeysEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryOpenSubKeysEx(
    ObjectAttributes* objectAttributes,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryOpenSubKeysEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, outputBufferLength, outputBuffer, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryPerformanceCounter` (Build 10.0.26340.10032 ref SSN 0x31, ordinal 2172).
using TFnZwQueryPerformanceCounter = TFnNtQueryPerformanceCounter;
[[nodiscard]] inline std::expected<TFnZwQueryPerformanceCounter, NativeError> ResolveZwQueryPerformanceCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryPerformanceCounter>(s_cache, ModuleNames::NtDll, "ZwQueryPerformanceCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryPerformanceCounter(LARGE_INTEGER* performanceCounter, LARGE_INTEGER* performanceFrequency) noexcept
{
    const auto fn = ResolveZwQueryPerformanceCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(performanceCounter, performanceFrequency);
}

/// @brief `Zw*` export alias of `NtQueryPortInformationProcess` (Build 10.0.26340.10032 ref SSN 0x166, ordinal 2173).
using TFnZwQueryPortInformationProcess = TFnNtQueryPortInformationProcess;
[[nodiscard]] inline std::expected<TFnZwQueryPortInformationProcess, NativeError> ResolveZwQueryPortInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryPortInformationProcess>(s_cache, ModuleNames::NtDll, "ZwQueryPortInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryPortInformationProcess() noexcept
{
    const auto fn = ResolveZwQueryPortInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtQueryQuotaInformationFile` (Build 10.0.26340.10032 ref SSN 0x167, ordinal 2174).
using TFnZwQueryQuotaInformationFile = TFnNtQueryQuotaInformationFile;
[[nodiscard]] inline std::expected<TFnZwQueryQuotaInformationFile, NativeError> ResolveZwQueryQuotaInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryQuotaInformationFile>(s_cache, ModuleNames::NtDll, "ZwQueryQuotaInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryQuotaInformationFile(
    NtHandle fileHandle,
    std::uint32_t* outputValue,
    void* outputBuffer,
    SizeT numberOfBytes,
    NtBoolean flag,
    const void* source,
    SizeT length,
    const void* source2,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryQuotaInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputValue, outputBuffer, numberOfBytes, flag, source, length, source2, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySection` (Build 10.0.26340.10032 ref SSN 0x51, ordinal 2175).
using TFnZwQuerySection = TFnNtQuerySection;
[[nodiscard]] inline std::expected<TFnZwQuerySection, NativeError> ResolveZwQuerySection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySection>(s_cache, ModuleNames::NtDll, "ZwQuerySection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySection(
    NtHandle sectionHandle,
    SectionInformationClass sectionInformationClass,
    void* sectionInformation,
    SizeT sectionInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, sectionInformationClass, sectionInformation, sectionInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySecurityAttributesToken` (Build 10.0.26340.10032 ref SSN 0x168, ordinal 2176).
using TFnZwQuerySecurityAttributesToken = TFnNtQuerySecurityAttributesToken;
[[nodiscard]] inline std::expected<TFnZwQuerySecurityAttributesToken, NativeError> ResolveZwQuerySecurityAttributesToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySecurityAttributesToken>(s_cache, ModuleNames::NtDll, "ZwQuerySecurityAttributesToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySecurityAttributesToken(
    NtHandle tokenHandle,
    UnicodeString* attributes,
    std::uint32_t numberOfAttributes,
    void* buffer,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySecurityAttributesToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, attributes, numberOfAttributes, buffer, length, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySecurityObject` (Build 10.0.26340.10032 ref SSN 0x169, ordinal 2177).
using TFnZwQuerySecurityObject = TFnNtQuerySecurityObject;
[[nodiscard]] inline std::expected<TFnZwQuerySecurityObject, NativeError> ResolveZwQuerySecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySecurityObject>(s_cache, ModuleNames::NtDll, "ZwQuerySecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySecurityObject(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor,
    std::uint32_t length,
    std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveZwQuerySecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, securityInformation, securityDescriptor, length, lengthNeeded);
}

/// @brief `Zw*` export alias of `NtQuerySecurityPolicy` (Build 10.0.26340.10032 ref SSN 0x16A, ordinal 2178).
using TFnZwQuerySecurityPolicy = TFnNtQuerySecurityPolicy;
[[nodiscard]] inline std::expected<TFnZwQuerySecurityPolicy, NativeError> ResolveZwQuerySecurityPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySecurityPolicy>(s_cache, ModuleNames::NtDll, "ZwQuerySecurityPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySecurityPolicy(
    const UnicodeString* policy,
    const UnicodeString* keyName,
    const UnicodeString* valueName,
    SecureSettingValueType* valueType,
    void* value,
    std::uint32_t* valueSize) noexcept
{
    const auto fn = ResolveZwQuerySecurityPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policy, keyName, valueName, valueType, value, valueSize);
}

/// @brief `Zw*` export alias of `NtQuerySemaphore` (Build 10.0.26340.10032 ref SSN 0x16B, ordinal 2179).
using TFnZwQuerySemaphore = TFnNtQuerySemaphore;
[[nodiscard]] inline std::expected<TFnZwQuerySemaphore, NativeError> ResolveZwQuerySemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySemaphore>(s_cache, ModuleNames::NtDll, "ZwQuerySemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySemaphore(
    NtHandle semaphoreHandle,
    SemaphoreInformationClass semaphoreInformationClass,
    void* semaphoreInformation,
    std::uint32_t semaphoreInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, semaphoreInformationClass, semaphoreInformation, semaphoreInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0x16C, ordinal 2180).
using TFnZwQuerySymbolicLinkObject = TFnNtQuerySymbolicLinkObject;
[[nodiscard]] inline std::expected<TFnZwQuerySymbolicLinkObject, NativeError> ResolveZwQuerySymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySymbolicLinkObject>(s_cache, ModuleNames::NtDll, "ZwQuerySymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySymbolicLinkObject(
    NtHandle linkHandle,
    UnicodeString* linkTarget,
    std::uint32_t* returnedLength) noexcept
{
    const auto fn = ResolveZwQuerySymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, linkTarget, returnedLength);
}

/// @brief `Zw*` export alias of `NtQuerySystemEnvironmentValue` (Build 10.0.26340.10032 ref SSN 0x16D, ordinal 2181).
using TFnZwQuerySystemEnvironmentValue = TFnNtQuerySystemEnvironmentValue;
[[nodiscard]] inline std::expected<TFnZwQuerySystemEnvironmentValue, NativeError> ResolveZwQuerySystemEnvironmentValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySystemEnvironmentValue>(s_cache, ModuleNames::NtDll, "ZwQuerySystemEnvironmentValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySystemEnvironmentValue(
    UnicodeString* variableName,
    wchar_t* variableValue,
    std::uint16_t valueLength,
    std::uint16_t* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySystemEnvironmentValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, variableValue, valueLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySystemEnvironmentValueEx` (Build 10.0.26340.10032 ref SSN 0x16E, ordinal 2182).
using TFnZwQuerySystemEnvironmentValueEx = TFnNtQuerySystemEnvironmentValueEx;
[[nodiscard]] inline std::expected<TFnZwQuerySystemEnvironmentValueEx, NativeError> ResolveZwQuerySystemEnvironmentValueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySystemEnvironmentValueEx>(s_cache, ModuleNames::NtDll, "ZwQuerySystemEnvironmentValueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySystemEnvironmentValueEx(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t* valueLength,
    std::uint32_t* attributes) noexcept
{
    const auto fn = ResolveZwQuerySystemEnvironmentValueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, vendorGuid, value, valueLength, attributes);
}

/// @brief `Zw*` export alias of `NtQuerySystemInformation` (Build 10.0.26340.10032 ref SSN 0x36, ordinal 2183).
using TFnZwQuerySystemInformation = TFnNtQuerySystemInformation;
[[nodiscard]] inline std::expected<TFnZwQuerySystemInformation, NativeError> ResolveZwQuerySystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySystemInformation>(s_cache, ModuleNames::NtDll, "ZwQuerySystemInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySystemInformation(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, systemInformation, systemInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySystemInformationEx` (Build 10.0.26340.10032 ref SSN 0x16F, ordinal 2184).
using TFnZwQuerySystemInformationEx = TFnNtQuerySystemInformationEx;
[[nodiscard]] inline std::expected<TFnZwQuerySystemInformationEx, NativeError> ResolveZwQuerySystemInformationEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySystemInformationEx>(s_cache, ModuleNames::NtDll, "ZwQuerySystemInformationEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySystemInformationEx(
    SystemInformationClass systemInformationClass,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQuerySystemInformationEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, inputBuffer, inputBufferLength, systemInformation, systemInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQuerySystemTime` (Build 10.0.26340.10032 ref SSN 0x5A, ordinal 2185).
using TFnZwQuerySystemTime = TFnNtQuerySystemTime;
[[nodiscard]] inline std::expected<TFnZwQuerySystemTime, NativeError> ResolveZwQuerySystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQuerySystemTime>(s_cache, ModuleNames::NtDll, "ZwQuerySystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQuerySystemTime(LARGE_INTEGER* systemTime) noexcept
{
    const auto fn = ResolveZwQuerySystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemTime);
}

/// @brief `Zw*` export alias of `NtQueryTimer` (Build 10.0.26340.10032 ref SSN 0x38, ordinal 2186).
using TFnZwQueryTimer = TFnNtQueryTimer;
[[nodiscard]] inline std::expected<TFnZwQueryTimer, NativeError> ResolveZwQueryTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryTimer>(s_cache, ModuleNames::NtDll, "ZwQueryTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryTimer(
    NtHandle timerHandle,
    TimerInformationClass timerInformationClass,
    void* timerInformation,
    std::uint32_t timerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwQueryTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, timerInformationClass, timerInformation, timerInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryTimerResolution` (Build 10.0.26340.10032 ref SSN 0x170, ordinal 2187).
using TFnZwQueryTimerResolution = TFnNtQueryTimerResolution;
[[nodiscard]] inline std::expected<TFnZwQueryTimerResolution, NativeError> ResolveZwQueryTimerResolution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryTimerResolution>(s_cache, ModuleNames::NtDll, "ZwQueryTimerResolution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryTimerResolution(
    std::uint32_t* maximumTime,
    std::uint32_t* minimumTime,
    std::uint32_t* currentTime) noexcept
{
    const auto fn = ResolveZwQueryTimerResolution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maximumTime, minimumTime, currentTime);
}

/// @brief `Zw*` export alias of `NtQueryValueKey` (Build 10.0.26340.10032 ref SSN 0x17, ordinal 2188).
using TFnZwQueryValueKey = TFnNtQueryValueKey;
[[nodiscard]] inline std::expected<TFnZwQueryValueKey, NativeError> ResolveZwQueryValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryValueKey>(s_cache, ModuleNames::NtDll, "ZwQueryValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryValueKey(
    NtHandle keyHandle,
    UnicodeString* valueName,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveZwQueryValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName, keyValueInformationClass, keyValueInformation, length, resultLength);
}

/// @brief `Zw*` export alias of `NtQueryVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x23, ordinal 2189).
using TFnZwQueryVirtualMemory = TFnNtQueryVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwQueryVirtualMemory, NativeError> ResolveZwQueryVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwQueryVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    MemoryInformationClass memoryInformationClass,
    void* memoryInformation,
    SizeT memoryInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveZwQueryVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, memoryInformationClass, memoryInformation, memoryInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtQueryVolumeInformationFile` (Build 10.0.26340.10032 ref SSN 0x49, ordinal 2190).
using TFnZwQueryVolumeInformationFile = TFnNtQueryVolumeInformationFile;
[[nodiscard]] inline std::expected<TFnZwQueryVolumeInformationFile, NativeError> ResolveZwQueryVolumeInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryVolumeInformationFile>(s_cache, ModuleNames::NtDll, "ZwQueryVolumeInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryVolumeInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass) noexcept
{
    const auto fn = ResolveZwQueryVolumeInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fsInformationClass);
}

/// @brief `Zw*` export alias of `NtQueryWnfStateData` (Build 10.0.26340.10032 ref SSN 0x171, ordinal 2191).
using TFnZwQueryWnfStateData = TFnNtQueryWnfStateData;
[[nodiscard]] inline std::expected<TFnZwQueryWnfStateData, NativeError> ResolveZwQueryWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryWnfStateData>(s_cache, ModuleNames::NtDll, "ZwQueryWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryWnfStateData(
    const void* stateName,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t* changeStamp,
    void* buffer,
    std::uint32_t* bufferSize) noexcept
{
    const auto fn = ResolveZwQueryWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, typeIdValue, explicitScope, changeStamp, buffer, bufferSize);
}

/// @brief `Zw*` export alias of `NtQueryWnfStateNameInformation` (Build 10.0.26340.10032 ref SSN 0x172, ordinal 2192).
using TFnZwQueryWnfStateNameInformation = TFnNtQueryWnfStateNameInformation;
[[nodiscard]] inline std::expected<TFnZwQueryWnfStateNameInformation, NativeError> ResolveZwQueryWnfStateNameInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueryWnfStateNameInformation>(s_cache, ModuleNames::NtDll, "ZwQueryWnfStateNameInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueryWnfStateNameInformation(
    const void* stateName,
    WnfStateNameInformation nameInfoClass,
    const void* explicitScope,
    void* infoBuffer,
    std::uint32_t infoBufferSize) noexcept
{
    const auto fn = ResolveZwQueryWnfStateNameInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, nameInfoClass, explicitScope, infoBuffer, infoBufferSize);
}

/// @brief `Zw*` export alias of `NtQueueApcThread` (Build 10.0.26340.10032 ref SSN 0x45, ordinal 2193).
using TFnZwQueueApcThread = TFnNtQueueApcThread;
[[nodiscard]] inline std::expected<TFnZwQueueApcThread, NativeError> ResolveZwQueueApcThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueueApcThread>(s_cache, ModuleNames::NtDll, "ZwQueueApcThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueueApcThread(
    NtHandle threadHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveZwQueueApcThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief `Zw*` export alias of `NtQueueApcThreadEx` (Build 10.0.26340.10032 ref SSN 0x173, ordinal 2194).
using TFnZwQueueApcThreadEx = TFnNtQueueApcThreadEx;
[[nodiscard]] inline std::expected<TFnZwQueueApcThreadEx, NativeError> ResolveZwQueueApcThreadEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueueApcThreadEx>(s_cache, ModuleNames::NtDll, "ZwQueueApcThreadEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueueApcThreadEx(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveZwQueueApcThreadEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, reserveHandle, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief `Zw*` export alias of `NtQueueApcThreadEx2` (Build 10.0.26340.10032 ref SSN 0x174, ordinal 2195).
using TFnZwQueueApcThreadEx2 = TFnNtQueueApcThreadEx2;
[[nodiscard]] inline std::expected<TFnZwQueueApcThreadEx2, NativeError> ResolveZwQueueApcThreadEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwQueueApcThreadEx2>(s_cache, ModuleNames::NtDll, "ZwQueueApcThreadEx2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwQueueApcThreadEx2(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    std::uint32_t apcFlags,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveZwQueueApcThreadEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, reserveHandle, apcFlags, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief `Zw*` export alias of `NtRaiseException` (Build 10.0.26340.10032 ref SSN 0x175, ordinal 2196).
using TFnZwRaiseException = TFnNtRaiseException;
[[nodiscard]] inline std::expected<TFnZwRaiseException, NativeError> ResolveZwRaiseException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRaiseException>(s_cache, ModuleNames::NtDll, "ZwRaiseException");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRaiseException(void* exceptionRecord, void* contextRecord, NtBoolean firstChance) noexcept
{
    const auto fn = ResolveZwRaiseException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionRecord, contextRecord, firstChance);
}

/// @brief `Zw*` export alias of `NtRaiseHardError` (Build 10.0.26340.10032 ref SSN 0x176, ordinal 2197).
using TFnZwRaiseHardError = TFnNtRaiseHardError;
[[nodiscard]] inline std::expected<TFnZwRaiseHardError, NativeError> ResolveZwRaiseHardError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRaiseHardError>(s_cache, ModuleNames::NtDll, "ZwRaiseHardError");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRaiseHardError(
    NtStatus errorStatus,
    std::uint32_t numberOfParameters,
    std::uint32_t unicodeStringParameterMask,
    ULongPtr* parameters,
    HardErrorResponseOption validResponseOptions,
    void* response) noexcept
{
    const auto fn = ResolveZwRaiseHardError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(errorStatus, numberOfParameters, unicodeStringParameterMask, parameters, validResponseOptions, response);
}

/// @brief `Zw*` export alias of `NtReadFile` (Build 10.0.26340.10032 ref SSN 0x6, ordinal 2198).
using TFnZwReadFile = TFnNtReadFile;
[[nodiscard]] inline std::expected<TFnZwReadFile, NativeError> ResolveZwReadFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadFile>(s_cache, ModuleNames::NtDll, "ZwReadFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key) noexcept
{
    const auto fn = ResolveZwReadFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, byteOffset, key);
}

/// @brief `Zw*` export alias of `NtReadFileScatter` (Build 10.0.26340.10032 ref SSN 0x2E, ordinal 2199).
using TFnZwReadFileScatter = TFnNtReadFileScatter;
[[nodiscard]] inline std::expected<TFnZwReadFileScatter, NativeError> ResolveZwReadFileScatter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadFileScatter>(s_cache, ModuleNames::NtDll, "ZwReadFileScatter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadFileScatter(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* segmentArray,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key) noexcept
{
    const auto fn = ResolveZwReadFileScatter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, segmentArray, length, byteOffset, key);
}

/// @brief `Zw*` export alias of `NtReadOnlyEnlistment` (Build 10.0.26340.10032 ref SSN 0x177, ordinal 2200).
using TFnZwReadOnlyEnlistment = TFnNtReadOnlyEnlistment;
[[nodiscard]] inline std::expected<TFnZwReadOnlyEnlistment, NativeError> ResolveZwReadOnlyEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadOnlyEnlistment>(s_cache, ModuleNames::NtDll, "ZwReadOnlyEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadOnlyEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwReadOnlyEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtReadRequestData` (Build 10.0.26340.10032 ref SSN 0x54, ordinal 2201).
using TFnZwReadRequestData = TFnNtReadRequestData;
[[nodiscard]] inline std::expected<TFnZwReadRequestData, NativeError> ResolveZwReadRequestData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadRequestData>(s_cache, ModuleNames::NtDll, "ZwReadRequestData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadRequestData(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveZwReadRequestData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, dataEntryIndex, buffer, bufferSize, numberOfBytesTransferred);
}

/// @brief `Zw*` export alias of `NtReadVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x3F, ordinal 2202).
using TFnZwReadVirtualMemory = TFnNtReadVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwReadVirtualMemory, NativeError> ResolveZwReadVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwReadVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveZwReadVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytes, numberOfBytesTransferred);
}

/// @brief `Zw*` export alias of `NtReadVirtualMemoryEx` (Build 10.0.26340.10032 ref SSN 0x178, ordinal 2203).
using TFnZwReadVirtualMemoryEx = TFnNtReadVirtualMemoryEx;
[[nodiscard]] inline std::expected<TFnZwReadVirtualMemoryEx, NativeError> ResolveZwReadVirtualMemoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReadVirtualMemoryEx>(s_cache, ModuleNames::NtDll, "ZwReadVirtualMemoryEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReadVirtualMemoryEx(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytesToRead,
    SizeT* numberOfBytesRead,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwReadVirtualMemoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytesToRead, numberOfBytesRead, flags);
}

/// @brief `Zw*` export alias of `NtRecoverEnlistment` (Build 10.0.26340.10032 ref SSN 0x179, ordinal 2204).
using TFnZwRecoverEnlistment = TFnNtRecoverEnlistment;
[[nodiscard]] inline std::expected<TFnZwRecoverEnlistment, NativeError> ResolveZwRecoverEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRecoverEnlistment>(s_cache, ModuleNames::NtDll, "ZwRecoverEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRecoverEnlistment(NtHandle enlistmentHandle, void* enlistmentKey) noexcept
{
    const auto fn = ResolveZwRecoverEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentKey);
}

/// @brief `Zw*` export alias of `NtRecoverResourceManager` (Build 10.0.26340.10032 ref SSN 0x17A, ordinal 2205).
using TFnZwRecoverResourceManager = TFnNtRecoverResourceManager;
[[nodiscard]] inline std::expected<TFnZwRecoverResourceManager, NativeError> ResolveZwRecoverResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRecoverResourceManager>(s_cache, ModuleNames::NtDll, "ZwRecoverResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRecoverResourceManager(NtHandle resourceManagerHandle) noexcept
{
    const auto fn = ResolveZwRecoverResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle);
}

/// @brief `Zw*` export alias of `NtRecoverTransactionManager` (Build 10.0.26340.10032 ref SSN 0x17B, ordinal 2206).
using TFnZwRecoverTransactionManager = TFnNtRecoverTransactionManager;
[[nodiscard]] inline std::expected<TFnZwRecoverTransactionManager, NativeError> ResolveZwRecoverTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRecoverTransactionManager>(s_cache, ModuleNames::NtDll, "ZwRecoverTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRecoverTransactionManager(NtHandle transactionManagerHandle) noexcept
{
    const auto fn = ResolveZwRecoverTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle);
}

/// @brief `Zw*` export alias of `NtRegisterProtocolAddressInformation` (Build 10.0.26340.10032 ref SSN 0x17C, ordinal 2207).
using TFnZwRegisterProtocolAddressInformation = TFnNtRegisterProtocolAddressInformation;
[[nodiscard]] inline std::expected<TFnZwRegisterProtocolAddressInformation, NativeError> ResolveZwRegisterProtocolAddressInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRegisterProtocolAddressInformation>(s_cache, ModuleNames::NtDll, "ZwRegisterProtocolAddressInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRegisterProtocolAddressInformation(
    NtHandle resourceManager,
    GUID* protocolId,
    std::uint32_t protocolInformationSize,
    void* protocolInformation,
    std::uint32_t createOptions) noexcept
{
    const auto fn = ResolveZwRegisterProtocolAddressInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManager, protocolId, protocolInformationSize, protocolInformation, createOptions);
}

/// @brief `Zw*` export alias of `NtRegisterThreadTerminatePort` (Build 10.0.26340.10032 ref SSN 0x17D, ordinal 2208).
using TFnZwRegisterThreadTerminatePort = TFnNtRegisterThreadTerminatePort;
[[nodiscard]] inline std::expected<TFnZwRegisterThreadTerminatePort, NativeError> ResolveZwRegisterThreadTerminatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRegisterThreadTerminatePort>(s_cache, ModuleNames::NtDll, "ZwRegisterThreadTerminatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRegisterThreadTerminatePort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveZwRegisterThreadTerminatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief `Zw*` export alias of `NtReleaseKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x17E, ordinal 2209).
using TFnZwReleaseKeyedEvent = TFnNtReleaseKeyedEvent;
[[nodiscard]] inline std::expected<TFnZwReleaseKeyedEvent, NativeError> ResolveZwReleaseKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReleaseKeyedEvent>(s_cache, ModuleNames::NtDll, "ZwReleaseKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReleaseKeyedEvent(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer) noexcept
{
    const auto fn = ResolveZwReleaseKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, ksemaphore, timeout, objectPointer);
}

/// @brief `Zw*` export alias of `NtReleaseMutant` (Build 10.0.26340.10032 ref SSN 0x20, ordinal 2210).
using TFnZwReleaseMutant = TFnNtReleaseMutant;
[[nodiscard]] inline std::expected<TFnZwReleaseMutant, NativeError> ResolveZwReleaseMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReleaseMutant>(s_cache, ModuleNames::NtDll, "ZwReleaseMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReleaseMutant(NtHandle mutantHandle, std::int32_t* previousCount) noexcept
{
    const auto fn = ResolveZwReleaseMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, previousCount);
}

/// @brief `Zw*` export alias of `NtReleaseSemaphore` (Build 10.0.26340.10032 ref SSN 0xA, ordinal 2211).
using TFnZwReleaseSemaphore = TFnNtReleaseSemaphore;
[[nodiscard]] inline std::expected<TFnZwReleaseSemaphore, NativeError> ResolveZwReleaseSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReleaseSemaphore>(s_cache, ModuleNames::NtDll, "ZwReleaseSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReleaseSemaphore(
    NtHandle semaphoreHandle,
    std::int32_t releaseCount,
    std::int32_t* previousCount) noexcept
{
    const auto fn = ResolveZwReleaseSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, releaseCount, previousCount);
}

/// @brief `Zw*` export alias of `NtReleaseWorkerFactoryWorker` (Build 10.0.26340.10032 ref SSN 0x17F, ordinal 2212).
using TFnZwReleaseWorkerFactoryWorker = TFnNtReleaseWorkerFactoryWorker;
[[nodiscard]] inline std::expected<TFnZwReleaseWorkerFactoryWorker, NativeError> ResolveZwReleaseWorkerFactoryWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReleaseWorkerFactoryWorker>(s_cache, ModuleNames::NtDll, "ZwReleaseWorkerFactoryWorker");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReleaseWorkerFactoryWorker(NtHandle workerFactoryHandle) noexcept
{
    const auto fn = ResolveZwReleaseWorkerFactoryWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle);
}

/// @brief `Zw*` export alias of `NtRemoveIoCompletion` (Build 10.0.26340.10032 ref SSN 0x9, ordinal 2213).
using TFnZwRemoveIoCompletion = TFnNtRemoveIoCompletion;
[[nodiscard]] inline std::expected<TFnZwRemoveIoCompletion, NativeError> ResolveZwRemoveIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRemoveIoCompletion>(s_cache, ModuleNames::NtDll, "ZwRemoveIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRemoveIoCompletion(
    NtHandle ioCompletionHandle,
    void** keyContext,
    void** apcContext,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwRemoveIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, keyContext, apcContext, ioStatusBlock, timeout);
}

/// @brief `Zw*` export alias of `NtRemoveIoCompletionEx` (Build 10.0.26340.10032 ref SSN 0x180, ordinal 2214).
using TFnZwRemoveIoCompletionEx = TFnNtRemoveIoCompletionEx;
[[nodiscard]] inline std::expected<TFnZwRemoveIoCompletionEx, NativeError> ResolveZwRemoveIoCompletionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRemoveIoCompletionEx>(s_cache, ModuleNames::NtDll, "ZwRemoveIoCompletionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRemoveIoCompletionEx(
    NtHandle ioCompletionHandle,
    NtBoolean* completionPortEntries,
    std::uint32_t count,
    std::uint32_t* numEntriesRemoved,
    void* userBuffer,
    NtBoolean alertable) noexcept
{
    const auto fn = ResolveZwRemoveIoCompletionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, completionPortEntries, count, numEntriesRemoved, userBuffer, alertable);
}

/// @brief `Zw*` export alias of `NtRemoveProcessDebug` (Build 10.0.26340.10032 ref SSN 0x181, ordinal 2215).
using TFnZwRemoveProcessDebug = TFnNtRemoveProcessDebug;
[[nodiscard]] inline std::expected<TFnZwRemoveProcessDebug, NativeError> ResolveZwRemoveProcessDebug() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRemoveProcessDebug>(s_cache, ModuleNames::NtDll, "ZwRemoveProcessDebug");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRemoveProcessDebug(NtHandle processHandle, NtHandle debugObjectHandle) noexcept
{
    const auto fn = ResolveZwRemoveProcessDebug();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, debugObjectHandle);
}

/// @brief `Zw*` export alias of `NtRenameKey` (Build 10.0.26340.10032 ref SSN 0x182, ordinal 2216).
using TFnZwRenameKey = TFnNtRenameKey;
[[nodiscard]] inline std::expected<TFnZwRenameKey, NativeError> ResolveZwRenameKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRenameKey>(s_cache, ModuleNames::NtDll, "ZwRenameKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRenameKey(NtHandle keyHandle, UnicodeString* newName) noexcept
{
    const auto fn = ResolveZwRenameKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, newName);
}

/// @brief `Zw*` export alias of `NtRenameTransactionManager` (Build 10.0.26340.10032 ref SSN 0x183, ordinal 2217).
using TFnZwRenameTransactionManager = TFnNtRenameTransactionManager;
[[nodiscard]] inline std::expected<TFnZwRenameTransactionManager, NativeError> ResolveZwRenameTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRenameTransactionManager>(s_cache, ModuleNames::NtDll, "ZwRenameTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRenameTransactionManager(UnicodeString* logFileName, const GUID* existingTransactionManagerGuid) noexcept
{
    const auto fn = ResolveZwRenameTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logFileName, existingTransactionManagerGuid);
}

/// @brief `Zw*` export alias of `NtReplaceKey` (Build 10.0.26340.10032 ref SSN 0x184, ordinal 2218).
using TFnZwReplaceKey = TFnNtReplaceKey;
[[nodiscard]] inline std::expected<TFnZwReplaceKey, NativeError> ResolveZwReplaceKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplaceKey>(s_cache, ModuleNames::NtDll, "ZwReplaceKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplaceKey(
    ObjectAttributes* objectAttributes,
    NtHandle keyHandle,
    ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveZwReplaceKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, keyHandle, objectAttributes2);
}

/// @brief `Zw*` export alias of `NtReplacePartitionUnit` (Build 10.0.26340.10032 ref SSN 0x185, ordinal 2219).
using TFnZwReplacePartitionUnit = TFnNtReplacePartitionUnit;
[[nodiscard]] inline std::expected<TFnZwReplacePartitionUnit, NativeError> ResolveZwReplacePartitionUnit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplacePartitionUnit>(s_cache, ModuleNames::NtDll, "ZwReplacePartitionUnit");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplacePartitionUnit(
    UnicodeString* targetPartition,
    UnicodeString* sparePartition,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwReplacePartitionUnit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetPartition, sparePartition, flags);
}

/// @brief `Zw*` export alias of `NtReplyPort` (Build 10.0.26340.10032 ref SSN 0xC, ordinal 2220).
using TFnZwReplyPort = TFnNtReplyPort;
[[nodiscard]] inline std::expected<TFnZwReplyPort, NativeError> ResolveZwReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplyPort>(s_cache, ModuleNames::NtDll, "ZwReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplyPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveZwReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief `Zw*` export alias of `NtReplyWaitReceivePort` (Build 10.0.26340.10032 ref SSN 0xB, ordinal 2221).
using TFnZwReplyWaitReceivePort = TFnNtReplyWaitReceivePort;
[[nodiscard]] inline std::expected<TFnZwReplyWaitReceivePort, NativeError> ResolveZwReplyWaitReceivePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplyWaitReceivePort>(s_cache, ModuleNames::NtDll, "ZwReplyWaitReceivePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplyWaitReceivePort(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwReplyWaitReceivePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputValue64, portMessage, outputFlag);
}

/// @brief `Zw*` export alias of `NtReplyWaitReceivePortEx` (Build 10.0.26340.10032 ref SSN 0x2B, ordinal 2222).
using TFnZwReplyWaitReceivePortEx = TFnNtReplyWaitReceivePortEx;
[[nodiscard]] inline std::expected<TFnZwReplyWaitReceivePortEx, NativeError> ResolveZwReplyWaitReceivePortEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplyWaitReceivePortEx>(s_cache, ModuleNames::NtDll, "ZwReplyWaitReceivePortEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplyWaitReceivePortEx(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwReplyWaitReceivePortEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputValue64, portMessage, outputFlag, timeout);
}

/// @brief `Zw*` export alias of `NtReplyWaitReplyPort` (Build 10.0.26340.10032 ref SSN 0x186, ordinal 2223).
using TFnZwReplyWaitReplyPort = TFnNtReplyWaitReplyPort;
[[nodiscard]] inline std::expected<TFnZwReplyWaitReplyPort, NativeError> ResolveZwReplyWaitReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwReplyWaitReplyPort>(s_cache, ModuleNames::NtDll, "ZwReplyWaitReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwReplyWaitReplyPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveZwReplyWaitReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief `Zw*` export alias of `NtRequestPort` (Build 10.0.26340.10032 ref SSN 0x187, ordinal 2224).
using TFnZwRequestPort = TFnNtRequestPort;
[[nodiscard]] inline std::expected<TFnZwRequestPort, NativeError> ResolveZwRequestPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRequestPort>(s_cache, ModuleNames::NtDll, "ZwRequestPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRequestPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveZwRequestPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief `Zw*` export alias of `NtRequestWaitReplyPort` (Build 10.0.26340.10032 ref SSN 0x22, ordinal 2225).
using TFnZwRequestWaitReplyPort = TFnNtRequestWaitReplyPort;
[[nodiscard]] inline std::expected<TFnZwRequestWaitReplyPort, NativeError> ResolveZwRequestWaitReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRequestWaitReplyPort>(s_cache, ModuleNames::NtDll, "ZwRequestWaitReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRequestWaitReplyPort(NtHandle portHandle, PortMessage* portMessage, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwRequestWaitReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, outputFlag);
}

/// @brief `Zw*` export alias of `NtResetEvent` (Build 10.0.26340.10032 ref SSN 0x188, ordinal 2226).
using TFnZwResetEvent = TFnNtResetEvent;
[[nodiscard]] inline std::expected<TFnZwResetEvent, NativeError> ResolveZwResetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwResetEvent>(s_cache, ModuleNames::NtDll, "ZwResetEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwResetEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveZwResetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief `Zw*` export alias of `NtResetWriteWatch` (Build 10.0.26340.10032 ref SSN 0x189, ordinal 2227).
using TFnZwResetWriteWatch = TFnNtResetWriteWatch;
[[nodiscard]] inline std::expected<TFnZwResetWriteWatch, NativeError> ResolveZwResetWriteWatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwResetWriteWatch>(s_cache, ModuleNames::NtDll, "ZwResetWriteWatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwResetWriteWatch(NtHandle processHandle, void* baseAddress, SizeT regionSize) noexcept
{
    const auto fn = ResolveZwResetWriteWatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize);
}

/// @brief `Zw*` export alias of `NtRestoreKey` (Build 10.0.26340.10032 ref SSN 0x18A, ordinal 2228).
using TFnZwRestoreKey = TFnNtRestoreKey;
[[nodiscard]] inline std::expected<TFnZwRestoreKey, NativeError> ResolveZwRestoreKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRestoreKey>(s_cache, ModuleNames::NtDll, "ZwRestoreKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRestoreKey(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwRestoreKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle, flags);
}

/// @brief `Zw*` export alias of `NtResumeProcess` (Build 10.0.26340.10032 ref SSN 0x18B, ordinal 2229).
using TFnZwResumeProcess = TFnNtResumeProcess;
[[nodiscard]] inline std::expected<TFnZwResumeProcess, NativeError> ResolveZwResumeProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwResumeProcess>(s_cache, ModuleNames::NtDll, "ZwResumeProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwResumeProcess(NtHandle processHandle) noexcept
{
    const auto fn = ResolveZwResumeProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief `Zw*` export alias of `NtResumeThread` (Build 10.0.26340.10032 ref SSN 0x52, ordinal 2230).
using TFnZwResumeThread = TFnNtResumeThread;
[[nodiscard]] inline std::expected<TFnZwResumeThread, NativeError> ResolveZwResumeThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwResumeThread>(s_cache, ModuleNames::NtDll, "ZwResumeThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwResumeThread(NtHandle threadHandle, std::uint32_t* previousSuspendCount) noexcept
{
    const auto fn = ResolveZwResumeThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, previousSuspendCount);
}

/// @brief `Zw*` export alias of `NtRevertContainerImpersonation` (Build 10.0.26340.10032 ref SSN 0x18C, ordinal 2231).
using TFnZwRevertContainerImpersonation = TFnNtRevertContainerImpersonation;
[[nodiscard]] inline std::expected<TFnZwRevertContainerImpersonation, NativeError> ResolveZwRevertContainerImpersonation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRevertContainerImpersonation>(s_cache, ModuleNames::NtDll, "ZwRevertContainerImpersonation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRevertContainerImpersonation() noexcept
{
    const auto fn = ResolveZwRevertContainerImpersonation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtRollbackComplete` (Build 10.0.26340.10032 ref SSN 0x18D, ordinal 2232).
using TFnZwRollbackComplete = TFnNtRollbackComplete;
[[nodiscard]] inline std::expected<TFnZwRollbackComplete, NativeError> ResolveZwRollbackComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRollbackComplete>(s_cache, ModuleNames::NtDll, "ZwRollbackComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRollbackComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwRollbackComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtRollbackEnlistment` (Build 10.0.26340.10032 ref SSN 0x18E, ordinal 2233).
using TFnZwRollbackEnlistment = TFnNtRollbackEnlistment;
[[nodiscard]] inline std::expected<TFnZwRollbackEnlistment, NativeError> ResolveZwRollbackEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRollbackEnlistment>(s_cache, ModuleNames::NtDll, "ZwRollbackEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRollbackEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwRollbackEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtRollbackRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x18F, ordinal 2234).
using TFnZwRollbackRegistryTransaction = TFnNtRollbackRegistryTransaction;
[[nodiscard]] inline std::expected<TFnZwRollbackRegistryTransaction, NativeError> ResolveZwRollbackRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRollbackRegistryTransaction>(s_cache, ModuleNames::NtDll, "ZwRollbackRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRollbackRegistryTransaction(NtHandle registryTransactionHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwRollbackRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, flags);
}

/// @brief `Zw*` export alias of `NtRollbackTransaction` (Build 10.0.26340.10032 ref SSN 0x190, ordinal 2235).
using TFnZwRollbackTransaction = TFnNtRollbackTransaction;
[[nodiscard]] inline std::expected<TFnZwRollbackTransaction, NativeError> ResolveZwRollbackTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRollbackTransaction>(s_cache, ModuleNames::NtDll, "ZwRollbackTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRollbackTransaction(NtHandle transactionHandle, NtBoolean wait) noexcept
{
    const auto fn = ResolveZwRollbackTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, wait);
}

/// @brief `Zw*` export alias of `NtRollforwardTransactionManager` (Build 10.0.26340.10032 ref SSN 0x191, ordinal 2236).
using TFnZwRollforwardTransactionManager = TFnNtRollforwardTransactionManager;
[[nodiscard]] inline std::expected<TFnZwRollforwardTransactionManager, NativeError> ResolveZwRollforwardTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwRollforwardTransactionManager>(s_cache, ModuleNames::NtDll, "ZwRollforwardTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwRollforwardTransactionManager(NtHandle transactionManagerHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwRollforwardTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtSaveKey` (Build 10.0.26340.10032 ref SSN 0x192, ordinal 2237).
using TFnZwSaveKey = TFnNtSaveKey;
[[nodiscard]] inline std::expected<TFnZwSaveKey, NativeError> ResolveZwSaveKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSaveKey>(s_cache, ModuleNames::NtDll, "ZwSaveKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSaveKey(NtHandle keyHandle, NtHandle fileHandle) noexcept
{
    const auto fn = ResolveZwSaveKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle);
}

/// @brief `Zw*` export alias of `NtSaveKeyEx` (Build 10.0.26340.10032 ref SSN 0x193, ordinal 2238).
using TFnZwSaveKeyEx = TFnNtSaveKeyEx;
[[nodiscard]] inline std::expected<TFnZwSaveKeyEx, NativeError> ResolveZwSaveKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSaveKeyEx>(s_cache, ModuleNames::NtDll, "ZwSaveKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSaveKeyEx(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwSaveKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle, flags);
}

/// @brief `Zw*` export alias of `NtSaveMergedKeys` (Build 10.0.26340.10032 ref SSN 0x194, ordinal 2239).
using TFnZwSaveMergedKeys = TFnNtSaveMergedKeys;
[[nodiscard]] inline std::expected<TFnZwSaveMergedKeys, NativeError> ResolveZwSaveMergedKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSaveMergedKeys>(s_cache, ModuleNames::NtDll, "ZwSaveMergedKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSaveMergedKeys(NtHandle keyHandle, NtHandle keyHandle2, NtHandle fileHandle) noexcept
{
    const auto fn = ResolveZwSaveMergedKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keyHandle2, fileHandle);
}

/// @brief `Zw*` export alias of `NtSecureConnectPort` (Build 10.0.26340.10032 ref SSN 0x195, ordinal 2240).
using TFnZwSecureConnectPort = TFnNtSecureConnectPort;
[[nodiscard]] inline std::expected<TFnZwSecureConnectPort, NativeError> ResolveZwSecureConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSecureConnectPort>(s_cache, ModuleNames::NtDll, "ZwSecureConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSecureConnectPort(
    NtHandle* portHandle,
    UnicodeString* portName,
    void* securityQos,
    void* clientView,
    void* requiredServerSid,
    void* serverView,
    std::uint32_t* maxMessageLength,
    void* connectionInformation,
    std::uint32_t* connectionInformationLength) noexcept
{
    const auto fn = ResolveZwSecureConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, securityQos, clientView, requiredServerSid, serverView, maxMessageLength, connectionInformation, connectionInformationLength);
}

/// @brief `Zw*` export alias of `NtSerializeBoot` (Build 10.0.26340.10032 ref SSN 0x196, ordinal 2241).
using TFnZwSerializeBoot = TFnNtSerializeBoot;
[[nodiscard]] inline std::expected<TFnZwSerializeBoot, NativeError> ResolveZwSerializeBoot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSerializeBoot>(s_cache, ModuleNames::NtDll, "ZwSerializeBoot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSerializeBoot() noexcept
{
    const auto fn = ResolveZwSerializeBoot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtSetBootEntryOrder` (Build 10.0.26340.10032 ref SSN 0x197, ordinal 2242).
using TFnZwSetBootEntryOrder = TFnNtSetBootEntryOrder;
[[nodiscard]] inline std::expected<TFnZwSetBootEntryOrder, NativeError> ResolveZwSetBootEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetBootEntryOrder>(s_cache, ModuleNames::NtDll, "ZwSetBootEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetBootEntryOrder(std::uint32_t* ids, std::uint32_t count) noexcept
{
    const auto fn = ResolveZwSetBootEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief `Zw*` export alias of `NtSetBootOptions` (Build 10.0.26340.10032 ref SSN 0x198, ordinal 2243).
using TFnZwSetBootOptions = TFnNtSetBootOptions;
[[nodiscard]] inline std::expected<TFnZwSetBootOptions, NativeError> ResolveZwSetBootOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetBootOptions>(s_cache, ModuleNames::NtDll, "ZwSetBootOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetBootOptions(void* bootOptions, std::uint32_t fieldsToChange) noexcept
{
    const auto fn = ResolveZwSetBootOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootOptions, fieldsToChange);
}

/// @brief `Zw*` export alias of `NtSetCachedSigningLevel` (Build 10.0.26340.10032 ref SSN 0x199, ordinal 2244).
using TFnZwSetCachedSigningLevel = TFnNtSetCachedSigningLevel;
[[nodiscard]] inline std::expected<TFnZwSetCachedSigningLevel, NativeError> ResolveZwSetCachedSigningLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetCachedSigningLevel>(s_cache, ModuleNames::NtDll, "ZwSetCachedSigningLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetCachedSigningLevel(
    std::uint32_t flags,
    std::uint32_t flags2,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile) noexcept
{
    const auto fn = ResolveZwSetCachedSigningLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2, sourceFiles, sourceFileCount, targetFile);
}

/// @brief `Zw*` export alias of `NtSetCachedSigningLevel2` (Build 10.0.26340.10032 ref SSN 0x19A, ordinal 2245).
using TFnZwSetCachedSigningLevel2 = TFnNtSetCachedSigningLevel2;
[[nodiscard]] inline std::expected<TFnZwSetCachedSigningLevel2, NativeError> ResolveZwSetCachedSigningLevel2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetCachedSigningLevel2>(s_cache, ModuleNames::NtDll, "ZwSetCachedSigningLevel2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetCachedSigningLevel2(
    std::uint32_t flags,
    std::uint8_t inputSigningLevel,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile,
    void* levelInformation) noexcept
{
    const auto fn = ResolveZwSetCachedSigningLevel2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputSigningLevel, sourceFiles, sourceFileCount, targetFile, levelInformation);
}

/// @brief `Zw*` export alias of `NtSetContextThread` (Build 10.0.26340.10032 ref SSN 0x19B, ordinal 2246).
using TFnZwSetContextThread = TFnNtSetContextThread;
[[nodiscard]] inline std::expected<TFnZwSetContextThread, NativeError> ResolveZwSetContextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetContextThread>(s_cache, ModuleNames::NtDll, "ZwSetContextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetContextThread(NtHandle threadHandle, const void* context) noexcept
{
    const auto fn = ResolveZwSetContextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, context);
}

/// @brief `Zw*` export alias of `NtSetDebugFilterState` (Build 10.0.26340.10032 ref SSN 0x19C, ordinal 2247).
using TFnZwSetDebugFilterState = TFnNtSetDebugFilterState;
[[nodiscard]] inline std::expected<TFnZwSetDebugFilterState, NativeError> ResolveZwSetDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetDebugFilterState>(s_cache, ModuleNames::NtDll, "ZwSetDebugFilterState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetDebugFilterState(std::uint32_t componentId, std::uint32_t level, NtBoolean state) noexcept
{
    const auto fn = ResolveZwSetDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level, state);
}

/// @brief `Zw*` export alias of `NtSetDefaultHardErrorPort` (Build 10.0.26340.10032 ref SSN 0x19D, ordinal 2248).
using TFnZwSetDefaultHardErrorPort = TFnNtSetDefaultHardErrorPort;
[[nodiscard]] inline std::expected<TFnZwSetDefaultHardErrorPort, NativeError> ResolveZwSetDefaultHardErrorPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetDefaultHardErrorPort>(s_cache, ModuleNames::NtDll, "ZwSetDefaultHardErrorPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetDefaultHardErrorPort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveZwSetDefaultHardErrorPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief `Zw*` export alias of `NtSetDefaultLocale` (Build 10.0.26340.10032 ref SSN 0x19E, ordinal 2249).
using TFnZwSetDefaultLocale = TFnNtSetDefaultLocale;
[[nodiscard]] inline std::expected<TFnZwSetDefaultLocale, NativeError> ResolveZwSetDefaultLocale() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetDefaultLocale>(s_cache, ModuleNames::NtDll, "ZwSetDefaultLocale");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetDefaultLocale(NtBoolean userProfile, std::uint32_t defaultLocaleId) noexcept
{
    const auto fn = ResolveZwSetDefaultLocale();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userProfile, defaultLocaleId);
}

/// @brief `Zw*` export alias of `NtSetDefaultUILanguage` (Build 10.0.26340.10032 ref SSN 0x19F, ordinal 2250).
using TFnZwSetDefaultUILanguage = TFnNtSetDefaultUILanguage;
[[nodiscard]] inline std::expected<TFnZwSetDefaultUILanguage, NativeError> ResolveZwSetDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetDefaultUILanguage>(s_cache, ModuleNames::NtDll, "ZwSetDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetDefaultUILanguage(std::uint16_t defaultUILanguageId) noexcept
{
    const auto fn = ResolveZwSetDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultUILanguageId);
}

/// @brief `Zw*` export alias of `NtSetDriverEntryOrder` (Build 10.0.26340.10032 ref SSN 0x1A0, ordinal 2251).
using TFnZwSetDriverEntryOrder = TFnNtSetDriverEntryOrder;
[[nodiscard]] inline std::expected<TFnZwSetDriverEntryOrder, NativeError> ResolveZwSetDriverEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetDriverEntryOrder>(s_cache, ModuleNames::NtDll, "ZwSetDriverEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetDriverEntryOrder(std::uint32_t* ids, std::uint32_t count) noexcept
{
    const auto fn = ResolveZwSetDriverEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief `Zw*` export alias of `NtSetEaFile` (Build 10.0.26340.10032 ref SSN 0x1A1, ordinal 2252).
using TFnZwSetEaFile = TFnNtSetEaFile;
[[nodiscard]] inline std::expected<TFnZwSetEaFile, NativeError> ResolveZwSetEaFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetEaFile>(s_cache, ModuleNames::NtDll, "ZwSetEaFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetEaFile(
    NtHandle file,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes) noexcept
{
    const auto fn = ResolveZwSetEaFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, outputValue, source, numberOfBytes);
}

/// @brief `Zw*` export alias of `NtSetEvent` (Build 10.0.26340.10032 ref SSN 0xE, ordinal 2253).
using TFnZwSetEvent = TFnNtSetEvent;
[[nodiscard]] inline std::expected<TFnZwSetEvent, NativeError> ResolveZwSetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetEvent>(s_cache, ModuleNames::NtDll, "ZwSetEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveZwSetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief `Zw*` export alias of `NtSetEventBoostPriority` (Build 10.0.26340.10032 ref SSN 0x2D, ordinal 2254).
using TFnZwSetEventBoostPriority = TFnNtSetEventBoostPriority;
[[nodiscard]] inline std::expected<TFnZwSetEventBoostPriority, NativeError> ResolveZwSetEventBoostPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetEventBoostPriority>(s_cache, ModuleNames::NtDll, "ZwSetEventBoostPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetEventBoostPriority(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveZwSetEventBoostPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief `Zw*` export alias of `NtSetEventEx` (Build 10.0.26340.10032 ref SSN 0x1A2, ordinal 2255).
using TFnZwSetEventEx = TFnNtSetEventEx;
[[nodiscard]] inline std::expected<TFnZwSetEventEx, NativeError> ResolveZwSetEventEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetEventEx>(s_cache, ModuleNames::NtDll, "ZwSetEventEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetEventEx(NtHandle eventHandle, std::int32_t* previousState, void* lock) noexcept
{
    const auto fn = ResolveZwSetEventEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState, lock);
}

/// @brief `Zw*` export alias of `NtSetHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1A3, ordinal 2256).
using TFnZwSetHighEventPair = TFnNtSetHighEventPair;
[[nodiscard]] inline std::expected<TFnZwSetHighEventPair, NativeError> ResolveZwSetHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetHighEventPair>(s_cache, ModuleNames::NtDll, "ZwSetHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwSetHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtSetHighWaitLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1A4, ordinal 2257).
using TFnZwSetHighWaitLowEventPair = TFnNtSetHighWaitLowEventPair;
[[nodiscard]] inline std::expected<TFnZwSetHighWaitLowEventPair, NativeError> ResolveZwSetHighWaitLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetHighWaitLowEventPair>(s_cache, ModuleNames::NtDll, "ZwSetHighWaitLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetHighWaitLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwSetHighWaitLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtSetIRTimer` (Build 10.0.26340.10032 ref SSN 0x1A5, ordinal 2258).
using TFnZwSetIRTimer = TFnNtSetIRTimer;
[[nodiscard]] inline std::expected<TFnZwSetIRTimer, NativeError> ResolveZwSetIRTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetIRTimer>(s_cache, ModuleNames::NtDll, "ZwSetIRTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetIRTimer(NtHandle timerHandle, void* userBuffer) noexcept
{
    const auto fn = ResolveZwSetIRTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, userBuffer);
}

/// @brief `Zw*` export alias of `NtSetInformationCpuPartition` (Build 10.0.26340.10032 ref SSN 0x1A6, ordinal 2259).
using TFnZwSetInformationCpuPartition = TFnNtSetInformationCpuPartition;
[[nodiscard]] inline std::expected<TFnZwSetInformationCpuPartition, NativeError> ResolveZwSetInformationCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationCpuPartition>(s_cache, ModuleNames::NtDll, "ZwSetInformationCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationCpuPartition(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    void* reserved1,
    std::uint32_t reserved2,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwSetInformationCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, cpuPartitionInformationClass, cpuPartitionInformation, cpuPartitionInformationLength, reserved1, reserved2, returnLength);
}

/// @brief `Zw*` export alias of `NtSetInformationDebugObject` (Build 10.0.26340.10032 ref SSN 0x1A7, ordinal 2260).
using TFnZwSetInformationDebugObject = TFnNtSetInformationDebugObject;
[[nodiscard]] inline std::expected<TFnZwSetInformationDebugObject, NativeError> ResolveZwSetInformationDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationDebugObject>(s_cache, ModuleNames::NtDll, "ZwSetInformationDebugObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationDebugObject(
    NtHandle debugObjectHandle,
    DebugObjectInformationClass debugObjectInformationClass,
    void* debugInformation,
    std::uint32_t debugInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwSetInformationDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, debugObjectInformationClass, debugInformation, debugInformationLength, returnLength);
}

/// @brief `Zw*` export alias of `NtSetInformationEnlistment` (Build 10.0.26340.10032 ref SSN 0x1A8, ordinal 2261).
using TFnZwSetInformationEnlistment = TFnNtSetInformationEnlistment;
[[nodiscard]] inline std::expected<TFnZwSetInformationEnlistment, NativeError> ResolveZwSetInformationEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationEnlistment>(s_cache, ModuleNames::NtDll, "ZwSetInformationEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationEnlistment(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentInformationClass, enlistmentInformation, enlistmentInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationFile` (Build 10.0.26340.10032 ref SSN 0x27, ordinal 2262).
using TFnZwSetInformationFile = TFnNtSetInformationFile;
[[nodiscard]] inline std::expected<TFnZwSetInformationFile, NativeError> ResolveZwSetInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationFile>(s_cache, ModuleNames::NtDll, "ZwSetInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveZwSetInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fileInformationClass);
}

/// @brief `Zw*` export alias of `NtSetInformationIoRing` (Build 10.0.26340.10032 ref SSN 0x1A9, ordinal 2263).
using TFnZwSetInformationIoRing = TFnNtSetInformationIoRing;
[[nodiscard]] inline std::expected<TFnZwSetInformationIoRing, NativeError> ResolveZwSetInformationIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationIoRing>(s_cache, ModuleNames::NtDll, "ZwSetInformationIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationIoRing(
    NtHandle ioRingHandle,
    std::uint32_t ioRingInformationClass,
    std::uint32_t ioRingInformationLength,
    void* ioRingInformation) noexcept
{
    const auto fn = ResolveZwSetInformationIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, ioRingInformationClass, ioRingInformationLength, ioRingInformation);
}

/// @brief `Zw*` export alias of `NtSetInformationJobObject` (Build 10.0.26340.10032 ref SSN 0x1AA, ordinal 2264).
using TFnZwSetInformationJobObject = TFnNtSetInformationJobObject;
[[nodiscard]] inline std::expected<TFnZwSetInformationJobObject, NativeError> ResolveZwSetInformationJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationJobObject>(s_cache, ModuleNames::NtDll, "ZwSetInformationJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationJobObject(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, jobObjectInformationClass, jobObjectInformation, jobObjectInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationKey` (Build 10.0.26340.10032 ref SSN 0x1AB, ordinal 2265).
using TFnZwSetInformationKey = TFnNtSetInformationKey;
[[nodiscard]] inline std::expected<TFnZwSetInformationKey, NativeError> ResolveZwSetInformationKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationKey>(s_cache, ModuleNames::NtDll, "ZwSetInformationKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationKey(
    NtHandle keyHandle,
    KeySetInformationClass keySetInformationClass,
    void* keySetInformation,
    std::uint32_t keySetInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keySetInformationClass, keySetInformation, keySetInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationObject` (Build 10.0.26340.10032 ref SSN 0x5C, ordinal 2266).
using TFnZwSetInformationObject = TFnNtSetInformationObject;
[[nodiscard]] inline std::expected<TFnZwSetInformationObject, NativeError> ResolveZwSetInformationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationObject>(s_cache, ModuleNames::NtDll, "ZwSetInformationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationObject(
    NtHandle directoryHandle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, objectInformationClass, objectInformation, objectInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationProcess` (Build 10.0.26340.10032 ref SSN 0x1C, ordinal 2267).
using TFnZwSetInformationProcess = TFnNtSetInformationProcess;
[[nodiscard]] inline std::expected<TFnZwSetInformationProcess, NativeError> ResolveZwSetInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationProcess>(s_cache, ModuleNames::NtDll, "ZwSetInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationProcess(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, processInformationClass, processInformation, processInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationResourceManager` (Build 10.0.26340.10032 ref SSN 0x1AC, ordinal 2268).
using TFnZwSetInformationResourceManager = TFnNtSetInformationResourceManager;
[[nodiscard]] inline std::expected<TFnZwSetInformationResourceManager, NativeError> ResolveZwSetInformationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationResourceManager>(s_cache, ModuleNames::NtDll, "ZwSetInformationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationResourceManager(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, resourceManagerInformationClass, resourceManagerInformation, resourceManagerInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationSymbolicLink` (Build 10.0.26340.10032 ref SSN 0x1AD, ordinal 2269).
using TFnZwSetInformationSymbolicLink = TFnNtSetInformationSymbolicLink;
[[nodiscard]] inline std::expected<TFnZwSetInformationSymbolicLink, NativeError> ResolveZwSetInformationSymbolicLink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationSymbolicLink>(s_cache, ModuleNames::NtDll, "ZwSetInformationSymbolicLink");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationSymbolicLink(
    NtHandle linkHandle,
    std::uint32_t symbolicLinkInformationClass,
    void* symbolicLinkInformation,
    std::uint32_t symbolicLinkInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationSymbolicLink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, symbolicLinkInformationClass, symbolicLinkInformation, symbolicLinkInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationThread` (Build 10.0.26340.10032 ref SSN 0xD, ordinal 2270).
using TFnZwSetInformationThread = TFnNtSetInformationThread;
[[nodiscard]] inline std::expected<TFnZwSetInformationThread, NativeError> ResolveZwSetInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationThread>(s_cache, ModuleNames::NtDll, "ZwSetInformationThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationThread(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadInformationClass, threadInformation, threadInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationToken` (Build 10.0.26340.10032 ref SSN 0x1AE, ordinal 2271).
using TFnZwSetInformationToken = TFnNtSetInformationToken;
[[nodiscard]] inline std::expected<TFnZwSetInformationToken, NativeError> ResolveZwSetInformationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationToken>(s_cache, ModuleNames::NtDll, "ZwSetInformationToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationToken(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationTransaction` (Build 10.0.26340.10032 ref SSN 0x1AF, ordinal 2272).
using TFnZwSetInformationTransaction = TFnNtSetInformationTransaction;
[[nodiscard]] inline std::expected<TFnZwSetInformationTransaction, NativeError> ResolveZwSetInformationTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationTransaction>(s_cache, ModuleNames::NtDll, "ZwSetInformationTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationTransaction(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, transactionInformationClass, transactionInformation, transactionInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationTransactionManager` (Build 10.0.26340.10032 ref SSN 0x1B0, ordinal 2273).
using TFnZwSetInformationTransactionManager = TFnNtSetInformationTransactionManager;
[[nodiscard]] inline std::expected<TFnZwSetInformationTransactionManager, NativeError> ResolveZwSetInformationTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationTransactionManager>(s_cache, ModuleNames::NtDll, "ZwSetInformationTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationTransactionManager(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, transactionManagerInformationClass, transactionManagerInformation, transactionManagerInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1B1, ordinal 2274).
using TFnZwSetInformationVirtualMemory = TFnNtSetInformationVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwSetInformationVirtualMemory, NativeError> ResolveZwSetInformationVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwSetInformationVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationVirtualMemory(
    NtHandle processHandle,
    VirtualMemoryInformationClass vmInformationClass,
    ULongPtr numberOfEntries,
    void* virtualAddresses,
    void* vmInformation,
    std::uint32_t vmInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, vmInformationClass, numberOfEntries, virtualAddresses, vmInformation, vmInformationLength);
}

/// @brief `Zw*` export alias of `NtSetInformationWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1B2, ordinal 2275).
using TFnZwSetInformationWorkerFactory = TFnNtSetInformationWorkerFactory;
[[nodiscard]] inline std::expected<TFnZwSetInformationWorkerFactory, NativeError> ResolveZwSetInformationWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetInformationWorkerFactory>(s_cache, ModuleNames::NtDll, "ZwSetInformationWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetInformationWorkerFactory(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength) noexcept
{
    const auto fn = ResolveZwSetInformationWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, workerFactoryInformationClass, workerFactoryInformation, workerFactoryInformationLength);
}

/// @brief `Zw*` export alias of `NtSetIntervalProfile` (Build 10.0.26340.10032 ref SSN 0x1B3, ordinal 2276).
using TFnZwSetIntervalProfile = TFnNtSetIntervalProfile;
[[nodiscard]] inline std::expected<TFnZwSetIntervalProfile, NativeError> ResolveZwSetIntervalProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetIntervalProfile>(s_cache, ModuleNames::NtDll, "ZwSetIntervalProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetIntervalProfile(std::uint32_t interval, KProfileSource profileSource) noexcept
{
    const auto fn = ResolveZwSetIntervalProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interval, profileSource);
}

/// @brief `Zw*` export alias of `NtSetIoCompletion` (Build 10.0.26340.10032 ref SSN 0x1B4, ordinal 2277).
using TFnZwSetIoCompletion = TFnNtSetIoCompletion;
[[nodiscard]] inline std::expected<TFnZwSetIoCompletion, NativeError> ResolveZwSetIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetIoCompletion>(s_cache, ModuleNames::NtDll, "ZwSetIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetIoCompletion(
    NtHandle ioCompletionHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation) noexcept
{
    const auto fn = ResolveZwSetIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, keyContext, apcContext, ioStatus, ioStatusInformation);
}

/// @brief `Zw*` export alias of `NtSetIoCompletionEx` (Build 10.0.26340.10032 ref SSN 0x1B5, ordinal 2278).
using TFnZwSetIoCompletionEx = TFnNtSetIoCompletionEx;
[[nodiscard]] inline std::expected<TFnZwSetIoCompletionEx, NativeError> ResolveZwSetIoCompletionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetIoCompletionEx>(s_cache, ModuleNames::NtDll, "ZwSetIoCompletionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetIoCompletionEx(
    NtHandle ioCompletionHandle,
    NtHandle ioCompletionPacketHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation) noexcept
{
    const auto fn = ResolveZwSetIoCompletionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, ioCompletionPacketHandle, keyContext, apcContext, ioStatus, ioStatusInformation);
}

/// @brief `Zw*` export alias of `NtSetLdtEntries` (Build 10.0.26340.10032 ref SSN 0x1B6, ordinal 2279).
using TFnZwSetLdtEntries = TFnNtSetLdtEntries;
[[nodiscard]] inline std::expected<TFnZwSetLdtEntries, NativeError> ResolveZwSetLdtEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetLdtEntries>(s_cache, ModuleNames::NtDll, "ZwSetLdtEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetLdtEntries(
    std::uint32_t selector0,
    std::uint32_t entry0Low,
    std::uint32_t entry0Hi,
    std::uint32_t selector1,
    std::uint32_t entry1Low,
    std::uint32_t entry1Hi) noexcept
{
    const auto fn = ResolveZwSetLdtEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(selector0, entry0Low, entry0Hi, selector1, entry1Low, entry1Hi);
}

/// @brief `Zw*` export alias of `NtSetLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1B7, ordinal 2280).
using TFnZwSetLowEventPair = TFnNtSetLowEventPair;
[[nodiscard]] inline std::expected<TFnZwSetLowEventPair, NativeError> ResolveZwSetLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetLowEventPair>(s_cache, ModuleNames::NtDll, "ZwSetLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwSetLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtSetLowWaitHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1B8, ordinal 2281).
using TFnZwSetLowWaitHighEventPair = TFnNtSetLowWaitHighEventPair;
[[nodiscard]] inline std::expected<TFnZwSetLowWaitHighEventPair, NativeError> ResolveZwSetLowWaitHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetLowWaitHighEventPair>(s_cache, ModuleNames::NtDll, "ZwSetLowWaitHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetLowWaitHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwSetLowWaitHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtSetQuotaInformationFile` (Build 10.0.26340.10032 ref SSN 0x1B9, ordinal 2282).
using TFnZwSetQuotaInformationFile = TFnNtSetQuotaInformationFile;
[[nodiscard]] inline std::expected<TFnZwSetQuotaInformationFile, NativeError> ResolveZwSetQuotaInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetQuotaInformationFile>(s_cache, ModuleNames::NtDll, "ZwSetQuotaInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetQuotaInformationFile(
    NtHandle fileHandle,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes) noexcept
{
    const auto fn = ResolveZwSetQuotaInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputValue, source, numberOfBytes);
}

/// @brief `Zw*` export alias of `NtSetSecurityObject` (Build 10.0.26340.10032 ref SSN 0x1BA, ordinal 2283).
using TFnZwSetSecurityObject = TFnNtSetSecurityObject;
[[nodiscard]] inline std::expected<TFnZwSetSecurityObject, NativeError> ResolveZwSetSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSecurityObject>(s_cache, ModuleNames::NtDll, "ZwSetSecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSecurityObject(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor) noexcept
{
    const auto fn = ResolveZwSetSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, securityInformation, securityDescriptor);
}

/// @brief `Zw*` export alias of `NtSetSystemEnvironmentValue` (Build 10.0.26340.10032 ref SSN 0x1BB, ordinal 2284).
using TFnZwSetSystemEnvironmentValue = TFnNtSetSystemEnvironmentValue;
[[nodiscard]] inline std::expected<TFnZwSetSystemEnvironmentValue, NativeError> ResolveZwSetSystemEnvironmentValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSystemEnvironmentValue>(s_cache, ModuleNames::NtDll, "ZwSetSystemEnvironmentValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSystemEnvironmentValue(UnicodeString* variableName, UnicodeString* variableValue) noexcept
{
    const auto fn = ResolveZwSetSystemEnvironmentValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, variableValue);
}

/// @brief `Zw*` export alias of `NtSetSystemEnvironmentValueEx` (Build 10.0.26340.10032 ref SSN 0x1BC, ordinal 2285).
using TFnZwSetSystemEnvironmentValueEx = TFnNtSetSystemEnvironmentValueEx;
[[nodiscard]] inline std::expected<TFnZwSetSystemEnvironmentValueEx, NativeError> ResolveZwSetSystemEnvironmentValueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSystemEnvironmentValueEx>(s_cache, ModuleNames::NtDll, "ZwSetSystemEnvironmentValueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSystemEnvironmentValueEx(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t valueLength,
    std::uint32_t attributes) noexcept
{
    const auto fn = ResolveZwSetSystemEnvironmentValueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, vendorGuid, value, valueLength, attributes);
}

/// @brief `Zw*` export alias of `NtSetSystemInformation` (Build 10.0.26340.10032 ref SSN 0x1BD, ordinal 2286).
using TFnZwSetSystemInformation = TFnNtSetSystemInformation;
[[nodiscard]] inline std::expected<TFnZwSetSystemInformation, NativeError> ResolveZwSetSystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSystemInformation>(s_cache, ModuleNames::NtDll, "ZwSetSystemInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSystemInformation(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength) noexcept
{
    const auto fn = ResolveZwSetSystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, systemInformation, systemInformationLength);
}

/// @brief `Zw*` export alias of `NtSetSystemPowerState` (Build 10.0.26340.10032 ref SSN 0x1BE, ordinal 2287).
using TFnZwSetSystemPowerState = TFnNtSetSystemPowerState;
[[nodiscard]] inline std::expected<TFnZwSetSystemPowerState, NativeError> ResolveZwSetSystemPowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSystemPowerState>(s_cache, ModuleNames::NtDll, "ZwSetSystemPowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSystemPowerState(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwSetSystemPowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemAction, lightestSystemState, flags);
}

/// @brief `Zw*` export alias of `NtSetSystemTime` (Build 10.0.26340.10032 ref SSN 0x1BF, ordinal 2288).
using TFnZwSetSystemTime = TFnNtSetSystemTime;
[[nodiscard]] inline std::expected<TFnZwSetSystemTime, NativeError> ResolveZwSetSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetSystemTime>(s_cache, ModuleNames::NtDll, "ZwSetSystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetSystemTime(void* objectPointer, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwSetSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputFlag);
}

/// @brief `Zw*` export alias of `NtSetThreadExecutionState` (Build 10.0.26340.10032 ref SSN 0x1C0, ordinal 2289).
using TFnZwSetThreadExecutionState = TFnNtSetThreadExecutionState;
[[nodiscard]] inline std::expected<TFnZwSetThreadExecutionState, NativeError> ResolveZwSetThreadExecutionState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetThreadExecutionState>(s_cache, ModuleNames::NtDll, "ZwSetThreadExecutionState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetThreadExecutionState(std::uint32_t esFlags, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwSetThreadExecutionState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(esFlags, outputValue);
}

/// @brief `Zw*` export alias of `NtSetTimer` (Build 10.0.26340.10032 ref SSN 0x62, ordinal 2290).
using TFnZwSetTimer = TFnNtSetTimer;
[[nodiscard]] inline std::expected<TFnZwSetTimer, NativeError> ResolveZwSetTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetTimer>(s_cache, ModuleNames::NtDll, "ZwSetTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetTimer(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    void* timerApcRoutine,
    void* timerContext,
    NtBoolean resumeTimer,
    std::int32_t period,
    NtBoolean* previousState) noexcept
{
    const auto fn = ResolveZwSetTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, dueTime, timerApcRoutine, timerContext, resumeTimer, period, previousState);
}

/// @brief `Zw*` export alias of `NtSetTimer2` (Build 10.0.26340.10032 ref SSN 0x1C1, ordinal 2291).
using TFnZwSetTimer2 = TFnNtSetTimer2;
[[nodiscard]] inline std::expected<TFnZwSetTimer2, NativeError> ResolveZwSetTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetTimer2>(s_cache, ModuleNames::NtDll, "ZwSetTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetTimer2(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    LARGE_INTEGER* period,
    void* parameters) noexcept
{
    const auto fn = ResolveZwSetTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, dueTime, period, parameters);
}

/// @brief `Zw*` export alias of `NtSetTimerEx` (Build 10.0.26340.10032 ref SSN 0x1C2, ordinal 2292).
using TFnZwSetTimerEx = TFnNtSetTimerEx;
[[nodiscard]] inline std::expected<TFnZwSetTimerEx, NativeError> ResolveZwSetTimerEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetTimerEx>(s_cache, ModuleNames::NtDll, "ZwSetTimerEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetTimerEx(
    NtHandle timerHandle,
    std::uint32_t timerSetInformationClass,
    void* timerSetInformation,
    std::uint32_t timerSetInformationLength) noexcept
{
    const auto fn = ResolveZwSetTimerEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, timerSetInformationClass, timerSetInformation, timerSetInformationLength);
}

/// @brief `Zw*` export alias of `NtSetTimerResolution` (Build 10.0.26340.10032 ref SSN 0x1C3, ordinal 2293).
using TFnZwSetTimerResolution = TFnNtSetTimerResolution;
[[nodiscard]] inline std::expected<TFnZwSetTimerResolution, NativeError> ResolveZwSetTimerResolution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetTimerResolution>(s_cache, ModuleNames::NtDll, "ZwSetTimerResolution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetTimerResolution(
    std::uint32_t desiredTime,
    NtBoolean setResolution,
    std::uint32_t* actualTime) noexcept
{
    const auto fn = ResolveZwSetTimerResolution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desiredTime, setResolution, actualTime);
}

/// @brief `Zw*` export alias of `NtSetUuidSeed` (Build 10.0.26340.10032 ref SSN 0x1C4, ordinal 2294).
using TFnZwSetUuidSeed = TFnNtSetUuidSeed;
[[nodiscard]] inline std::expected<TFnZwSetUuidSeed, NativeError> ResolveZwSetUuidSeed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetUuidSeed>(s_cache, ModuleNames::NtDll, "ZwSetUuidSeed");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetUuidSeed(const std::uint8_t* seed) noexcept
{
    const auto fn = ResolveZwSetUuidSeed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(seed);
}

/// @brief `Zw*` export alias of `NtSetValueKey` (Build 10.0.26340.10032 ref SSN 0x60, ordinal 2295).
using TFnZwSetValueKey = TFnNtSetValueKey;
[[nodiscard]] inline std::expected<TFnZwSetValueKey, NativeError> ResolveZwSetValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetValueKey>(s_cache, ModuleNames::NtDll, "ZwSetValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetValueKey(
    NtHandle keyHandle,
    UnicodeString* valueName,
    std::uint32_t titleIndex,
    std::uint32_t type,
    void* data,
    std::uint32_t dataSize) noexcept
{
    const auto fn = ResolveZwSetValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName, titleIndex, type, data, dataSize);
}

/// @brief `Zw*` export alias of `NtSetVolumeInformationFile` (Build 10.0.26340.10032 ref SSN 0x1C5, ordinal 2296).
using TFnZwSetVolumeInformationFile = TFnNtSetVolumeInformationFile;
[[nodiscard]] inline std::expected<TFnZwSetVolumeInformationFile, NativeError> ResolveZwSetVolumeInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetVolumeInformationFile>(s_cache, ModuleNames::NtDll, "ZwSetVolumeInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetVolumeInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass) noexcept
{
    const auto fn = ResolveZwSetVolumeInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fsInformationClass);
}

/// @brief `Zw*` export alias of `NtSetWnfProcessNotificationEvent` (Build 10.0.26340.10032 ref SSN 0x1C6, ordinal 2297).
using TFnZwSetWnfProcessNotificationEvent = TFnNtSetWnfProcessNotificationEvent;
[[nodiscard]] inline std::expected<TFnZwSetWnfProcessNotificationEvent, NativeError> ResolveZwSetWnfProcessNotificationEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSetWnfProcessNotificationEvent>(s_cache, ModuleNames::NtDll, "ZwSetWnfProcessNotificationEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSetWnfProcessNotificationEvent(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveZwSetWnfProcessNotificationEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief `Zw*` export alias of `NtShutdownSystem` (Build 10.0.26340.10032 ref SSN 0x1C7, ordinal 2298).
using TFnZwShutdownSystem = TFnNtShutdownSystem;
[[nodiscard]] inline std::expected<TFnZwShutdownSystem, NativeError> ResolveZwShutdownSystem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwShutdownSystem>(s_cache, ModuleNames::NtDll, "ZwShutdownSystem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwShutdownSystem(ShutdownAction action) noexcept
{
    const auto fn = ResolveZwShutdownSystem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(action);
}

/// @brief `Zw*` export alias of `NtShutdownWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1C8, ordinal 2299).
using TFnZwShutdownWorkerFactory = TFnNtShutdownWorkerFactory;
[[nodiscard]] inline std::expected<TFnZwShutdownWorkerFactory, NativeError> ResolveZwShutdownWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwShutdownWorkerFactory>(s_cache, ModuleNames::NtDll, "ZwShutdownWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwShutdownWorkerFactory(NtHandle workerFactoryHandle, std::int32_t* pendingWorkerCount) noexcept
{
    const auto fn = ResolveZwShutdownWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, pendingWorkerCount);
}

/// @brief `Zw*` export alias of `NtSignalAndWaitForSingleObject` (Build 10.0.26340.10032 ref SSN 0x1C9, ordinal 2300).
using TFnZwSignalAndWaitForSingleObject = TFnNtSignalAndWaitForSingleObject;
[[nodiscard]] inline std::expected<TFnZwSignalAndWaitForSingleObject, NativeError> ResolveZwSignalAndWaitForSingleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSignalAndWaitForSingleObject>(s_cache, ModuleNames::NtDll, "ZwSignalAndWaitForSingleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSignalAndWaitForSingleObject(
    NtHandle andWaitForSingleObjectHandle,
    NtHandle andWaitForSingleObjectHandle2,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwSignalAndWaitForSingleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(andWaitForSingleObjectHandle, andWaitForSingleObjectHandle2, alertable, timeout);
}

/// @brief `Zw*` export alias of `NtSinglePhaseReject` (Build 10.0.26340.10032 ref SSN 0x1CA, ordinal 2301).
using TFnZwSinglePhaseReject = TFnNtSinglePhaseReject;
[[nodiscard]] inline std::expected<TFnZwSinglePhaseReject, NativeError> ResolveZwSinglePhaseReject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSinglePhaseReject>(s_cache, ModuleNames::NtDll, "ZwSinglePhaseReject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSinglePhaseReject(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveZwSinglePhaseReject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief `Zw*` export alias of `NtStartProfile` (Build 10.0.26340.10032 ref SSN 0x1CB, ordinal 2302).
using TFnZwStartProfile = TFnNtStartProfile;
[[nodiscard]] inline std::expected<TFnZwStartProfile, NativeError> ResolveZwStartProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwStartProfile>(s_cache, ModuleNames::NtDll, "ZwStartProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwStartProfile(NtHandle profileHandle) noexcept
{
    const auto fn = ResolveZwStartProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle);
}

/// @brief `Zw*` export alias of `NtStopProfile` (Build 10.0.26340.10032 ref SSN 0x1CC, ordinal 2303).
using TFnZwStopProfile = TFnNtStopProfile;
[[nodiscard]] inline std::expected<TFnZwStopProfile, NativeError> ResolveZwStopProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwStopProfile>(s_cache, ModuleNames::NtDll, "ZwStopProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwStopProfile(NtHandle profileHandle) noexcept
{
    const auto fn = ResolveZwStopProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle);
}

/// @brief `Zw*` export alias of `NtSubmitIoRing` (Build 10.0.26340.10032 ref SSN 0x1CD, ordinal 2304).
using TFnZwSubmitIoRing = TFnNtSubmitIoRing;
[[nodiscard]] inline std::expected<TFnZwSubmitIoRing, NativeError> ResolveZwSubmitIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSubmitIoRing>(s_cache, ModuleNames::NtDll, "ZwSubmitIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSubmitIoRing(
    NtHandle ioRingHandle,
    std::uint32_t flags,
    std::uint32_t waitOperations,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwSubmitIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, flags, waitOperations, timeout);
}

/// @brief `Zw*` export alias of `NtSubscribeWnfStateChange` (Build 10.0.26340.10032 ref SSN 0x1CE, ordinal 2305).
using TFnZwSubscribeWnfStateChange = TFnNtSubscribeWnfStateChange;
[[nodiscard]] inline std::expected<TFnZwSubscribeWnfStateChange, NativeError> ResolveZwSubscribeWnfStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSubscribeWnfStateChange>(s_cache, ModuleNames::NtDll, "ZwSubscribeWnfStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSubscribeWnfStateChange(
    const void* stateName,
    std::uint32_t changeStamp,
    std::uint32_t eventMask,
    std::uint64_t* subscriptionId) noexcept
{
    const auto fn = ResolveZwSubscribeWnfStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, changeStamp, eventMask, subscriptionId);
}

/// @brief `Zw*` export alias of `NtSuspendProcess` (Build 10.0.26340.10032 ref SSN 0x1CF, ordinal 2306).
using TFnZwSuspendProcess = TFnNtSuspendProcess;
[[nodiscard]] inline std::expected<TFnZwSuspendProcess, NativeError> ResolveZwSuspendProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSuspendProcess>(s_cache, ModuleNames::NtDll, "ZwSuspendProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSuspendProcess(NtHandle processHandle) noexcept
{
    const auto fn = ResolveZwSuspendProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief `Zw*` export alias of `NtSuspendThread` (Build 10.0.26340.10032 ref SSN 0x1D0, ordinal 2307).
using TFnZwSuspendThread = TFnNtSuspendThread;
[[nodiscard]] inline std::expected<TFnZwSuspendThread, NativeError> ResolveZwSuspendThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSuspendThread>(s_cache, ModuleNames::NtDll, "ZwSuspendThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSuspendThread(NtHandle threadHandle, std::uint32_t* previousSuspendCount) noexcept
{
    const auto fn = ResolveZwSuspendThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, previousSuspendCount);
}

/// @brief `Zw*` export alias of `NtSystemDebugControl` (Build 10.0.26340.10032 ref SSN 0x1D1, ordinal 2308).
using TFnZwSystemDebugControl = TFnNtSystemDebugControl;
[[nodiscard]] inline std::expected<TFnZwSystemDebugControl, NativeError> ResolveZwSystemDebugControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwSystemDebugControl>(s_cache, ModuleNames::NtDll, "ZwSystemDebugControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwSystemDebugControl(
    SysDbgCommand command,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwSystemDebugControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(command, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength, returnLength);
}

/// @brief `Zw*` export alias of `NtTerminateEnclave` (Build 10.0.26340.10032 ref SSN 0x1D2, ordinal 2309).
using TFnZwTerminateEnclave = TFnNtTerminateEnclave;
[[nodiscard]] inline std::expected<TFnZwTerminateEnclave, NativeError> ResolveZwTerminateEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTerminateEnclave>(s_cache, ModuleNames::NtDll, "ZwTerminateEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTerminateEnclave(void* address, NtBoolean wait) noexcept
{
    const auto fn = ResolveZwTerminateEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, wait);
}

/// @brief `Zw*` export alias of `NtTerminateJobObject` (Build 10.0.26340.10032 ref SSN 0x1D3, ordinal 2310).
using TFnZwTerminateJobObject = TFnNtTerminateJobObject;
[[nodiscard]] inline std::expected<TFnZwTerminateJobObject, NativeError> ResolveZwTerminateJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTerminateJobObject>(s_cache, ModuleNames::NtDll, "ZwTerminateJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTerminateJobObject(NtHandle jobHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveZwTerminateJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, exitCode);
}

/// @brief `Zw*` export alias of `NtTerminateProcess` (Build 10.0.26340.10032 ref SSN 0x2C, ordinal 2311).
using TFnZwTerminateProcess = TFnNtTerminateProcess;
[[nodiscard]] inline std::expected<TFnZwTerminateProcess, NativeError> ResolveZwTerminateProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTerminateProcess>(s_cache, ModuleNames::NtDll, "ZwTerminateProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTerminateProcess(NtHandle processHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveZwTerminateProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, exitCode);
}

/// @brief `Zw*` export alias of `NtTerminateThread` (Build 10.0.26340.10032 ref SSN 0x53, ordinal 2312).
using TFnZwTerminateThread = TFnNtTerminateThread;
[[nodiscard]] inline std::expected<TFnZwTerminateThread, NativeError> ResolveZwTerminateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTerminateThread>(s_cache, ModuleNames::NtDll, "ZwTerminateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTerminateThread(NtHandle threadHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveZwTerminateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, exitCode);
}

/// @brief `Zw*` export alias of `NtTestAlert` (Build 10.0.26340.10032 ref SSN 0x1D4, ordinal 2313).
using TFnZwTestAlert = TFnNtTestAlert;
[[nodiscard]] inline std::expected<TFnZwTestAlert, NativeError> ResolveZwTestAlert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTestAlert>(s_cache, ModuleNames::NtDll, "ZwTestAlert");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTestAlert() noexcept
{
    const auto fn = ResolveZwTestAlert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtThawRegistry` (Build 10.0.26340.10032 ref SSN 0x1D5, ordinal 2314).
using TFnZwThawRegistry = TFnNtThawRegistry;
[[nodiscard]] inline std::expected<TFnZwThawRegistry, NativeError> ResolveZwThawRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwThawRegistry>(s_cache, ModuleNames::NtDll, "ZwThawRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwThawRegistry() noexcept
{
    const auto fn = ResolveZwThawRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtThawTransactions` (Build 10.0.26340.10032 ref SSN 0x1D6, ordinal 2315).
using TFnZwThawTransactions = TFnNtThawTransactions;
[[nodiscard]] inline std::expected<TFnZwThawTransactions, NativeError> ResolveZwThawTransactions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwThawTransactions>(s_cache, ModuleNames::NtDll, "ZwThawTransactions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwThawTransactions() noexcept
{
    const auto fn = ResolveZwThawTransactions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief `Zw*` export alias of `NtTraceControl` (Build 10.0.26340.10032 ref SSN 0x1D7, ordinal 2316).
using TFnZwTraceControl = TFnNtTraceControl;
[[nodiscard]] inline std::expected<TFnZwTraceControl, NativeError> ResolveZwTraceControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTraceControl>(s_cache, ModuleNames::NtDll, "ZwTraceControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTraceControl(
    TraceInformationClass functionCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveZwTraceControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(functionCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength, returnLength);
}

/// @brief `Zw*` export alias of `NtTraceEvent` (Build 10.0.26340.10032 ref SSN 0x5E, ordinal 2317).
using TFnZwTraceEvent = TFnNtTraceEvent;
[[nodiscard]] inline std::expected<TFnZwTraceEvent, NativeError> ResolveZwTraceEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTraceEvent>(s_cache, ModuleNames::NtDll, "ZwTraceEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTraceEvent(
    NtHandle traceRegistrationHandle,
    std::uint32_t flags,
    SizeT length,
    const void* eventDescriptor) noexcept
{
    const auto fn = ResolveZwTraceEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceRegistrationHandle, flags, length, eventDescriptor);
}

/// @brief `Zw*` export alias of `NtTranslateFilePath` (Build 10.0.26340.10032 ref SSN 0x1D8, ordinal 2318).
using TFnZwTranslateFilePath = TFnNtTranslateFilePath;
[[nodiscard]] inline std::expected<TFnZwTranslateFilePath, NativeError> ResolveZwTranslateFilePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwTranslateFilePath>(s_cache, ModuleNames::NtDll, "ZwTranslateFilePath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwTranslateFilePath(
    const void* source,
    SizeT numberOfBytes,
    void* destination,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveZwTranslateFilePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, numberOfBytes, destination, outputValue);
}

/// @brief `Zw*` export alias of `NtUmsThreadYield` (Build 10.0.26340.10032 ref SSN 0x1D9, ordinal 2319).
using TFnZwUmsThreadYield = TFnNtUmsThreadYield;
[[nodiscard]] inline std::expected<TFnZwUmsThreadYield, NativeError> ResolveZwUmsThreadYield() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUmsThreadYield>(s_cache, ModuleNames::NtDll, "ZwUmsThreadYield");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUmsThreadYield(void* schedulerParam) noexcept
{
    const auto fn = ResolveZwUmsThreadYield();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(schedulerParam);
}

/// @brief `Zw*` export alias of `NtUnloadDriver` (Build 10.0.26340.10032 ref SSN 0x1DA, ordinal 2320).
using TFnZwUnloadDriver = TFnNtUnloadDriver;
[[nodiscard]] inline std::expected<TFnZwUnloadDriver, NativeError> ResolveZwUnloadDriver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnloadDriver>(s_cache, ModuleNames::NtDll, "ZwUnloadDriver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnloadDriver(const void* inputBuffer) noexcept
{
    const auto fn = ResolveZwUnloadDriver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief `Zw*` export alias of `NtUnloadKey` (Build 10.0.26340.10032 ref SSN 0x1DB, ordinal 2321).
using TFnZwUnloadKey = TFnNtUnloadKey;
[[nodiscard]] inline std::expected<TFnZwUnloadKey, NativeError> ResolveZwUnloadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnloadKey>(s_cache, ModuleNames::NtDll, "ZwUnloadKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnloadKey(ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveZwUnloadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes);
}

/// @brief `Zw*` export alias of `NtUnloadKey2` (Build 10.0.26340.10032 ref SSN 0x1DC, ordinal 2322).
using TFnZwUnloadKey2 = TFnNtUnloadKey2;
[[nodiscard]] inline std::expected<TFnZwUnloadKey2, NativeError> ResolveZwUnloadKey2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnloadKey2>(s_cache, ModuleNames::NtDll, "ZwUnloadKey2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnloadKey2(ObjectAttributes* targetKey, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwUnloadKey2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, flags);
}

/// @brief `Zw*` export alias of `NtUnloadKeyEx` (Build 10.0.26340.10032 ref SSN 0x1DD, ordinal 2323).
using TFnZwUnloadKeyEx = TFnNtUnloadKeyEx;
[[nodiscard]] inline std::expected<TFnZwUnloadKeyEx, NativeError> ResolveZwUnloadKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnloadKeyEx>(s_cache, ModuleNames::NtDll, "ZwUnloadKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnloadKeyEx(ObjectAttributes* targetKey, NtHandle event) noexcept
{
    const auto fn = ResolveZwUnloadKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, event);
}

/// @brief `Zw*` export alias of `NtUnlockFile` (Build 10.0.26340.10032 ref SSN 0x1DE, ordinal 2324).
using TFnZwUnlockFile = TFnNtUnlockFile;
[[nodiscard]] inline std::expected<TFnZwUnlockFile, NativeError> ResolveZwUnlockFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnlockFile>(s_cache, ModuleNames::NtDll, "ZwUnlockFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnlockFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* byteOffset,
    LARGE_INTEGER* length,
    std::uint32_t key) noexcept
{
    const auto fn = ResolveZwUnlockFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, byteOffset, length, key);
}

/// @brief `Zw*` export alias of `NtUnlockVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1DF, ordinal 2325).
using TFnZwUnlockVirtualMemory = TFnNtUnlockVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwUnlockVirtualMemory, NativeError> ResolveZwUnlockVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnlockVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwUnlockVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnlockVirtualMemory(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveZwUnlockVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, size, flags);
}

/// @brief `Zw*` export alias of `NtUnmapViewOfSection` (Build 10.0.26340.10032 ref SSN 0x2A, ordinal 2326).
using TFnZwUnmapViewOfSection = TFnNtUnmapViewOfSection;
[[nodiscard]] inline std::expected<TFnZwUnmapViewOfSection, NativeError> ResolveZwUnmapViewOfSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnmapViewOfSection>(s_cache, ModuleNames::NtDll, "ZwUnmapViewOfSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnmapViewOfSection(NtHandle processHandle, void* baseAddress) noexcept
{
    const auto fn = ResolveZwUnmapViewOfSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress);
}

/// @brief `Zw*` export alias of `NtUnmapViewOfSectionEx` (Build 10.0.26340.10032 ref SSN 0x1E0, ordinal 2327).
using TFnZwUnmapViewOfSectionEx = TFnNtUnmapViewOfSectionEx;
[[nodiscard]] inline std::expected<TFnZwUnmapViewOfSectionEx, NativeError> ResolveZwUnmapViewOfSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnmapViewOfSectionEx>(s_cache, ModuleNames::NtDll, "ZwUnmapViewOfSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnmapViewOfSectionEx(NtHandle sectionHandle, void* baseAddress, std::uint32_t unmapFlags) noexcept
{
    const auto fn = ResolveZwUnmapViewOfSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, baseAddress, unmapFlags);
}

/// @brief `Zw*` export alias of `NtUnsubscribeWnfStateChange` (Build 10.0.26340.10032 ref SSN 0x1E1, ordinal 2328).
using TFnZwUnsubscribeWnfStateChange = TFnNtUnsubscribeWnfStateChange;
[[nodiscard]] inline std::expected<TFnZwUnsubscribeWnfStateChange, NativeError> ResolveZwUnsubscribeWnfStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUnsubscribeWnfStateChange>(s_cache, ModuleNames::NtDll, "ZwUnsubscribeWnfStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUnsubscribeWnfStateChange(const void* inputBuffer) noexcept
{
    const auto fn = ResolveZwUnsubscribeWnfStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief `Zw*` export alias of `NtUpdateWnfStateData` (Build 10.0.26340.10032 ref SSN 0x1E2, ordinal 2329).
using TFnZwUpdateWnfStateData = TFnNtUpdateWnfStateData;
[[nodiscard]] inline std::expected<TFnZwUpdateWnfStateData, NativeError> ResolveZwUpdateWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwUpdateWnfStateData>(s_cache, ModuleNames::NtDll, "ZwUpdateWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwUpdateWnfStateData(
    const void* stateName,
    const void* buffer,
    std::uint32_t length,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t matchingChangeStamp,
    std::uint32_t checkStamp) noexcept
{
    const auto fn = ResolveZwUpdateWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, buffer, length, typeIdValue, explicitScope, matchingChangeStamp, checkStamp);
}

/// @brief `Zw*` export alias of `NtVdmControl` (Build 10.0.26340.10032 ref SSN 0x1E3, ordinal 2330).
using TFnZwVdmControl = TFnNtVdmControl;
[[nodiscard]] inline std::expected<TFnZwVdmControl, NativeError> ResolveZwVdmControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwVdmControl>(s_cache, ModuleNames::NtDll, "ZwVdmControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwVdmControl(std::uint32_t service, void* serviceData) noexcept
{
    const auto fn = ResolveZwVdmControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(service, serviceData);
}

/// @brief `Zw*` export alias of `NtWaitForAlertByThreadId` (Build 10.0.26340.10032 ref SSN 0x1E4, ordinal 2331).
using TFnZwWaitForAlertByThreadId = TFnNtWaitForAlertByThreadId;
[[nodiscard]] inline std::expected<TFnZwWaitForAlertByThreadId, NativeError> ResolveZwWaitForAlertByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForAlertByThreadId>(s_cache, ModuleNames::NtDll, "ZwWaitForAlertByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForAlertByThreadId(void* address, LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwWaitForAlertByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, timeout);
}

/// @brief `Zw*` export alias of `NtWaitForDebugEvent` (Build 10.0.26340.10032 ref SSN 0x1E5, ordinal 2332).
using TFnZwWaitForDebugEvent = TFnNtWaitForDebugEvent;
[[nodiscard]] inline std::expected<TFnZwWaitForDebugEvent, NativeError> ResolveZwWaitForDebugEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForDebugEvent>(s_cache, ModuleNames::NtDll, "ZwWaitForDebugEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForDebugEvent(
    NtHandle debugObjectHandle,
    NtBoolean flag,
    LARGE_INTEGER* timeout,
    NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveZwWaitForDebugEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, flag, timeout, outputFlag);
}

/// @brief `Zw*` export alias of `NtWaitForKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x1E6, ordinal 2333).
using TFnZwWaitForKeyedEvent = TFnNtWaitForKeyedEvent;
[[nodiscard]] inline std::expected<TFnZwWaitForKeyedEvent, NativeError> ResolveZwWaitForKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForKeyedEvent>(s_cache, ModuleNames::NtDll, "ZwWaitForKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForKeyedEvent(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer) noexcept
{
    const auto fn = ResolveZwWaitForKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, ksemaphore, timeout, objectPointer);
}

/// @brief `Zw*` export alias of `NtWaitForMultipleObjects` (Build 10.0.26340.10032 ref SSN 0x5B, ordinal 2334).
using TFnZwWaitForMultipleObjects = TFnNtWaitForMultipleObjects;
[[nodiscard]] inline std::expected<TFnZwWaitForMultipleObjects, NativeError> ResolveZwWaitForMultipleObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForMultipleObjects>(s_cache, ModuleNames::NtDll, "ZwWaitForMultipleObjects");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForMultipleObjects(
    std::uint32_t count,
    NtHandle* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwWaitForMultipleObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, handles, waitType, alertable, timeout);
}

/// @brief `Zw*` export alias of `NtWaitForMultipleObjects32` (Build 10.0.26340.10032 ref SSN 0x1A, ordinal 2335).
using TFnZwWaitForMultipleObjects32 = TFnNtWaitForMultipleObjects32;
[[nodiscard]] inline std::expected<TFnZwWaitForMultipleObjects32, NativeError> ResolveZwWaitForMultipleObjects32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForMultipleObjects32>(s_cache, ModuleNames::NtDll, "ZwWaitForMultipleObjects32");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForMultipleObjects32(
    std::uint32_t count,
    std::uint32_t* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwWaitForMultipleObjects32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, handles, waitType, alertable, timeout);
}

/// @brief `Zw*` export alias of `NtWaitForSingleObject` (Build 10.0.26340.10032 ref SSN 0x4, ordinal 2336).
using TFnZwWaitForSingleObject = TFnNtWaitForSingleObject;
[[nodiscard]] inline std::expected<TFnZwWaitForSingleObject, NativeError> ResolveZwWaitForSingleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForSingleObject>(s_cache, ModuleNames::NtDll, "ZwWaitForSingleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForSingleObject(NtHandle handle, NtBoolean alertable, LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveZwWaitForSingleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, alertable, timeout);
}

/// @brief `Zw*` export alias of `NtWaitForWorkViaWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1E7, ordinal 2337).
/// @note Build 26340 `KiArgumentTable` `sa=1` confirms 5 parameters on both `Nt` and `Zw` entry points.
using TFnZwWaitForWorkViaWorkerFactory = TFnNtWaitForWorkViaWorkerFactory;
[[nodiscard]] inline std::expected<TFnZwWaitForWorkViaWorkerFactory, NativeError> ResolveZwWaitForWorkViaWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitForWorkViaWorkerFactory>(s_cache, ModuleNames::NtDll, "ZwWaitForWorkViaWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitForWorkViaWorkerFactory(
    NtHandle workerFactoryHandle,
    void* miniPackets,
    std::uint32_t count,
    std::uint32_t* packetsReturned,
    void* deferredWork) noexcept
{
    const auto fn = ResolveZwWaitForWorkViaWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, miniPackets, count, packetsReturned, deferredWork);
}

/// @brief `Zw*` export alias of `NtWaitHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1E8, ordinal 2338).
using TFnZwWaitHighEventPair = TFnNtWaitHighEventPair;
[[nodiscard]] inline std::expected<TFnZwWaitHighEventPair, NativeError> ResolveZwWaitHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitHighEventPair>(s_cache, ModuleNames::NtDll, "ZwWaitHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwWaitHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtWaitLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1E9, ordinal 2339).
using TFnZwWaitLowEventPair = TFnNtWaitLowEventPair;
[[nodiscard]] inline std::expected<TFnZwWaitLowEventPair, NativeError> ResolveZwWaitLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWaitLowEventPair>(s_cache, ModuleNames::NtDll, "ZwWaitLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWaitLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveZwWaitLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief `Zw*` export alias of `NtWorkerFactoryWorkerReady` (Build 10.0.26340.10032 ref SSN 0x1, ordinal 2340).
using TFnZwWorkerFactoryWorkerReady = TFnNtWorkerFactoryWorkerReady;
[[nodiscard]] inline std::expected<TFnZwWorkerFactoryWorkerReady, NativeError> ResolveZwWorkerFactoryWorkerReady() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWorkerFactoryWorkerReady>(s_cache, ModuleNames::NtDll, "ZwWorkerFactoryWorkerReady");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWorkerFactoryWorkerReady(NtHandle workerFactoryHandle) noexcept
{
    const auto fn = ResolveZwWorkerFactoryWorkerReady();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle);
}

/// @brief `Zw*` export alias of `NtWriteFile` (Build 10.0.26340.10032 ref SSN 0x8, ordinal 2341).
using TFnZwWriteFile = TFnNtWriteFile;
[[nodiscard]] inline std::expected<TFnZwWriteFile, NativeError> ResolveZwWriteFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWriteFile>(s_cache, ModuleNames::NtDll, "ZwWriteFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWriteFile(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key) noexcept
{
    const auto fn = ResolveZwWriteFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, byteOffset, key);
}

/// @brief `Zw*` export alias of `NtWriteFileGather` (Build 10.0.26340.10032 ref SSN 0x1B, ordinal 2342).
using TFnZwWriteFileGather = TFnNtWriteFileGather;
[[nodiscard]] inline std::expected<TFnZwWriteFileGather, NativeError> ResolveZwWriteFileGather() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWriteFileGather>(s_cache, ModuleNames::NtDll, "ZwWriteFileGather");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWriteFileGather(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* segmentArray,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key) noexcept
{
    const auto fn = ResolveZwWriteFileGather();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, segmentArray, length, byteOffset, key);
}

/// @brief `Zw*` export alias of `NtWriteRequestData` (Build 10.0.26340.10032 ref SSN 0x57, ordinal 2343).
using TFnZwWriteRequestData = TFnNtWriteRequestData;
[[nodiscard]] inline std::expected<TFnZwWriteRequestData, NativeError> ResolveZwWriteRequestData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWriteRequestData>(s_cache, ModuleNames::NtDll, "ZwWriteRequestData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWriteRequestData(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveZwWriteRequestData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, dataEntryIndex, buffer, bufferSize, numberOfBytesTransferred);
}

/// @brief `Zw*` export alias of `NtWriteVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x3A, ordinal 2344).
using TFnZwWriteVirtualMemory = TFnNtWriteVirtualMemory;
[[nodiscard]] inline std::expected<TFnZwWriteVirtualMemory, NativeError> ResolveZwWriteVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwWriteVirtualMemory>(s_cache, ModuleNames::NtDll, "ZwWriteVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwWriteVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveZwWriteVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytes, numberOfBytesTransferred);
}

/// @brief `Zw*` export alias of `NtYieldExecution` (Build 10.0.26340.10032 ref SSN 0x46, ordinal 2345).
using TFnZwYieldExecution = TFnNtYieldExecution;
[[nodiscard]] inline std::expected<TFnZwYieldExecution, NativeError> ResolveZwYieldExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnZwYieldExecution>(s_cache, ModuleNames::NtDll, "ZwYieldExecution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeZwYieldExecution() noexcept
{
    const auto fn = ResolveZwYieldExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

} // namespace CbNt::Native
