#pragma once

/// @file NtAlpc.h
/// @brief ALPC and legacy LPC port, message, section, view, and security context system calls.
/// @note Contains 41 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAcceptConnectPort` (Build 10.0.26340.10032 ref SSN 0x2, stack args = 2).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param portContext [in,optional] Native type `PVOID`.
/// @param connectionRequest [in] Native type `PPORT_MESSAGE`.
/// @param acceptConnection [in] Native type `BOOLEAN`.
/// @param serverView [in,out,optional] Native type `PVOID`.
/// @param clientView [out,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_CID, STATUS_REQUEST_CANCELED).
/// @note Kernel stub: `ntoskrnl.exe!NtAcceptConnectPort` (0xA26720).
/// @note Ref SSN 0x2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAcceptConnectPort (0xA26720).
using TFnNtAcceptConnectPort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    void* portContext,
    PortMessage* connectionRequest,
    NtBoolean acceptConnection,
    void* serverView,
    void* clientView);
/// @brief Dynamically resolves `NtAcceptConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAcceptConnectPort, NativeError> ResolveNtAcceptConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAcceptConnectPort>(s_cache, ModuleNames::NtDll, "NtAcceptConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAcceptConnectPort(
    NtHandle* portHandle,
    void* portContext,
    PortMessage* connectionRequest,
    NtBoolean acceptConnection,
    void* serverView,
    void* clientView) noexcept
{
    const auto fn = ResolveNtAcceptConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portContext, connectionRequest, acceptConnection, serverView, clientView);
}

/// @brief Native NT system call `NtAlpcAcceptConnectPort` (Build 10.0.26340.10032 ref SSN 0x79, stack args = 5).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param connectionPortHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param portAttributes [in,optional] Native type `PVOID`.
/// @param portContext [in,optional] Native type `PVOID`.
/// @param connectionRequest [in] Native type `PPORT_MESSAGE`.
/// @param connectionMessageAttributes [in,out,optional] Native type `PVOID`.
/// @param acceptConnection [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcAcceptConnectPort` (0xA267A0).
/// @note Ref SSN 0x79 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcAcceptConnectPort (0xA267A0).
using TFnNtAlpcAcceptConnectPort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    NtHandle connectionPortHandle,
    std::uint32_t flags,
    ObjectAttributes* objectAttributes,
    void* portAttributes,
    void* portContext,
    PortMessage* connectionRequest,
    void* connectionMessageAttributes,
    NtBoolean acceptConnection);
/// @brief Dynamically resolves `NtAlpcAcceptConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcAcceptConnectPort, NativeError> ResolveNtAlpcAcceptConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcAcceptConnectPort>(s_cache, ModuleNames::NtDll, "NtAlpcAcceptConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcAcceptConnectPort(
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
    const auto fn = ResolveNtAlpcAcceptConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, connectionPortHandle, flags, objectAttributes, portAttributes, portContext, connectionRequest, connectionMessageAttributes, acceptConnection);
}

/// @brief Native NT system call `NtAlpcCancelMessage` (Build 10.0.26340.10032 ref SSN 0x7A, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param messageContext [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_CONTEXT_MISMATCH, STATUS_INVALID_PARAMETER, STATUS_MESSAGE_NOT_FOUND, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCancelMessage` (0x9EDC50).
/// @note Ref SSN 0x7A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCancelMessage (0x9EDC50).
using TFnNtAlpcCancelMessage = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, void* messageContext);
/// @brief Dynamically resolves `NtAlpcCancelMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCancelMessage, NativeError> ResolveNtAlpcCancelMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCancelMessage>(s_cache, ModuleNames::NtDll, "NtAlpcCancelMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCancelMessage(NtHandle portHandle, std::uint32_t flags, void* messageContext) noexcept
{
    const auto fn = ResolveNtAlpcCancelMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, messageContext);
}

/// @brief Native NT system call `NtAlpcConnectPort` (Build 10.0.26340.10032 ref SSN 0x7B, stack args = 7).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param portName [in] Native type `PUNICODE_STRING`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param portAttributes [in,optional] Native type `PVOID`.
/// @param flags [in] Native type `ULONG`.
/// @param requiredServerSid [in,optional] Native type `PSID`.
/// @param connectionMessage [in,out,optional] Native type `PPORT_MESSAGE`.
/// @param bufferLength [in,out,optional] Native type `PSIZE_T`.
/// @param outMessageAttributes [in,out,optional] Native type `PVOID`.
/// @param inMessageAttributes [in,out,optional] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcConnectPort` (0x936370).
/// @note Ref SSN 0x7B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcConnectPort (0x936370).
using TFnNtAlpcConnectPort = NtStatus(CBNT_NTAPI*)(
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
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtAlpcConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcConnectPort, NativeError> ResolveNtAlpcConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcConnectPort>(s_cache, ModuleNames::NtDll, "NtAlpcConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcConnectPort(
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
    const auto fn = ResolveNtAlpcConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, objectAttributes, portAttributes, flags, requiredServerSid, connectionMessage, bufferLength, outMessageAttributes, inMessageAttributes, timeout);
}

/// @brief Native NT system call `NtAlpcConnectPortEx` (Build 10.0.26340.10032 ref SSN 0x7C, stack args = 7).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param connectionPortObjectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param clientPortObjectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param portAttributes [in,optional] Native type `PVOID`.
/// @param flags [in] Native type `ULONG`.
/// @param serverSecurityRequirements [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param connectionMessage [in,out,optional] Native type `PPORT_MESSAGE`.
/// @param bufferLength [in,out,optional] Native type `PSIZE_T`.
/// @param outMessageAttributes [in,out,optional] Native type `PVOID`.
/// @param inMessageAttributes [in,out,optional] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcConnectPortEx` (0x9354E0).
/// @note Ref SSN 0x7C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcConnectPortEx (0x9354E0).
using TFnNtAlpcConnectPortEx = NtStatus(CBNT_NTAPI*)(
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
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtAlpcConnectPortEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcConnectPortEx, NativeError> ResolveNtAlpcConnectPortEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcConnectPortEx>(s_cache, ModuleNames::NtDll, "NtAlpcConnectPortEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcConnectPortEx(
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
    const auto fn = ResolveNtAlpcConnectPortEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, connectionPortObjectAttributes, clientPortObjectAttributes, portAttributes, flags, serverSecurityRequirements, connectionMessage, bufferLength, outMessageAttributes, inMessageAttributes, timeout);
}

/// @brief Native NT system call `NtAlpcCreatePort` (Build 10.0.26340.10032 ref SSN 0x7D, stack args = 0).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param portAttributes [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCreatePort` (0x9D7630).
/// @note Ref SSN 0x7D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCreatePort (0x9D7630).
using TFnNtAlpcCreatePort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    void* portAttributes);
/// @brief Dynamically resolves `NtAlpcCreatePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCreatePort, NativeError> ResolveNtAlpcCreatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCreatePort>(s_cache, ModuleNames::NtDll, "NtAlpcCreatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCreatePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    void* portAttributes) noexcept
{
    const auto fn = ResolveNtAlpcCreatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, portAttributes);
}

/// @brief Native NT system call `NtAlpcCreatePortSection` (Build 10.0.26340.10032 ref SSN 0x7E, stack args = 2).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param sectionHandle [in,optional] Native type `HANDLE`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param size [out] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCreatePortSection` (0x944400).
/// @note Ref SSN 0x7E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 3/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCreatePortSection (0x944400).
using TFnNtAlpcCreatePortSection = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    std::uint32_t flags,
    NtHandle sectionHandle,
    void* outputBuffer,
    std::uint64_t* outputValue64,
    SizeT* size);
/// @brief Dynamically resolves `NtAlpcCreatePortSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCreatePortSection, NativeError> ResolveNtAlpcCreatePortSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCreatePortSection>(s_cache, ModuleNames::NtDll, "NtAlpcCreatePortSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCreatePortSection(
    NtHandle portHandle,
    std::uint32_t flags,
    NtHandle sectionHandle,
    void* outputBuffer,
    std::uint64_t* outputValue64,
    SizeT* size) noexcept
{
    const auto fn = ResolveNtAlpcCreatePortSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, sectionHandle, outputBuffer, outputValue64, size);
}

/// @brief Native NT system call `NtAlpcCreateResourceReserve` (Build 10.0.26340.10032 ref SSN 0x7F, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param character [in,optional] Native type `CHAR`.
/// @param length [in] Native type `SIZE_T`.
/// @param outputValue [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCreateResourceReserve` (0x9EF780).
/// @note Ref SSN 0x7F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 2/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCreateResourceReserve (0x9EF780).
using TFnNtAlpcCreateResourceReserve = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    char character,
    SizeT length,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtAlpcCreateResourceReserve` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCreateResourceReserve, NativeError> ResolveNtAlpcCreateResourceReserve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCreateResourceReserve>(s_cache, ModuleNames::NtDll, "NtAlpcCreateResourceReserve");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCreateResourceReserve(
    NtHandle portHandle,
    char character,
    SizeT length,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtAlpcCreateResourceReserve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, character, length, outputValue);
}

/// @brief Native NT system call `NtAlpcCreateSectionView` (Build 10.0.26340.10032 ref SSN 0x80, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param viewAttributes [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCreateSectionView` (0x88C860).
/// @note Ref SSN 0x80 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCreateSectionView (0x88C860).
using TFnNtAlpcCreateSectionView = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, void* viewAttributes);
/// @brief Dynamically resolves `NtAlpcCreateSectionView` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCreateSectionView, NativeError> ResolveNtAlpcCreateSectionView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCreateSectionView>(s_cache, ModuleNames::NtDll, "NtAlpcCreateSectionView");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCreateSectionView(NtHandle portHandle, std::uint32_t flags, void* viewAttributes) noexcept
{
    const auto fn = ResolveNtAlpcCreateSectionView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, viewAttributes);
}

/// @brief Native NT system call `NtAlpcCreateSecurityContext` (Build 10.0.26340.10032 ref SSN 0x81, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param securityAttribute [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcCreateSecurityContext` (0x88B8B0).
/// @note Ref SSN 0x81 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcCreateSecurityContext (0x88B8B0).
using TFnNtAlpcCreateSecurityContext = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, void* securityAttribute);
/// @brief Dynamically resolves `NtAlpcCreateSecurityContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcCreateSecurityContext, NativeError> ResolveNtAlpcCreateSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcCreateSecurityContext>(s_cache, ModuleNames::NtDll, "NtAlpcCreateSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcCreateSecurityContext(NtHandle portHandle, std::uint32_t flags, void* securityAttribute) noexcept
{
    const auto fn = ResolveNtAlpcCreateSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, securityAttribute);
}

/// @brief Native NT system call `NtAlpcDeletePortSection` (Build 10.0.26340.10032 ref SSN 0x82, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param sectionHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_DELETE_PENDING, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcDeletePortSection` (0x88CC30).
/// @note Ref SSN 0x82 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcDeletePortSection (0x88CC30).
using TFnNtAlpcDeletePortSection = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, NtHandle sectionHandle);
/// @brief Dynamically resolves `NtAlpcDeletePortSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcDeletePortSection, NativeError> ResolveNtAlpcDeletePortSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcDeletePortSection>(s_cache, ModuleNames::NtDll, "NtAlpcDeletePortSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcDeletePortSection(NtHandle portHandle, std::uint32_t flags, NtHandle sectionHandle) noexcept
{
    const auto fn = ResolveNtAlpcDeletePortSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, sectionHandle);
}

/// @brief Native NT system call `NtAlpcDeleteResourceReserve` (Build 10.0.26340.10032 ref SSN 0x83, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param resourceId [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_DELETE_PENDING, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcDeleteResourceReserve` (0x88C760).
/// @note Ref SSN 0x83 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcDeleteResourceReserve (0x88C760).
using TFnNtAlpcDeleteResourceReserve = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, NtHandle resourceId);
/// @brief Dynamically resolves `NtAlpcDeleteResourceReserve` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcDeleteResourceReserve, NativeError> ResolveNtAlpcDeleteResourceReserve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcDeleteResourceReserve>(s_cache, ModuleNames::NtDll, "NtAlpcDeleteResourceReserve");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcDeleteResourceReserve(NtHandle portHandle, std::uint32_t flags, NtHandle resourceId) noexcept
{
    const auto fn = ResolveNtAlpcDeleteResourceReserve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, resourceId);
}

/// @brief Native NT system call `NtAlpcDeleteSectionView` (Build 10.0.26340.10032 ref SSN 0x84, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param viewBase [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_ADDRESS, STATUS_INVALID_PARAMETER, STATUS_RETRY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcDeleteSectionView` (0xA20000).
/// @note Ref SSN 0x84 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcDeleteSectionView (0xA20000).
using TFnNtAlpcDeleteSectionView = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, void* viewBase);
/// @brief Dynamically resolves `NtAlpcDeleteSectionView` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcDeleteSectionView, NativeError> ResolveNtAlpcDeleteSectionView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcDeleteSectionView>(s_cache, ModuleNames::NtDll, "NtAlpcDeleteSectionView");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcDeleteSectionView(NtHandle portHandle, std::uint32_t flags, void* viewBase) noexcept
{
    const auto fn = ResolveNtAlpcDeleteSectionView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, viewBase);
}

/// @brief Native NT system call `NtAlpcDeleteSecurityContext` (Build 10.0.26340.10032 ref SSN 0x85, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param contextHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_DELETE_PENDING, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcDeleteSecurityContext` (0x88B630).
/// @note Ref SSN 0x85 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcDeleteSecurityContext (0x88B630).
using TFnNtAlpcDeleteSecurityContext = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle);
/// @brief Dynamically resolves `NtAlpcDeleteSecurityContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcDeleteSecurityContext, NativeError> ResolveNtAlpcDeleteSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcDeleteSecurityContext>(s_cache, ModuleNames::NtDll, "NtAlpcDeleteSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcDeleteSecurityContext(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle) noexcept
{
    const auto fn = ResolveNtAlpcDeleteSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, contextHandle);
}

/// @brief Native NT system call `NtAlpcDisconnectPort` (Build 10.0.26340.10032 ref SSN 0x86, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcDisconnectPort` (0xA02360).
/// @note Ref SSN 0x86 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcDisconnectPort (0xA02360).
using TFnNtAlpcDisconnectPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtAlpcDisconnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcDisconnectPort, NativeError> ResolveNtAlpcDisconnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcDisconnectPort>(s_cache, ModuleNames::NtDll, "NtAlpcDisconnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcDisconnectPort(NtHandle portHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtAlpcDisconnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags);
}

/// @brief Native NT system call `NtAlpcImpersonateClientContainerOfPort` (Build 10.0.26340.10032 ref SSN 0x87, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in,out] Native type `PVOID`.
/// @param character [in,optional] Native type `CHAR`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcImpersonateClientContainerOfPort` (0x7533E0).
/// @note Ref SSN 0x87 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcImpersonateClientContainerOfPort (0x7533E0).
using TFnNtAlpcImpersonateClientContainerOfPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, void* portMessage, char character);
/// @brief Dynamically resolves `NtAlpcImpersonateClientContainerOfPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcImpersonateClientContainerOfPort, NativeError> ResolveNtAlpcImpersonateClientContainerOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcImpersonateClientContainerOfPort>(s_cache, ModuleNames::NtDll, "NtAlpcImpersonateClientContainerOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcImpersonateClientContainerOfPort(NtHandle portHandle, void* portMessage, char character) noexcept
{
    const auto fn = ResolveNtAlpcImpersonateClientContainerOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, character);
}

/// @brief Native NT system call `NtAlpcImpersonateClientOfPort` (Build 10.0.26340.10032 ref SSN 0x88, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param message [in,optional] Native type `PPORT_MESSAGE`.
/// @param flags [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_MESSAGE, STATUS_INVALID_PARAMETER, STATUS_OBJECTID_NOT_FOUND, STATUS_RESOURCE_IN_USE, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcImpersonateClientOfPort` (0x997EC0).
/// @note Ref SSN 0x88 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcImpersonateClientOfPort (0x997EC0).
using TFnNtAlpcImpersonateClientOfPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, PortMessage* message, void* flags);
/// @brief Dynamically resolves `NtAlpcImpersonateClientOfPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcImpersonateClientOfPort, NativeError> ResolveNtAlpcImpersonateClientOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcImpersonateClientOfPort>(s_cache, ModuleNames::NtDll, "NtAlpcImpersonateClientOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcImpersonateClientOfPort(NtHandle portHandle, PortMessage* message, void* flags) noexcept
{
    const auto fn = ResolveNtAlpcImpersonateClientOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, flags);
}

/// @brief Native NT system call `NtAlpcOpenSenderProcess` (Build 10.0.26340.10032 ref SSN 0x89, stack args = 2).
/// @param senderProcessHandle [out] Native type `PHANDLE`.
/// @param portHandle [in] Native type `HANDLE`.
/// @param inputBuffer [in] Native type `const void*`.
/// @param flags [in] Native type `ULONG`.
/// @param desiredAccess [in] Native type `ULONG_PTR`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_CID, STATUS_PORT_DISCONNECTED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcOpenSenderProcess` (0x9DF5B0).
/// @note Ref SSN 0x89 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 3/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcOpenSenderProcess (0x9DF5B0).
/// @note Win32 callers: `rpcrt4!I_RpcOpenClientProcess`
using TFnNtAlpcOpenSenderProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle* senderProcessHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    ULongPtr desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtAlpcOpenSenderProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcOpenSenderProcess, NativeError> ResolveNtAlpcOpenSenderProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcOpenSenderProcess>(s_cache, ModuleNames::NtDll, "NtAlpcOpenSenderProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcOpenSenderProcess(
    NtHandle* senderProcessHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    ULongPtr desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtAlpcOpenSenderProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(senderProcessHandle, portHandle, inputBuffer, flags, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtAlpcOpenSenderThread` (Build 10.0.26340.10032 ref SSN 0x8A, stack args = 2).
/// @param senderThreadHandle [out] Native type `PHANDLE`.
/// @param portHandle [in] Native type `HANDLE`.
/// @param inputBuffer [in] Native type `const void*`.
/// @param flags [in] Native type `ULONG`.
/// @param flags2 [in] Native type `ULONG`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcOpenSenderThread` (0x9B8D50).
/// @note Ref SSN 0x8A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 3/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcOpenSenderThread (0x9B8D50).
using TFnNtAlpcOpenSenderThread = NtStatus(CBNT_NTAPI*)(
    NtHandle* senderThreadHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    std::uint32_t flags2,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtAlpcOpenSenderThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcOpenSenderThread, NativeError> ResolveNtAlpcOpenSenderThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcOpenSenderThread>(s_cache, ModuleNames::NtDll, "NtAlpcOpenSenderThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcOpenSenderThread(
    NtHandle* senderThreadHandle,
    NtHandle portHandle,
    const void* inputBuffer,
    std::uint32_t flags,
    std::uint32_t flags2,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtAlpcOpenSenderThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(senderThreadHandle, portHandle, inputBuffer, flags, flags2, objectAttributes);
}

/// @brief Native NT system call `NtAlpcQueryInformation` (Build 10.0.26340.10032 ref SSN 0x8B, stack args = 1).
/// @param portHandle [in,optional] Native type `HANDLE`.
/// @param portInformationClass [in] Native type `ALPC_PORT_INFORMATION_CLASS`.
/// @param portInformation [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcQueryInformation` (0x901CE0).
/// @note Ref SSN 0x8B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcQueryInformation (0x901CE0).
using TFnNtAlpcQueryInformation = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtAlpcQueryInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcQueryInformation, NativeError> ResolveNtAlpcQueryInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcQueryInformation>(s_cache, ModuleNames::NtDll, "NtAlpcQueryInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcQueryInformation(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtAlpcQueryInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, length, returnLength);
}

/// @brief Native NT system call `NtAlpcQueryInformationMessage` (Build 10.0.26340.10032 ref SSN 0x8C, stack args = 2).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in] Native type `PPORT_MESSAGE`.
/// @param messageInformationClass [in] Native type `ALPC_MESSAGE_INFORMATION_CLASS`.
/// @param messageInformation [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_PENDING, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcQueryInformationMessage` (0x88CD90).
/// @note Ref SSN 0x8C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcQueryInformationMessage (0x88CD90).
using TFnNtAlpcQueryInformationMessage = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    PortMessage* portMessage,
    AlpcMessageInformationClass messageInformationClass,
    void* messageInformation,
    std::uint32_t length,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtAlpcQueryInformationMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcQueryInformationMessage, NativeError> ResolveNtAlpcQueryInformationMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcQueryInformationMessage>(s_cache, ModuleNames::NtDll, "NtAlpcQueryInformationMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcQueryInformationMessage(
    NtHandle portHandle,
    PortMessage* portMessage,
    AlpcMessageInformationClass messageInformationClass,
    void* messageInformation,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtAlpcQueryInformationMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, messageInformationClass, messageInformation, length, returnLength);
}

/// @brief Native NT system call `NtAlpcRevokeSecurityContext` (Build 10.0.26340.10032 ref SSN 0x8D, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param contextHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcRevokeSecurityContext` (0x753630).
/// @note Ref SSN 0x8D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcRevokeSecurityContext (0x753630).
using TFnNtAlpcRevokeSecurityContext = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle);
/// @brief Dynamically resolves `NtAlpcRevokeSecurityContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcRevokeSecurityContext, NativeError> ResolveNtAlpcRevokeSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcRevokeSecurityContext>(s_cache, ModuleNames::NtDll, "NtAlpcRevokeSecurityContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcRevokeSecurityContext(NtHandle portHandle, std::uint32_t flags, NtHandle contextHandle) noexcept
{
    const auto fn = ResolveNtAlpcRevokeSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, flags, contextHandle);
}

/// @brief Native NT system call `NtAlpcSendWaitReceivePort` (Build 10.0.26340.10032 ref SSN 0x8E, stack args = 4).
/// @param portHandle [in] Native type `HANDLE`.
/// @param kevent [in,out] Native type `PVOID`.
/// @param portMessage [in,out,optional] Native type `PVOID`.
/// @param alpcMessageAttributes [in,out] Native type `PVOID`.
/// @param portMessage2 [in,out,optional] Native type `PVOID`.
/// @param outputValue64 [in,out] Native type `PULONG64`.
/// @param alpcMessageAttributes2 [in,out] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_2, STATUS_LPC_RECEIVE_BUFFER_EXPECTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcSendWaitReceivePort` (0x982380).
/// @note Ref SSN 0x8E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 1/8 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcSendWaitReceivePort (0x982380).
using TFnNtAlpcSendWaitReceivePort = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    void* kevent,
    void* portMessage,
    void* alpcMessageAttributes,
    void* portMessage2,
    std::uint64_t* outputValue64,
    void* alpcMessageAttributes2,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtAlpcSendWaitReceivePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcSendWaitReceivePort, NativeError> ResolveNtAlpcSendWaitReceivePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcSendWaitReceivePort>(s_cache, ModuleNames::NtDll, "NtAlpcSendWaitReceivePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcSendWaitReceivePort(
    NtHandle portHandle,
    void* kevent,
    void* portMessage,
    void* alpcMessageAttributes,
    void* portMessage2,
    std::uint64_t* outputValue64,
    void* alpcMessageAttributes2,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtAlpcSendWaitReceivePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, kevent, portMessage, alpcMessageAttributes, portMessage2, outputValue64, alpcMessageAttributes2, timeout);
}

/// @brief Native NT system call `NtAlpcSetInformation` (Build 10.0.26340.10032 ref SSN 0x8F, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portInformationClass [in] Native type `ALPC_PORT_INFORMATION_CLASS`.
/// @param portInformation [in,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlpcSetInformation` (0xA27BE0).
/// @note Ref SSN 0x8F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlpcSetInformation (0xA27BE0).
using TFnNtAlpcSetInformation = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length);
/// @brief Dynamically resolves `NtAlpcSetInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlpcSetInformation, NativeError> ResolveNtAlpcSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlpcSetInformation>(s_cache, ModuleNames::NtDll, "NtAlpcSetInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlpcSetInformation(
    NtHandle portHandle,
    AlpcPortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t length) noexcept
{
    const auto fn = ResolveNtAlpcSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, length);
}

/// @brief Native NT system call `NtCompleteConnectPort` (Build 10.0.26340.10032 ref SSN 0xA2, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCompleteConnectPort` (0xA92890) [ICF-folded with `xHalGetInterruptTranslator`].
/// @note Ref SSN 0xA2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompleteConnectPort (0xA92890) [ICF-folded with xHalGetInterruptTranslator].
using TFnNtCompleteConnectPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `NtCompleteConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompleteConnectPort, NativeError> ResolveNtCompleteConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompleteConnectPort>(s_cache, ModuleNames::NtDll, "NtCompleteConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompleteConnectPort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveNtCompleteConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief Native NT system call `NtConnectPort` (Build 10.0.26340.10032 ref SSN 0xA4, stack args = 4).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param portName [out] Native type `PUNICODE_STRING`.
/// @param securityQos [in] Native type `PVOID`.
/// @param clientView [in,out,optional] Native type `PVOID`.
/// @param serverView [in,out,optional] Native type `PVOID`.
/// @param maxMessageLength [out,optional] Native type `PULONG`.
/// @param connectionInformation [in,out,optional] Native type `PVOID`.
/// @param connectionInformationLength [in,out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtConnectPort` (0x934480).
/// @note Ref SSN 0xA4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtConnectPort (0x934480).
using TFnNtConnectPort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    UnicodeString* portName,
    void* securityQos,
    void* clientView,
    void* serverView,
    std::uint32_t* maxMessageLength,
    void* connectionInformation,
    std::uint32_t* connectionInformationLength);
/// @brief Dynamically resolves `NtConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtConnectPort, NativeError> ResolveNtConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtConnectPort>(s_cache, ModuleNames::NtDll, "NtConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtConnectPort(
    NtHandle* portHandle,
    UnicodeString* portName,
    void* securityQos,
    void* clientView,
    void* serverView,
    std::uint32_t* maxMessageLength,
    void* connectionInformation,
    std::uint32_t* connectionInformationLength) noexcept
{
    const auto fn = ResolveNtConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, securityQos, clientView, serverView, maxMessageLength, connectionInformation, connectionInformationLength);
}

/// @brief Native NT system call `NtCreatePort` (Build 10.0.26340.10032 ref SSN 0xBE, stack args = 1).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param maxConnectionInfoLength [in] Native type `ULONG`.
/// @param maxMessageLength [in] Native type `ULONG`.
/// @param maxPoolUsage [in,optional] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreatePort` (0x753000).
/// @note Ref SSN 0xBE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreatePort (0x753000).
using TFnNtCreatePort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage);
/// @brief Dynamically resolves `NtCreatePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreatePort, NativeError> ResolveNtCreatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreatePort>(s_cache, ModuleNames::NtDll, "NtCreatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreatePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage) noexcept
{
    const auto fn = ResolveNtCreatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, maxConnectionInfoLength, maxMessageLength, maxPoolUsage);
}

/// @brief Native NT system call `NtCreateWaitablePort` (Build 10.0.26340.10032 ref SSN 0xD3, stack args = 1).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param maxConnectionInfoLength [in] Native type `ULONG`.
/// @param maxMessageLength [in] Native type `ULONG`.
/// @param maxPoolUsage [in,optional] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateWaitablePort` (0x753040).
/// @note Ref SSN 0xD3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateWaitablePort (0x753040).
using TFnNtCreateWaitablePort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage);
/// @brief Dynamically resolves `NtCreateWaitablePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateWaitablePort, NativeError> ResolveNtCreateWaitablePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateWaitablePort>(s_cache, ModuleNames::NtDll, "NtCreateWaitablePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateWaitablePort(
    NtHandle* portHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t maxConnectionInfoLength,
    std::uint32_t maxMessageLength,
    std::uint32_t maxPoolUsage) noexcept
{
    const auto fn = ResolveNtCreateWaitablePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, objectAttributes, maxConnectionInfoLength, maxMessageLength, maxPoolUsage);
}

/// @brief Native NT system call `NtImpersonateClientOfPort` (Build 10.0.26340.10032 ref SSN 0x1F, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param enabled [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_MESSAGE, STATUS_REPLY_MESSAGE_MISMATCH).
/// @note Kernel stub: `ntoskrnl.exe!NtImpersonateClientOfPort` (0x997E90).
/// @note Ref SSN 0x1F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtImpersonateClientOfPort (0x997E90).
using TFnNtImpersonateClientOfPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, NtBoolean enabled);
/// @brief Dynamically resolves `NtImpersonateClientOfPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtImpersonateClientOfPort, NativeError> ResolveNtImpersonateClientOfPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtImpersonateClientOfPort>(s_cache, ModuleNames::NtDll, "NtImpersonateClientOfPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtImpersonateClientOfPort(NtHandle portHandle, NtBoolean enabled) noexcept
{
    const auto fn = ResolveNtImpersonateClientOfPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, enabled);
}

/// @brief Native NT system call `NtListenPort` (Build 10.0.26340.10032 ref SSN 0x10D, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param outputFlag [in,out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtListenPort` (0x753080).
/// @note Ref SSN 0x10D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtListenPort (0x753080).
using TFnNtListenPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtListenPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtListenPort, NativeError> ResolveNtListenPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtListenPort>(s_cache, ModuleNames::NtDll, "NtListenPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtListenPort(NtHandle portHandle, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtListenPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputFlag);
}

/// @brief Native NT system call `NtQueryInformationPort` (Build 10.0.26340.10032 ref SSN 0x158, stack args = 1).
/// @param portHandle [in,optional] Native type `HANDLE`.
/// @param portInformationClass [in] Native type `PORT_INFORMATION_CLASS`.
/// @param portInformation [out] Native type `PVOID`.
/// @param portInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationPort` (0x7530E0).
/// @note Ref SSN 0x158 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationPort (0x7530E0).
using TFnNtQueryInformationPort = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    PortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t portInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationPort, NativeError> ResolveNtQueryInformationPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationPort>(s_cache, ModuleNames::NtDll, "NtQueryInformationPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationPort(
    NtHandle portHandle,
    PortInformationClass portInformationClass,
    void* portInformation,
    std::uint32_t portInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformationClass, portInformation, portInformationLength, returnLength);
}

/// @brief Native NT system call `NtReadRequestData` (Build 10.0.26340.10032 ref SSN 0x54, stack args = 2).
/// @param portHandle [in] Native type `HANDLE`.
/// @param message [in] Native type `PPORT_MESSAGE`.
/// @param dataEntryIndex [in] Native type `ULONG`.
/// @param buffer [out] Native type `PVOID`.
/// @param bufferSize [in] Native type `SIZE_T`.
/// @param numberOfBytesTransferred [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_SUPPORTED).
/// @note Kernel stub: `ntoskrnl.exe!NtReadRequestData` (0x7531B0) [ICF-folded with `NtWriteRequestData`].
/// @note Ref SSN 0x54 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadRequestData (0x7531B0) [ICF-folded with NtWriteRequestData].
using TFnNtReadRequestData = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred);
/// @brief Dynamically resolves `NtReadRequestData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadRequestData, NativeError> ResolveNtReadRequestData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadRequestData>(s_cache, ModuleNames::NtDll, "NtReadRequestData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadRequestData(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveNtReadRequestData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, dataEntryIndex, buffer, bufferSize, numberOfBytesTransferred);
}

/// @brief Native NT system call `NtReplyPort` (Build 10.0.26340.10032 ref SSN 0xC, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in,out] Native type `PPORT_MESSAGE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PORT_DISCONNECTED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReplyPort` (0x9621B0).
/// @note Ref SSN 0xC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplyPort (0x9621B0).
using TFnNtReplyPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, PortMessage* portMessage);
/// @brief Dynamically resolves `NtReplyPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplyPort, NativeError> ResolveNtReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplyPort>(s_cache, ModuleNames::NtDll, "NtReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplyPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveNtReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief Native NT system call `NtReplyWaitReceivePort` (Build 10.0.26340.10032 ref SSN 0xB, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param portMessage [in,out] Native type `PPORT_MESSAGE`.
/// @param outputFlag [in,out] Native type `PBOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtReplyWaitReceivePort` (0x961C40).
/// @note Ref SSN 0xB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 1/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplyWaitReceivePort (0x961C40).
using TFnNtReplyWaitReceivePort = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtReplyWaitReceivePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplyWaitReceivePort, NativeError> ResolveNtReplyWaitReceivePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplyWaitReceivePort>(s_cache, ModuleNames::NtDll, "NtReplyWaitReceivePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplyWaitReceivePort(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtReplyWaitReceivePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputValue64, portMessage, outputFlag);
}

/// @brief Native NT system call `NtReplyWaitReceivePortEx` (Build 10.0.26340.10032 ref SSN 0x2B, stack args = 1).
/// @param portHandle [in] Native type `HANDLE`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param portMessage [in,out,optional] Native type `PPORT_MESSAGE`.
/// @param outputFlag [out] Native type `PBOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_PORT_DISCONNECTED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReplyWaitReceivePortEx` (0x961C60).
/// @note Ref SSN 0x2B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 3/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplyWaitReceivePortEx (0x961C60).
using TFnNtReplyWaitReceivePortEx = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtReplyWaitReceivePortEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplyWaitReceivePortEx, NativeError> ResolveNtReplyWaitReceivePortEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplyWaitReceivePortEx>(s_cache, ModuleNames::NtDll, "NtReplyWaitReceivePortEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplyWaitReceivePortEx(
    NtHandle portHandle,
    std::uint64_t* outputValue64,
    PortMessage* portMessage,
    NtBoolean* outputFlag,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtReplyWaitReceivePortEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputValue64, portMessage, outputFlag, timeout);
}

/// @brief Native NT system call `NtReplyWaitReplyPort` (Build 10.0.26340.10032 ref SSN 0x186, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in,out] Native type `PPORT_MESSAGE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_LPC_REPLY_LOST, STATUS_MESSAGE_LOST, STATUS_PORT_DISCONNECTED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReplyWaitReplyPort` (0x7531E0).
/// @note Ref SSN 0x186 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplyWaitReplyPort (0x7531E0).
using TFnNtReplyWaitReplyPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, PortMessage* portMessage);
/// @brief Dynamically resolves `NtReplyWaitReplyPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplyWaitReplyPort, NativeError> ResolveNtReplyWaitReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplyWaitReplyPort>(s_cache, ModuleNames::NtDll, "NtReplyWaitReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplyWaitReplyPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveNtReplyWaitReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief Native NT system call `NtRequestPort` (Build 10.0.26340.10032 ref SSN 0x187, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in,out] Native type `PPORT_MESSAGE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRequestPort` (0x9627E0).
/// @note Ref SSN 0x187 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRequestPort (0x9627E0).
using TFnNtRequestPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, PortMessage* portMessage);
/// @brief Dynamically resolves `NtRequestPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRequestPort, NativeError> ResolveNtRequestPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRequestPort>(s_cache, ModuleNames::NtDll, "NtRequestPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRequestPort(NtHandle portHandle, PortMessage* portMessage) noexcept
{
    const auto fn = ResolveNtRequestPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage);
}

/// @brief Native NT system call `NtRequestWaitReplyPort` (Build 10.0.26340.10032 ref SSN 0x22, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @param portMessage [in,out] Native type `PPORT_MESSAGE`.
/// @param outputFlag [in,out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_LPC_REPLY_LOST, STATUS_MESSAGE_LOST, STATUS_PORT_DISCONNECTED, STATUS_REQUEST_CANCELED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRequestWaitReplyPort` (0xA202A0).
/// @note Ref SSN 0x22 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRequestWaitReplyPort (0xA202A0).
using TFnNtRequestWaitReplyPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, PortMessage* portMessage, NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtRequestWaitReplyPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRequestWaitReplyPort, NativeError> ResolveNtRequestWaitReplyPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRequestWaitReplyPort>(s_cache, ModuleNames::NtDll, "NtRequestWaitReplyPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRequestWaitReplyPort(NtHandle portHandle, PortMessage* portMessage, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtRequestWaitReplyPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portMessage, outputFlag);
}

/// @brief Native NT system call `NtSecureConnectPort` (Build 10.0.26340.10032 ref SSN 0x195, stack args = 5).
/// @param portHandle [out] Native type `PHANDLE`.
/// @param portName [out] Native type `PUNICODE_STRING`.
/// @param securityQos [in,optional] Native type `PVOID`.
/// @param clientView [in,out,optional] Native type `PVOID`.
/// @param requiredServerSid [in,optional] Native type `PSID`.
/// @param serverView [in,out,optional] Native type `PVOID`.
/// @param maxMessageLength [out,optional] Native type `PULONG`.
/// @param connectionInformation [in,out,optional] Native type `PVOID`.
/// @param connectionInformationLength [in,out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSecureConnectPort` (0x934D30).
/// @note Ref SSN 0x195 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSecureConnectPort (0x934D30).
using TFnNtSecureConnectPort = NtStatus(CBNT_NTAPI*)(
    NtHandle* portHandle,
    UnicodeString* portName,
    void* securityQos,
    void* clientView,
    void* requiredServerSid,
    void* serverView,
    std::uint32_t* maxMessageLength,
    void* connectionInformation,
    std::uint32_t* connectionInformationLength);
/// @brief Dynamically resolves `NtSecureConnectPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSecureConnectPort, NativeError> ResolveNtSecureConnectPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSecureConnectPort>(s_cache, ModuleNames::NtDll, "NtSecureConnectPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSecureConnectPort(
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
    const auto fn = ResolveNtSecureConnectPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portName, securityQos, clientView, requiredServerSid, serverView, maxMessageLength, connectionInformation, connectionInformationLength);
}

/// @brief Native NT system call `NtSetDefaultHardErrorPort` (Build 10.0.26340.10032 ref SSN 0x19D, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtSetDefaultHardErrorPort` (0x7D91C0).
/// @note Ref SSN 0x19D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetDefaultHardErrorPort (0x7D91C0).
using TFnNtSetDefaultHardErrorPort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `NtSetDefaultHardErrorPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetDefaultHardErrorPort, NativeError> ResolveNtSetDefaultHardErrorPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetDefaultHardErrorPort>(s_cache, ModuleNames::NtDll, "NtSetDefaultHardErrorPort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetDefaultHardErrorPort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveNtSetDefaultHardErrorPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief Native NT system call `NtWriteRequestData` (Build 10.0.26340.10032 ref SSN 0x57, stack args = 2).
/// @param portHandle [in] Native type `HANDLE`.
/// @param message [in] Native type `PPORT_MESSAGE`.
/// @param dataEntryIndex [in] Native type `ULONG`.
/// @param buffer [in] Native type `PVOID`.
/// @param bufferSize [in] Native type `SIZE_T`.
/// @param numberOfBytesTransferred [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_SUPPORTED).
/// @note Kernel stub: `ntoskrnl.exe!NtWriteRequestData` (0x7531B0).
/// @note Ref SSN 0x57 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWriteRequestData (0x7531B0).
using TFnNtWriteRequestData = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred);
/// @brief Dynamically resolves `NtWriteRequestData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWriteRequestData, NativeError> ResolveNtWriteRequestData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWriteRequestData>(s_cache, ModuleNames::NtDll, "NtWriteRequestData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWriteRequestData(
    NtHandle portHandle,
    PortMessage* message,
    std::uint32_t dataEntryIndex,
    void* buffer,
    SizeT bufferSize,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveNtWriteRequestData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, message, dataEntryIndex, buffer, bufferSize, numberOfBytesTransferred);
}

} // namespace CbNt::Native
