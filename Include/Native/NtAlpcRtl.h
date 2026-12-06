#pragma once

/// @file NtAlpcRtl.h
/// @brief ntdll user-mode ALPC helper (Alpc*) message attribute exports.
/// @note Contains 15 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `AlpcAdjustCompletionListConcurrencyCount` (clean-room binary inference, ordinal 12, RVA 0x107C40).
/// @param portHandle [in] Source type `HANDLE`.
/// @param portInformation [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSetInformation`
using TFnAlpcAdjustCompletionListConcurrencyCount = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, void* portInformation);
/// @brief Dynamically resolves `AlpcAdjustCompletionListConcurrencyCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcAdjustCompletionListConcurrencyCount, NativeError> ResolveAlpcAdjustCompletionListConcurrencyCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcAdjustCompletionListConcurrencyCount>(s_cache, ModuleNames::NtDll, "AlpcAdjustCompletionListConcurrencyCount");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcAdjustCompletionListConcurrencyCount(NtHandle portHandle, void* portInformation) noexcept
{
    const auto fn = ResolveAlpcAdjustCompletionListConcurrencyCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformation);
}

/// @brief Exported ntdll routine `AlpcFreeCompletionListMessage` (clean-room binary inference, ordinal 13, RVA 0xD9700).
/// @param completionList [in] Source type `ULONG_PTR`.
/// @param portMessage [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnAlpcFreeCompletionListMessage = void(CBNT_NTAPI*)(ULongPtr completionList, void* portMessage);
/// @brief Dynamically resolves `AlpcFreeCompletionListMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcFreeCompletionListMessage, NativeError> ResolveAlpcFreeCompletionListMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcFreeCompletionListMessage>(s_cache, ModuleNames::NtDll, "AlpcFreeCompletionListMessage");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeAlpcFreeCompletionListMessage(ULongPtr completionList, void* portMessage) noexcept
{
    const auto fn = ResolveAlpcFreeCompletionListMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(completionList, portMessage);
    return {};
}

/// @brief Exported ntdll routine `AlpcGetCompletionListLastMessageInformation` (clean-room binary inference, ordinal 14, RVA 0x13BBD0).
/// @param completionList [in] Source type `ULONG_PTR`.
/// @param lastMessageId [in] Source type `ULONG_PTR`.
/// @param lastCallbackId [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnAlpcGetCompletionListLastMessageInformation = void(CBNT_NTAPI*)(ULongPtr completionList, ULongPtr lastMessageId, ULongPtr lastCallbackId);
/// @brief Dynamically resolves `AlpcGetCompletionListLastMessageInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetCompletionListLastMessageInformation, NativeError> ResolveAlpcGetCompletionListLastMessageInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetCompletionListLastMessageInformation>(s_cache, ModuleNames::NtDll, "AlpcGetCompletionListLastMessageInformation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeAlpcGetCompletionListLastMessageInformation(ULongPtr completionList, ULongPtr lastMessageId, ULongPtr lastCallbackId) noexcept
{
    const auto fn = ResolveAlpcGetCompletionListLastMessageInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(completionList, lastMessageId, lastCallbackId);
    return {};
}

/// @brief Exported ntdll routine `AlpcGetCompletionListMessageAttributes` (clean-room binary inference, ordinal 15, RVA 0x13BBF0).
/// @param completionList [in] Source type `ULONG_PTR`.
/// @param message [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnAlpcGetCompletionListMessageAttributes = NtStatus(CBNT_NTAPI*)(ULongPtr completionList, ULongPtr message);
/// @brief Dynamically resolves `AlpcGetCompletionListMessageAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetCompletionListMessageAttributes, NativeError> ResolveAlpcGetCompletionListMessageAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetCompletionListMessageAttributes>(s_cache, ModuleNames::NtDll, "AlpcGetCompletionListMessageAttributes");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcGetCompletionListMessageAttributes(ULongPtr completionList, ULongPtr message) noexcept
{
    const auto fn = ResolveAlpcGetCompletionListMessageAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(completionList, message);
}

/// @brief Exported ntdll routine `AlpcGetHeaderSize` (clean-room binary inference, ordinal 16, RVA 0xE15E0).
/// @param flags [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnAlpcGetHeaderSize = std::uint32_t(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `AlpcGetHeaderSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetHeaderSize, NativeError> ResolveAlpcGetHeaderSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetHeaderSize>(s_cache, ModuleNames::NtDll, "AlpcGetHeaderSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeAlpcGetHeaderSize(std::uint32_t flags) noexcept
{
    const auto fn = ResolveAlpcGetHeaderSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `AlpcGetMessageAttribute` (clean-room binary inference, ordinal 17, RVA 0xE15A0).
/// @param buffer [in] Source type `ULONG_PTR`.
/// @param attributeFlag [in] Source type `ULONG_PTR`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnAlpcGetMessageAttribute = void*(CBNT_NTAPI*)(ULongPtr buffer, ULongPtr attributeFlag);
/// @brief Dynamically resolves `AlpcGetMessageAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetMessageAttribute, NativeError> ResolveAlpcGetMessageAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetMessageAttribute>(s_cache, ModuleNames::NtDll, "AlpcGetMessageAttribute");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeAlpcGetMessageAttribute(ULongPtr buffer, ULongPtr attributeFlag) noexcept
{
    const auto fn = ResolveAlpcGetMessageAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, attributeFlag);
}

/// @brief Exported ntdll routine `AlpcGetMessageFromCompletionList` (clean-room binary inference, ordinal 18, RVA 0x627D0).
/// @param attributeBuffer [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnAlpcGetMessageFromCompletionList = NtStatus(CBNT_NTAPI*)(ULongPtr attributeBuffer, void* outputPointer);
/// @brief Dynamically resolves `AlpcGetMessageFromCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetMessageFromCompletionList, NativeError> ResolveAlpcGetMessageFromCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetMessageFromCompletionList>(s_cache, ModuleNames::NtDll, "AlpcGetMessageFromCompletionList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcGetMessageFromCompletionList(ULongPtr attributeBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveAlpcGetMessageFromCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(attributeBuffer, outputPointer);
}

/// @brief Exported ntdll routine `AlpcGetOutstandingCompletionListMessageCount` (clean-room binary inference, ordinal 19, RVA 0xF1020).
/// @param completionList [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnAlpcGetOutstandingCompletionListMessageCount = void(CBNT_NTAPI*)(ULongPtr completionList);
/// @brief Dynamically resolves `AlpcGetOutstandingCompletionListMessageCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcGetOutstandingCompletionListMessageCount, NativeError> ResolveAlpcGetOutstandingCompletionListMessageCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcGetOutstandingCompletionListMessageCount>(s_cache, ModuleNames::NtDll, "AlpcGetOutstandingCompletionListMessageCount");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeAlpcGetOutstandingCompletionListMessageCount(ULongPtr completionList) noexcept
{
    const auto fn = ResolveAlpcGetOutstandingCompletionListMessageCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(completionList);
    return {};
}

/// @brief Exported ntdll routine `AlpcInitializeMessageAttribute` (clean-room binary inference, ordinal 20, RVA 0xE1540).
/// @param flags [in] Source type `ULONG`.
/// @param outputValue [out,optional] Source type `PULONG`.
/// @param bufferSize [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnAlpcInitializeMessageAttribute = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    std::uint32_t* outputValue,
    ULongPtr bufferSize,
    void* outputPointer);
/// @brief Dynamically resolves `AlpcInitializeMessageAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcInitializeMessageAttribute, NativeError> ResolveAlpcInitializeMessageAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcInitializeMessageAttribute>(s_cache, ModuleNames::NtDll, "AlpcInitializeMessageAttribute");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcInitializeMessageAttribute(
    std::uint32_t flags,
    std::uint32_t* outputValue,
    ULongPtr bufferSize,
    void* outputPointer) noexcept
{
    const auto fn = ResolveAlpcInitializeMessageAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputValue, bufferSize, outputPointer);
}

/// @brief Exported ntdll routine `AlpcMaxAllowedMessageLength` (clean-room binary inference, ordinal 21, RVA 0x101DB0).
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnAlpcMaxAllowedMessageLength = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `AlpcMaxAllowedMessageLength` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcMaxAllowedMessageLength, NativeError> ResolveAlpcMaxAllowedMessageLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcMaxAllowedMessageLength>(s_cache, ModuleNames::NtDll, "AlpcMaxAllowedMessageLength");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeAlpcMaxAllowedMessageLength() noexcept
{
    const auto fn = ResolveAlpcMaxAllowedMessageLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `AlpcRegisterCompletionList` (clean-room binary inference, ordinal 22, RVA 0x1036D0).
/// @param portHandle [in] Source type `HANDLE`.
/// @param portInformation [in,optional] Source type `PVOID`.
/// @param size [in] Source type `ULONG_PTR`.
/// @param concurrencyCount [in] Source type `ULONG_PTR`.
/// @param attributeFlags [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSetInformation`
using TFnAlpcRegisterCompletionList = NtStatus(CBNT_NTAPI*)(
    NtHandle portHandle,
    void* portInformation,
    ULongPtr size,
    ULongPtr concurrencyCount,
    ULongPtr attributeFlags);
/// @brief Dynamically resolves `AlpcRegisterCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcRegisterCompletionList, NativeError> ResolveAlpcRegisterCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcRegisterCompletionList>(s_cache, ModuleNames::NtDll, "AlpcRegisterCompletionList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcRegisterCompletionList(
    NtHandle portHandle,
    void* portInformation,
    ULongPtr size,
    ULongPtr concurrencyCount,
    ULongPtr attributeFlags) noexcept
{
    const auto fn = ResolveAlpcRegisterCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, portInformation, size, concurrencyCount, attributeFlags);
}

/// @brief Exported ntdll routine `AlpcRegisterCompletionListWorkerThread` (clean-room binary inference, ordinal 23, RVA 0xE00C0).
/// @param completionListWorkerThreadHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnAlpcRegisterCompletionListWorkerThread = NtStatus(CBNT_NTAPI*)(ULongPtr completionListWorkerThreadHandle);
/// @brief Dynamically resolves `AlpcRegisterCompletionListWorkerThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcRegisterCompletionListWorkerThread, NativeError> ResolveAlpcRegisterCompletionListWorkerThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcRegisterCompletionListWorkerThread>(s_cache, ModuleNames::NtDll, "AlpcRegisterCompletionListWorkerThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcRegisterCompletionListWorkerThread(ULongPtr completionListWorkerThreadHandle) noexcept
{
    const auto fn = ResolveAlpcRegisterCompletionListWorkerThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(completionListWorkerThreadHandle);
}

/// @brief Exported ntdll routine `AlpcRundownCompletionList` (clean-room binary inference, ordinal 24, RVA 0x10B310).
/// @param portHandle [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSetInformation`
using TFnAlpcRundownCompletionList = void(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `AlpcRundownCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcRundownCompletionList, NativeError> ResolveAlpcRundownCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcRundownCompletionList>(s_cache, ModuleNames::NtDll, "AlpcRundownCompletionList");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeAlpcRundownCompletionList(NtHandle portHandle) noexcept
{
    const auto fn = ResolveAlpcRundownCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(portHandle);
    return {};
}

/// @brief Exported ntdll routine `AlpcUnregisterCompletionList` (clean-room binary inference, ordinal 25, RVA 0x10BAE0).
/// @param portHandle [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSetInformation`
using TFnAlpcUnregisterCompletionList = void(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `AlpcUnregisterCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcUnregisterCompletionList, NativeError> ResolveAlpcUnregisterCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcUnregisterCompletionList>(s_cache, ModuleNames::NtDll, "AlpcUnregisterCompletionList");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeAlpcUnregisterCompletionList(NtHandle portHandle) noexcept
{
    const auto fn = ResolveAlpcUnregisterCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(portHandle);
    return {};
}

/// @brief Exported ntdll routine `AlpcUnregisterCompletionListWorkerThread` (clean-room binary inference, ordinal 26, RVA 0xE0220).
/// @param completionListWorkerThreadHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnAlpcUnregisterCompletionListWorkerThread = NtStatus(CBNT_NTAPI*)(ULongPtr completionListWorkerThreadHandle);
/// @brief Dynamically resolves `AlpcUnregisterCompletionListWorkerThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnAlpcUnregisterCompletionListWorkerThread, NativeError> ResolveAlpcUnregisterCompletionListWorkerThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnAlpcUnregisterCompletionListWorkerThread>(s_cache, ModuleNames::NtDll, "AlpcUnregisterCompletionListWorkerThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeAlpcUnregisterCompletionListWorkerThread(ULongPtr completionListWorkerThreadHandle) noexcept
{
    const auto fn = ResolveAlpcUnregisterCompletionListWorkerThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(completionListWorkerThreadHandle);
}

} // namespace CbNt::Native
