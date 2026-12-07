#pragma once

/// @file NtIo.h
/// @brief File, device, pipe, mailslot, I/O completion port, and IoRing system calls.
/// @note Contains 46 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtCancelIoFile` (Build 10.0.26340.10032 ref SSN 0x5D, stack args = 0).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCancelIoFile` (0x9DCE60).
/// @note Ref SSN 0x5D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelIoFile (0x9DCE60).
/// @note Win32 callers: `kernelbase!CancelIo`
using TFnNtCancelIoFile = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, IoStatusBlock* ioStatusBlock);
/// @brief Dynamically resolves `NtCancelIoFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelIoFile, NativeError> ResolveNtCancelIoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelIoFile>(s_cache, ModuleNames::NtDll, "NtCancelIoFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelIoFile(NtHandle fileHandle, IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveNtCancelIoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock);
}

/// @brief Native NT system call `NtCancelIoFileEx` (Build 10.0.26340.10032 ref SSN 0x94, stack args = 0).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioRequestToCancel [in,optional] Native type `PIO_STATUS_BLOCK`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCancelIoFileEx` (0xA336D0).
/// @note Ref SSN 0x94 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelIoFileEx (0xA336D0).
/// @note Win32 callers: `kernelbase!CancelIoEx`
using TFnNtCancelIoFileEx = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock);
/// @brief Dynamically resolves `NtCancelIoFileEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelIoFileEx, NativeError> ResolveNtCancelIoFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelIoFileEx>(s_cache, ModuleNames::NtDll, "NtCancelIoFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelIoFileEx(
    NtHandle fileHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveNtCancelIoFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioRequestToCancel, ioStatusBlock);
}

/// @brief Native NT system call `NtCancelSynchronousIoFile` (Build 10.0.26340.10032 ref SSN 0x95, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param ioRequestToCancel [in,optional] Native type `PIO_STATUS_BLOCK`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCancelSynchronousIoFile` (0xAB28B0).
/// @note Ref SSN 0x95 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelSynchronousIoFile (0xAB28B0).
/// @note Win32 callers: `kernelbase!CancelSynchronousIo`
using TFnNtCancelSynchronousIoFile = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock);
/// @brief Dynamically resolves `NtCancelSynchronousIoFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelSynchronousIoFile, NativeError> ResolveNtCancelSynchronousIoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelSynchronousIoFile>(s_cache, ModuleNames::NtDll, "NtCancelSynchronousIoFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelSynchronousIoFile(
    NtHandle threadHandle,
    IoStatusBlock* ioRequestToCancel,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveNtCancelSynchronousIoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, ioRequestToCancel, ioStatusBlock);
}

/// @brief Native NT system call `NtCopyFileChunk` (Build 10.0.26340.10032 ref SSN 0xA7, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param fileHandle2 [in] Native type `HANDLE`.
/// @param eventHandle [in,optional] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @param newFileName [in] Native type `PCWSTR`.
/// @param existingFileName [in] Native type `PCWSTR`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @param userBuffer2 [in,out] Native type `PVOID`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_FILE_HANDLE_REVOKED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PENDING, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCopyFileChunk` (0xAA9280).
/// @note Ref SSN 0xA7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 1/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCopyFileChunk (0xAA9280).
/// @note Win32 callers: `kernelbase!BasepCopyFileExW`
using TFnNtCopyFileChunk = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle fileHandle2,
    NtHandle eventHandle,
    IoStatusBlock* ioStatusBlock,
    SizeT numberOfBytes,
    const wchar_t* newFileName,
    const wchar_t* existingFileName,
    void* userBuffer,
    void* userBuffer2,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCopyFileChunk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCopyFileChunk, NativeError> ResolveNtCopyFileChunk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCopyFileChunk>(s_cache, ModuleNames::NtDll, "NtCopyFileChunk");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCopyFileChunk(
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
    const auto fn = ResolveNtCopyFileChunk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, fileHandle2, eventHandle, ioStatusBlock, numberOfBytes, newFileName, existingFileName, userBuffer, userBuffer2, flags);
}

/// @brief Native NT system call `NtCreateFile` (Build 10.0.26340.10032 ref SSN 0x55, stack args = 7).
/// @param fileHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param allocationSize [in,optional] Native type `PLARGE_INTEGER`.
/// @param fileAttributes [in] Native type `ULONG`.
/// @param shareAccess [in] Native type `ULONG`.
/// @param createDisposition [in] Native type `ULONG`.
/// @param createOptions [in] Native type `ULONG`.
/// @param eaBuffer [in,optional] Native type `PVOID`.
/// @param eaLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_OBJECT_NAME_NOT_FOUND, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateFile` (0x8DEC30).
/// @note Ref SSN 0x55 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=7, SysWOW64 ret=44B, ntoskrnl!NtCreateFile (0x8DEC30).
/// @note Win32 callers: `cfgmgr32!CMP_Register_Notification`, `cfgmgr32!SwDeviceCreate`, `fltlib!FilterConnectCommunicationPort`, `kernelbase!BasepCopyFileExW`, `kernelbase!Beep`, `kernelbase!CreateConsoleScreenBuffer`
using TFnNtCreateFile = NtStatus(CBNT_NTAPI*)(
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
    std::uint32_t eaLength);
/// @brief Dynamically resolves `NtCreateFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateFile, NativeError> ResolveNtCreateFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateFile>(s_cache, ModuleNames::NtDll, "NtCreateFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateFile(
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
    const auto fn = ResolveNtCreateFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, allocationSize, fileAttributes, shareAccess, createDisposition, createOptions, eaBuffer, eaLength);
}

/// @brief Native NT system call `NtCreateIoCompletion` (Build 10.0.26340.10032 ref SSN 0xB2, stack args = 0).
/// @param ioCompletionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param numberOfConcurrentThreads [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateIoCompletion` (0xA1EC80).
/// @note Ref SSN 0xB2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateIoCompletion (0xA1EC80).
/// @note Win32 callers: `kernelbase!CreateIoCompletionPort`
using TFnNtCreateIoCompletion = NtStatus(CBNT_NTAPI*)(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t numberOfConcurrentThreads);
/// @brief Dynamically resolves `NtCreateIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateIoCompletion, NativeError> ResolveNtCreateIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateIoCompletion>(s_cache, ModuleNames::NtDll, "NtCreateIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateIoCompletion(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t numberOfConcurrentThreads) noexcept
{
    const auto fn = ResolveNtCreateIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, desiredAccess, objectAttributes, numberOfConcurrentThreads);
}

/// @brief Native NT system call `NtCreateIoRing` (Build 10.0.26340.10032 ref SSN 0xB3, stack args = 1).
/// @param ioRingHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param inputBlock16 [in] Native type `const void*`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER_2, STATUS_IORING_COMPLETION_QUEUE_TOO_BIG, STATUS_IORING_REQUIRED_FLAG_NOT_SUPPORTED, STATUS_IORING_SUBMISSION_QUEUE_TOO_BIG, STATUS_IORING_VERSION_NOT_SUPPORTED).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateIoRing` (0x727490).
/// @note Ref SSN 0xB3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 4/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateIoRing (0x727490).
using TFnNtCreateIoRing = NtStatus(CBNT_NTAPI*)(
    NtHandle* ioRingHandle,
    AccessMask desiredAccess,
    const void* inputBlock16,
    std::uint32_t outputBufferLength,
    void* outputBuffer);
/// @brief Dynamically resolves `NtCreateIoRing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateIoRing, NativeError> ResolveNtCreateIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateIoRing>(s_cache, ModuleNames::NtDll, "NtCreateIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateIoRing(
    NtHandle* ioRingHandle,
    AccessMask desiredAccess,
    const void* inputBlock16,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtCreateIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, desiredAccess, inputBlock16, outputBufferLength, outputBuffer);
}

/// @brief Native NT system call `NtCreateMailslotFile` (Build 10.0.26340.10032 ref SSN 0xB9, stack args = 4).
/// @param fileHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param createOptions [in] Native type `ULONG`.
/// @param mailslotQuota [in] Native type `ULONG`.
/// @param maximumMessageSize [in] Native type `ULONG`.
/// @param readTimeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateMailslotFile` (0xA8F700).
/// @note Ref SSN 0xB9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateMailslotFile (0xA8F700).
/// @note Win32 callers: `kernel32!CreateMailslotW`
using TFnNtCreateMailslotFile = NtStatus(CBNT_NTAPI*)(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t createOptions,
    std::uint32_t mailslotQuota,
    std::uint32_t maximumMessageSize,
    LARGE_INTEGER* readTimeout);
/// @brief Dynamically resolves `NtCreateMailslotFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateMailslotFile, NativeError> ResolveNtCreateMailslotFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateMailslotFile>(s_cache, ModuleNames::NtDll, "NtCreateMailslotFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateMailslotFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t createOptions,
    std::uint32_t mailslotQuota,
    std::uint32_t maximumMessageSize,
    LARGE_INTEGER* readTimeout) noexcept
{
    const auto fn = ResolveNtCreateMailslotFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, createOptions, mailslotQuota, maximumMessageSize, readTimeout);
}

/// @brief Native NT system call `NtCreateNamedPipeFile` (Build 10.0.26340.10032 ref SSN 0xBB, stack args = 10).
/// @param fileHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param ioStatusBlock [out,optional] Native type `PVOID*`.
/// @param shareAccess [in] Native type `ULONG_PTR`.
/// @param createDisposition [in] Native type `ULONG_PTR`.
/// @param createOptions [in] Native type `ULONG_PTR`.
/// @param namedPipeType [in] Native type `ULONG_PTR`.
/// @param readMode [in] Native type `ULONG_PTR`.
/// @param completionMode [in] Native type `ULONG_PTR`.
/// @param maximumInstances [in] Native type `ULONG_PTR`.
/// @param inboundQuota [in] Native type `ULONG_PTR`.
/// @param outboundQuota [in] Native type `ULONG_PTR`.
/// @param defaultTimeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateNamedPipeFile` (0xA2E9E0).
/// @note Ref SSN 0xBB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=10`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=10, SysWOW64 ret=56B, 4/14 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateNamedPipeFile (0xA2E9E0).
/// @note Win32 callers: `kernelbase!CreateNamedPipeW`, `kernelbase!CreatePipe`
using TFnNtCreateNamedPipeFile = NtStatus(CBNT_NTAPI*)(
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
    LARGE_INTEGER* defaultTimeout);
/// @brief Dynamically resolves `NtCreateNamedPipeFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateNamedPipeFile, NativeError> ResolveNtCreateNamedPipeFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateNamedPipeFile>(s_cache, ModuleNames::NtDll, "NtCreateNamedPipeFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateNamedPipeFile(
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
    const auto fn = ResolveNtCreateNamedPipeFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, shareAccess, createDisposition, createOptions, namedPipeType, readMode, completionMode, maximumInstances, inboundQuota, outboundQuota, defaultTimeout);
}

/// @brief Native NT system call `NtCreatePagingFile` (Build 10.0.26340.10032 ref SSN 0xBC, stack args = 0).
/// @param pageFileName [in] Native type `PUNICODE_STRING`.
/// @param minimumSize [in] Native type `PLARGE_INTEGER`.
/// @param maximumSize [in] Native type `PLARGE_INTEGER`.
/// @param priority [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreatePagingFile` (0x809A30).
/// @note Ref SSN 0xBC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreatePagingFile (0x809A30).
using TFnNtCreatePagingFile = NtStatus(CBNT_NTAPI*)(
    UnicodeString* pageFileName,
    LARGE_INTEGER* minimumSize,
    LARGE_INTEGER* maximumSize,
    std::uint32_t priority);
/// @brief Dynamically resolves `NtCreatePagingFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreatePagingFile, NativeError> ResolveNtCreatePagingFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreatePagingFile>(s_cache, ModuleNames::NtDll, "NtCreatePagingFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreatePagingFile(
    UnicodeString* pageFileName,
    LARGE_INTEGER* minimumSize,
    LARGE_INTEGER* maximumSize,
    std::uint32_t priority) noexcept
{
    const auto fn = ResolveNtCreatePagingFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pageFileName, minimumSize, maximumSize, priority);
}

/// @brief Native NT system call `NtDeleteFile` (Build 10.0.26340.10032 ref SSN 0xDB, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteFile` (0xA926C0).
/// @note Ref SSN 0xDB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteFile (0xA926C0).
using TFnNtDeleteFile = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtDeleteFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteFile, NativeError> ResolveNtDeleteFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteFile>(s_cache, ModuleNames::NtDll, "NtDeleteFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteFile(ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtDeleteFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes);
}

/// @brief Native NT system call `NtDeviceIoControlFile` (Build 10.0.26340.10032 ref SSN 0x7, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PIO_APC_ROUTINE`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param ioControlCode [in] Native type `ULONG`.
/// @param inputBuffer [in,optional] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtDeviceIoControlFile` (0x8DCEC0).
/// @note Ref SSN 0x7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=6, SysWOW64 ret=40B, ntoskrnl!NtDeviceIoControlFile (0x8DCEC0).
/// @note Win32 callers: `bcrypt!BCryptResolveProviders`, `kernelbase!Beep`, `kernelbase!ClearCommBreak`, `kernelbase!ClearCommError`, `kernelbase!DeviceIoControl`, `kernelbase!EscapeCommFunction`
using TFnNtDeviceIoControlFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t ioControlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtDeviceIoControlFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeviceIoControlFile, NativeError> ResolveNtDeviceIoControlFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeviceIoControlFile>(s_cache, ModuleNames::NtDll, "NtDeviceIoControlFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeviceIoControlFile(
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
    const auto fn = ResolveNtDeviceIoControlFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, ioControlCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief Native NT system call `NtFlushBuffersFile` (Build 10.0.26340.10032 ref SSN 0x4B, stack args = 0).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtFlushBuffersFile` (0x9FBA60).
/// @note Ref SSN 0x4B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushBuffersFile (0x9FBA60).
/// @note Win32 callers: `kernelbase!FlushFileBuffers`
using TFnNtFlushBuffersFile = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, IoStatusBlock* ioStatusBlock);
/// @brief Dynamically resolves `NtFlushBuffersFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushBuffersFile, NativeError> ResolveNtFlushBuffersFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushBuffersFile>(s_cache, ModuleNames::NtDll, "NtFlushBuffersFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushBuffersFile(NtHandle fileHandle, IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveNtFlushBuffersFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock);
}

/// @brief Native NT system call `NtFlushBuffersFileEx` (Build 10.0.26340.10032 ref SSN 0xEF, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param parameters [in,optional] Native type `PVOID`.
/// @param parametersSize [in] Native type `ULONG`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFlushBuffersFileEx` (0x9FBA90).
/// @note Ref SSN 0xEF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushBuffersFileEx (0x9FBA90).
using TFnNtFlushBuffersFileEx = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    std::uint32_t flags,
    void* parameters,
    std::uint32_t parametersSize,
    IoStatusBlock* ioStatusBlock);
/// @brief Dynamically resolves `NtFlushBuffersFileEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushBuffersFileEx, NativeError> ResolveNtFlushBuffersFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushBuffersFileEx>(s_cache, ModuleNames::NtDll, "NtFlushBuffersFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushBuffersFileEx(
    NtHandle fileHandle,
    std::uint32_t flags,
    void* parameters,
    std::uint32_t parametersSize,
    IoStatusBlock* ioStatusBlock) noexcept
{
    const auto fn = ResolveNtFlushBuffersFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, flags, parameters, parametersSize, ioStatusBlock);
}

/// @brief Native NT system call `NtFsControlFile` (Build 10.0.26340.10032 ref SSN 0x39, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fsControlCode [in] Native type `ULONG`.
/// @param inputBuffer [in,optional] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtFsControlFile` (0x8DCE50).
/// @note Ref SSN 0x39 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFsControlFile (0x8DCE50).
/// @note Win32 callers: `kernelbase!BasepCopyFileExW`, `kernelbase!ConnectNamedPipe`, `kernelbase!CreateDirectoryExW`, `kernelbase!CreateSymbolicLinkW`, `kernelbase!DeviceIoControl`, `kernelbase!DisconnectNamedPipe`
using TFnNtFsControlFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t fsControlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtFsControlFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFsControlFile, NativeError> ResolveNtFsControlFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFsControlFile>(s_cache, ModuleNames::NtDll, "NtFsControlFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFsControlFile(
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
    const auto fn = ResolveNtFsControlFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fsControlCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief Native NT system call `NtLockFile` (Build 10.0.26340.10032 ref SSN 0x114, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param byteOffset [in] Native type `PLARGE_INTEGER`.
/// @param length [in] Native type `PLARGE_INTEGER`.
/// @param key [in] Native type `ULONG`.
/// @param failImmediately [in] Native type `BOOLEAN`.
/// @param exclusiveLock [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtLockFile` (0x9C5E60).
/// @note Ref SSN 0x114 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLockFile (0x9C5E60).
/// @note Win32 callers: `kernelbase!LockFile`, `kernelbase!LockFileEx`
using TFnNtLockFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* byteOffset,
    LARGE_INTEGER* length,
    std::uint32_t key,
    NtBoolean failImmediately,
    NtBoolean exclusiveLock);
/// @brief Dynamically resolves `NtLockFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLockFile, NativeError> ResolveNtLockFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLockFile>(s_cache, ModuleNames::NtDll, "NtLockFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLockFile(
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
    const auto fn = ResolveNtLockFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, byteOffset, length, key, failImmediately, exclusiveLock);
}

/// @brief Native NT system call `NtNotifyChangeDirectoryFile` (Build 10.0.26340.10032 ref SSN 0x122, stack args = 5).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param buffer [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param completionFilter [in] Native type `ULONG`.
/// @param watchTree [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtNotifyChangeDirectoryFile` (0xA08E10).
/// @note Ref SSN 0x122 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtNotifyChangeDirectoryFile (0xA08E10).
/// @note Win32 callers: `kernelbase!FindFirstChangeNotificationW`, `kernelbase!FindNextChangeNotification`
using TFnNtNotifyChangeDirectoryFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    std::uint32_t completionFilter,
    NtBoolean watchTree);
/// @brief Dynamically resolves `NtNotifyChangeDirectoryFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyChangeDirectoryFile, NativeError> ResolveNtNotifyChangeDirectoryFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyChangeDirectoryFile>(s_cache, ModuleNames::NtDll, "NtNotifyChangeDirectoryFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtNotifyChangeDirectoryFile(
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
    const auto fn = ResolveNtNotifyChangeDirectoryFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, completionFilter, watchTree);
}

/// @brief Native NT system call `NtNotifyChangeDirectoryFileEx` (Build 10.0.26340.10032 ref SSN 0x123, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param buffer [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param completionFilter [in] Native type `ULONG`.
/// @param watchTree [in] Native type `BOOLEAN`.
/// @param directoryNotifyInformationClass [in] Native type `DIRECTORY_NOTIFY_INFORMATION_CLASS`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtNotifyChangeDirectoryFileEx` (0xA08E70).
/// @note Ref SSN 0x123 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtNotifyChangeDirectoryFileEx (0xA08E70).
/// @note Win32 callers: `kernelbase!ReadDirectoryChangesExW`, `kernelbase!ReadDirectoryChangesW`
using TFnNtNotifyChangeDirectoryFileEx = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    std::uint32_t completionFilter,
    NtBoolean watchTree,
    DirectoryNotifyInformationClass directoryNotifyInformationClass);
/// @brief Dynamically resolves `NtNotifyChangeDirectoryFileEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyChangeDirectoryFileEx, NativeError> ResolveNtNotifyChangeDirectoryFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyChangeDirectoryFileEx>(s_cache, ModuleNames::NtDll, "NtNotifyChangeDirectoryFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtNotifyChangeDirectoryFileEx(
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
    const auto fn = ResolveNtNotifyChangeDirectoryFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, completionFilter, watchTree, directoryNotifyInformationClass);
}

/// @brief Native NT system call `NtOpenFile` (Build 10.0.26340.10032 ref SSN 0x33, stack args = 2).
/// @param fileHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param shareAccess [in] Native type `ULONG`.
/// @param openOptions [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenFile` (0x8DEBC0).
/// @note Ref SSN 0x33 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=2, SysWOW64 ret=24B, ntoskrnl!NtOpenFile (0x8DEBC0).
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `kernel32!SetVolumeLabelW`, `kernelbase!BasepNotifyTrackingService`, `kernelbase!CreateDirectoryExW`, `kernelbase!CreateHardLinkW`, `kernelbase!CreatePipe`
using TFnNtOpenFile = NtStatus(CBNT_NTAPI*)(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t shareAccess,
    std::uint32_t openOptions);
/// @brief Dynamically resolves `NtOpenFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenFile, NativeError> ResolveNtOpenFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenFile>(s_cache, ModuleNames::NtDll, "NtOpenFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenFile(
    NtHandle* fileHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t shareAccess,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveNtOpenFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, desiredAccess, objectAttributes, ioStatusBlock, shareAccess, openOptions);
}

/// @brief Native NT system call `NtOpenIoCompletion` (Build 10.0.26340.10032 ref SSN 0x12A, stack args = 0).
/// @param ioCompletionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenIoCompletion` (0x725470).
/// @note Ref SSN 0x12A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenIoCompletion (0x725470).
using TFnNtOpenIoCompletion = NtStatus(CBNT_NTAPI*)(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenIoCompletion, NativeError> ResolveNtOpenIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenIoCompletion>(s_cache, ModuleNames::NtDll, "NtOpenIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenIoCompletion(
    NtHandle* ioCompletionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtQueryAttributesFile` (Build 10.0.26340.10032 ref SSN 0x3D, stack args = 0).
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param fileInformation [out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryAttributesFile` (0x8795E0).
/// @note Ref SSN 0x3D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryAttributesFile (0x8795E0).
/// @note Win32 callers: `kernelbase!GetFileAttributesW`
using TFnNtQueryAttributesFile = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes, void* fileInformation);
/// @brief Dynamically resolves `NtQueryAttributesFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryAttributesFile, NativeError> ResolveNtQueryAttributesFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryAttributesFile>(s_cache, ModuleNames::NtDll, "NtQueryAttributesFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryAttributesFile(ObjectAttributes* objectAttributes, void* fileInformation) noexcept
{
    const auto fn = ResolveNtQueryAttributesFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, fileInformation);
}

/// @brief Native NT system call `NtQueryDirectoryFile` (Build 10.0.26340.10032 ref SSN 0x35, stack args = 7).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fileInformationClass [in] Native type `FILE_INFORMATION_CLASS`.
/// @param returnSingleEntry [in] Native type `BOOLEAN`.
/// @param fileName [in,optional] Native type `PUNICODE_STRING`.
/// @param restartScan [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDirectoryFile` (0x8910C0).
/// @note Ref SSN 0x35 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDirectoryFile (0x8910C0).
/// @note Win32 callers: `kernelbase!GetFileInformationByHandleEx`, `ws2_32!WahNotifyAllProcesses`
using TFnNtQueryDirectoryFile = NtStatus(CBNT_NTAPI*)(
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
    NtBoolean restartScan);
/// @brief Dynamically resolves `NtQueryDirectoryFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDirectoryFile, NativeError> ResolveNtQueryDirectoryFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDirectoryFile>(s_cache, ModuleNames::NtDll, "NtQueryDirectoryFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDirectoryFile(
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
    const auto fn = ResolveNtQueryDirectoryFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInformation, length, fileInformationClass, returnSingleEntry, fileName, restartScan);
}

/// @brief Native NT system call `NtQueryDirectoryFileEx` (Build 10.0.26340.10032 ref SSN 0x14E, stack args = 6).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fileInformationClass [in] Native type `FILE_INFORMATION_CLASS`.
/// @param queryFlags [in] Native type `ULONG`.
/// @param fileName [in,optional] Native type `PUNICODE_STRING`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDirectoryFileEx` (0x8911C0).
/// @note Ref SSN 0x14E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDirectoryFileEx (0x8911C0).
/// @note Win32 callers: `kernelbase!FindNextFileW`
using TFnNtQueryDirectoryFileEx = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass,
    std::uint32_t queryFlags,
    UnicodeString* fileName);
/// @brief Dynamically resolves `NtQueryDirectoryFileEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDirectoryFileEx, NativeError> ResolveNtQueryDirectoryFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDirectoryFileEx>(s_cache, ModuleNames::NtDll, "NtQueryDirectoryFileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDirectoryFileEx(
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
    const auto fn = ResolveNtQueryDirectoryFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInformation, length, fileInformationClass, queryFlags, fileName);
}

/// @brief Native NT system call `NtQueryEaFile` (Build 10.0.26340.10032 ref SSN 0x151, stack args = 5).
/// @param file [in] Native type `HANDLE`.
/// @param outputValue [out] Native type `PULONG`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param flag [in,optional] Native type `BOOLEAN`.
/// @param source [in] Native type `const void*`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @param userBuffer [in,out,optional] Native type `PVOID`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_EA_LIST_INCONSISTENT, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryEaFile` (0x9FB0A0).
/// @note Ref SSN 0x151 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 5/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryEaFile (0x9FB0A0).
/// @note Win32 callers: `kernelbase!CreateDirectoryExW`
using TFnNtQueryEaFile = NtStatus(CBNT_NTAPI*)(
    NtHandle file,
    std::uint32_t* outputValue,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    NtBoolean flag,
    const void* source,
    SizeT numberOfBytes,
    void* userBuffer,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryEaFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryEaFile, NativeError> ResolveNtQueryEaFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryEaFile>(s_cache, ModuleNames::NtDll, "NtQueryEaFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryEaFile(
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
    const auto fn = ResolveNtQueryEaFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, outputValue, outputBuffer, outputBufferLength, flag, source, numberOfBytes, userBuffer, returnLength);
}

/// @brief Native NT system call `NtQueryFullAttributesFile` (Build 10.0.26340.10032 ref SSN 0x152, stack args = 0).
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param fileInformation [out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryFullAttributesFile` (0x879350).
/// @note Ref SSN 0x152 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryFullAttributesFile (0x879350).
/// @note Win32 callers: `kernelbase!GetFileAttributesExW`
using TFnNtQueryFullAttributesFile = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes, void* fileInformation);
/// @brief Dynamically resolves `NtQueryFullAttributesFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryFullAttributesFile, NativeError> ResolveNtQueryFullAttributesFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryFullAttributesFile>(s_cache, ModuleNames::NtDll, "NtQueryFullAttributesFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryFullAttributesFile(ObjectAttributes* objectAttributes, void* fileInformation) noexcept
{
    const auto fn = ResolveNtQueryFullAttributesFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, fileInformation);
}

/// @brief Native NT system call `NtQueryInformationFile` (Build 10.0.26340.10032 ref SSN 0x11, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fileInformationClass [in] Native type `FILE_INFORMATION_CLASS`.
/// @return `NtStatus` (observed kernel codes: STATUS_ALERTED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_PENDING, STATUS_SUCCESS, STATUS_USER_APC).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationFile` (0x8E07B0).
/// @note Ref SSN 0x11 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationFile (0x8E07B0).
/// @note Win32 callers: `hid!HidD_GetAttributes`, `kernel32!BackupReadEx`, `kernel32!GetFileBandwidthReservation`, `kernel32!GetMailslotInfo`, `kernel32!GetNumaNodeNumberFromHandle`, `kernel32!SetFileBandwidthReservation`
using TFnNtQueryInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass);
/// @brief Dynamically resolves `NtQueryInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationFile, NativeError> ResolveNtQueryInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationFile>(s_cache, ModuleNames::NtDll, "NtQueryInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveNtQueryInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fileInformationClass);
}

/// @brief Native NT system call `NtQueryIoCompletion` (Build 10.0.26340.10032 ref SSN 0x15F, stack args = 1).
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param ioCompletionInformationClass [in] Native type `IO_COMPLETION_INFORMATION_CLASS`.
/// @param ioCompletionInformation [out] Native type `PVOID`.
/// @param ioCompletionInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryIoCompletion` (0xA85290).
/// @note Ref SSN 0x15F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryIoCompletion (0xA85290).
using TFnNtQueryIoCompletion = NtStatus(CBNT_NTAPI*)(
    NtHandle ioCompletionHandle,
    IoCompletionInformationClass ioCompletionInformationClass,
    void* ioCompletionInformation,
    std::uint32_t ioCompletionInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryIoCompletion, NativeError> ResolveNtQueryIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryIoCompletion>(s_cache, ModuleNames::NtDll, "NtQueryIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryIoCompletion(
    NtHandle ioCompletionHandle,
    IoCompletionInformationClass ioCompletionInformationClass,
    void* ioCompletionInformation,
    std::uint32_t ioCompletionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, ioCompletionInformationClass, ioCompletionInformation, ioCompletionInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryIoRingCapabilities` (Build 10.0.26340.10032 ref SSN 0x160, stack args = 0).
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryIoRingCapabilities` (0x727C60).
/// @note Ref SSN 0x160 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryIoRingCapabilities (0x727C60).
using TFnNtQueryIoRingCapabilities = NtStatus(CBNT_NTAPI*)(std::uint32_t outputBufferLength, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryIoRingCapabilities` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryIoRingCapabilities, NativeError> ResolveNtQueryIoRingCapabilities() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryIoRingCapabilities>(s_cache, ModuleNames::NtDll, "NtQueryIoRingCapabilities");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryIoRingCapabilities(std::uint32_t outputBufferLength, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryIoRingCapabilities();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBufferLength, outputBuffer);
}

/// @brief Native NT system call `NtQueryQuotaInformationFile` (Build 10.0.26340.10032 ref SSN 0x167, stack args = 5).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param outputValue [out] Native type `PULONG`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @param numberOfBytes [in,optional] Native type `SIZE_T`.
/// @param flag [in,optional] Native type `BOOLEAN`.
/// @param source [in,optional] Native type `const void*`.
/// @param length [in,optional] Native type `SIZE_T`.
/// @param source2 [in,optional] Native type `const void*`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_INVALID_SID, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryQuotaInformationFile` (0x727F40).
/// @note Ref SSN 0x167 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 3/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryQuotaInformationFile (0x727F40).
using TFnNtQueryQuotaInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    std::uint32_t* outputValue,
    void* outputBuffer,
    SizeT numberOfBytes,
    NtBoolean flag,
    const void* source,
    SizeT length,
    const void* source2,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryQuotaInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryQuotaInformationFile, NativeError> ResolveNtQueryQuotaInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryQuotaInformationFile>(s_cache, ModuleNames::NtDll, "NtQueryQuotaInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryQuotaInformationFile(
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
    const auto fn = ResolveNtQueryQuotaInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputValue, outputBuffer, numberOfBytes, flag, source, length, source2, returnLength);
}

/// @brief Native NT system call `NtQueryVolumeInformationFile` (Build 10.0.26340.10032 ref SSN 0x49, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fsInformationClass [in] Native type `FSINFOCLASS`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_DEVICE_REQUEST, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryVolumeInformationFile` (0x8DFBD0).
/// @note Ref SSN 0x49 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryVolumeInformationFile (0x8DFBD0).
/// @note Win32 callers: `kernel32!OpenFile`, `kernelbase!BasepCopyFileExW`, `kernelbase!GetDiskFreeSpaceExW`, `kernelbase!GetDiskFreeSpaceW`, `kernelbase!GetDiskSpaceInformationW`, `kernelbase!GetDriveTypeW`
using TFnNtQueryVolumeInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass);
/// @brief Dynamically resolves `NtQueryVolumeInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryVolumeInformationFile, NativeError> ResolveNtQueryVolumeInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryVolumeInformationFile>(s_cache, ModuleNames::NtDll, "NtQueryVolumeInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryVolumeInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass) noexcept
{
    const auto fn = ResolveNtQueryVolumeInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fsInformationClass);
}

/// @brief Native NT system call `NtReadFile` (Build 10.0.26340.10032 ref SSN 0x6, stack args = 5).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param buffer [out] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param byteOffset [in,optional] Native type `PLARGE_INTEGER`.
/// @param key [in,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReadFile` (0x8E1190).
/// @note Ref SSN 0x6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadFile (0x8E1190).
/// @note Win32 callers: `kernelbase!ReadFile`, `kernelbase!ReadFileEx`
using TFnNtReadFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key);
/// @brief Dynamically resolves `NtReadFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadFile, NativeError> ResolveNtReadFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadFile>(s_cache, ModuleNames::NtDll, "NtReadFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadFile(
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
    const auto fn = ResolveNtReadFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, byteOffset, key);
}

/// @brief Native NT system call `NtReadFileScatter` (Build 10.0.26340.10032 ref SSN 0x2E, stack args = 5).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param segmentArray [in] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param byteOffset [in,optional] Native type `PLARGE_INTEGER`.
/// @param key [in,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReadFileScatter` (0xAD9610).
/// @note Ref SSN 0x2E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadFileScatter (0xAD9610).
/// @note Win32 callers: `kernelbase!ReadFileScatter`
using TFnNtReadFileScatter = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* segmentArray,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key);
/// @brief Dynamically resolves `NtReadFileScatter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadFileScatter, NativeError> ResolveNtReadFileScatter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadFileScatter>(s_cache, ModuleNames::NtDll, "NtReadFileScatter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadFileScatter(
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
    const auto fn = ResolveNtReadFileScatter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, segmentArray, length, byteOffset, key);
}

/// @brief Native NT system call `NtRemoveIoCompletion` (Build 10.0.26340.10032 ref SSN 0x9, stack args = 1).
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param keyContext [out] Native type `PVOID*`.
/// @param apcContext [out] Native type `PVOID*`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRemoveIoCompletion` (0x85AF10).
/// @note Ref SSN 0x9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRemoveIoCompletion (0x85AF10).
/// @note Win32 callers: `kernelbase!GetQueuedCompletionStatus`
using TFnNtRemoveIoCompletion = NtStatus(CBNT_NTAPI*)(
    NtHandle ioCompletionHandle,
    void** keyContext,
    void** apcContext,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtRemoveIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRemoveIoCompletion, NativeError> ResolveNtRemoveIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRemoveIoCompletion>(s_cache, ModuleNames::NtDll, "NtRemoveIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRemoveIoCompletion(
    NtHandle ioCompletionHandle,
    void** keyContext,
    void** apcContext,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtRemoveIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, keyContext, apcContext, ioStatusBlock, timeout);
}

/// @brief Native NT system call `NtRemoveIoCompletionEx` (Build 10.0.26340.10032 ref SSN 0x180, stack args = 2).
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param completionPortEntries [out] Native type `PBOOLEAN`.
/// @param count [in] Native type `const void*`.
/// @param numEntriesRemoved [out] Native type `PULONG`.
/// @param userBuffer [in,out,optional] Native type `PVOID`.
/// @param alertable [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRemoveIoCompletionEx` (0x85E740).
/// @note Ref SSN 0x180 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 4/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRemoveIoCompletionEx (0x85E740).
/// @note Win32 callers: `kernelbase!GetQueuedCompletionStatusEx`
using TFnNtRemoveIoCompletionEx = NtStatus(CBNT_NTAPI*)(
    NtHandle ioCompletionHandle,
    NtBoolean* completionPortEntries,
    const void* count,
    std::uint32_t* numEntriesRemoved,
    void* userBuffer,
    NtBoolean alertable);
/// @brief Dynamically resolves `NtRemoveIoCompletionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRemoveIoCompletionEx, NativeError> ResolveNtRemoveIoCompletionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRemoveIoCompletionEx>(s_cache, ModuleNames::NtDll, "NtRemoveIoCompletionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRemoveIoCompletionEx(
    NtHandle ioCompletionHandle,
    NtBoolean* completionPortEntries,
    const void* count,
    std::uint32_t* numEntriesRemoved,
    void* userBuffer,
    NtBoolean alertable) noexcept
{
    const auto fn = ResolveNtRemoveIoCompletionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, completionPortEntries, count, numEntriesRemoved, userBuffer, alertable);
}

/// @brief Native NT system call `NtSetEaFile` (Build 10.0.26340.10032 ref SSN 0x1A1, stack args = 0).
/// @param file [in] Native type `HANDLE`.
/// @param outputValue [out] Native type `PULONG`.
/// @param source [in] Native type `const void*`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetEaFile` (0xA709C0).
/// @note Ref SSN 0x1A1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 1/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetEaFile (0xA709C0).
using TFnNtSetEaFile = NtStatus(CBNT_NTAPI*)(
    NtHandle file,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes);
/// @brief Dynamically resolves `NtSetEaFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetEaFile, NativeError> ResolveNtSetEaFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetEaFile>(s_cache, ModuleNames::NtDll, "NtSetEaFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetEaFile(
    NtHandle file,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes) noexcept
{
    const auto fn = ResolveNtSetEaFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, outputValue, source, numberOfBytes);
}

/// @brief Native NT system call `NtSetInformationFile` (Build 10.0.26340.10032 ref SSN 0x27, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [in] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fileInformationClass [in] Native type `FILE_INFORMATION_CLASS`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_ALERTED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationFile` (0x404600).
/// @note Ref SSN 0x27 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationFile (0x404600).
/// @note Win32 callers: `kernel32!SetFileBandwidthReservation`, `kernel32!SetFileCompletionNotificationModes`, `kernel32!SetFileShortNameW`, `kernel32!SetMailslotInfo`, `kernelbase!BasepCopyFileExW`, `kernelbase!BasepNotifyTrackingService`
using TFnNtSetInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass);
/// @brief Dynamically resolves `NtSetInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationFile, NativeError> ResolveNtSetInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationFile>(s_cache, ModuleNames::NtDll, "NtSetInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveNtSetInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fileInformationClass);
}

/// @brief Native NT system call `NtSetInformationIoRing` (Build 10.0.26340.10032 ref SSN 0x1A9, stack args = 0).
/// @param ioRingHandle [in] Native type `HANDLE`.
/// @param ioRingInformationClass [in] Native type `ULONG`.
/// @param ioRingInformationLength [in] Native type `ULONG`.
/// @param ioRingInformation [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_HANDLE, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER_4, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationIoRing` (0x727CE0).
/// @note Ref SSN 0x1A9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationIoRing (0x727CE0).
/// @note Win32 callers: `kernelbase!SetIoRingCompletionEvent`
using TFnNtSetInformationIoRing = NtStatus(CBNT_NTAPI*)(
    NtHandle ioRingHandle,
    std::uint32_t ioRingInformationClass,
    std::uint32_t ioRingInformationLength,
    void* ioRingInformation);
/// @brief Dynamically resolves `NtSetInformationIoRing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationIoRing, NativeError> ResolveNtSetInformationIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationIoRing>(s_cache, ModuleNames::NtDll, "NtSetInformationIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationIoRing(
    NtHandle ioRingHandle,
    std::uint32_t ioRingInformationClass,
    std::uint32_t ioRingInformationLength,
    void* ioRingInformation) noexcept
{
    const auto fn = ResolveNtSetInformationIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, ioRingInformationClass, ioRingInformationLength, ioRingInformation);
}

/// @brief Native NT system call `NtSetIoCompletion` (Build 10.0.26340.10032 ref SSN 0x1B4, stack args = 1).
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param keyContext [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatus [in] Native type `NTSTATUS`.
/// @param ioStatusInformation [in] Native type `ULONG_PTR`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetIoCompletion` (0x9CD530).
/// @note Ref SSN 0x1B4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetIoCompletion (0x9CD530).
/// @note Win32 callers: `kernelbase!PostQueuedCompletionStatus`
using TFnNtSetIoCompletion = NtStatus(CBNT_NTAPI*)(
    NtHandle ioCompletionHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation);
/// @brief Dynamically resolves `NtSetIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetIoCompletion, NativeError> ResolveNtSetIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetIoCompletion>(s_cache, ModuleNames::NtDll, "NtSetIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetIoCompletion(
    NtHandle ioCompletionHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation) noexcept
{
    const auto fn = ResolveNtSetIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, keyContext, apcContext, ioStatus, ioStatusInformation);
}

/// @brief Native NT system call `NtSetIoCompletionEx` (Build 10.0.26340.10032 ref SSN 0x1B5, stack args = 2).
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param ioCompletionPacketHandle [in] Native type `HANDLE`.
/// @param keyContext [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatus [in] Native type `NTSTATUS`.
/// @param ioStatusInformation [in] Native type `ULONG_PTR`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_2, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetIoCompletionEx` (0x9ABDA0).
/// @note Ref SSN 0x1B5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetIoCompletionEx (0x9ABDA0).
using TFnNtSetIoCompletionEx = NtStatus(CBNT_NTAPI*)(
    NtHandle ioCompletionHandle,
    NtHandle ioCompletionPacketHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation);
/// @brief Dynamically resolves `NtSetIoCompletionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetIoCompletionEx, NativeError> ResolveNtSetIoCompletionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetIoCompletionEx>(s_cache, ModuleNames::NtDll, "NtSetIoCompletionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetIoCompletionEx(
    NtHandle ioCompletionHandle,
    NtHandle ioCompletionPacketHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation) noexcept
{
    const auto fn = ResolveNtSetIoCompletionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioCompletionHandle, ioCompletionPacketHandle, keyContext, apcContext, ioStatus, ioStatusInformation);
}

/// @brief Native NT system call `NtSetQuotaInformationFile` (Build 10.0.26340.10032 ref SSN 0x1B9, stack args = 0).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param outputValue [out] Native type `PULONG`.
/// @param source [in] Native type `const void*`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetQuotaInformationFile` (0x7286C0).
/// @note Ref SSN 0x1B9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 1/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetQuotaInformationFile (0x7286C0).
using TFnNtSetQuotaInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes);
/// @brief Dynamically resolves `NtSetQuotaInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetQuotaInformationFile, NativeError> ResolveNtSetQuotaInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetQuotaInformationFile>(s_cache, ModuleNames::NtDll, "NtSetQuotaInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetQuotaInformationFile(
    NtHandle fileHandle,
    std::uint32_t* outputValue,
    const void* source,
    SizeT numberOfBytes) noexcept
{
    const auto fn = ResolveNtSetQuotaInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputValue, source, numberOfBytes);
}

/// @brief Native NT system call `NtSetVolumeInformationFile` (Build 10.0.26340.10032 ref SSN 0x1C5, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param fileInformation [in] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param fsInformationClass [in] Native type `FSINFOCLASS`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetVolumeInformationFile` (0x7286E0).
/// @note Ref SSN 0x1C5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetVolumeInformationFile (0x7286E0).
/// @note Win32 callers: `kernel32!SetVolumeLabelW`
using TFnNtSetVolumeInformationFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass);
/// @brief Dynamically resolves `NtSetVolumeInformationFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetVolumeInformationFile, NativeError> ResolveNtSetVolumeInformationFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetVolumeInformationFile>(s_cache, ModuleNames::NtDll, "NtSetVolumeInformationFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetVolumeInformationFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    void* fileInformation,
    std::uint32_t length,
    FsInformationClass fsInformationClass) noexcept
{
    const auto fn = ResolveNtSetVolumeInformationFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, fileInformation, length, fsInformationClass);
}

/// @brief Native NT system call `NtSubmitIoRing` (Build 10.0.26340.10032 ref SSN 0x1CD, stack args = 0).
/// @param ioRingHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param waitOperations [in] Native type `ULONG`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_IORING_COMPLETION_QUEUE_TOO_FULL, STATUS_IORING_CORRUPT, STATUS_IORING_REQUIRED_FLAG_NOT_SUPPORTED, STATUS_IORING_SUBMIT_IN_PROGRESS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSubmitIoRing` (0x4C6150).
/// @note Ref SSN 0x1CD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSubmitIoRing (0x4C6150).
using TFnNtSubmitIoRing = NtStatus(CBNT_NTAPI*)(
    NtHandle ioRingHandle,
    std::uint32_t flags,
    std::uint32_t waitOperations,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtSubmitIoRing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSubmitIoRing, NativeError> ResolveNtSubmitIoRing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSubmitIoRing>(s_cache, ModuleNames::NtDll, "NtSubmitIoRing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSubmitIoRing(
    NtHandle ioRingHandle,
    std::uint32_t flags,
    std::uint32_t waitOperations,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtSubmitIoRing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ioRingHandle, flags, waitOperations, timeout);
}

/// @brief Native NT system call `NtTranslateFilePath` (Build 10.0.26340.10032 ref SSN 0x1D8, stack args = 0).
/// @param source [in] Native type `const void*`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @param destination [out,optional] Native type `PVOID`.
/// @param outputValue [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtTranslateFilePath` (0x999F20).
/// @note Ref SSN 0x1D8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 1/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTranslateFilePath (0x999F20).
using TFnNtTranslateFilePath = NtStatus(CBNT_NTAPI*)(
    const void* source,
    SizeT numberOfBytes,
    void* destination,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtTranslateFilePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTranslateFilePath, NativeError> ResolveNtTranslateFilePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTranslateFilePath>(s_cache, ModuleNames::NtDll, "NtTranslateFilePath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTranslateFilePath(
    const void* source,
    SizeT numberOfBytes,
    void* destination,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtTranslateFilePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, numberOfBytes, destination, outputValue);
}

/// @brief Native NT system call `NtUnlockFile` (Build 10.0.26340.10032 ref SSN 0x1DE, stack args = 1).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param byteOffset [in] Native type `PLARGE_INTEGER`.
/// @param length [in] Native type `PLARGE_INTEGER`.
/// @param key [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtUnlockFile` (0x9D5C80).
/// @note Ref SSN 0x1DE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnlockFile (0x9D5C80).
/// @note Win32 callers: `kernelbase!UnlockFile`, `kernelbase!UnlockFileEx`
using TFnNtUnlockFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* byteOffset,
    LARGE_INTEGER* length,
    std::uint32_t key);
/// @brief Dynamically resolves `NtUnlockFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnlockFile, NativeError> ResolveNtUnlockFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnlockFile>(s_cache, ModuleNames::NtDll, "NtUnlockFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnlockFile(
    NtHandle fileHandle,
    IoStatusBlock* ioStatusBlock,
    LARGE_INTEGER* byteOffset,
    LARGE_INTEGER* length,
    std::uint32_t key) noexcept
{
    const auto fn = ResolveNtUnlockFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, ioStatusBlock, byteOffset, length, key);
}

/// @brief Native NT system call `NtWriteFile` (Build 10.0.26340.10032 ref SSN 0x8, stack args = 5).
/// @param fileHandle [in,optional] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param buffer [in] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param byteOffset [in,optional] Native type `PLARGE_INTEGER`.
/// @param key [in,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_FILE_HANDLE_REVOKED, STATUS_HANDLE_REVOKED, STATUS_INVALID_HANDLE, STATUS_OBJECT_TYPE_MISMATCH).
/// @note Kernel stub: `ntoskrnl.exe!NtWriteFile` (0x891AD0).
/// @note Ref SSN 0x8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWriteFile (0x891AD0).
/// @note Win32 callers: `kernelbase!WriteFile`, `kernelbase!WriteFileEx`
using TFnNtWriteFile = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* buffer,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key);
/// @brief Dynamically resolves `NtWriteFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWriteFile, NativeError> ResolveNtWriteFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWriteFile>(s_cache, ModuleNames::NtDll, "NtWriteFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWriteFile(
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
    const auto fn = ResolveNtWriteFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, buffer, length, byteOffset, key);
}

/// @brief Native NT system call `NtWriteFileGather` (Build 10.0.26340.10032 ref SSN 0x1B, stack args = 5).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param segmentArray [in] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param byteOffset [in,optional] Native type `PLARGE_INTEGER`.
/// @param key [in,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtWriteFileGather` (0xAC1EB0).
/// @note Ref SSN 0x1B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWriteFileGather (0xAC1EB0).
/// @note Win32 callers: `kernelbase!WriteFileGather`
using TFnNtWriteFileGather = NtStatus(CBNT_NTAPI*)(
    NtHandle fileHandle,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    void* segmentArray,
    std::uint32_t length,
    LARGE_INTEGER* byteOffset,
    std::uint32_t* key);
/// @brief Dynamically resolves `NtWriteFileGather` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWriteFileGather, NativeError> ResolveNtWriteFileGather() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWriteFileGather>(s_cache, ModuleNames::NtDll, "NtWriteFileGather");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWriteFileGather(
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
    const auto fn = ResolveNtWriteFileGather();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, segmentArray, length, byteOffset, key);
}

} // namespace CbNt::Native
