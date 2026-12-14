#pragma once

/// @file NtRtlMemory.h
/// @brief ntdll Rtl* heap, memory, bitmap, AVL/RB tree, hash table, SList, and compression exports.
/// @note Contains 194 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `RtlAddRefMemoryStream` (manual-audited, ordinal 745, RVA 0x103330).
/// @param stream [in,out] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnRtlAddRefMemoryStream = std::uint32_t(CBNT_NTAPI*)(void* stream);
/// @brief Dynamically resolves `RtlAddRefMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddRefMemoryStream, NativeError> ResolveRtlAddRefMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddRefMemoryStream>(s_cache, ModuleNames::NtDll, "RtlAddRefMemoryStream");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlAddRefMemoryStream(void* stream) noexcept
{
    const auto fn = ResolveRtlAddRefMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream);
}

/// @brief Exported ntdll routine `RtlAddressInSectionTable` (clean-room binary inference, ordinal 751, RVA 0x66970).
/// @param objectPointer [in] Source type `PVOID`.
/// @param controlPc [in] Source type `ULONG_PTR`.
/// @param controlPc2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlGetImageFileMachines`
using TFnRtlAddressInSectionTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr controlPc, ULongPtr controlPc2);
/// @brief Dynamically resolves `RtlAddressInSectionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddressInSectionTable, NativeError> ResolveRtlAddressInSectionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddressInSectionTable>(s_cache, ModuleNames::NtDll, "RtlAddressInSectionTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddressInSectionTable(void* objectPointer, ULongPtr controlPc, ULongPtr controlPc2) noexcept
{
    const auto fn = ResolveRtlAddressInSectionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, controlPc, controlPc2);
}

/// @brief Exported ntdll routine `RtlAllocateHeap` (clean-room binary inference, ordinal 757, RVA 0x311D0).
/// @param heapHandle [out,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param size [in] Source type `SIZE_T`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `advapi32!AuditComputeEffectivePolicyByToken`, `advapi32!EnumerateTraceGuids`, `bcrypt!BCryptCreateHash`, `bcrypt!BCryptDuplicateHash`, `bcrypt!BCryptGenerateSymmetricKey`, `bcrypt!BCryptImportKeyPair`
using TFnRtlAllocateHeap = void*(CBNT_NTAPI*)(void* heapHandle, std::uint32_t flags, SizeT size);
/// @brief Dynamically resolves `RtlAllocateHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateHeap, NativeError> ResolveRtlAllocateHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateHeap>(s_cache, ModuleNames::NtDll, "RtlAllocateHeap");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateHeap(void* heapHandle, std::uint32_t flags, SizeT size) noexcept
{
    const auto fn = ResolveRtlAllocateHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, size);
}

/// @brief Exported ntdll routine `RtlAllocateMemoryBlockLookaside` (clean-room binary inference, ordinal 758, RVA 0x175010).
/// @param memoryBlockLookasideData [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlAllocateMemoryBlockLookaside = void*(CBNT_NTAPI*)(ULongPtr memoryBlockLookasideData, ULongPtr length, void* outputPointer);
/// @brief Dynamically resolves `RtlAllocateMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateMemoryBlockLookaside, NativeError> ResolveRtlAllocateMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlAllocateMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateMemoryBlockLookaside(ULongPtr memoryBlockLookasideData, ULongPtr length, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAllocateMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryBlockLookasideData, length, outputPointer);
}

/// @brief Exported ntdll routine `RtlAllocateMemoryZone` (clean-room binary inference, ordinal 759, RVA 0x175140).
/// @param memoryZoneData [in] Source type `ULONG_PTR`.
/// @param length [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlAllocateMemoryZone = void*(CBNT_NTAPI*)(ULongPtr memoryZoneData, ULongPtr length, void* outputPointer);
/// @brief Dynamically resolves `RtlAllocateMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateMemoryZone, NativeError> ResolveRtlAllocateMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateMemoryZone>(s_cache, ModuleNames::NtDll, "RtlAllocateMemoryZone");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateMemoryZone(ULongPtr memoryZoneData, ULongPtr length, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAllocateMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryZoneData, length, outputPointer);
}

/// @brief Exported ntdll routine `RtlAvlInsertNodeEx` (PDB-IPI-verified, ordinal 780, RVA 0x66460).
/// @param rtlAvlTree [in,out] Source type `PVOID`.
/// @param rtlBalancedNode [in,out,optional] Source type `RTL_BALANCED_NODE*`.
/// @param rangeBase [in] Source type `UCHAR`.
/// @param rtlBalancedNode2 [in,out] Source type `RTL_BALANCED_NODE*`.
/// @return `void`.
/// @note Win32 callers: `ntdll!RtlAddFunctionTable`, `ntdll!RtlAddGrowableFunctionTable`, `ntdll!RtlInstallFunctionTableCallback`
using TFnRtlAvlInsertNodeEx = void(CBNT_NTAPI*)(
    void* rtlAvlTree,
    void* rtlBalancedNode,
    std::uint8_t rangeBase,
    void* rtlBalancedNode2);
/// @brief Dynamically resolves `RtlAvlInsertNodeEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAvlInsertNodeEx, NativeError> ResolveRtlAvlInsertNodeEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAvlInsertNodeEx>(s_cache, ModuleNames::NtDll, "RtlAvlInsertNodeEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAvlInsertNodeEx(
    void* rtlAvlTree,
    void* rtlBalancedNode,
    std::uint8_t rangeBase,
    void* rtlBalancedNode2) noexcept
{
    const auto fn = ResolveRtlAvlInsertNodeEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlAvlTree, rtlBalancedNode, rangeBase, rtlBalancedNode2);
    return {};
}

/// @brief Exported ntdll routine `RtlAvlRemoveNode` (clean-room binary inference, ordinal 781, RVA 0xE5070).
/// @param outputPointer [out] Source type `PVOID`.
/// @param contextStruct [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlDeleteFunctionTable`, `ntdll!RtlDeleteGrowableFunctionTable`
using TFnRtlAvlRemoveNode = NtStatus(CBNT_NTAPI*)(void* outputPointer, void* contextStruct);
/// @brief Dynamically resolves `RtlAvlRemoveNode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAvlRemoveNode, NativeError> ResolveRtlAvlRemoveNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAvlRemoveNode>(s_cache, ModuleNames::NtDll, "RtlAvlRemoveNode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAvlRemoveNode(void* outputPointer, void* contextStruct) noexcept
{
    const auto fn = ResolveRtlAvlRemoveNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, contextStruct);
}

/// @brief Exported ntdll routine `RtlCheckForOrphanedCriticalSections` (clean-room binary inference, ordinal 795, RVA 0xF1230).
/// @param criticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtQueryDebugFilterState`, `NtQueryInformationThread`, `NtRaiseException`
using TFnRtlCheckForOrphanedCriticalSections = void(CBNT_NTAPI*)(RtlCriticalSection* criticalSection);
/// @brief Dynamically resolves `RtlCheckForOrphanedCriticalSections` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckForOrphanedCriticalSections, NativeError> ResolveRtlCheckForOrphanedCriticalSections() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckForOrphanedCriticalSections>(s_cache, ModuleNames::NtDll, "RtlCheckForOrphanedCriticalSections");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCheckForOrphanedCriticalSections(RtlCriticalSection* criticalSection) noexcept
{
    const auto fn = ResolveRtlCheckForOrphanedCriticalSections();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(criticalSection);
    return {};
}

/// @brief Exported ntdll routine `RtlCloneMemoryStream` (manual-audited, ordinal 811, RVA 0x139320).
/// @param stream [in] Source type `PVOID`.
/// @param ppstm [out] Source type `PVOID*`.
/// @return `std::int32_t`.
/// @note IStream::Clone (SysWOW64 ret 8).
using TFnRtlCloneMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, void** ppstm);
/// @brief Dynamically resolves `RtlCloneMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCloneMemoryStream, NativeError> ResolveRtlCloneMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCloneMemoryStream>(s_cache, ModuleNames::NtDll, "RtlCloneMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlCloneMemoryStream(void* stream, void** ppstm) noexcept
{
    const auto fn = ResolveRtlCloneMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, ppstm);
}

/// @brief Exported ntdll routine `RtlCommitMemoryStream` (manual-audited, ordinal 816, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param grfCommitFlags [in] Source type `ULONG`.
/// @return `std::int32_t`.
/// @note IStream::Commit (SysWOW64 ret 8).
using TFnRtlCommitMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, std::uint32_t grfCommitFlags);
/// @brief Dynamically resolves `RtlCommitMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCommitMemoryStream, NativeError> ResolveRtlCommitMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCommitMemoryStream>(s_cache, ModuleNames::NtDll, "RtlCommitMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlCommitMemoryStream(void* stream, std::uint32_t grfCommitFlags) noexcept
{
    const auto fn = ResolveRtlCommitMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, grfCommitFlags);
}

/// @brief Exported ntdll routine `RtlCompactHeap` (clean-room binary inference, ordinal 817, RVA 0x103340).
/// @param heapHandle [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernel32!GlobalCompact`
using TFnRtlCompactHeap = NtStatus(CBNT_NTAPI*)(void* heapHandle, ULongPtr parameter);
/// @brief Dynamically resolves `RtlCompactHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompactHeap, NativeError> ResolveRtlCompactHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompactHeap>(s_cache, ModuleNames::NtDll, "RtlCompactHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompactHeap(void* heapHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlCompactHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, parameter);
}

/// @brief Exported ntdll routine `RtlCompareMemory` (SDK-verified, ordinal 821, RVA 0x16A6C0).
/// @param source1 [out] Source type `VOID*`.
/// @param source2 [in] Source type `const VOID*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `SizeT`.
/// @note Win32 callers: `kernelbase!QueryDosDeviceW`, `ntdll!RtlCompareUnicodeString`, `sechost!CredIsProtectedW`, `virtdisk!GetStorageDependencyInformation`, `ws2_32!GetAddrInfoExW`
using TFnRtlCompareMemory = SizeT(CBNT_NTAPI*)(void* source1, const void* source2, SizeT length);
/// @brief Dynamically resolves `RtlCompareMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareMemory, NativeError> ResolveRtlCompareMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareMemory>(s_cache, ModuleNames::NtDll, "RtlCompareMemory");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> InvokeRtlCompareMemory(void* source1, const void* source2, SizeT length) noexcept
{
    const auto fn = ResolveRtlCompareMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source1, source2, length);
}

/// @brief Exported ntdll routine `RtlCompareMemoryUlong` (PDB-IPI-verified, ordinal 822, RVA 0x16A740).
/// @param heapBase [in,out] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @param unsignedlong [in] Source type `ULONG`.
/// @return `std::uint64_t`.
using TFnRtlCompareMemoryUlong = std::uint64_t(CBNT_NTAPI*)(void* heapBase, SizeT size, std::uint32_t unsignedlong);
/// @brief Dynamically resolves `RtlCompareMemoryUlong` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareMemoryUlong, NativeError> ResolveRtlCompareMemoryUlong() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareMemoryUlong>(s_cache, ModuleNames::NtDll, "RtlCompareMemoryUlong");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeRtlCompareMemoryUlong(void* heapBase, SizeT size, std::uint32_t unsignedlong) noexcept
{
    const auto fn = ResolveRtlCompareMemoryUlong();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapBase, size, unsignedlong);
}

/// @brief Exported ntdll routine `RtlCompressBuffer` (clean-room binary inference, ordinal 827, RVA 0xF88F0).
/// @param compressionFormatAndEngine [in] Source type `USHORT`.
/// @param uncompressedBuffer [in] Source type `PUCHAR`.
/// @param uncompressedBufferSize [in] Source type `ULONG`.
/// @param compressedBuffer [out] Source type `PUCHAR`.
/// @param compressedBufferSize [in] Source type `ULONG`.
/// @param uncompressedChunkSize [in] Source type `ULONG`.
/// @param finalCompressedSize [out] Source type `PULONG`.
/// @param workSpace [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
using TFnRtlCompressBuffer = NtStatus(CBNT_NTAPI*)(
    std::uint16_t compressionFormatAndEngine,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t uncompressedChunkSize,
    std::uint32_t* finalCompressedSize,
    void* workSpace);
/// @brief Dynamically resolves `RtlCompressBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompressBuffer, NativeError> ResolveRtlCompressBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompressBuffer>(s_cache, ModuleNames::NtDll, "RtlCompressBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompressBuffer(
    std::uint16_t compressionFormatAndEngine,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t uncompressedChunkSize,
    std::uint32_t* finalCompressedSize,
    void* workSpace) noexcept
{
    const auto fn = ResolveRtlCompressBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compressionFormatAndEngine, uncompressedBuffer, uncompressedBufferSize, compressedBuffer, compressedBufferSize, uncompressedChunkSize, finalCompressedSize, workSpace);
}

/// @brief Exported ntdll routine `RtlComputeCrc32` (clean-room binary inference, ordinal 828, RVA 0x104890).
/// @param partialCrc [in] Source type `ULONG`.
/// @param compressedData [in] Source type `const void*`.
/// @param length [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlComputeCrc32 = std::uint32_t(CBNT_NTAPI*)(
    std::uint32_t partialCrc,
    const void* compressedData,
    std::uint32_t length);
/// @brief Dynamically resolves `RtlComputeCrc32` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlComputeCrc32, NativeError> ResolveRtlComputeCrc32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlComputeCrc32>(s_cache, ModuleNames::NtDll, "RtlComputeCrc32");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlComputeCrc32(
    std::uint32_t partialCrc,
    const void* compressedData,
    std::uint32_t length) noexcept
{
    const auto fn = ResolveRtlComputeCrc32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(partialCrc, compressedData, length);
}

/// @brief Exported ntdll routine `RtlComputeImportTableHash` (clean-room binary inference, ordinal 829, RVA 0x13B100).
/// @param fileHandle [in,optional] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outHeaders [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateSection`, `NtMapViewOfSection`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnRtlComputeImportTableHash = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, ULongPtr parameter, void* outHeaders);
/// @brief Dynamically resolves `RtlComputeImportTableHash` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlComputeImportTableHash, NativeError> ResolveRtlComputeImportTableHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlComputeImportTableHash>(s_cache, ModuleNames::NtDll, "RtlComputeImportTableHash");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlComputeImportTableHash(NtHandle fileHandle, ULongPtr parameter, void* outHeaders) noexcept
{
    const auto fn = ResolveRtlComputeImportTableHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, parameter, outHeaders);
}

/// @brief Exported ntdll routine `RtlComputePrivatizedDllName_U` (clean-room binary inference, ordinal 830, RVA 0x102E10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param objectPointer3 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlComputePrivatizedDllName_U = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, void* objectPointer3);
/// @brief Dynamically resolves `RtlComputePrivatizedDllName_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlComputePrivatizedDllName_U, NativeError> ResolveRtlComputePrivatizedDllName_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlComputePrivatizedDllName_U>(s_cache, ModuleNames::NtDll, "RtlComputePrivatizedDllName_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlComputePrivatizedDllName_U(void* objectPointer, void* objectPointer2, void* objectPointer3) noexcept
{
    const auto fn = ResolveRtlComputePrivatizedDllName_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, objectPointer3);
}

/// @brief Exported ntdll routine `RtlContractHashTable` (clean-room binary inference, ordinal 835, RVA 0xE27F0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlContractHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlContractHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlContractHashTable, NativeError> ResolveRtlContractHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlContractHashTable>(s_cache, ModuleNames::NtDll, "RtlContractHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlContractHashTable(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlContractHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlCopyBitMap` (clean-room binary inference, ordinal 844, RVA 0x141EE0).
/// @param bitMapHeader [in,out] Source type `PRTL_BITMAP`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCopyBitMap = void(CBNT_NTAPI*)(RtlBitmap* bitMapHeader, void* objectPointer, void* destination);
/// @brief Dynamically resolves `RtlCopyBitMap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyBitMap, NativeError> ResolveRtlCopyBitMap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyBitMap>(s_cache, ModuleNames::NtDll, "RtlCopyBitMap");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyBitMap(RtlBitmap* bitMapHeader, void* objectPointer, void* destination) noexcept
{
    const auto fn = ResolveRtlCopyBitMap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, objectPointer, destination);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyContext` (clean-room binary inference, ordinal 845, RVA 0xD8660).
/// @param crossPlatformContext [in,out] Source type `PVOID`.
/// @param contextFlags [in] Source type `ULONG`.
/// @param crossPlatformContext2 [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CopyContext`
using TFnRtlCopyContext = NtStatus(CBNT_NTAPI*)(
    void* crossPlatformContext,
    std::uint32_t contextFlags,
    void* crossPlatformContext2);
/// @brief Dynamically resolves `RtlCopyContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyContext, NativeError> ResolveRtlCopyContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyContext>(s_cache, ModuleNames::NtDll, "RtlCopyContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCopyContext(
    void* crossPlatformContext,
    std::uint32_t contextFlags,
    void* crossPlatformContext2) noexcept
{
    const auto fn = ResolveRtlCopyContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossPlatformContext, contextFlags, crossPlatformContext2);
}

/// @brief Exported ntdll routine `RtlCopyExtendedContext` (clean-room binary inference, ordinal 846, RVA 0x149330).
/// @param destination [in] Source type `ULONG_PTR`.
/// @param contextFlags [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCopyExtendedContext = void(CBNT_NTAPI*)(ULongPtr destination, ULongPtr contextFlags, const void* source);
/// @brief Dynamically resolves `RtlCopyExtendedContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyExtendedContext, NativeError> ResolveRtlCopyExtendedContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyExtendedContext>(s_cache, ModuleNames::NtDll, "RtlCopyExtendedContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyExtendedContext(ULongPtr destination, ULongPtr contextFlags, const void* source) noexcept
{
    const auto fn = ResolveRtlCopyExtendedContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, contextFlags, source);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyLuid` (clean-room binary inference, ordinal 847, RVA 0xE7F70).
/// @param luid [in,out] Source type `PLUID`.
/// @param userSid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlCopyLuid = void(CBNT_NTAPI*)(LUID* luid, void* userSid);
/// @brief Dynamically resolves `RtlCopyLuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyLuid, NativeError> ResolveRtlCopyLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyLuid>(s_cache, ModuleNames::NtDll, "RtlCopyLuid");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyLuid(LUID* luid, void* userSid) noexcept
{
    const auto fn = ResolveRtlCopyLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(luid, userSid);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyLuidAndAttributesArray` (clean-room binary inference, ordinal 848, RVA 0x13E2A0).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCopyLuidAndAttributesArray = void(CBNT_NTAPI*)(ULongPtr enabled, ULongPtr parameter, void* outputPointer);
/// @brief Dynamically resolves `RtlCopyLuidAndAttributesArray` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyLuidAndAttributesArray, NativeError> ResolveRtlCopyLuidAndAttributesArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyLuidAndAttributesArray>(s_cache, ModuleNames::NtDll, "RtlCopyLuidAndAttributesArray");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyLuidAndAttributesArray(ULongPtr enabled, ULongPtr parameter, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCopyLuidAndAttributesArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(enabled, parameter, outputPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyMappedMemory` (clean-room binary inference, ordinal 849, RVA 0xF9490).
/// @param destination [out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCopyMappedMemory = void(CBNT_NTAPI*)(void* destination, const void* source, SizeT length);
/// @brief Dynamically resolves `RtlCopyMappedMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyMappedMemory, NativeError> ResolveRtlCopyMappedMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyMappedMemory>(s_cache, ModuleNames::NtDll, "RtlCopyMappedMemory");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyMappedMemory(void* destination, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveRtlCopyMappedMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, source, length);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyMemory` (SDK-verified, ordinal 850, RVA 0x16BBC0).
/// @param destination [in] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Win32 callers: `ntdll!RtlConvertDeviceFamilyInfoToString`, `ntdll!RtlConvertSidToUnicodeString`, `ntdll!RtlCreateUnicodeString`, `ntdll!RtlIpv6StringToAddressA`, `ntdll!RtlIpv6StringToAddressW`, `ntdll!RtlNormalizeSecurityDescriptor`
using TFnRtlCopyMemory = void(CBNT_NTAPI*)(void* destination, const void* source, SizeT length);
/// @brief Dynamically resolves `RtlCopyMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyMemory, NativeError> ResolveRtlCopyMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyMemory>(s_cache, ModuleNames::NtDll, "RtlCopyMemory");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyMemory(void* destination, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveRtlCopyMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, source, length);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyMemoryNonTemporal` (manual-audited, ordinal 851, RVA 0x16A770).
/// @param destination [out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Verified against ntdll.pdb LF_FUNC_ID + wntdll.pdb S_PUB32 `_RtlCopyMemoryNonTemporal@12` (SIZE_T length).
/// @note Win32 callers: `ntdll!RtlWriteNonVolatileMemory`
using TFnRtlCopyMemoryNonTemporal = void(CBNT_NTAPI*)(void* destination, const void* source, SizeT length);
/// @brief Dynamically resolves `RtlCopyMemoryNonTemporal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyMemoryNonTemporal, NativeError> ResolveRtlCopyMemoryNonTemporal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyMemoryNonTemporal>(s_cache, ModuleNames::NtDll, "RtlCopyMemoryNonTemporal");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyMemoryNonTemporal(void* destination, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveRtlCopyMemoryNonTemporal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, source, length);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyMemoryStreamTo` (manual-audited, ordinal 852, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param pstm [in,out] Source type `PVOID`.
/// @param cb [in] Source type `ULARGE_INTEGER`.
/// @param read [out,optional] Source type `PULARGE_INTEGER`.
/// @param written [out,optional] Source type `PULARGE_INTEGER`.
/// @return `std::int32_t`.
/// @note IStream::CopyTo: 4+4+8+4+4 = 24B (SysWOW64 ret 18h).
using TFnRtlCopyMemoryStreamTo = std::int32_t(CBNT_NTAPI*)(
    void* stream,
    void* pstm,
    ULARGE_INTEGER cb,
    ULARGE_INTEGER* read,
    ULARGE_INTEGER* written);
/// @brief Dynamically resolves `RtlCopyMemoryStreamTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyMemoryStreamTo, NativeError> ResolveRtlCopyMemoryStreamTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyMemoryStreamTo>(s_cache, ModuleNames::NtDll, "RtlCopyMemoryStreamTo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlCopyMemoryStreamTo(
    void* stream,
    void* pstm,
    ULARGE_INTEGER cb,
    ULARGE_INTEGER* read,
    ULARGE_INTEGER* written) noexcept
{
    const auto fn = ResolveRtlCopyMemoryStreamTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pstm, cb, read, written);
}

/// @brief Exported ntdll routine `RtlCopyOutOfProcessMemoryStreamTo` (manual-audited, ordinal 853, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param pstm [in,out] Source type `PVOID`.
/// @param cb [in] Source type `ULARGE_INTEGER`.
/// @param read [out,optional] Source type `PULARGE_INTEGER`.
/// @param written [out,optional] Source type `PULARGE_INTEGER`.
/// @return `std::int32_t`.
/// @note IStream::CopyTo out-of-process: 4+4+8+4+4 = 24B (SysWOW64 ret 18h).
using TFnRtlCopyOutOfProcessMemoryStreamTo = std::int32_t(CBNT_NTAPI*)(
    void* stream,
    void* pstm,
    ULARGE_INTEGER cb,
    ULARGE_INTEGER* read,
    ULARGE_INTEGER* written);
/// @brief Dynamically resolves `RtlCopyOutOfProcessMemoryStreamTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyOutOfProcessMemoryStreamTo, NativeError> ResolveRtlCopyOutOfProcessMemoryStreamTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyOutOfProcessMemoryStreamTo>(s_cache, ModuleNames::NtDll, "RtlCopyOutOfProcessMemoryStreamTo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlCopyOutOfProcessMemoryStreamTo(
    void* stream,
    void* pstm,
    ULARGE_INTEGER cb,
    ULARGE_INTEGER* read,
    ULARGE_INTEGER* written) noexcept
{
    const auto fn = ResolveRtlCopyOutOfProcessMemoryStreamTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pstm, cb, read, written);
}

/// @brief Exported ntdll routine `RtlCopySecurityDescriptor` (clean-room binary inference, ordinal 854, RVA 0xF36C0).
/// @param source [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlCopySecurityDescriptor = NtStatus(CBNT_NTAPI*)(const void* source, void* outputPointer);
/// @brief Dynamically resolves `RtlCopySecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopySecurityDescriptor, NativeError> ResolveRtlCopySecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopySecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlCopySecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCopySecurityDescriptor(const void* source, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCopySecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, outputPointer);
}

/// @brief Exported ntdll routine `RtlCopySid` (manual-audited, ordinal 855, RVA 0xAB880).
/// @param destinationSidLength [in] Source type `ULONG`.
/// @param destinationSid [out] Source type `PSID`.
/// @param sourceSid [in] Source type `PSID`.
/// @return `NtStatus`.
/// @note Copies the header and subauthorities from an existing SID into caller storage when the destination has sufficient capacity. Both x86 images have a 12-byte argument area.
/// @note Win32 callers: `advapi32!AddConditionalAce`, `advapi32!ConvertStringSidToSidW`, `kernelbase!CopySid`, `sechost!ConvertStringSidToSidW`, `sechost!LsaICLookupNames`
using TFnRtlCopySid = NtStatus(CBNT_NTAPI*)(std::uint32_t destinationSidLength, PSID destinationSid, PSID sourceSid);
/// @brief Dynamically resolves `RtlCopySid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopySid, NativeError> ResolveRtlCopySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopySid>(s_cache, ModuleNames::NtDll, "RtlCopySid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCopySid(std::uint32_t destinationSidLength, PSID destinationSid, PSID sourceSid) noexcept
{
    const auto fn = ResolveRtlCopySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationSidLength, destinationSid, sourceSid);
}

/// @brief Exported ntdll routine `RtlCopySidAndAttributesArray` (clean-room binary inference, ordinal 856, RVA 0x13E2D0).
/// @param sid [in] Source type `ULONG_PTR`.
/// @param sidAndAttributesArrayData [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param destinationSid [out] Source type `PSID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
using TFnRtlCopySidAndAttributesArray = NtStatus(CBNT_NTAPI*)(
    ULongPtr sid,
    ULongPtr sidAndAttributesArrayData,
    ULongPtr length,
    ULongPtr parameter,
    void* destinationSid,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlCopySidAndAttributesArray` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopySidAndAttributesArray, NativeError> ResolveRtlCopySidAndAttributesArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopySidAndAttributesArray>(s_cache, ModuleNames::NtDll, "RtlCopySidAndAttributesArray");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCopySidAndAttributesArray(
    ULongPtr sid,
    ULongPtr sidAndAttributesArrayData,
    ULongPtr length,
    ULongPtr parameter,
    void* destinationSid,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlCopySidAndAttributesArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, sidAndAttributesArrayData, length, parameter, destinationSid, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlCrc32` (SDK-verified, ordinal 859, RVA 0xF7B40).
/// @param buffer [in] Source type `const void*`.
/// @param size [in] Source type `size_t`.
/// @param initialCrc [in] Source type `DWORD`.
/// @return `std::uint32_t`.
using TFnRtlCrc32 = std::uint32_t(CBNT_NTAPI*)(const void* buffer, SizeT size, std::uint32_t initialCrc);
/// @brief Dynamically resolves `RtlCrc32` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCrc32, NativeError> ResolveRtlCrc32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCrc32>(s_cache, ModuleNames::NtDll, "RtlCrc32");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlCrc32(const void* buffer, SizeT size, std::uint32_t initialCrc) noexcept
{
    const auto fn = ResolveRtlCrc32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, size, initialCrc);
}

/// @brief Exported ntdll routine `RtlCrc64` (SDK-verified, ordinal 860, RVA 0x10D720).
/// @param buffer [in] Source type `const void*`.
/// @param size [in] Source type `size_t`.
/// @param initialCrc [in] Source type `ULONGLONG`.
/// @return `std::uint64_t`.
using TFnRtlCrc64 = std::uint64_t(CBNT_NTAPI*)(const void* buffer, SizeT size, std::uint64_t initialCrc);
/// @brief Dynamically resolves `RtlCrc64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCrc64, NativeError> ResolveRtlCrc64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCrc64>(s_cache, ModuleNames::NtDll, "RtlCrc64");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeRtlCrc64(const void* buffer, SizeT size, std::uint64_t initialCrc) noexcept
{
    const auto fn = ResolveRtlCrc64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, size, initialCrc);
}

/// @brief Exported ntdll routine `RtlCreateHashTable` (clean-room binary inference, ordinal 869, RVA 0x104310).
/// @param hashTable [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlCreateHashTable = void(CBNT_NTAPI*)(ULongPtr hashTable, SizeT size, void* baseAddress);
/// @brief Dynamically resolves `RtlCreateHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateHashTable, NativeError> ResolveRtlCreateHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateHashTable>(s_cache, ModuleNames::NtDll, "RtlCreateHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCreateHashTable(ULongPtr hashTable, SizeT size, void* baseAddress) noexcept
{
    const auto fn = ResolveRtlCreateHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hashTable, size, baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateHashTableEx` (clean-room binary inference, ordinal 870, RVA 0x1491D0).
/// @param hashTable [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param baseAddress2 [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlCreateHashTableEx = void(CBNT_NTAPI*)(ULongPtr hashTable, SizeT size, void* baseAddress, void* baseAddress2);
/// @brief Dynamically resolves `RtlCreateHashTableEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateHashTableEx, NativeError> ResolveRtlCreateHashTableEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateHashTableEx>(s_cache, ModuleNames::NtDll, "RtlCreateHashTableEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCreateHashTableEx(ULongPtr hashTable, SizeT size, void* baseAddress, void* baseAddress2) noexcept
{
    const auto fn = ResolveRtlCreateHashTableEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hashTable, size, baseAddress, baseAddress2);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateHeap` (clean-room binary inference, ordinal 871, RVA 0x692D0).
/// @param flags [in] Source type `ULONG`.
/// @param heapBase [in,optional] Source type `PVOID`.
/// @param reserveSize [in,optional] Source type `SIZE_T`.
/// @param commitSize [in,optional] Source type `SIZE_T`.
/// @param lock [in,optional] Source type `PVOID`.
/// @param parameters [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQueryVirtualMemory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!HeapCreate`
using TFnRtlCreateHeap = void*(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* heapBase,
    SizeT reserveSize,
    SizeT commitSize,
    void* lock,
    void* parameters);
/// @brief Dynamically resolves `RtlCreateHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateHeap, NativeError> ResolveRtlCreateHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateHeap>(s_cache, ModuleNames::NtDll, "RtlCreateHeap");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlCreateHeap(
    std::uint32_t flags,
    void* heapBase,
    SizeT reserveSize,
    SizeT commitSize,
    void* lock,
    void* parameters) noexcept
{
    const auto fn = ResolveRtlCreateHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, heapBase, reserveSize, commitSize, lock, parameters);
}

/// @brief Exported ntdll routine `RtlCreateMemoryBlockLookaside` (clean-room binary inference, ordinal 872, RVA 0x70130).
/// @param outputPointer [out] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param size2 [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlCreateMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    ULongPtr enabled,
    SizeT size,
    ULongPtr parameter,
    SizeT size2);
/// @brief Dynamically resolves `RtlCreateMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateMemoryBlockLookaside, NativeError> ResolveRtlCreateMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlCreateMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateMemoryBlockLookaside(
    void* outputPointer,
    ULongPtr enabled,
    SizeT size,
    ULongPtr parameter,
    SizeT size2) noexcept
{
    const auto fn = ResolveRtlCreateMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, enabled, size, parameter, size2);
}

/// @brief Exported ntdll routine `RtlCreateMemoryZone` (clean-room binary inference, ordinal 873, RVA 0x70370).
/// @param outputPointer [out] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlCreateMemoryZone = NtStatus(CBNT_NTAPI*)(void* outputPointer, SizeT size, ULongPtr enabled);
/// @brief Dynamically resolves `RtlCreateMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateMemoryZone, NativeError> ResolveRtlCreateMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateMemoryZone>(s_cache, ModuleNames::NtDll, "RtlCreateMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateMemoryZone(void* outputPointer, SizeT size, ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlCreateMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, size, enabled);
}

/// @brief Exported ntdll routine `RtlCreateTagHeap` (clean-room binary inference, ordinal 883, RVA 0xF2D70).
/// @param source [out,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param tagPrefix [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
using TFnRtlCreateTagHeap = NtStatus(CBNT_NTAPI*)(void* source, ULongPtr flags, ULongPtr tagPrefix, void* outputPointer);
/// @brief Dynamically resolves `RtlCreateTagHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateTagHeap, NativeError> ResolveRtlCreateTagHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateTagHeap>(s_cache, ModuleNames::NtDll, "RtlCreateTagHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateTagHeap(void* source, ULongPtr flags, ULongPtr tagPrefix, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateTagHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, flags, tagPrefix, outputPointer);
}

/// @brief Exported ntdll routine `RtlCreateVirtualAccountSid` (clean-room binary inference, ordinal 896, RVA 0xD0DA0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputWord [out] Source type `PUSHORT`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlCreateVirtualAccountSid = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr parameter,
    std::uint16_t* outputWord,
    void* outputPointer);
/// @brief Dynamically resolves `RtlCreateVirtualAccountSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateVirtualAccountSid, NativeError> ResolveRtlCreateVirtualAccountSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateVirtualAccountSid>(s_cache, ModuleNames::NtDll, "RtlCreateVirtualAccountSid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateVirtualAccountSid(
    void* objectPointer,
    ULongPtr parameter,
    std::uint16_t* outputWord,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateVirtualAccountSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, outputWord, outputPointer);
}

/// @brief Exported ntdll routine `RtlDecompressBuffer` (clean-room binary inference, ordinal 908, RVA 0x148E60).
/// @param compressionFormat [in] Source type `USHORT`.
/// @param uncompressedBuffer [out] Source type `PUCHAR`.
/// @param uncompressedBufferSize [in] Source type `ULONG`.
/// @param compressedBuffer [in] Source type `PUCHAR`.
/// @param compressedBufferSize [in] Source type `ULONG`.
/// @param finalUncompressedSize [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlDecompressBuffer = NtStatus(CBNT_NTAPI*)(
    std::uint16_t compressionFormat,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t* finalUncompressedSize);
/// @brief Dynamically resolves `RtlDecompressBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecompressBuffer, NativeError> ResolveRtlDecompressBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecompressBuffer>(s_cache, ModuleNames::NtDll, "RtlDecompressBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDecompressBuffer(
    std::uint16_t compressionFormat,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t* finalUncompressedSize) noexcept
{
    const auto fn = ResolveRtlDecompressBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compressionFormat, uncompressedBuffer, uncompressedBufferSize, compressedBuffer, compressedBufferSize, finalUncompressedSize);
}

/// @brief Exported ntdll routine `RtlDecompressBufferEx` (clean-room binary inference, ordinal 909, RVA 0xF9640).
/// @param compressionFormat [in] Source type `ULONG_PTR`.
/// @param uncompressedBuffer [out] Source type `PUCHAR`.
/// @param uncompressedBufferSize [in] Source type `ULONG`.
/// @param compressedBuffer [out] Source type `PUCHAR`.
/// @param compressedBufferSize [in] Source type `ULONG`.
/// @param finalUncompressedSize [out] Source type `PULONG`.
/// @param workSpace [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
using TFnRtlDecompressBufferEx = NtStatus(CBNT_NTAPI*)(
    ULongPtr compressionFormat,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t* finalUncompressedSize,
    ULongPtr workSpace);
/// @brief Dynamically resolves `RtlDecompressBufferEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecompressBufferEx, NativeError> ResolveRtlDecompressBufferEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecompressBufferEx>(s_cache, ModuleNames::NtDll, "RtlDecompressBufferEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDecompressBufferEx(
    ULongPtr compressionFormat,
    std::uint8_t* uncompressedBuffer,
    std::uint32_t uncompressedBufferSize,
    std::uint8_t* compressedBuffer,
    std::uint32_t compressedBufferSize,
    std::uint32_t* finalUncompressedSize,
    ULongPtr workSpace) noexcept
{
    const auto fn = ResolveRtlDecompressBufferEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compressionFormat, uncompressedBuffer, uncompressedBufferSize, compressedBuffer, compressedBufferSize, finalUncompressedSize, workSpace);
}

/// @brief Exported ntdll routine `RtlDecompressFragment` (clean-room binary inference, ordinal 910, RVA 0x148EE0).
/// @param compressionFormat [in] Source type `ULONG_PTR`.
/// @param uncompressedFragment [in] Source type `ULONG_PTR`.
/// @param uncompressedFragmentSize [in] Source type `ULONG_PTR`.
/// @param compressedBuffer [in] Source type `ULONG_PTR`.
/// @param compressedBufferSize [in] Source type `ULONG_PTR`.
/// @param fragmentOffset [in] Source type `ULONG_PTR`.
/// @param finalUncompressedSize [in] Source type `ULONG_PTR`.
/// @param workSpace [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
using TFnRtlDecompressFragment = NtStatus(CBNT_NTAPI*)(
    ULongPtr compressionFormat,
    ULongPtr uncompressedFragment,
    ULongPtr uncompressedFragmentSize,
    ULongPtr compressedBuffer,
    ULongPtr compressedBufferSize,
    ULongPtr fragmentOffset,
    ULongPtr finalUncompressedSize,
    ULongPtr workSpace);
/// @brief Dynamically resolves `RtlDecompressFragment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecompressFragment, NativeError> ResolveRtlDecompressFragment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecompressFragment>(s_cache, ModuleNames::NtDll, "RtlDecompressFragment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDecompressFragment(
    ULongPtr compressionFormat,
    ULongPtr uncompressedFragment,
    ULongPtr uncompressedFragmentSize,
    ULongPtr compressedBuffer,
    ULongPtr compressedBufferSize,
    ULongPtr fragmentOffset,
    ULongPtr finalUncompressedSize,
    ULongPtr workSpace) noexcept
{
    const auto fn = ResolveRtlDecompressFragment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compressionFormat, uncompressedFragment, uncompressedFragmentSize, compressedBuffer, compressedBufferSize, fragmentOffset, finalUncompressedSize, workSpace);
}

/// @brief Exported ntdll routine `RtlDeleteCriticalSection` (PDB-IPI-verified, ordinal 918, RVA 0x69920).
/// @param rtlCriticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Kernel path: `NtClose`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!FindClose`
using TFnRtlDeleteCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlDeleteCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteCriticalSection, NativeError> ResolveRtlDeleteCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteCriticalSection>(s_cache, ModuleNames::NtDll, "RtlDeleteCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteCriticalSection(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlDeleteCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlCriticalSection);
}

/// @brief Exported ntdll routine `RtlDeleteElementGenericTable` (manual-audited, ordinal 919, RVA 0xC4600).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Uses the comparison callback to find a record in the splay table. A match removes the node, updates the count and invokes the release callback. Both x86 images have a 8-byte argument area.
using TFnRtlDeleteElementGenericTable = NtBoolean(CBNT_NTAPI*)(RtlGenericTable* table, void* buffer);
/// @brief Dynamically resolves `RtlDeleteElementGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteElementGenericTable, NativeError> ResolveRtlDeleteElementGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteElementGenericTable>(s_cache, ModuleNames::NtDll, "RtlDeleteElementGenericTable");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDeleteElementGenericTable(RtlGenericTable* table, void* buffer) noexcept
{
    const auto fn = ResolveRtlDeleteElementGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer);
}

/// @brief Exported ntdll routine `RtlDeleteElementGenericTableAvl` (manual-audited, ordinal 920, RVA 0x17DC0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Uses the comparison callback to find a record in the AVL table. A match removes the node, updates the count and invokes the release callback. Both x86 images have a 8-byte argument area.
using TFnRtlDeleteElementGenericTableAvl = NtBoolean(CBNT_NTAPI*)(RtlAvlTable* table, void* buffer);
/// @brief Dynamically resolves `RtlDeleteElementGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteElementGenericTableAvl, NativeError> ResolveRtlDeleteElementGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteElementGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlDeleteElementGenericTableAvl");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDeleteElementGenericTableAvl(RtlAvlTable* table, void* buffer) noexcept
{
    const auto fn = ResolveRtlDeleteElementGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer);
}

/// @brief Exported ntdll routine `RtlDeleteElementGenericTableAvlEx` (manual-audited, ordinal 921, RVA 0x18920).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param nodeOrParent [in] Source type `PVOID`.
/// @return `void`.
/// @note Removes a known AVL node without a second key search. The routine adjusts the count and releases the node through the table's free callback. Both x86 images have a 8-byte argument area.
using TFnRtlDeleteElementGenericTableAvlEx = void(CBNT_NTAPI*)(RtlAvlTable* table, void* nodeOrParent);
/// @brief Dynamically resolves `RtlDeleteElementGenericTableAvlEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteElementGenericTableAvlEx, NativeError> ResolveRtlDeleteElementGenericTableAvlEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteElementGenericTableAvlEx>(s_cache, ModuleNames::NtDll, "RtlDeleteElementGenericTableAvlEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteElementGenericTableAvlEx(RtlAvlTable* table, void* nodeOrParent) noexcept
{
    const auto fn = ResolveRtlDeleteElementGenericTableAvlEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(table, nodeOrParent);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteHashTable` (clean-room binary inference, ordinal 924, RVA 0xE2D30).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlDeleteHashTable = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlDeleteHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteHashTable, NativeError> ResolveRtlDeleteHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteHashTable>(s_cache, ModuleNames::NtDll, "RtlDeleteHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteHashTable(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlDeleteHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlDeregisterSecureMemoryCacheCallback` (clean-room binary inference, ordinal 935, RVA 0x149E20).
/// @param callBack [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!RemoveSecureMemoryCacheCallback`
using TFnRtlDeregisterSecureMemoryCacheCallback = NtStatus(CBNT_NTAPI*)(ULongPtr callBack);
/// @brief Dynamically resolves `RtlDeregisterSecureMemoryCacheCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeregisterSecureMemoryCacheCallback, NativeError> ResolveRtlDeregisterSecureMemoryCacheCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeregisterSecureMemoryCacheCallback>(s_cache, ModuleNames::NtDll, "RtlDeregisterSecureMemoryCacheCallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeregisterSecureMemoryCacheCallback(ULongPtr callBack) noexcept
{
    const auto fn = ResolveRtlDeregisterSecureMemoryCacheCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callBack);
}

/// @brief Exported ntdll routine `RtlDestroyHeap` (clean-room binary inference, ordinal 942, RVA 0x68D80).
/// @param heapHandle [out,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!HeapDestroy`
using TFnRtlDestroyHeap = void*(CBNT_NTAPI*)(void* heapHandle);
/// @brief Dynamically resolves `RtlDestroyHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyHeap, NativeError> ResolveRtlDestroyHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyHeap>(s_cache, ModuleNames::NtDll, "RtlDestroyHeap");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlDestroyHeap(void* heapHandle) noexcept
{
    const auto fn = ResolveRtlDestroyHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle);
}

/// @brief Exported ntdll routine `RtlDestroyMemoryBlockLookaside` (clean-room binary inference, ordinal 943, RVA 0x105550).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlDestroyMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlDestroyMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyMemoryBlockLookaside, NativeError> ResolveRtlDestroyMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlDestroyMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyMemoryBlockLookaside(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlDestroyMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlDestroyMemoryZone` (clean-room binary inference, ordinal 944, RVA 0x1055B0).
/// @param memoryZoneHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtFreeVirtualMemory`
using TFnRtlDestroyMemoryZone = NtStatus(CBNT_NTAPI*)(ULongPtr memoryZoneHandle);
/// @brief Dynamically resolves `RtlDestroyMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyMemoryZone, NativeError> ResolveRtlDestroyMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyMemoryZone>(s_cache, ModuleNames::NtDll, "RtlDestroyMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyMemoryZone(ULongPtr memoryZoneHandle) noexcept
{
    const auto fn = ResolveRtlDestroyMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryZoneHandle);
}

/// @brief Exported ntdll routine `RtlDetectHeapLeaks` (clean-room binary inference, ordinal 947, RVA 0x101940).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlDetectHeapLeaks = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDetectHeapLeaks` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDetectHeapLeaks, NativeError> ResolveRtlDetectHeapLeaks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDetectHeapLeaks>(s_cache, ModuleNames::NtDll, "RtlDetectHeapLeaks");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDetectHeapLeaks() noexcept
{
    const auto fn = ResolveRtlDetectHeapLeaks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlDisownModuleHeapAllocation` (manual-audited, ordinal 950, RVA 0xF76E0).
/// @param heapHandle [in] Source type `HANDLE`.
/// @param allocation [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Retired no-op stub on x64; SysWOW64 ret 8 (2 params).
using TFnRtlDisownModuleHeapAllocation = NtStatus(CBNT_NTAPI*)(NtHandle heapHandle, void* allocation);
/// @brief Dynamically resolves `RtlDisownModuleHeapAllocation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDisownModuleHeapAllocation, NativeError> ResolveRtlDisownModuleHeapAllocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDisownModuleHeapAllocation>(s_cache, ModuleNames::NtDll, "RtlDisownModuleHeapAllocation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDisownModuleHeapAllocation(NtHandle heapHandle, void* allocation) noexcept
{
    const auto fn = ResolveRtlDisownModuleHeapAllocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, allocation);
}

/// @brief Exported ntdll routine `RtlDnsHostNameToComputerName` (clean-room binary inference, ordinal 952, RVA 0xD2500).
/// @param objectPointer [in] Source type `PVOID`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @param inputBlock16Length [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlDnsHostNameToComputerName = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    const void* inputBlock16,
    ULongPtr inputBlock16Length);
/// @brief Dynamically resolves `RtlDnsHostNameToComputerName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDnsHostNameToComputerName, NativeError> ResolveRtlDnsHostNameToComputerName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDnsHostNameToComputerName>(s_cache, ModuleNames::NtDll, "RtlDnsHostNameToComputerName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDnsHostNameToComputerName(
    void* objectPointer,
    const void* inputBlock16,
    ULongPtr inputBlock16Length) noexcept
{
    const auto fn = ResolveRtlDnsHostNameToComputerName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, inputBlock16, inputBlock16Length);
}

/// @brief Exported ntdll routine `RtlEnableEarlyCriticalSectionEventCreation` (clean-room binary inference, ordinal 970, RVA 0x13FF80).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlEnableEarlyCriticalSectionEventCreation = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlEnableEarlyCriticalSectionEventCreation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnableEarlyCriticalSectionEventCreation, NativeError> ResolveRtlEnableEarlyCriticalSectionEventCreation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnableEarlyCriticalSectionEventCreation>(s_cache, ModuleNames::NtDll, "RtlEnableEarlyCriticalSectionEventCreation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnableEarlyCriticalSectionEventCreation() noexcept
{
    const auto fn = ResolveRtlEnableEarlyCriticalSectionEventCreation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlEndEnumerationHashTable` (clean-room binary inference, ordinal 977, RVA 0xF79B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEndEnumerationHashTable = void(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlEndEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEndEnumerationHashTable, NativeError> ResolveRtlEndEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEndEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlEndEnumerationHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlEndEnumerationHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlEndEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, objectPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlEndStrongEnumerationHashTable` (clean-room binary inference, ordinal 978, RVA 0xFA5F0).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlEndStrongEnumerationHashTable = void(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `RtlEndStrongEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEndStrongEnumerationHashTable, NativeError> ResolveRtlEndStrongEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEndStrongEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlEndStrongEnumerationHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlEndStrongEnumerationHashTable(ULongPtr reserved1, ULongPtr reserved2) noexcept
{
    const auto fn = ResolveRtlEndStrongEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(reserved1, reserved2);
    return {};
}

/// @brief Exported ntdll routine `RtlEndWeakEnumerationHashTable` (clean-room binary inference, ordinal 979, RVA 0x1491E0).
/// @param hashTable [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEndWeakEnumerationHashTable = void(CBNT_NTAPI*)(ULongPtr hashTable, ULongPtr count);
/// @brief Dynamically resolves `RtlEndWeakEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEndWeakEnumerationHashTable, NativeError> ResolveRtlEndWeakEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEndWeakEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlEndWeakEnumerationHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlEndWeakEnumerationHashTable(ULongPtr hashTable, ULongPtr count) noexcept
{
    const auto fn = ResolveRtlEndWeakEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hashTable, count);
    return {};
}

/// @brief Exported ntdll routine `RtlEnterCriticalSection` (PDB-IPI-verified, ordinal 980, RVA 0x1CEA0).
/// @param rtlCriticalSection [in,out,optional] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
/// @note Win32 callers: `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `advapi32!CreateCodeAuthzLevel`, `advapi32!GetInformationCodeAuthzLevelW`, `advapi32!IdentifyCodeAuthzLevelW`, `advapi32!SaferSetLevelInformation`, `gdi32full!ColorMatchToTarget`
using TFnRtlEnterCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlEnterCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnterCriticalSection, NativeError> ResolveRtlEnterCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnterCriticalSection>(s_cache, ModuleNames::NtDll, "RtlEnterCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnterCriticalSection(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlEnterCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlCriticalSection);
}

/// @brief Exported ntdll routine `RtlEnumProcessHeaps` (clean-room binary inference, ordinal 982, RVA 0x1470E0).
/// @param enumProcessHeapsContext [in] Source type `ULONG_PTR`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEnumProcessHeaps = void(CBNT_NTAPI*)(ULongPtr enumProcessHeapsContext, ULongPtr callbackContext);
/// @brief Dynamically resolves `RtlEnumProcessHeaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumProcessHeaps, NativeError> ResolveRtlEnumProcessHeaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumProcessHeaps>(s_cache, ModuleNames::NtDll, "RtlEnumProcessHeaps");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlEnumProcessHeaps(ULongPtr enumProcessHeapsContext, ULongPtr callbackContext) noexcept
{
    const auto fn = ResolveRtlEnumProcessHeaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(enumProcessHeapsContext, callbackContext);
    return {};
}

/// @brief Exported ntdll routine `RtlEnumerateEntryHashTable` (clean-room binary inference, ordinal 983, RVA 0xE0280).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlEnumerateEntryHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlEnumerateEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateEntryHashTable, NativeError> ResolveRtlEnumerateEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlEnumerateEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnumerateEntryHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlEnumerateEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlEnumerateGenericTable` (manual-audited, ordinal 984, RVA 0xC44C0).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param restart [in] Source type `BOOLEAN`.
/// @return `void*`.
/// @note Walks records of a splay table in key order using traversal state held by the table. Restart the traversal after changing its contents. Both x86 images have a 8-byte argument area.
using TFnRtlEnumerateGenericTable = void*(CBNT_NTAPI*)(RtlGenericTable* table, NtBoolean restart);
/// @brief Dynamically resolves `RtlEnumerateGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateGenericTable, NativeError> ResolveRtlEnumerateGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateGenericTable>(s_cache, ModuleNames::NtDll, "RtlEnumerateGenericTable");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEnumerateGenericTable(RtlGenericTable* table, NtBoolean restart) noexcept
{
    const auto fn = ResolveRtlEnumerateGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, restart);
}

/// @brief Exported ntdll routine `RtlEnumerateGenericTableAvl` (manual-audited, ordinal 985, RVA 0xF44D0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param restart [in] Source type `BOOLEAN`.
/// @return `void*`.
/// @note Walks records of a AVL table in key order using traversal state held by the table. Restart the traversal after changing its contents. Both x86 images have a 8-byte argument area.
using TFnRtlEnumerateGenericTableAvl = void*(CBNT_NTAPI*)(RtlAvlTable* table, NtBoolean restart);
/// @brief Dynamically resolves `RtlEnumerateGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateGenericTableAvl, NativeError> ResolveRtlEnumerateGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlEnumerateGenericTableAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEnumerateGenericTableAvl(RtlAvlTable* table, NtBoolean restart) noexcept
{
    const auto fn = ResolveRtlEnumerateGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, restart);
}

/// @brief Exported ntdll routine `RtlEnumerateGenericTableLikeADirectory` (manual-audited, ordinal 986, RVA 0x149BE0).
/// @param table [in] Source type `PRTL_AVL_TABLE`.
/// @param matchFunction [in,optional] Source type `PRTL_AVL_MATCH_FUNCTION`.
/// @param matchData [in,optional] Source type `PVOID`.
/// @param nextFlag [in] Source type `ULONG`.
/// @param restartKey [in,out] Source type `PVOID*`.
/// @param deleteCount [in,out] Source type `PULONG`.
/// @param buffer [in] Source type `PVOID`.
/// @return `void*`.
/// @note Enumerates AVL records starting at a supplied key or cursor. The deletion count lets the routine detect when it must search again. A callback can restrict the returned records. Both x86 images have a 28-byte argument area.
using TFnRtlEnumerateGenericTableLikeADirectory = void*(CBNT_NTAPI*)(
    RtlAvlTable* table,
    RtlAvlMatchFunction matchFunction,
    void* matchData,
    std::uint32_t nextFlag,
    void** restartKey,
    std::uint32_t* deleteCount,
    void* buffer);
/// @brief Dynamically resolves `RtlEnumerateGenericTableLikeADirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateGenericTableLikeADirectory, NativeError> ResolveRtlEnumerateGenericTableLikeADirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateGenericTableLikeADirectory>(s_cache, ModuleNames::NtDll, "RtlEnumerateGenericTableLikeADirectory");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEnumerateGenericTableLikeADirectory(
    RtlAvlTable* table,
    RtlAvlMatchFunction matchFunction,
    void* matchData,
    std::uint32_t nextFlag,
    void** restartKey,
    std::uint32_t* deleteCount,
    void* buffer) noexcept
{
    const auto fn = ResolveRtlEnumerateGenericTableLikeADirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, matchFunction, matchData, nextFlag, restartKey, deleteCount, buffer);
}

/// @brief Exported ntdll routine `RtlEnumerateGenericTableWithoutSplaying` (manual-audited, ordinal 987, RVA 0xDA920).
/// @param table [in] Source type `PRTL_GENERIC_TABLE`.
/// @param restartKey [in,out] Source type `PVOID*`.
/// @return `void*`.
/// @note Walks the splay table in key order using a cursor owned by the caller. Independent cursors can enumerate the same unchanged table. Both x86 images have a 8-byte argument area.
using TFnRtlEnumerateGenericTableWithoutSplaying = void*(CBNT_NTAPI*)(RtlGenericTable* table, void** restartKey);
/// @brief Dynamically resolves `RtlEnumerateGenericTableWithoutSplaying` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateGenericTableWithoutSplaying, NativeError> ResolveRtlEnumerateGenericTableWithoutSplaying() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateGenericTableWithoutSplaying>(s_cache, ModuleNames::NtDll, "RtlEnumerateGenericTableWithoutSplaying");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEnumerateGenericTableWithoutSplaying(RtlGenericTable* table, void** restartKey) noexcept
{
    const auto fn = ResolveRtlEnumerateGenericTableWithoutSplaying();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, restartKey);
}

/// @brief Exported ntdll routine `RtlEnumerateGenericTableWithoutSplayingAvl` (manual-audited, ordinal 988, RVA 0xE6BE0).
/// @param table [in] Source type `PRTL_AVL_TABLE`.
/// @param restartKey [in,out] Source type `PVOID*`.
/// @return `void*`.
/// @note Walks the AVL table in key order using a cursor owned by the caller. Independent cursors can enumerate the same unchanged table. Both x86 images have a 8-byte argument area.
using TFnRtlEnumerateGenericTableWithoutSplayingAvl = void*(CBNT_NTAPI*)(RtlAvlTable* table, void** restartKey);
/// @brief Dynamically resolves `RtlEnumerateGenericTableWithoutSplayingAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnumerateGenericTableWithoutSplayingAvl, NativeError> ResolveRtlEnumerateGenericTableWithoutSplayingAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnumerateGenericTableWithoutSplayingAvl>(s_cache, ModuleNames::NtDll, "RtlEnumerateGenericTableWithoutSplayingAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEnumerateGenericTableWithoutSplayingAvl(RtlAvlTable* table, void** restartKey) noexcept
{
    const auto fn = ResolveRtlEnumerateGenericTableWithoutSplayingAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, restartKey);
}

/// @brief Exported ntdll routine `RtlEqualComputerName` (clean-room binary inference, ordinal 989, RVA 0x141950).
/// @param length [in] Source type `SIZE_T`.
/// @param length2 [in] Source type `SIZE_T`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEqualComputerName = NtBoolean(CBNT_NTAPI*)(SizeT length, SizeT length2);
/// @brief Dynamically resolves `RtlEqualComputerName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualComputerName, NativeError> ResolveRtlEqualComputerName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualComputerName>(s_cache, ModuleNames::NtDll, "RtlEqualComputerName");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualComputerName(SizeT length, SizeT length2) noexcept
{
    const auto fn = ResolveRtlEqualComputerName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, length2);
}

/// @brief Exported ntdll routine `RtlExpandHashTable` (clean-room binary inference, ordinal 1007, RVA 0xE2950).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlExpandHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlExpandHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExpandHashTable, NativeError> ResolveRtlExpandHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExpandHashTable>(s_cache, ModuleNames::NtDll, "RtlExpandHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlExpandHashTable(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlExpandHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlExtendMemoryBlockLookaside` (clean-room binary inference, ordinal 1009, RVA 0x10CAF0).
/// @param memoryBlockLookasideData [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtFreeVirtualMemory`, `NtLockVirtualMemory`
using TFnRtlExtendMemoryBlockLookaside = void(CBNT_NTAPI*)(ULongPtr memoryBlockLookasideData, SizeT size);
/// @brief Dynamically resolves `RtlExtendMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExtendMemoryBlockLookaside, NativeError> ResolveRtlExtendMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExtendMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlExtendMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlExtendMemoryBlockLookaside(ULongPtr memoryBlockLookasideData, SizeT size) noexcept
{
    const auto fn = ResolveRtlExtendMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(memoryBlockLookasideData, size);
    return {};
}

/// @brief Exported ntdll routine `RtlExtendMemoryZone` (clean-room binary inference, ordinal 1010, RVA 0xF75D0).
/// @param outputStruct [out] Source type `PVOID`.
/// @param size [in,optional] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtFreeVirtualMemory`, `NtLockVirtualMemory`
using TFnRtlExtendMemoryZone = NtStatus(CBNT_NTAPI*)(void* outputStruct, SizeT size);
/// @brief Dynamically resolves `RtlExtendMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExtendMemoryZone, NativeError> ResolveRtlExtendMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExtendMemoryZone>(s_cache, ModuleNames::NtDll, "RtlExtendMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlExtendMemoryZone(void* outputStruct, SizeT size) noexcept
{
    const auto fn = ResolveRtlExtendMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, size);
}

/// @brief Exported ntdll routine `RtlFillMemory` (clean-room binary inference, ordinal 1012, RVA 0x10B800).
/// @param memoryContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFillMemory = void(CBNT_NTAPI*)(ULongPtr memoryContext, ULongPtr length, ULongPtr parameter);
/// @brief Dynamically resolves `RtlFillMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFillMemory, NativeError> ResolveRtlFillMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFillMemory>(s_cache, ModuleNames::NtDll, "RtlFillMemory");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFillMemory(ULongPtr memoryContext, ULongPtr length, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlFillMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(memoryContext, length, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlFillMemoryNonTemporal` (clean-room binary inference, ordinal 1013, RVA 0x16A8B0).
/// @param nvDestination [in] Source type `PVOID`.
/// @param size [in,optional] Source type `SIZE_T`.
/// @param value [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlFillNonVolatileMemory`
using TFnRtlFillMemoryNonTemporal = void(CBNT_NTAPI*)(void* nvDestination, SizeT size, ULongPtr value);
/// @brief Dynamically resolves `RtlFillMemoryNonTemporal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFillMemoryNonTemporal, NativeError> ResolveRtlFillMemoryNonTemporal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFillMemoryNonTemporal>(s_cache, ModuleNames::NtDll, "RtlFillMemoryNonTemporal");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFillMemoryNonTemporal(void* nvDestination, SizeT size, ULongPtr value) noexcept
{
    const auto fn = ResolveRtlFillMemoryNonTemporal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(nvDestination, size, value);
    return {};
}

/// @brief Exported ntdll routine `RtlFillNonVolatileMemory` (SDK-verified, ordinal 1014, RVA 0x14A4C0).
/// @param nvToken [in] Source type `PVOID`.
/// @param nvDestination [in] Source type `void*`.
/// @param size [in] Source type `SIZE_T`.
/// @param value [in] Source type `const BYTE`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`.
using TFnRtlFillNonVolatileMemory = std::uint32_t(CBNT_NTAPI*)(
    void* nvToken,
    void* nvDestination,
    SizeT size,
    std::uint8_t value,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlFillNonVolatileMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFillNonVolatileMemory, NativeError> ResolveRtlFillNonVolatileMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFillNonVolatileMemory>(s_cache, ModuleNames::NtDll, "RtlFillNonVolatileMemory");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFillNonVolatileMemory(
    void* nvToken,
    void* nvDestination,
    SizeT size,
    std::uint8_t value,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlFillNonVolatileMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken, nvDestination, size, value, flags);
}

/// @brief Exported ntdll routine `RtlFinalReleaseOutOfProcessMemoryStream` (manual-audited, ordinal 1015, RVA 0xFA5F0).
/// @param stream [in,out] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlFinalReleaseOutOfProcessMemoryStream = void(CBNT_NTAPI*)(void* stream);
/// @brief Dynamically resolves `RtlFinalReleaseOutOfProcessMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFinalReleaseOutOfProcessMemoryStream, NativeError> ResolveRtlFinalReleaseOutOfProcessMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFinalReleaseOutOfProcessMemoryStream>(s_cache, ModuleNames::NtDll, "RtlFinalReleaseOutOfProcessMemoryStream");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFinalReleaseOutOfProcessMemoryStream(void* stream) noexcept
{
    const auto fn = ResolveRtlFinalReleaseOutOfProcessMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stream);
    return {};
}

/// @brief Exported ntdll routine `RtlFindClearRuns` (clean-room binary inference, ordinal 1024, RVA 0xE1250).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlFindClearRuns = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr enabled);
/// @brief Dynamically resolves `RtlFindClearRuns` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClearRuns, NativeError> ResolveRtlFindClearRuns() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClearRuns>(s_cache, ModuleNames::NtDll, "RtlFindClearRuns");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindClearRuns(
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlFindClearRuns();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, parameter2, enabled);
}

/// @brief Exported ntdll routine `RtlFindLastBackwardRunClear` (clean-room binary inference, ordinal 1027, RVA 0xF5310).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindLastBackwardRunClear = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags, void* outputPointer);
/// @brief Dynamically resolves `RtlFindLastBackwardRunClear` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindLastBackwardRunClear, NativeError> ResolveRtlFindLastBackwardRunClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindLastBackwardRunClear>(s_cache, ModuleNames::NtDll, "RtlFindLastBackwardRunClear");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindLastBackwardRunClear(void* objectPointer, ULongPtr flags, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindLastBackwardRunClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, flags, outputPointer);
}

/// @brief Exported ntdll routine `RtlFindLongestRunClear` (clean-room binary inference, ordinal 1029, RVA 0xE1210).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlFindLongestRunClear = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlFindLongestRunClear` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindLongestRunClear, NativeError> ResolveRtlFindLongestRunClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindLongestRunClear>(s_cache, ModuleNames::NtDll, "RtlFindLongestRunClear");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindLongestRunClear(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindLongestRunClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlFindNextForwardRunClear` (clean-room binary inference, ordinal 1032, RVA 0xDA0F0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindNextForwardRunClear = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags, void* outputPointer);
/// @brief Dynamically resolves `RtlFindNextForwardRunClear` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindNextForwardRunClear, NativeError> ResolveRtlFindNextForwardRunClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindNextForwardRunClear>(s_cache, ModuleNames::NtDll, "RtlFindNextForwardRunClear");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindNextForwardRunClear(void* objectPointer, ULongPtr flags, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindNextForwardRunClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, flags, outputPointer);
}

/// @brief Exported ntdll routine `RtlFirstEntrySList` (SDK-verified, ordinal 1038, RVA 0x16A1A0).
/// @param listHead [in] Source type `const SLIST_HEADER*`.
/// @return `void*`.
using TFnRtlFirstEntrySList = void*(CBNT_NTAPI*)(const void* listHead);
/// @brief Dynamically resolves `RtlFirstEntrySList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFirstEntrySList, NativeError> ResolveRtlFirstEntrySList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFirstEntrySList>(s_cache, ModuleNames::NtDll, "RtlFirstEntrySList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlFirstEntrySList(const void* listHead) noexcept
{
    const auto fn = ResolveRtlFirstEntrySList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead);
}

/// @brief Exported ntdll routine `RtlFlushHeaps` (clean-room binary inference, ordinal 1046, RVA 0x109640).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlFlushHeaps = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlFlushHeaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlushHeaps, NativeError> ResolveRtlFlushHeaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlushHeaps>(s_cache, ModuleNames::NtDll, "RtlFlushHeaps");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFlushHeaps() noexcept
{
    const auto fn = ResolveRtlFlushHeaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlFlushNonVolatileMemory` (SDK-verified, ordinal 1047, RVA 0x14A290).
/// @param nvToken [in] Source type `PVOID`.
/// @param nvBuffer [in] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `ntdll!RtlFillNonVolatileMemory`, `ntdll!RtlFlushNonVolatileMemoryRanges`, `ntdll!RtlWriteNonVolatileMemory`
using TFnRtlFlushNonVolatileMemory = std::uint32_t(CBNT_NTAPI*)(void* nvToken, void* nvBuffer, SizeT size, std::uint32_t flags);
/// @brief Dynamically resolves `RtlFlushNonVolatileMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlushNonVolatileMemory, NativeError> ResolveRtlFlushNonVolatileMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlushNonVolatileMemory>(s_cache, ModuleNames::NtDll, "RtlFlushNonVolatileMemory");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFlushNonVolatileMemory(void* nvToken, void* nvBuffer, SizeT size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlFlushNonVolatileMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken, nvBuffer, size, flags);
}

/// @brief Exported ntdll routine `RtlFlushNonVolatileMemoryRanges` (SDK-verified, ordinal 1048, RVA 0x14A570).
/// @param nvToken [in] Source type `PVOID`.
/// @param nvRanges [in] Source type `PVOID`.
/// @param numRanges [in] Source type `SIZE_T`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`.
using TFnRtlFlushNonVolatileMemoryRanges = std::uint32_t(CBNT_NTAPI*)(void* nvToken, void* nvRanges, SizeT numRanges, std::uint32_t flags);
/// @brief Dynamically resolves `RtlFlushNonVolatileMemoryRanges` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlushNonVolatileMemoryRanges, NativeError> ResolveRtlFlushNonVolatileMemoryRanges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlushNonVolatileMemoryRanges>(s_cache, ModuleNames::NtDll, "RtlFlushNonVolatileMemoryRanges");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFlushNonVolatileMemoryRanges(void* nvToken, void* nvRanges, SizeT numRanges, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlFlushNonVolatileMemoryRanges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken, nvRanges, numRanges, flags);
}

/// @brief Exported ntdll routine `RtlFlushSecureMemoryCache` (clean-room binary inference, ordinal 1049, RVA 0x107EA0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param size [in,optional] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!UnmapViewOfFile`, `kernelbase!UnmapViewOfFile2`, `kernelbase!UnmapViewOfFileEx`, `kernelbase!VirtualFree`, `kernelbase!VirtualFreeEx`, `kernelbase!VirtualProtect`
using TFnRtlFlushSecureMemoryCache = NtStatus(CBNT_NTAPI*)(void* baseAddress, SizeT size);
/// @brief Dynamically resolves `RtlFlushSecureMemoryCache` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlushSecureMemoryCache, NativeError> ResolveRtlFlushSecureMemoryCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlushSecureMemoryCache>(s_cache, ModuleNames::NtDll, "RtlFlushSecureMemoryCache");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFlushSecureMemoryCache(void* baseAddress, SizeT size) noexcept
{
    const auto fn = ResolveRtlFlushSecureMemoryCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, size);
}

/// @brief Exported ntdll routine `RtlFreeHeap` (clean-room binary inference, ordinal 1056, RVA 0x27220).
/// @param heapHandle [out,optional] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param heapBase [out,optional] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `advapi32!AuditComputeEffectivePolicyByToken`, `advapi32!EnumerateTraceGuids`, `advapi32!OpenBackupEventLogW`, `advapi32!OpenTraceA`, `advapi32!RegSaveKeyA`, `advapi32!RegSaveKeyW`
using TFnRtlFreeHeap = NtBoolean(CBNT_NTAPI*)(void* heapHandle, std::uint32_t flags, void* heapBase);
/// @brief Dynamically resolves `RtlFreeHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeHeap, NativeError> ResolveRtlFreeHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeHeap>(s_cache, ModuleNames::NtDll, "RtlFreeHeap");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlFreeHeap(void* heapHandle, std::uint32_t flags, void* heapBase) noexcept
{
    const auto fn = ResolveRtlFreeHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, heapBase);
}

/// @brief Exported ntdll routine `RtlFreeMemoryBlockLookaside` (clean-room binary inference, ordinal 1057, RVA 0x1751A0).
/// @param memoryBlockLookasideObject [in] Source type `ULONG_PTR`.
/// @param memoryBlockLookasideData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlFreeMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(ULongPtr memoryBlockLookasideObject, ULongPtr memoryBlockLookasideData);
/// @brief Dynamically resolves `RtlFreeMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeMemoryBlockLookaside, NativeError> ResolveRtlFreeMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlFreeMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFreeMemoryBlockLookaside(ULongPtr memoryBlockLookasideObject, ULongPtr memoryBlockLookasideData) noexcept
{
    const auto fn = ResolveRtlFreeMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryBlockLookasideObject, memoryBlockLookasideData);
}

/// @brief Exported ntdll routine `RtlGetCompressionWorkSpaceSize` (clean-room binary inference, ordinal 1076, RVA 0xFC3D0).
/// @param compressionFormatAndEngine [in] Source type `USHORT`.
/// @param compressBufferWorkSpaceSize [out] Source type `PULONG`.
/// @param compressFragmentWorkSpaceSize [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetCompressionWorkSpaceSize = NtStatus(CBNT_NTAPI*)(
    std::uint16_t compressionFormatAndEngine,
    std::uint32_t* compressBufferWorkSpaceSize,
    std::uint32_t* compressFragmentWorkSpaceSize);
/// @brief Dynamically resolves `RtlGetCompressionWorkSpaceSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCompressionWorkSpaceSize, NativeError> ResolveRtlGetCompressionWorkSpaceSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCompressionWorkSpaceSize>(s_cache, ModuleNames::NtDll, "RtlGetCompressionWorkSpaceSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetCompressionWorkSpaceSize(
    std::uint16_t compressionFormatAndEngine,
    std::uint32_t* compressBufferWorkSpaceSize,
    std::uint32_t* compressFragmentWorkSpaceSize) noexcept
{
    const auto fn = ResolveRtlGetCompressionWorkSpaceSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compressionFormatAndEngine, compressBufferWorkSpaceSize, compressFragmentWorkSpaceSize);
}

/// @brief Exported ntdll routine `RtlGetCriticalSectionRecursionCount` (clean-room binary inference, ordinal 1079, RVA 0x10D040).
/// @param criticalSection [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlGetCriticalSectionRecursionCount = void(CBNT_NTAPI*)(ULongPtr criticalSection);
/// @brief Dynamically resolves `RtlGetCriticalSectionRecursionCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCriticalSectionRecursionCount, NativeError> ResolveRtlGetCriticalSectionRecursionCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCriticalSectionRecursionCount>(s_cache, ModuleNames::NtDll, "RtlGetCriticalSectionRecursionCount");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetCriticalSectionRecursionCount(ULongPtr criticalSection) noexcept
{
    const auto fn = ResolveRtlGetCriticalSectionRecursionCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(criticalSection);
    return {};
}

/// @brief Exported ntdll routine `RtlGetElementGenericTable` (manual-audited, ordinal 1090, RVA 0xF3220).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param index [in] Source type `ULONG`.
/// @return `void*`.
/// @note Retrieves a record by its zero-based position in the splay table. On this build the index follows insertion order. Deletions can shift the positions of other records. Both x86 images have a 8-byte argument area.
using TFnRtlGetElementGenericTable = void*(CBNT_NTAPI*)(RtlGenericTable* table, std::uint32_t index);
/// @brief Dynamically resolves `RtlGetElementGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetElementGenericTable, NativeError> ResolveRtlGetElementGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetElementGenericTable>(s_cache, ModuleNames::NtDll, "RtlGetElementGenericTable");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlGetElementGenericTable(RtlGenericTable* table, std::uint32_t index) noexcept
{
    const auto fn = ResolveRtlGetElementGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, index);
}

/// @brief Exported ntdll routine `RtlGetElementGenericTableAvl` (manual-audited, ordinal 1091, RVA 0x149CF0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param index [in] Source type `ULONG`.
/// @return `void*`.
/// @note Retrieves a record by its zero-based position in the AVL table. On this build the index follows the comparison callback's order. Deletions can shift the positions of other records. Both x86 images have a 8-byte argument area.
using TFnRtlGetElementGenericTableAvl = void*(CBNT_NTAPI*)(RtlAvlTable* table, std::uint32_t index);
/// @brief Dynamically resolves `RtlGetElementGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetElementGenericTableAvl, NativeError> ResolveRtlGetElementGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetElementGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlGetElementGenericTableAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlGetElementGenericTableAvl(RtlAvlTable* table, std::uint32_t index) noexcept
{
    const auto fn = ResolveRtlGetElementGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, index);
}

/// @brief Exported ntdll routine `RtlGetNextEntryHashTable` (clean-room binary inference, ordinal 1117, RVA 0xEEB10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetNextEntryHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlGetNextEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNextEntryHashTable, NativeError> ResolveRtlGetNextEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNextEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlGetNextEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetNextEntryHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlGetNextEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlGetProcessHeaps` (clean-room binary inference, ordinal 1127, RVA 0x10ADD0).
/// @param numberOfHeaps [in] Source type `ULONG`.
/// @param processHeaps [in] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetProcessHeaps = NtStatus(CBNT_NTAPI*)(std::uint32_t numberOfHeaps, NtHandle* processHeaps);
/// @brief Dynamically resolves `RtlGetProcessHeaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetProcessHeaps, NativeError> ResolveRtlGetProcessHeaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetProcessHeaps>(s_cache, ModuleNames::NtDll, "RtlGetProcessHeaps");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetProcessHeaps(std::uint32_t numberOfHeaps, NtHandle* processHeaps) noexcept
{
    const auto fn = ResolveRtlGetProcessHeaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numberOfHeaps, processHeaps);
}

/// @brief Exported ntdll routine `RtlGetUserInfoHeap` (clean-room binary inference, ordinal 1152, RVA 0x50120).
/// @param heap [in,out] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param mem [in] Source type `HANDLE`.
/// @param mem2 [out,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!LocalHandle`, `kernelbase!GlobalFlags`, `kernelbase!GlobalHandle`, `kernelbase!GlobalReAlloc`, `kernelbase!GlobalSize`, `kernelbase!LocalFlags`
using TFnRtlGetUserInfoHeap = NtStatus(CBNT_NTAPI*)(
    void* heap,
    std::uint32_t flags,
    NtHandle mem,
    void* mem2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlGetUserInfoHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUserInfoHeap, NativeError> ResolveRtlGetUserInfoHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUserInfoHeap>(s_cache, ModuleNames::NtDll, "RtlGetUserInfoHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetUserInfoHeap(
    void* heap,
    std::uint32_t flags,
    NtHandle mem,
    void* mem2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetUserInfoHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, flags, mem, mem2, outputPointer);
}

/// @brief Exported ntdll routine `RtlHeapTrkInitialize` (clean-room binary inference, ordinal 1158, RVA 0x10BCC0).
/// @param sectionHandle [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtMapViewOfSection`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtTraceEvent`, `NtUnmapViewOfSection`
using TFnRtlHeapTrkInitialize = NtStatus(CBNT_NTAPI*)(NtHandle sectionHandle);
/// @brief Dynamically resolves `RtlHeapTrkInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlHeapTrkInitialize, NativeError> ResolveRtlHeapTrkInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlHeapTrkInitialize>(s_cache, ModuleNames::NtDll, "RtlHeapTrkInitialize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlHeapTrkInitialize(NtHandle sectionHandle) noexcept
{
    const auto fn = ResolveRtlHeapTrkInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle);
}

/// @brief Exported ntdll routine `RtlImageRvaToSection` (clean-room binary inference, ordinal 1166, RVA 0xE1140).
/// @param objectPointer [in] Source type `PVOID`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param rva [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlImageRvaToSection = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr unusedArg2, std::uint32_t rva);
/// @brief Dynamically resolves `RtlImageRvaToSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImageRvaToSection, NativeError> ResolveRtlImageRvaToSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImageRvaToSection>(s_cache, ModuleNames::NtDll, "RtlImageRvaToSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlImageRvaToSection(void* objectPointer, ULongPtr unusedArg2, std::uint32_t rva) noexcept
{
    const auto fn = ResolveRtlImageRvaToSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, unusedArg2, rva);
}

/// @brief Exported ntdll routine `RtlInitEnumerationHashTable` (clean-room binary inference, ordinal 1175, RVA 0xDBC10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitEnumerationHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlInitEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitEnumerationHashTable, NativeError> ResolveRtlInitEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlInitEnumerationHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitEnumerationHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlInitEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlInitMemoryStream` (manual-audited, ordinal 1176, RVA 0xFA5F0).
/// @param stream [out] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlInitMemoryStream = void(CBNT_NTAPI*)(void* stream);
/// @brief Dynamically resolves `RtlInitMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitMemoryStream, NativeError> ResolveRtlInitMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitMemoryStream>(s_cache, ModuleNames::NtDll, "RtlInitMemoryStream");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitMemoryStream(void* stream) noexcept
{
    const auto fn = ResolveRtlInitMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stream);
    return {};
}

/// @brief Exported ntdll routine `RtlInitOutOfProcessMemoryStream` (manual-audited, ordinal 1178, RVA 0xFA5F0).
/// @param stream [out] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlInitOutOfProcessMemoryStream = void(CBNT_NTAPI*)(void* stream);
/// @brief Dynamically resolves `RtlInitOutOfProcessMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitOutOfProcessMemoryStream, NativeError> ResolveRtlInitOutOfProcessMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitOutOfProcessMemoryStream>(s_cache, ModuleNames::NtDll, "RtlInitOutOfProcessMemoryStream");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitOutOfProcessMemoryStream(void* stream) noexcept
{
    const auto fn = ResolveRtlInitOutOfProcessMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stream);
    return {};
}

/// @brief Exported ntdll routine `RtlInitStrongEnumerationHashTable` (clean-room binary inference, ordinal 1181, RVA 0x1491F0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitStrongEnumerationHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlInitStrongEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitStrongEnumerationHashTable, NativeError> ResolveRtlInitStrongEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitStrongEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlInitStrongEnumerationHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitStrongEnumerationHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlInitStrongEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlInitWeakEnumerationHashTable` (clean-room binary inference, ordinal 1186, RVA 0x149240).
/// @param hashTable [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitWeakEnumerationHashTable = void(CBNT_NTAPI*)(ULongPtr hashTable, ULongPtr count);
/// @brief Dynamically resolves `RtlInitWeakEnumerationHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitWeakEnumerationHashTable, NativeError> ResolveRtlInitWeakEnumerationHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitWeakEnumerationHashTable>(s_cache, ModuleNames::NtDll, "RtlInitWeakEnumerationHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitWeakEnumerationHashTable(ULongPtr hashTable, ULongPtr count) noexcept
{
    const auto fn = ResolveRtlInitWeakEnumerationHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hashTable, count);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeCriticalSection` (clean-room binary inference, ordinal 1193, RVA 0xD57C0).
/// @param criticalSection [out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtTraceEvent`
using TFnRtlInitializeCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection);
/// @brief Dynamically resolves `RtlInitializeCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeCriticalSection, NativeError> ResolveRtlInitializeCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeCriticalSection>(s_cache, ModuleNames::NtDll, "RtlInitializeCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeCriticalSection(RtlCriticalSection* criticalSection) noexcept
{
    const auto fn = ResolveRtlInitializeCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

/// @brief Exported ntdll routine `RtlInitializeCriticalSectionAndSpinCount` (clean-room binary inference, ordinal 1194, RVA 0xD3D20).
/// @param criticalSection [out] Source type `PRTL_CRITICAL_SECTION`.
/// @param spinCount [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!InitializeCriticalSectionAndSpinCount`, `rpcrt4!I_RpcRequestMutex`
using TFnRtlInitializeCriticalSectionAndSpinCount = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection, std::uint32_t spinCount);
/// @brief Dynamically resolves `RtlInitializeCriticalSectionAndSpinCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeCriticalSectionAndSpinCount, NativeError> ResolveRtlInitializeCriticalSectionAndSpinCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeCriticalSectionAndSpinCount>(s_cache, ModuleNames::NtDll, "RtlInitializeCriticalSectionAndSpinCount");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeCriticalSectionAndSpinCount(RtlCriticalSection* criticalSection, std::uint32_t spinCount) noexcept
{
    const auto fn = ResolveRtlInitializeCriticalSectionAndSpinCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection, spinCount);
}

/// @brief Exported ntdll routine `RtlInitializeCriticalSectionEx` (PDB-IPI-verified, ordinal 1195, RVA 0x4A390).
/// @param rtlCriticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @param spinCount [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!InitializeCriticalSectionEx`
using TFnRtlInitializeCriticalSectionEx = NtStatus(CBNT_NTAPI*)(
    RtlCriticalSection* rtlCriticalSection,
    std::uint32_t spinCount,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlInitializeCriticalSectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeCriticalSectionEx, NativeError> ResolveRtlInitializeCriticalSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeCriticalSectionEx>(s_cache, ModuleNames::NtDll, "RtlInitializeCriticalSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeCriticalSectionEx(
    RtlCriticalSection* rtlCriticalSection,
    std::uint32_t spinCount,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlInitializeCriticalSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlCriticalSection, spinCount, flags);
}

/// @brief Exported ntdll routine `RtlInitializeGenericTable` (manual-audited, ordinal 1198, RVA 0xF4ED0).
/// @param table [out] Source type `PRTL_GENERIC_TABLE`.
/// @param compareRoutine [in] Source type `PRTL_GENERIC_COMPARE_ROUTINE`.
/// @param allocateRoutine [in] Source type `PRTL_GENERIC_ALLOCATE_ROUTINE`.
/// @param freeRoutine [in] Source type `PRTL_GENERIC_FREE_ROUTINE`.
/// @param tableContext [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Initializes an empty splay table with comparison, allocation and release callbacks. The caller owns the table and must remove its entries before discarding it. Both x86 images have a 20-byte argument area.
using TFnRtlInitializeGenericTable = void(CBNT_NTAPI*)(
    RtlGenericTable* table,
    RtlGenericCompareRoutine compareRoutine,
    RtlGenericAllocateRoutine allocateRoutine,
    RtlGenericFreeRoutine freeRoutine,
    void* tableContext);
/// @brief Dynamically resolves `RtlInitializeGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeGenericTable, NativeError> ResolveRtlInitializeGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeGenericTable>(s_cache, ModuleNames::NtDll, "RtlInitializeGenericTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeGenericTable(
    RtlGenericTable* table,
    RtlGenericCompareRoutine compareRoutine,
    RtlGenericAllocateRoutine allocateRoutine,
    RtlGenericFreeRoutine freeRoutine,
    void* tableContext) noexcept
{
    const auto fn = ResolveRtlInitializeGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(table, compareRoutine, allocateRoutine, freeRoutine, tableContext);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeGenericTableAvl` (manual-audited, ordinal 1199, RVA 0xF7950).
/// @param table [out] Source type `PRTL_AVL_TABLE`.
/// @param compareRoutine [in] Source type `PRTL_AVL_COMPARE_ROUTINE`.
/// @param allocateRoutine [in] Source type `PRTL_AVL_ALLOCATE_ROUTINE`.
/// @param freeRoutine [in] Source type `PRTL_AVL_FREE_ROUTINE`.
/// @param tableContext [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Initializes an empty AVL table with comparison, allocation and release callbacks. The caller owns the table and must remove its entries before discarding it. Both x86 images have a 20-byte argument area.
using TFnRtlInitializeGenericTableAvl = void(CBNT_NTAPI*)(
    RtlAvlTable* table,
    RtlAvlCompareRoutine compareRoutine,
    RtlAvlAllocateRoutine allocateRoutine,
    RtlAvlFreeRoutine freeRoutine,
    void* tableContext);
/// @brief Dynamically resolves `RtlInitializeGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeGenericTableAvl, NativeError> ResolveRtlInitializeGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlInitializeGenericTableAvl");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeGenericTableAvl(
    RtlAvlTable* table,
    RtlAvlCompareRoutine compareRoutine,
    RtlAvlAllocateRoutine allocateRoutine,
    RtlAvlFreeRoutine freeRoutine,
    void* tableContext) noexcept
{
    const auto fn = ResolveRtlInitializeGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(table, compareRoutine, allocateRoutine, freeRoutine, tableContext);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeSListHead` (SDK-verified, ordinal 1204, RVA 0x70340).
/// @param listHead [out] Source type `PSLIST_HEADER`.
/// @return `void`.
using TFnRtlInitializeSListHead = void(CBNT_NTAPI*)(void* listHead);
/// @brief Dynamically resolves `RtlInitializeSListHead` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeSListHead, NativeError> ResolveRtlInitializeSListHead() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeSListHead>(s_cache, ModuleNames::NtDll, "RtlInitializeSListHead");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeSListHead(void* listHead) noexcept
{
    const auto fn = ResolveRtlInitializeSListHead();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(listHead);
    return {};
}

/// @brief Exported ntdll routine `RtlInsertElementGenericTable` (manual-audited, ordinal 1208, RVA 0xC4930).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `CLONG`.
/// @param newElement [out,optional] Source type `PBOOLEAN`.
/// @return `void*`.
/// @note Searches for the key and inserts a copy of the record into the splay table when the key is absent. An equal key preserves the existing record. Both x86 images have a 16-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlInsertElementGenericTable = void*(CBNT_NTAPI*)(
    RtlGenericTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement);
/// @brief Dynamically resolves `RtlInsertElementGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInsertElementGenericTable, NativeError> ResolveRtlInsertElementGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInsertElementGenericTable>(s_cache, ModuleNames::NtDll, "RtlInsertElementGenericTable");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInsertElementGenericTable(
    RtlGenericTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement) noexcept
{
    const auto fn = ResolveRtlInsertElementGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, bufferSize, newElement);
}

/// @brief Exported ntdll routine `RtlInsertElementGenericTableAvl` (manual-audited, ordinal 1209, RVA 0x17EB0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `CLONG`.
/// @param newElement [out,optional] Source type `PBOOLEAN`.
/// @return `void*`.
/// @note Searches for the key and inserts a copy of the record into the AVL table when the key is absent. An equal key preserves the existing record. Both x86 images have a 16-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `rpcrt4!NDRSContextMarshall2`
using TFnRtlInsertElementGenericTableAvl = void*(CBNT_NTAPI*)(
    RtlAvlTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement);
/// @brief Dynamically resolves `RtlInsertElementGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInsertElementGenericTableAvl, NativeError> ResolveRtlInsertElementGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInsertElementGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlInsertElementGenericTableAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInsertElementGenericTableAvl(
    RtlAvlTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement) noexcept
{
    const auto fn = ResolveRtlInsertElementGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, bufferSize, newElement);
}

/// @brief Exported ntdll routine `RtlInsertElementGenericTableFull` (manual-audited, ordinal 1210, RVA 0xC4AB0).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `CLONG`.
/// @param newElement [out,optional] Source type `PBOOLEAN`.
/// @param nodeOrParent [in,out,optional] Source type `PVOID`.
/// @param searchResult [in] Source type `TABLE_SEARCH_RESULT`.
/// @return `void*`.
/// @note Uses a previous full lookup to insert a copy of the record into the splay table when the key is absent. An equal key preserves the existing record. The x86 inventory also contains another epilogue. The expected 24-byte cleanup is present in both images.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlInsertElementGenericTableFull = void*(CBNT_NTAPI*)(
    RtlGenericTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement,
    void* nodeOrParent,
    RtlTableSearchResult searchResult);
/// @brief Dynamically resolves `RtlInsertElementGenericTableFull` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInsertElementGenericTableFull, NativeError> ResolveRtlInsertElementGenericTableFull() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInsertElementGenericTableFull>(s_cache, ModuleNames::NtDll, "RtlInsertElementGenericTableFull");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInsertElementGenericTableFull(
    RtlGenericTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement,
    void* nodeOrParent,
    RtlTableSearchResult searchResult) noexcept
{
    const auto fn = ResolveRtlInsertElementGenericTableFull();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, bufferSize, newElement, nodeOrParent, searchResult);
}

/// @brief Exported ntdll routine `RtlInsertElementGenericTableFullAvl` (manual-audited, ordinal 1211, RVA 0x17760).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `CLONG`.
/// @param newElement [out,optional] Source type `PBOOLEAN`.
/// @param nodeOrParent [in,out,optional] Source type `PVOID`.
/// @param searchResult [in] Source type `TABLE_SEARCH_RESULT`.
/// @return `void*`.
/// @note Uses a previous full lookup to insert a copy of the record into the AVL table when the key is absent. An equal key preserves the existing record. Both x86 images have a 24-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlInsertElementGenericTableFullAvl = void*(CBNT_NTAPI*)(
    RtlAvlTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement,
    void* nodeOrParent,
    RtlTableSearchResult searchResult);
/// @brief Dynamically resolves `RtlInsertElementGenericTableFullAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInsertElementGenericTableFullAvl, NativeError> ResolveRtlInsertElementGenericTableFullAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInsertElementGenericTableFullAvl>(s_cache, ModuleNames::NtDll, "RtlInsertElementGenericTableFullAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInsertElementGenericTableFullAvl(
    RtlAvlTable* table,
    void* buffer,
    std::int32_t bufferSize,
    NtBoolean* newElement,
    void* nodeOrParent,
    RtlTableSearchResult searchResult) noexcept
{
    const auto fn = ResolveRtlInsertElementGenericTableFullAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, bufferSize, newElement, nodeOrParent, searchResult);
}

/// @brief Exported ntdll routine `RtlInsertEntryHashTable` (clean-room binary inference, ordinal 1212, RVA 0xDBAD0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param string [in] Source type `PCWSTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlInsertEntryHashTable = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    void* objectPointer2,
    const wchar_t* string,
    void* outputPointer);
/// @brief Dynamically resolves `RtlInsertEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInsertEntryHashTable, NativeError> ResolveRtlInsertEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInsertEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlInsertEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInsertEntryHashTable(
    void* objectPointer,
    void* objectPointer2,
    const wchar_t* string,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlInsertEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, string, outputPointer);
}

/// @brief Exported ntdll routine `RtlInterlockedClearBitRun` (clean-room binary inference, ordinal 1217, RVA 0xE75E0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param buffer [in] Source type `const void*`.
/// @param bufferLength [in,optional] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlInterlockedClearBitRun = void(CBNT_NTAPI*)(void* objectPointer, const void* buffer, ULongPtr bufferLength);
/// @brief Dynamically resolves `RtlInterlockedClearBitRun` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedClearBitRun, NativeError> ResolveRtlInterlockedClearBitRun() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedClearBitRun>(s_cache, ModuleNames::NtDll, "RtlInterlockedClearBitRun");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInterlockedClearBitRun(void* objectPointer, const void* buffer, ULongPtr bufferLength) noexcept
{
    const auto fn = ResolveRtlInterlockedClearBitRun();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, buffer, bufferLength);
    return {};
}

/// @brief Exported ntdll routine `RtlInterlockedClearBitRunEx` (manual-audited, ordinal 1218, RVA 0xF7150).
/// @param bitMapHeader [in] Source type `PVOID`.
/// @param startingIndex [in] Source type `ULONG_PTR`.
/// @param numberToClear [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlInterlockedClearBitRunEx = ULongPtr(CBNT_NTAPI*)(void* bitMapHeader, ULongPtr startingIndex, ULongPtr numberToClear);
/// @brief Dynamically resolves `RtlInterlockedClearBitRunEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedClearBitRunEx, NativeError> ResolveRtlInterlockedClearBitRunEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedClearBitRunEx>(s_cache, ModuleNames::NtDll, "RtlInterlockedClearBitRunEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeRtlInterlockedClearBitRunEx(void* bitMapHeader, ULongPtr startingIndex, ULongPtr numberToClear) noexcept
{
    const auto fn = ResolveRtlInterlockedClearBitRunEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitMapHeader, startingIndex, numberToClear);
}

/// @brief Exported ntdll routine `RtlInterlockedFlushSList` (SDK-verified, ordinal 1219, RVA 0xEB530).
/// @param listHead [in,out] Source type `PVOID`.
/// @return `void*`.
using TFnRtlInterlockedFlushSList = void*(CBNT_NTAPI*)(void* listHead);
/// @brief Dynamically resolves `RtlInterlockedFlushSList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedFlushSList, NativeError> ResolveRtlInterlockedFlushSList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedFlushSList>(s_cache, ModuleNames::NtDll, "RtlInterlockedFlushSList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInterlockedFlushSList(void* listHead) noexcept
{
    const auto fn = ResolveRtlInterlockedFlushSList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead);
}

/// @brief Exported ntdll routine `RtlInterlockedPopEntrySList` (SDK-verified, ordinal 1220, RVA 0x16A1B0).
/// @param listHead [in,out] Source type `PSLIST_HEADER`.
/// @return `void*`.
using TFnRtlInterlockedPopEntrySList = void*(CBNT_NTAPI*)(void* listHead);
/// @brief Dynamically resolves `RtlInterlockedPopEntrySList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedPopEntrySList, NativeError> ResolveRtlInterlockedPopEntrySList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedPopEntrySList>(s_cache, ModuleNames::NtDll, "RtlInterlockedPopEntrySList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInterlockedPopEntrySList(void* listHead) noexcept
{
    const auto fn = ResolveRtlInterlockedPopEntrySList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead);
}

/// @brief Exported ntdll routine `RtlInterlockedPushEntrySList` (SDK-verified, ordinal 1221, RVA 0xEB330).
/// @param listHead [in,out] Source type `PSLIST_HEADER`.
/// @param listEntry [in,out] Source type `__drv_aliasesMem PSLIST_ENTRY`.
/// @return `void*`.
using TFnRtlInterlockedPushEntrySList = void*(CBNT_NTAPI*)(void* listHead, ULongPtr listEntry);
/// @brief Dynamically resolves `RtlInterlockedPushEntrySList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedPushEntrySList, NativeError> ResolveRtlInterlockedPushEntrySList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedPushEntrySList>(s_cache, ModuleNames::NtDll, "RtlInterlockedPushEntrySList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInterlockedPushEntrySList(void* listHead, ULongPtr listEntry) noexcept
{
    const auto fn = ResolveRtlInterlockedPushEntrySList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead, listEntry);
}

/// @brief Exported ntdll routine `RtlInterlockedPushListSList` (manual-audited, ordinal 1222, RVA 0x16A260).
/// @param listHead [in,out] Source type `PVOID`.
/// @param list [in,out] Source type `PVOID`.
/// @param listEnd [in,out] Source type `PVOID`.
/// @param count [in] Source type `ULONG`.
/// @return `void*`.
/// @note SysWOW64 __fastcall (ecx, edx + 2 stack args -> ret 8).
/// @note Win32 callers: `ntdll!RtlInterlockedPushListSListEx`
using TFnRtlInterlockedPushListSList = void*(CBNT_FASTCALL*)(void* listHead, void* list, void* listEnd, std::uint32_t count);
/// @brief Dynamically resolves `RtlInterlockedPushListSList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedPushListSList, NativeError> ResolveRtlInterlockedPushListSList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedPushListSList>(s_cache, ModuleNames::NtDll, "RtlInterlockedPushListSList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInterlockedPushListSList(void* listHead, void* list, void* listEnd, std::uint32_t count) noexcept
{
    const auto fn = ResolveRtlInterlockedPushListSList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead, list, listEnd, count);
}

/// @brief Exported ntdll routine `RtlInterlockedPushListSListEx` (SDK-verified, ordinal 1223, RVA 0x1040C0).
/// @param listHead [in,out] Source type `PSLIST_HEADER`.
/// @param list [in,out] Source type `__drv_aliasesMem PSLIST_ENTRY`.
/// @param listEnd [in,out] Source type `PSLIST_ENTRY`.
/// @param count [in] Source type `DWORD`.
/// @return `void*`.
using TFnRtlInterlockedPushListSListEx = void*(CBNT_NTAPI*)(void* listHead, ULongPtr list, void* listEnd, std::uint32_t count);
/// @brief Dynamically resolves `RtlInterlockedPushListSListEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedPushListSListEx, NativeError> ResolveRtlInterlockedPushListSListEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedPushListSListEx>(s_cache, ModuleNames::NtDll, "RtlInterlockedPushListSListEx");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlInterlockedPushListSListEx(void* listHead, ULongPtr list, void* listEnd, std::uint32_t count) noexcept
{
    const auto fn = ResolveRtlInterlockedPushListSListEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead, list, listEnd, count);
}

/// @brief Exported ntdll routine `RtlInterlockedSetBitRun` (clean-room binary inference, ordinal 1224, RVA 0x142F40).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param mode [in,optional] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlInterlockedSetBitRun = void(CBNT_NTAPI*)(void* objectPointer, std::uint32_t flags, ULongPtr mode);
/// @brief Dynamically resolves `RtlInterlockedSetBitRun` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInterlockedSetBitRun, NativeError> ResolveRtlInterlockedSetBitRun() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInterlockedSetBitRun>(s_cache, ModuleNames::NtDll, "RtlInterlockedSetBitRun");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInterlockedSetBitRun(void* objectPointer, std::uint32_t flags, ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlInterlockedSetBitRun();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, flags, mode);
    return {};
}

/// @brief Exported ntdll routine `RtlIsCriticalSectionLocked` (clean-room binary inference, ordinal 1247, RVA 0x114330).
/// @param criticalSection [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsCriticalSectionLocked = NtBoolean(CBNT_NTAPI*)(ULongPtr criticalSection);
/// @brief Dynamically resolves `RtlIsCriticalSectionLocked` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCriticalSectionLocked, NativeError> ResolveRtlIsCriticalSectionLocked() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCriticalSectionLocked>(s_cache, ModuleNames::NtDll, "RtlIsCriticalSectionLocked");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCriticalSectionLocked(ULongPtr criticalSection) noexcept
{
    const auto fn = ResolveRtlIsCriticalSectionLocked();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

/// @brief Exported ntdll routine `RtlIsCriticalSectionLockedByThread` (clean-room binary inference, ordinal 1248, RVA 0xE0AD0).
/// @param criticalSection [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsCriticalSectionLockedByThread = NtBoolean(CBNT_NTAPI*)(ULongPtr criticalSection);
/// @brief Dynamically resolves `RtlIsCriticalSectionLockedByThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCriticalSectionLockedByThread, NativeError> ResolveRtlIsCriticalSectionLockedByThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCriticalSectionLockedByThread>(s_cache, ModuleNames::NtDll, "RtlIsCriticalSectionLockedByThread");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCriticalSectionLockedByThread(ULongPtr criticalSection) noexcept
{
    const auto fn = ResolveRtlIsCriticalSectionLockedByThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

/// @brief Exported ntdll routine `RtlIsGenericTableEmpty` (manual-audited, ordinal 1257, RVA 0xE1640).
/// @param table [in] Source type `PRTL_GENERIC_TABLE`.
/// @return `NtBoolean`.
/// @note Checks whether the splay table contains any records. Inserting the first record clears the empty condition and deleting the last restores it. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `advapi32!IdentifyCodeAuthzLevelW`
using TFnRtlIsGenericTableEmpty = NtBoolean(CBNT_NTAPI*)(RtlGenericTable* table);
/// @brief Dynamically resolves `RtlIsGenericTableEmpty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsGenericTableEmpty, NativeError> ResolveRtlIsGenericTableEmpty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsGenericTableEmpty>(s_cache, ModuleNames::NtDll, "RtlIsGenericTableEmpty");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsGenericTableEmpty(RtlGenericTable* table) noexcept
{
    const auto fn = ResolveRtlIsGenericTableEmpty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table);
}

/// @brief Exported ntdll routine `RtlIsGenericTableEmptyAvl` (manual-audited, ordinal 1258, RVA 0x103F50).
/// @param table [in] Source type `PRTL_AVL_TABLE`.
/// @return `NtBoolean`.
/// @note Checks whether the AVL table contains any records. Inserting the first record clears the empty condition and deleting the last restores it. Both x86 images have a 4-byte argument area.
using TFnRtlIsGenericTableEmptyAvl = NtBoolean(CBNT_NTAPI*)(RtlAvlTable* table);
/// @brief Dynamically resolves `RtlIsGenericTableEmptyAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsGenericTableEmptyAvl, NativeError> ResolveRtlIsGenericTableEmptyAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsGenericTableEmptyAvl>(s_cache, ModuleNames::NtDll, "RtlIsGenericTableEmptyAvl");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsGenericTableEmptyAvl(RtlAvlTable* table) noexcept
{
    const auto fn = ResolveRtlIsGenericTableEmptyAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table);
}

/// @brief Exported ntdll routine `RtlIsZeroMemory` (SDK-verified, ordinal 1280, RVA 0x14C100).
/// @param buffer [in] Source type `PVOID`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtBoolean`.
using TFnRtlIsZeroMemory = NtBoolean(CBNT_NTAPI*)(void* buffer, SizeT length);
/// @brief Dynamically resolves `RtlIsZeroMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsZeroMemory, NativeError> ResolveRtlIsZeroMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsZeroMemory>(s_cache, ModuleNames::NtDll, "RtlIsZeroMemory");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsZeroMemory(void* buffer, SizeT length) noexcept
{
    const auto fn = ResolveRtlIsZeroMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, length);
}

/// @brief Exported ntdll routine `RtlLeaveCriticalSection` (PDB-IPI-verified, ordinal 1285, RVA 0x1CFA0).
/// @param rtlCriticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtRaiseException`, `NtSetEventEx`, `NtSetInformationThread`
/// @note Win32 callers: `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `advapi32!CreateCodeAuthzLevel`, `advapi32!GetInformationCodeAuthzLevelW`, `advapi32!IdentifyCodeAuthzLevelW`, `advapi32!SaferSetLevelInformation`, `gdi32full!ColorMatchToTarget`
using TFnRtlLeaveCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlLeaveCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLeaveCriticalSection, NativeError> ResolveRtlLeaveCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLeaveCriticalSection>(s_cache, ModuleNames::NtDll, "RtlLeaveCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLeaveCriticalSection(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlLeaveCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlCriticalSection);
}

/// @brief Exported ntdll routine `RtlLengthCurrentClearRunBackwardEx` (manual-audited, ordinal 1286, RVA 0x143000).
/// @param bitMapHeader [in] Source type `PVOID`.
/// @param startingIndex [in] Source type `ULONG_PTR`.
/// @param maxLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlLengthCurrentClearRunBackwardEx = ULongPtr(CBNT_NTAPI*)(void* bitMapHeader, ULongPtr startingIndex, ULongPtr maxLength);
/// @brief Dynamically resolves `RtlLengthCurrentClearRunBackwardEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthCurrentClearRunBackwardEx, NativeError> ResolveRtlLengthCurrentClearRunBackwardEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthCurrentClearRunBackwardEx>(s_cache, ModuleNames::NtDll, "RtlLengthCurrentClearRunBackwardEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeRtlLengthCurrentClearRunBackwardEx(void* bitMapHeader, ULongPtr startingIndex, ULongPtr maxLength) noexcept
{
    const auto fn = ResolveRtlLengthCurrentClearRunBackwardEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitMapHeader, startingIndex, maxLength);
}

/// @brief Exported ntdll routine `RtlLengthCurrentClearRunForwardEx` (clean-room binary inference, ordinal 1287, RVA 0x122F40).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlLengthCurrentClearRunForwardEx = std::uint32_t(CBNT_NTAPI*)(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr length);
/// @brief Dynamically resolves `RtlLengthCurrentClearRunForwardEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthCurrentClearRunForwardEx, NativeError> ResolveRtlLengthCurrentClearRunForwardEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthCurrentClearRunForwardEx>(s_cache, ModuleNames::NtDll, "RtlLengthCurrentClearRunForwardEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlLengthCurrentClearRunForwardEx(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr length) noexcept
{
    const auto fn = ResolveRtlLengthCurrentClearRunForwardEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, length);
}

/// @brief Exported ntdll routine `RtlLockHeap` (clean-room binary inference, ordinal 1300, RVA 0x529B0).
/// @param heapHandle [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernel32!LocalHandle`, `kernelbase!GlobalAlloc`, `kernelbase!GlobalFlags`, `kernelbase!GlobalFree`, `kernelbase!GlobalHandle`, `kernelbase!GlobalLock`
using TFnRtlLockHeap = NtStatus(CBNT_NTAPI*)(void* heapHandle);
/// @brief Dynamically resolves `RtlLockHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockHeap, NativeError> ResolveRtlLockHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockHeap>(s_cache, ModuleNames::NtDll, "RtlLockHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockHeap(void* heapHandle) noexcept
{
    const auto fn = ResolveRtlLockHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle);
}

/// @brief Exported ntdll routine `RtlLockMemoryBlockLookaside` (clean-room binary inference, ordinal 1301, RVA 0xC83A0).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlLockMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlLockMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockMemoryBlockLookaside, NativeError> ResolveRtlLockMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlLockMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockMemoryBlockLookaside(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlLockMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlLockMemoryStreamRegion` (manual-audited, ordinal 1302, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param libOffset [in] Source type `ULARGE_INTEGER`.
/// @param cb [in] Source type `ULARGE_INTEGER`.
/// @param lockType [in] Source type `ULONG`.
/// @return `std::int32_t`.
/// @note IStream::LockRegion: 4+8+8+4 = 24B (SysWOW64 ret 18h).
using TFnRtlLockMemoryStreamRegion = std::int32_t(CBNT_NTAPI*)(
    void* stream,
    ULARGE_INTEGER libOffset,
    ULARGE_INTEGER cb,
    std::uint32_t lockType);
/// @brief Dynamically resolves `RtlLockMemoryStreamRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockMemoryStreamRegion, NativeError> ResolveRtlLockMemoryStreamRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockMemoryStreamRegion>(s_cache, ModuleNames::NtDll, "RtlLockMemoryStreamRegion");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlLockMemoryStreamRegion(
    void* stream,
    ULARGE_INTEGER libOffset,
    ULARGE_INTEGER cb,
    std::uint32_t lockType) noexcept
{
    const auto fn = ResolveRtlLockMemoryStreamRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, libOffset, cb, lockType);
}

/// @brief Exported ntdll routine `RtlLockMemoryZone` (clean-room binary inference, ordinal 1303, RVA 0xC8420).
/// @param memoryZone [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtLockVirtualMemory`, `NtUnlockVirtualMemory`
using TFnRtlLockMemoryZone = NtStatus(CBNT_NTAPI*)(ULongPtr memoryZone);
/// @brief Dynamically resolves `RtlLockMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockMemoryZone, NativeError> ResolveRtlLockMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockMemoryZone>(s_cache, ModuleNames::NtDll, "RtlLockMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockMemoryZone(ULongPtr memoryZone) noexcept
{
    const auto fn = ResolveRtlLockMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryZone);
}

/// @brief Exported ntdll routine `RtlLockModuleSection` (clean-room binary inference, ordinal 1304, RVA 0xC8750).
/// @param moduleSection [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlLockModuleSection = NtStatus(CBNT_NTAPI*)(ULongPtr moduleSection);
/// @brief Dynamically resolves `RtlLockModuleSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockModuleSection, NativeError> ResolveRtlLockModuleSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockModuleSection>(s_cache, ModuleNames::NtDll, "RtlLockModuleSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockModuleSection(ULongPtr moduleSection) noexcept
{
    const auto fn = ResolveRtlLockModuleSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleSection);
}

/// @brief Exported ntdll routine `RtlLookupElementGenericTable` (manual-audited, ordinal 1308, RVA 0xC4CA0).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @return `void*`.
/// @note Searches the splay table for a record equal to the supplied key using the comparison callback. The result remains owned by the table and must not be freed by the caller. Both x86 images have a 8-byte argument area.
using TFnRtlLookupElementGenericTable = void*(CBNT_NTAPI*)(RtlGenericTable* table, void* buffer);
/// @brief Dynamically resolves `RtlLookupElementGenericTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupElementGenericTable, NativeError> ResolveRtlLookupElementGenericTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupElementGenericTable>(s_cache, ModuleNames::NtDll, "RtlLookupElementGenericTable");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupElementGenericTable(RtlGenericTable* table, void* buffer) noexcept
{
    const auto fn = ResolveRtlLookupElementGenericTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer);
}

/// @brief Exported ntdll routine `RtlLookupElementGenericTableAvl` (manual-audited, ordinal 1309, RVA 0x182C0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @return `void*`.
/// @note Searches the AVL table for a record equal to the supplied key using the comparison callback. The result remains owned by the table and must not be freed by the caller. Both x86 images have a 8-byte argument area.
/// @note Win32 callers: `rpcrt4!NDRSContextUnmarshall2`
using TFnRtlLookupElementGenericTableAvl = void*(CBNT_NTAPI*)(RtlAvlTable* table, void* buffer);
/// @brief Dynamically resolves `RtlLookupElementGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupElementGenericTableAvl, NativeError> ResolveRtlLookupElementGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupElementGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlLookupElementGenericTableAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupElementGenericTableAvl(RtlAvlTable* table, void* buffer) noexcept
{
    const auto fn = ResolveRtlLookupElementGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer);
}

/// @brief Exported ntdll routine `RtlLookupElementGenericTableFull` (manual-audited, ordinal 1310, RVA 0xC4BD0).
/// @param table [in,out] Source type `PRTL_GENERIC_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param nodeOrParent [out] Source type `PVOID*`.
/// @param searchResult [out] Source type `TABLE_SEARCH_RESULT*`.
/// @return `void*`.
/// @note Searches the splay table for a record equal to the supplied key using the comparison callback. It also describes the node or insertion position for a subsequent operation on the unchanged table. Both x86 images have a 16-byte argument area.
using TFnRtlLookupElementGenericTableFull = void*(CBNT_NTAPI*)(
    RtlGenericTable* table,
    void* buffer,
    void** nodeOrParent,
    RtlTableSearchResult* searchResult);
/// @brief Dynamically resolves `RtlLookupElementGenericTableFull` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupElementGenericTableFull, NativeError> ResolveRtlLookupElementGenericTableFull() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupElementGenericTableFull>(s_cache, ModuleNames::NtDll, "RtlLookupElementGenericTableFull");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupElementGenericTableFull(
    RtlGenericTable* table,
    void* buffer,
    void** nodeOrParent,
    RtlTableSearchResult* searchResult) noexcept
{
    const auto fn = ResolveRtlLookupElementGenericTableFull();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, nodeOrParent, searchResult);
}

/// @brief Exported ntdll routine `RtlLookupElementGenericTableFullAvl` (manual-audited, ordinal 1311, RVA 0x181C0).
/// @param table [in,out] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param nodeOrParent [out] Source type `PVOID*`.
/// @param searchResult [out] Source type `TABLE_SEARCH_RESULT*`.
/// @return `void*`.
/// @note Searches the AVL table for a record equal to the supplied key using the comparison callback. It also describes the node or insertion position for a subsequent operation on the unchanged table. Both x86 images have a 16-byte argument area.
using TFnRtlLookupElementGenericTableFullAvl = void*(CBNT_NTAPI*)(
    RtlAvlTable* table,
    void* buffer,
    void** nodeOrParent,
    RtlTableSearchResult* searchResult);
/// @brief Dynamically resolves `RtlLookupElementGenericTableFullAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupElementGenericTableFullAvl, NativeError> ResolveRtlLookupElementGenericTableFullAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupElementGenericTableFullAvl>(s_cache, ModuleNames::NtDll, "RtlLookupElementGenericTableFullAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupElementGenericTableFullAvl(
    RtlAvlTable* table,
    void* buffer,
    void** nodeOrParent,
    RtlTableSearchResult* searchResult) noexcept
{
    const auto fn = ResolveRtlLookupElementGenericTableFullAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, nodeOrParent, searchResult);
}

/// @brief Exported ntdll routine `RtlLookupEntryHashTable` (clean-room binary inference, ordinal 1312, RVA 0xE05B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param string [in] Source type `PCWSTR`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlLookupEntryHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, const wchar_t* string, void* objectPointer2);
/// @brief Dynamically resolves `RtlLookupEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupEntryHashTable, NativeError> ResolveRtlLookupEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlLookupEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLookupEntryHashTable(void* objectPointer, const wchar_t* string, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlLookupEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, string, objectPointer2);
}

/// @brief Exported ntdll routine `RtlLookupFirstMatchingElementGenericTableAvl` (manual-audited, ordinal 1313, RVA 0xF4630).
/// @param table [in] Source type `PRTL_AVL_TABLE`.
/// @param buffer [in] Source type `PVOID`.
/// @param restartKey [out] Source type `PVOID*`.
/// @return `void*`.
/// @note Finds the first AVL record matching a key and initializes the caller's cursor so enumeration can continue from the match. Both x86 images have a 12-byte argument area.
using TFnRtlLookupFirstMatchingElementGenericTableAvl = void*(CBNT_NTAPI*)(RtlAvlTable* table, void* buffer, void** restartKey);
/// @brief Dynamically resolves `RtlLookupFirstMatchingElementGenericTableAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupFirstMatchingElementGenericTableAvl, NativeError> ResolveRtlLookupFirstMatchingElementGenericTableAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupFirstMatchingElementGenericTableAvl>(s_cache, ModuleNames::NtDll, "RtlLookupFirstMatchingElementGenericTableAvl");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupFirstMatchingElementGenericTableAvl(RtlAvlTable* table, void* buffer, void** restartKey) noexcept
{
    const auto fn = ResolveRtlLookupFirstMatchingElementGenericTableAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table, buffer, restartKey);
}

/// @brief Exported ntdll routine `RtlMoveMemory` (manual-audited, ordinal 1319, RVA 0x16BBC0).
/// @param destination [out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `void`.
/// @note SysWOW64 __stdcall ret 0Ch (12B = 3 params).
using TFnRtlMoveMemory = void(CBNT_NTAPI*)(void* destination, const void* source, SizeT length);
/// @brief Dynamically resolves `RtlMoveMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMoveMemory, NativeError> ResolveRtlMoveMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMoveMemory>(s_cache, ModuleNames::NtDll, "RtlMoveMemory");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlMoveMemory(void* destination, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveRtlMoveMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, source, length);
    return {};
}

/// @brief Exported ntdll routine `RtlMultipleAllocateHeap` (clean-room binary inference, ordinal 1323, RVA 0x147190).
/// @param heapHandle [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param size [in] Source type `SIZE_T`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlMultipleAllocateHeap = NtStatus(CBNT_NTAPI*)(
    void* heapHandle,
    std::uint32_t flags,
    SizeT size,
    ULongPtr count,
    ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlMultipleAllocateHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMultipleAllocateHeap, NativeError> ResolveRtlMultipleAllocateHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMultipleAllocateHeap>(s_cache, ModuleNames::NtDll, "RtlMultipleAllocateHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMultipleAllocateHeap(
    void* heapHandle,
    std::uint32_t flags,
    SizeT size,
    ULongPtr count,
    ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlMultipleAllocateHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, size, count, outputBuffer);
}

/// @brief Exported ntdll routine `RtlMultipleFreeHeap` (clean-room binary inference, ordinal 1324, RVA 0x147200).
/// @param heapHandle [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlMultipleFreeHeap = NtStatus(CBNT_NTAPI*)(
    void* heapHandle,
    std::uint32_t flags,
    ULongPtr count,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlMultipleFreeHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMultipleFreeHeap, NativeError> ResolveRtlMultipleFreeHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMultipleFreeHeap>(s_cache, ModuleNames::NtDll, "RtlMultipleFreeHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMultipleFreeHeap(
    void* heapHandle,
    std::uint32_t flags,
    ULongPtr count,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlMultipleFreeHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, count, parameter);
}

/// @brief Exported ntdll routine `RtlNumberGenericTableElements` (manual-audited, ordinal 1339, RVA 0xFA4D0).
/// @param table [in] Source type `PRTL_GENERIC_TABLE`.
/// @return `std::uint32_t`.
/// @note Reads the number of records currently stored in the splay table. An insertion with an existing key leaves this count unchanged. Both x86 images have a 4-byte argument area.
using TFnRtlNumberGenericTableElements = std::uint32_t(CBNT_NTAPI*)(RtlGenericTable* table);
/// @brief Dynamically resolves `RtlNumberGenericTableElements` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberGenericTableElements, NativeError> ResolveRtlNumberGenericTableElements() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberGenericTableElements>(s_cache, ModuleNames::NtDll, "RtlNumberGenericTableElements");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberGenericTableElements(RtlGenericTable* table) noexcept
{
    const auto fn = ResolveRtlNumberGenericTableElements();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table);
}

/// @brief Exported ntdll routine `RtlNumberGenericTableElementsAvl` (manual-audited, ordinal 1340, RVA 0xF9630).
/// @param table [in] Source type `PRTL_AVL_TABLE`.
/// @return `std::uint32_t`.
/// @note Reads the number of records currently stored in the AVL table. An insertion with an existing key leaves this count unchanged. Both x86 images have a 4-byte argument area.
using TFnRtlNumberGenericTableElementsAvl = std::uint32_t(CBNT_NTAPI*)(RtlAvlTable* table);
/// @brief Dynamically resolves `RtlNumberGenericTableElementsAvl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberGenericTableElementsAvl, NativeError> ResolveRtlNumberGenericTableElementsAvl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberGenericTableElementsAvl>(s_cache, ModuleNames::NtDll, "RtlNumberGenericTableElementsAvl");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberGenericTableElementsAvl(RtlAvlTable* table) noexcept
{
    const auto fn = ResolveRtlNumberGenericTableElementsAvl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(table);
}

/// @brief Exported ntdll routine `RtlProtectHeap` (clean-room binary inference, ordinal 1363, RVA 0x66CA0).
/// @param address [in] Source type `const void*`.
/// @param newProtect [in,optional] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `ntdll!RtlAddFunctionTable`, `ntdll!RtlAddGrowableFunctionTable`, `ntdll!RtlDeleteFunctionTable`, `ntdll!RtlDeleteGrowableFunctionTable`, `ntdll!RtlGrowFunctionTable`, `ntdll!RtlInstallFunctionTableCallback`
using TFnRtlProtectHeap = void(CBNT_NTAPI*)(const void* address, std::uint32_t newProtect);
/// @brief Dynamically resolves `RtlProtectHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlProtectHeap, NativeError> ResolveRtlProtectHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlProtectHeap>(s_cache, ModuleNames::NtDll, "RtlProtectHeap");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlProtectHeap(const void* address, std::uint32_t newProtect) noexcept
{
    const auto fn = ResolveRtlProtectHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(address, newProtect);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryAllInternalRuntimeFeatureConfigurations` (clean-room binary inference, ordinal 1369, RVA 0x14C7F0).
/// @param featureId [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryAllInternalRuntimeFeatureConfigurations = NtStatus(CBNT_NTAPI*)(
    ULongPtr featureId,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    void* destination,
    void* outputPointer);
/// @brief Dynamically resolves `RtlQueryAllInternalRuntimeFeatureConfigurations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryAllInternalRuntimeFeatureConfigurations, NativeError> ResolveRtlQueryAllInternalRuntimeFeatureConfigurations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryAllInternalRuntimeFeatureConfigurations>(s_cache, ModuleNames::NtDll, "RtlQueryAllInternalRuntimeFeatureConfigurations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryAllInternalRuntimeFeatureConfigurations(
    ULongPtr featureId,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    void* destination,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryAllInternalRuntimeFeatureConfigurations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, unusedArg2, unusedArg3, destination, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryCriticalSectionOwner` (clean-room binary inference, ordinal 1371, RVA 0x86960).
/// @param criticalSection [in,out,optional] Source type `PRTL_CRITICAL_SECTION`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtReadVirtualMemory`, `NtSetInformationThread`
using TFnRtlQueryCriticalSectionOwner = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection, ULongPtr enabled);
/// @brief Dynamically resolves `RtlQueryCriticalSectionOwner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryCriticalSectionOwner, NativeError> ResolveRtlQueryCriticalSectionOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryCriticalSectionOwner>(s_cache, ModuleNames::NtDll, "RtlQueryCriticalSectionOwner");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryCriticalSectionOwner(RtlCriticalSection* criticalSection, ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlQueryCriticalSectionOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection, enabled);
}

/// @brief Exported ntdll routine `RtlQueryDepthSList` (SDK-verified, ordinal 1372, RVA 0xE0EA0).
/// @param listHead [in] Source type `PSLIST_HEADER`.
/// @return `std::uint16_t`.
using TFnRtlQueryDepthSList = std::uint16_t(CBNT_NTAPI*)(void* listHead);
/// @brief Dynamically resolves `RtlQueryDepthSList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryDepthSList, NativeError> ResolveRtlQueryDepthSList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryDepthSList>(s_cache, ModuleNames::NtDll, "RtlQueryDepthSList");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> InvokeRtlQueryDepthSList(void* listHead) noexcept
{
    const auto fn = ResolveRtlQueryDepthSList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(listHead);
}

/// @brief Exported ntdll routine `RtlQueryHeapInformation` (clean-room binary inference, ordinal 1380, RVA 0x87480).
/// @param heapHandle [in] Source type `PVOID`.
/// @param heapInformationClass [in] Source type `HANDLE`.
/// @param heapInformation [out] Source type `PVOID`.
/// @param heapInformationLength [in] Source type `SIZE_T`.
/// @param returnLength [out,optional] Source type `PSIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtMapViewOfSection`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!HeapQueryInformation`, `kernelbase!HeapSummary`
using TFnRtlQueryHeapInformation = NtStatus(CBNT_NTAPI*)(
    void* heapHandle,
    NtHandle heapInformationClass,
    void* heapInformation,
    SizeT heapInformationLength,
    SizeT* returnLength);
/// @brief Dynamically resolves `RtlQueryHeapInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryHeapInformation, NativeError> ResolveRtlQueryHeapInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryHeapInformation>(s_cache, ModuleNames::NtDll, "RtlQueryHeapInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryHeapInformation(
    void* heapHandle,
    NtHandle heapInformationClass,
    void* heapInformation,
    SizeT heapInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveRtlQueryHeapInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, heapInformationClass, heapInformation, heapInformationLength, returnLength);
}

/// @brief Exported ntdll routine `RtlQueryInterfaceMemoryStream` (manual-audited, ordinal 1385, RVA 0x139320).
/// @param stream [in] Source type `PVOID`.
/// @param riid [in] Source type `const GUID*`.
/// @param object [out] Source type `PVOID*`.
/// @return `std::int32_t`.
/// @note IStream::QueryInterface (SysWOW64 ret 0Ch).
using TFnRtlQueryInterfaceMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, const GUID* riid, void** object);
/// @brief Dynamically resolves `RtlQueryInterfaceMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryInterfaceMemoryStream, NativeError> ResolveRtlQueryInterfaceMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryInterfaceMemoryStream>(s_cache, ModuleNames::NtDll, "RtlQueryInterfaceMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlQueryInterfaceMemoryStream(void* stream, const GUID* riid, void** object) noexcept
{
    const auto fn = ResolveRtlQueryInterfaceMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, riid, object);
}

/// @brief Exported ntdll routine `RtlQueryProcessHeapInformation` (clean-room binary inference, ordinal 1397, RVA 0x86D00).
/// @param address [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateSection`, `NtMapViewOfSection`, `NtUnmapViewOfSection`
using TFnRtlQueryProcessHeapInformation = NtStatus(CBNT_NTAPI*)(void* address);
/// @brief Dynamically resolves `RtlQueryProcessHeapInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProcessHeapInformation, NativeError> ResolveRtlQueryProcessHeapInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProcessHeapInformation>(s_cache, ModuleNames::NtDll, "RtlQueryProcessHeapInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProcessHeapInformation(void* address) noexcept
{
    const auto fn = ResolveRtlQueryProcessHeapInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address);
}

/// @brief Exported ntdll routine `RtlQueryTagHeap` (clean-room binary inference, ordinal 1408, RVA 0x147270).
/// @param heap [in,out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
using TFnRtlQueryTagHeap = NtStatus(CBNT_NTAPI*)(
    void* heap,
    ULongPtr parameter,
    std::uint32_t flags,
    ULongPtr enabled,
    void* objectPointer);
/// @brief Dynamically resolves `RtlQueryTagHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryTagHeap, NativeError> ResolveRtlQueryTagHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryTagHeap>(s_cache, ModuleNames::NtDll, "RtlQueryTagHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryTagHeap(
    void* heap,
    ULongPtr parameter,
    std::uint32_t flags,
    ULongPtr enabled,
    void* objectPointer) noexcept
{
    const auto fn = ResolveRtlQueryTagHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, parameter, flags, enabled, objectPointer);
}

/// @brief Exported ntdll routine `RtlQueryValidationRunlevel` (clean-room binary inference, ordinal 1415, RVA 0x14CCC0).
/// @param valueName [in] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryValueKey`
using TFnRtlQueryValidationRunlevel = NtStatus(CBNT_NTAPI*)(UnicodeString* valueName);
/// @brief Dynamically resolves `RtlQueryValidationRunlevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryValidationRunlevel, NativeError> ResolveRtlQueryValidationRunlevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryValidationRunlevel>(s_cache, ModuleNames::NtDll, "RtlQueryValidationRunlevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryValidationRunlevel(UnicodeString* valueName) noexcept
{
    const auto fn = ResolveRtlQueryValidationRunlevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(valueName);
}

/// @brief Exported ntdll routine `RtlReAllocateHeap` (clean-room binary inference, ordinal 1435, RVA 0x5BD20).
/// @param heapHandle [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!GlobalReAlloc`, `kernelbase!LocalReAlloc`, `user32!DrawTextExA`
using TFnRtlReAllocateHeap = void*(CBNT_NTAPI*)(void* heapHandle, std::uint32_t flags, void* baseAddress, SizeT size);
/// @brief Dynamically resolves `RtlReAllocateHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReAllocateHeap, NativeError> ResolveRtlReAllocateHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReAllocateHeap>(s_cache, ModuleNames::NtDll, "RtlReAllocateHeap");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlReAllocateHeap(void* heapHandle, std::uint32_t flags, void* baseAddress, SizeT size) noexcept
{
    const auto fn = ResolveRtlReAllocateHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, baseAddress, size);
}

/// @brief Exported ntdll routine `RtlReadMemoryStream` (manual-audited, ordinal 1436, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param pv [out] Source type `PVOID`.
/// @param cb [in] Source type `ULONG`.
/// @param read [out,optional] Source type `PULONG`.
/// @return `std::int32_t`.
/// @note IStream::Read (SysWOW64 ret 10h).
using TFnRtlReadMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, void* pv, std::uint32_t cb, std::uint32_t* read);
/// @brief Dynamically resolves `RtlReadMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReadMemoryStream, NativeError> ResolveRtlReadMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReadMemoryStream>(s_cache, ModuleNames::NtDll, "RtlReadMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlReadMemoryStream(void* stream, void* pv, std::uint32_t cb, std::uint32_t* read) noexcept
{
    const auto fn = ResolveRtlReadMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pv, cb, read);
}

/// @brief Exported ntdll routine `RtlReadOutOfProcessMemoryStream` (manual-audited, ordinal 1437, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param pv [out] Source type `PVOID`.
/// @param cb [in] Source type `ULONG`.
/// @param read [out,optional] Source type `PULONG`.
/// @return `std::int32_t`.
/// @note IStream::Read out-of-process (SysWOW64 ret 10h).
using TFnRtlReadOutOfProcessMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, void* pv, std::uint32_t cb, std::uint32_t* read);
/// @brief Dynamically resolves `RtlReadOutOfProcessMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReadOutOfProcessMemoryStream, NativeError> ResolveRtlReadOutOfProcessMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReadOutOfProcessMemoryStream>(s_cache, ModuleNames::NtDll, "RtlReadOutOfProcessMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlReadOutOfProcessMemoryStream(void* stream, void* pv, std::uint32_t cb, std::uint32_t* read) noexcept
{
    const auto fn = ResolveRtlReadOutOfProcessMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pv, cb, read);
}

/// @brief Exported ntdll routine `RtlRegisterSecureMemoryCacheCallback` (clean-room binary inference, ordinal 1443, RVA 0x149EE0).
/// @param callBack [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformation`
/// @note Win32 callers: `kernel32!AddSecureMemoryCacheCallback`
using TFnRtlRegisterSecureMemoryCacheCallback = NtStatus(CBNT_NTAPI*)(ULongPtr callBack);
/// @brief Dynamically resolves `RtlRegisterSecureMemoryCacheCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRegisterSecureMemoryCacheCallback, NativeError> ResolveRtlRegisterSecureMemoryCacheCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRegisterSecureMemoryCacheCallback>(s_cache, ModuleNames::NtDll, "RtlRegisterSecureMemoryCacheCallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRegisterSecureMemoryCacheCallback(ULongPtr callBack) noexcept
{
    const auto fn = ResolveRtlRegisterSecureMemoryCacheCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callBack);
}

/// @brief Exported ntdll routine `RtlReleaseMemoryStream` (manual-audited, ordinal 1447, RVA 0x103330).
/// @param stream [in,out] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnRtlReleaseMemoryStream = std::uint32_t(CBNT_NTAPI*)(void* stream);
/// @brief Dynamically resolves `RtlReleaseMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseMemoryStream, NativeError> ResolveRtlReleaseMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseMemoryStream>(s_cache, ModuleNames::NtDll, "RtlReleaseMemoryStream");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlReleaseMemoryStream(void* stream) noexcept
{
    const auto fn = ResolveRtlReleaseMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream);
}

/// @brief Exported ntdll routine `RtlRemoveEntryHashTable` (clean-room binary inference, ordinal 1456, RVA 0xE8230).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlRemoveEntryHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, void* outputPointer);
/// @brief Dynamically resolves `RtlRemoveEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemoveEntryHashTable, NativeError> ResolveRtlRemoveEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemoveEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlRemoveEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRemoveEntryHashTable(void* objectPointer, void* objectPointer2, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlRemoveEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, outputPointer);
}

/// @brief Exported ntdll routine `RtlResetMemoryBlockLookaside` (clean-room binary inference, ordinal 1468, RVA 0x141890).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlResetMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlResetMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlResetMemoryBlockLookaside, NativeError> ResolveRtlResetMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlResetMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlResetMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlResetMemoryBlockLookaside(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlResetMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlResetMemoryZone` (clean-room binary inference, ordinal 1469, RVA 0x1418F0).
/// @param memoryZone [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlResetMemoryZone = NtStatus(CBNT_NTAPI*)(ULongPtr memoryZone);
/// @brief Dynamically resolves `RtlResetMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlResetMemoryZone, NativeError> ResolveRtlResetMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlResetMemoryZone>(s_cache, ModuleNames::NtDll, "RtlResetMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlResetMemoryZone(ULongPtr memoryZone) noexcept
{
    const auto fn = ResolveRtlResetMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryZone);
}

/// @brief Exported ntdll routine `RtlRevertMemoryStream` (clean-room binary inference, ordinal 1478, RVA 0x139320).
/// @param stream [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRevertMemoryStream = void(CBNT_NTAPI*)(ULongPtr stream);
/// @brief Dynamically resolves `RtlRevertMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRevertMemoryStream, NativeError> ResolveRtlRevertMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRevertMemoryStream>(s_cache, ModuleNames::NtDll, "RtlRevertMemoryStream");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRevertMemoryStream(ULongPtr stream) noexcept
{
    const auto fn = ResolveRtlRevertMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stream);
    return {};
}

/// @brief Exported ntdll routine `RtlRunOnceBeginInitialize` (clean-room binary inference, ordinal 1481, RVA 0x8AF10).
/// @param initOnce [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param context [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!InitOnceBeginInitialize`
using TFnRtlRunOnceBeginInitialize = NtStatus(CBNT_NTAPI*)(void* initOnce, std::uint32_t flags, void* context);
/// @brief Dynamically resolves `RtlRunOnceBeginInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunOnceBeginInitialize, NativeError> ResolveRtlRunOnceBeginInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunOnceBeginInitialize>(s_cache, ModuleNames::NtDll, "RtlRunOnceBeginInitialize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRunOnceBeginInitialize(void* initOnce, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveRtlRunOnceBeginInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(initOnce, flags, context);
}

/// @brief Exported ntdll routine `RtlRunOnceComplete` (clean-room binary inference, ordinal 1482, RVA 0x95600).
/// @param initOnce [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param context [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`
/// @note Win32 callers: `kernelbase!InitOnceComplete`
using TFnRtlRunOnceComplete = NtStatus(CBNT_NTAPI*)(void* initOnce, std::uint32_t flags, void* context);
/// @brief Dynamically resolves `RtlRunOnceComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunOnceComplete, NativeError> ResolveRtlRunOnceComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunOnceComplete>(s_cache, ModuleNames::NtDll, "RtlRunOnceComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRunOnceComplete(void* initOnce, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveRtlRunOnceComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(initOnce, flags, context);
}

/// @brief Exported ntdll routine `RtlRunOnceExecuteOnce` (clean-room binary inference, ordinal 1483, RVA 0x94BE0).
/// @param initOnce [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param initFn [in] Source type `ULONG_PTR`.
/// @param context [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `advapi32!PerfCloseQueryHandle`, `advapi32!PerfEnumerateCounterSet`, `advapi32!PerfEnumerateCounterSetInstances`, `advapi32!PerfOpenQueryHandle`, `advapi32!PerfQueryCounterData`, `advapi32!PerfQueryCounterInfo`
using TFnRtlRunOnceExecuteOnce = NtStatus(CBNT_NTAPI*)(void* initOnce, ULongPtr parameter, ULongPtr initFn, void* context);
/// @brief Dynamically resolves `RtlRunOnceExecuteOnce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunOnceExecuteOnce, NativeError> ResolveRtlRunOnceExecuteOnce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunOnceExecuteOnce>(s_cache, ModuleNames::NtDll, "RtlRunOnceExecuteOnce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRunOnceExecuteOnce(void* initOnce, ULongPtr parameter, ULongPtr initFn, void* context) noexcept
{
    const auto fn = ResolveRtlRunOnceExecuteOnce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(initOnce, parameter, initFn, context);
}

/// @brief Exported ntdll routine `RtlRunOnceInitialize` (clean-room binary inference, ordinal 1484, RVA 0xE6E30).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRunOnceInitialize = void(CBNT_NTAPI*)(ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlRunOnceInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunOnceInitialize, NativeError> ResolveRtlRunOnceInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunOnceInitialize>(s_cache, ModuleNames::NtDll, "RtlRunOnceInitialize");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRunOnceInitialize(ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlRunOnceInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputBuffer);
    return {};
}

/// @brief Exported ntdll routine `RtlSeekMemoryStream` (manual-audited, ordinal 1487, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param dlibMove [in] Source type `LARGE_INTEGER`.
/// @param origin [in] Source type `ULONG`.
/// @param plibNewPosition [out,optional] Source type `PULARGE_INTEGER`.
/// @return `std::int32_t`.
/// @note IStream::Seek: 4+8+4+4 = 20B (SysWOW64 ret 14h).
using TFnRtlSeekMemoryStream = std::int32_t(CBNT_NTAPI*)(
    void* stream,
    LARGE_INTEGER dlibMove,
    std::uint32_t origin,
    ULARGE_INTEGER* plibNewPosition);
/// @brief Dynamically resolves `RtlSeekMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSeekMemoryStream, NativeError> ResolveRtlSeekMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSeekMemoryStream>(s_cache, ModuleNames::NtDll, "RtlSeekMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlSeekMemoryStream(
    void* stream,
    LARGE_INTEGER dlibMove,
    std::uint32_t origin,
    ULARGE_INTEGER* plibNewPosition) noexcept
{
    const auto fn = ResolveRtlSeekMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, dlibMove, origin, plibNewPosition);
}

/// @brief Exported ntdll routine `RtlSetCriticalSectionSpinCount` (clean-room binary inference, ordinal 1499, RVA 0xDAAD0).
/// @param criticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @param spinCount [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlSetCriticalSectionSpinCount = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection, std::uint32_t spinCount);
/// @brief Dynamically resolves `RtlSetCriticalSectionSpinCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetCriticalSectionSpinCount, NativeError> ResolveRtlSetCriticalSectionSpinCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetCriticalSectionSpinCount>(s_cache, ModuleNames::NtDll, "RtlSetCriticalSectionSpinCount");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetCriticalSectionSpinCount(RtlCriticalSection* criticalSection, std::uint32_t spinCount) noexcept
{
    const auto fn = ResolveRtlSetCriticalSectionSpinCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection, spinCount);
}

/// @brief Exported ntdll routine `RtlSetHeapInformation` (clean-room binary inference, ordinal 1511, RVA 0x93FD0).
/// @param heapHandle [in,optional] Source type `PVOID`.
/// @param heapInformationClass [in] Source type `HANDLE`.
/// @param heapInformation [out] Source type `PVOID`.
/// @param heapInformationLength [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!HeapSetInformation`
using TFnRtlSetHeapInformation = NtStatus(CBNT_NTAPI*)(
    void* heapHandle,
    NtHandle heapInformationClass,
    void* heapInformation,
    SizeT heapInformationLength);
/// @brief Dynamically resolves `RtlSetHeapInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetHeapInformation, NativeError> ResolveRtlSetHeapInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetHeapInformation>(s_cache, ModuleNames::NtDll, "RtlSetHeapInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetHeapInformation(
    void* heapHandle,
    NtHandle heapInformationClass,
    void* heapInformation,
    SizeT heapInformationLength) noexcept
{
    const auto fn = ResolveRtlSetHeapInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, heapInformationClass, heapInformation, heapInformationLength);
}

/// @brief Exported ntdll routine `RtlSetMemoryStreamSize` (manual-audited, ordinal 1517, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param libNewSize [in] Source type `ULARGE_INTEGER`.
/// @return `std::int32_t`.
/// @note IStream::SetSize: 4+8 = 12B (SysWOW64 ret 0Ch).
using TFnRtlSetMemoryStreamSize = std::int32_t(CBNT_NTAPI*)(void* stream, ULARGE_INTEGER libNewSize);
/// @brief Dynamically resolves `RtlSetMemoryStreamSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetMemoryStreamSize, NativeError> ResolveRtlSetMemoryStreamSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetMemoryStreamSize>(s_cache, ModuleNames::NtDll, "RtlSetMemoryStreamSize");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlSetMemoryStreamSize(void* stream, ULARGE_INTEGER libNewSize) noexcept
{
    const auto fn = ResolveRtlSetMemoryStreamSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, libNewSize);
}

/// @brief Exported ntdll routine `RtlSetUserFlagsHeap` (clean-room binary inference, ordinal 1545, RVA 0x4FC70).
/// @param heap [in,out] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param dataBuffer [in,out,optional] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
using TFnRtlSetUserFlagsHeap = NtStatus(CBNT_NTAPI*)(
    void* heap,
    std::uint32_t flags,
    void* dataBuffer,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `RtlSetUserFlagsHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetUserFlagsHeap, NativeError> ResolveRtlSetUserFlagsHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetUserFlagsHeap>(s_cache, ModuleNames::NtDll, "RtlSetUserFlagsHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetUserFlagsHeap(
    void* heap,
    std::uint32_t flags,
    void* dataBuffer,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveRtlSetUserFlagsHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, flags, dataBuffer, outputBuffer, outputBuffer2);
}

/// @brief Exported ntdll routine `RtlSetUserValueHeap` (clean-room binary inference, ordinal 1546, RVA 0x52B60).
/// @param heap [in,out] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param heapEntry [in,out] Source type `PVOID`.
/// @param mem [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!GlobalAlloc`, `kernelbase!GlobalReAlloc`, `kernelbase!LocalAlloc`, `kernelbase!LocalReAlloc`
using TFnRtlSetUserValueHeap = NtStatus(CBNT_NTAPI*)(void* heap, std::uint32_t flags, void* heapEntry, NtHandle mem);
/// @brief Dynamically resolves `RtlSetUserValueHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetUserValueHeap, NativeError> ResolveRtlSetUserValueHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetUserValueHeap>(s_cache, ModuleNames::NtDll, "RtlSetUserValueHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetUserValueHeap(void* heap, std::uint32_t flags, void* heapEntry, NtHandle mem) noexcept
{
    const auto fn = ResolveRtlSetUserValueHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, flags, heapEntry, mem);
}

/// @brief Exported ntdll routine `RtlSizeHeap` (clean-room binary inference, ordinal 1553, RVA 0x535E0).
/// @param heapHandle [out,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param baseAddress [in,optional] Source type `const void*`.
/// @return `SizeT`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!GlobalReAlloc`, `kernelbase!GlobalSize`, `kernelbase!LocalSize`
using TFnRtlSizeHeap = SizeT(CBNT_NTAPI*)(void* heapHandle, std::uint32_t flags, const void* baseAddress);
/// @brief Dynamically resolves `RtlSizeHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSizeHeap, NativeError> ResolveRtlSizeHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSizeHeap>(s_cache, ModuleNames::NtDll, "RtlSizeHeap");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> InvokeRtlSizeHeap(void* heapHandle, std::uint32_t flags, const void* baseAddress) noexcept
{
    const auto fn = ResolveRtlSizeHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, baseAddress);
}

/// @brief Exported ntdll routine `RtlStatMemoryStream` (manual-audited, ordinal 1558, RVA 0x139320).
/// @param stream [in] Source type `PVOID`.
/// @param pstatstg [out] Source type `PVOID`.
/// @param grfStatFlag [in] Source type `ULONG`.
/// @return `std::int32_t`.
/// @note IStream::Stat (SysWOW64 ret 0Ch).
using TFnRtlStatMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, void* pstatstg, std::uint32_t grfStatFlag);
/// @brief Dynamically resolves `RtlStatMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlStatMemoryStream, NativeError> ResolveRtlStatMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlStatMemoryStream>(s_cache, ModuleNames::NtDll, "RtlStatMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlStatMemoryStream(void* stream, void* pstatstg, std::uint32_t grfStatFlag) noexcept
{
    const auto fn = ResolveRtlStatMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pstatstg, grfStatFlag);
}

/// @brief Exported ntdll routine `RtlStronglyEnumerateEntryHashTable` (clean-room binary inference, ordinal 1561, RVA 0xE2790).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlStronglyEnumerateEntryHashTable = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlStronglyEnumerateEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlStronglyEnumerateEntryHashTable, NativeError> ResolveRtlStronglyEnumerateEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlStronglyEnumerateEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlStronglyEnumerateEntryHashTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlStronglyEnumerateEntryHashTable(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlStronglyEnumerateEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlTryEnterCriticalSection` (PDB-IPI-verified, ordinal 1594, RVA 0x970E0).
/// @param rtlCriticalSection [in,out,optional] Source type `PRTL_CRITICAL_SECTION`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtSetInformationThread`
using TFnRtlTryEnterCriticalSection = std::uint32_t(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlTryEnterCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTryEnterCriticalSection, NativeError> ResolveRtlTryEnterCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTryEnterCriticalSection>(s_cache, ModuleNames::NtDll, "RtlTryEnterCriticalSection");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlTryEnterCriticalSection(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlTryEnterCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlCriticalSection);
}

/// @brief Exported ntdll routine `RtlUnlockHeap` (clean-room binary inference, ordinal 1616, RVA 0x527C0).
/// @param heapHandle [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernel32!LocalHandle`, `kernelbase!GlobalAlloc`, `kernelbase!GlobalFlags`, `kernelbase!GlobalFree`, `kernelbase!GlobalHandle`, `kernelbase!GlobalLock`
using TFnRtlUnlockHeap = NtStatus(CBNT_NTAPI*)(void* heapHandle);
/// @brief Dynamically resolves `RtlUnlockHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockHeap, NativeError> ResolveRtlUnlockHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockHeap>(s_cache, ModuleNames::NtDll, "RtlUnlockHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockHeap(void* heapHandle) noexcept
{
    const auto fn = ResolveRtlUnlockHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle);
}

/// @brief Exported ntdll routine `RtlUnlockMemoryBlockLookaside` (clean-room binary inference, ordinal 1617, RVA 0xC8340).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlUnlockMemoryBlockLookaside = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlUnlockMemoryBlockLookaside` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockMemoryBlockLookaside, NativeError> ResolveRtlUnlockMemoryBlockLookaside() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockMemoryBlockLookaside>(s_cache, ModuleNames::NtDll, "RtlUnlockMemoryBlockLookaside");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockMemoryBlockLookaside(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlUnlockMemoryBlockLookaside();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlUnlockMemoryStreamRegion` (manual-audited, ordinal 1618, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param libOffset [in] Source type `ULARGE_INTEGER`.
/// @param cb [in] Source type `ULARGE_INTEGER`.
/// @param lockType [in] Source type `ULONG`.
/// @return `std::int32_t`.
/// @note IStream::UnlockRegion: 4+8+8+4 = 24B (SysWOW64 ret 18h).
using TFnRtlUnlockMemoryStreamRegion = std::int32_t(CBNT_NTAPI*)(
    void* stream,
    ULARGE_INTEGER libOffset,
    ULARGE_INTEGER cb,
    std::uint32_t lockType);
/// @brief Dynamically resolves `RtlUnlockMemoryStreamRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockMemoryStreamRegion, NativeError> ResolveRtlUnlockMemoryStreamRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockMemoryStreamRegion>(s_cache, ModuleNames::NtDll, "RtlUnlockMemoryStreamRegion");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlUnlockMemoryStreamRegion(
    void* stream,
    ULARGE_INTEGER libOffset,
    ULARGE_INTEGER cb,
    std::uint32_t lockType) noexcept
{
    const auto fn = ResolveRtlUnlockMemoryStreamRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, libOffset, cb, lockType);
}

/// @brief Exported ntdll routine `RtlUnlockMemoryZone` (clean-room binary inference, ordinal 1619, RVA 0xC8260).
/// @param memoryZone [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtUnlockVirtualMemory`
using TFnRtlUnlockMemoryZone = NtStatus(CBNT_NTAPI*)(ULongPtr memoryZone);
/// @brief Dynamically resolves `RtlUnlockMemoryZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockMemoryZone, NativeError> ResolveRtlUnlockMemoryZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockMemoryZone>(s_cache, ModuleNames::NtDll, "RtlUnlockMemoryZone");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockMemoryZone(ULongPtr memoryZone) noexcept
{
    const auto fn = ResolveRtlUnlockMemoryZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryZone);
}

/// @brief Exported ntdll routine `RtlUnlockModuleSection` (clean-room binary inference, ordinal 1620, RVA 0xC86A0).
/// @param moduleSection [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtUnlockVirtualMemory`
using TFnRtlUnlockModuleSection = NtStatus(CBNT_NTAPI*)(ULongPtr moduleSection);
/// @brief Dynamically resolves `RtlUnlockModuleSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockModuleSection, NativeError> ResolveRtlUnlockModuleSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockModuleSection>(s_cache, ModuleNames::NtDll, "RtlUnlockModuleSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockModuleSection(ULongPtr moduleSection) noexcept
{
    const auto fn = ResolveRtlUnlockModuleSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleSection);
}

/// @brief Exported ntdll routine `RtlUpdateClonedCriticalSection` (clean-room binary inference, ordinal 1636, RVA 0x103B70).
/// @param criticalSection [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlUpdateClonedCriticalSection = void(CBNT_NTAPI*)(ULongPtr criticalSection);
/// @brief Dynamically resolves `RtlUpdateClonedCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpdateClonedCriticalSection, NativeError> ResolveRtlUpdateClonedCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpdateClonedCriticalSection>(s_cache, ModuleNames::NtDll, "RtlUpdateClonedCriticalSection");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUpdateClonedCriticalSection(ULongPtr criticalSection) noexcept
{
    const auto fn = ResolveRtlUpdateClonedCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(criticalSection);
    return {};
}

/// @brief Exported ntdll routine `RtlValidateHeap` (clean-room binary inference, ordinal 1649, RVA 0x520A0).
/// @param heapHandle [out] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param mem [in,optional] Source type `const void*`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!HeapValidate`
using TFnRtlValidateHeap = NtBoolean(CBNT_NTAPI*)(void* heapHandle, std::uint32_t flags, const void* mem);
/// @brief Dynamically resolves `RtlValidateHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidateHeap, NativeError> ResolveRtlValidateHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidateHeap>(s_cache, ModuleNames::NtDll, "RtlValidateHeap");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidateHeap(void* heapHandle, std::uint32_t flags, const void* mem) noexcept
{
    const auto fn = ResolveRtlValidateHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heapHandle, flags, mem);
}

/// @brief Exported ntdll routine `RtlValidateProcessHeaps` (clean-room binary inference, ordinal 1650, RVA 0x147580).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlValidateProcessHeaps = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlValidateProcessHeaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidateProcessHeaps, NativeError> ResolveRtlValidateProcessHeaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidateProcessHeaps>(s_cache, ModuleNames::NtDll, "RtlValidateProcessHeaps");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidateProcessHeaps() noexcept
{
    const auto fn = ResolveRtlValidateProcessHeaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlVirtualUnwind` (SDK-verified, ordinal 1654, RVA 0x21200).
/// @param handlerType [in] Source type `DWORD`.
/// @param imageBase [in] Source type `DWORD64`.
/// @param controlPc [in] Source type `DWORD64`.
/// @param functionEntry [in] Source type `PVOID`.
/// @param contextRecord [in,out] Source type `PCONTEXT`.
/// @param handlerData [out] Source type `PVOID*`.
/// @param establisherFrame [out] Source type `PVOID`.
/// @param contextPointers [in,optional] Source type `PKNONVOLATILE_CONTEXT_POINTERS`.
/// @return `void*`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernel32!RtlVirtualUnwind`, `ntdll!RtlRaiseException`, `ntdll!RtlUnwindEx`
using TFnRtlVirtualUnwind = void*(CBNT_NTAPI*)(
    std::uint32_t handlerType,
    std::uint64_t imageBase,
    std::uint64_t controlPc,
    void* functionEntry,
    void* contextRecord,
    void** handlerData,
    void* establisherFrame,
    void* contextPointers);
/// @brief Dynamically resolves `RtlVirtualUnwind` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlVirtualUnwind, NativeError> ResolveRtlVirtualUnwind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlVirtualUnwind>(s_cache, ModuleNames::NtDll, "RtlVirtualUnwind");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlVirtualUnwind(
    std::uint32_t handlerType,
    std::uint64_t imageBase,
    std::uint64_t controlPc,
    void* functionEntry,
    void* contextRecord,
    void** handlerData,
    void* establisherFrame,
    void* contextPointers) noexcept
{
    const auto fn = ResolveRtlVirtualUnwind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handlerType, imageBase, controlPc, functionEntry, contextRecord, handlerData, establisherFrame, contextPointers);
}

/// @brief Exported ntdll routine `RtlVirtualUnwind2` (SDK-verified, ordinal 1655, RVA 0x1E590).
/// @param handlerType [in] Source type `ULONG`.
/// @param imageBase [in] Source type `ULONG64`.
/// @param controlPc [in] Source type `ULONG64`.
/// @param functionEntry [in] Source type `PVOID`.
/// @param contextRecord [in] Source type `PCONTEXT`.
/// @param machineFrameUnwound [out] Source type `PBOOLEAN`.
/// @param handlerData [out] Source type `PVOID*`.
/// @param establisherFrame [out] Source type `PULONG64`.
/// @param contextPointers [in] Source type `PKNONVOLATILE_CONTEXT_POINTERS`.
/// @param lowLimit [in] Source type `PULONG64`.
/// @param highLimit [in] Source type `PULONG64`.
/// @param handlerRoutine [out] Source type `PEXCEPTION_ROUTINE*`.
/// @param unwindFlags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernel32!RtlVirtualUnwind2`
using TFnRtlVirtualUnwind2 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t handlerType,
    std::uint64_t imageBase,
    std::uint64_t controlPc,
    void* functionEntry,
    void* contextRecord,
    NtBoolean* machineFrameUnwound,
    void** handlerData,
    std::uint64_t* establisherFrame,
    void* contextPointers,
    std::uint64_t* lowLimit,
    std::uint64_t* highLimit,
    void* handlerRoutine,
    std::uint32_t unwindFlags);
/// @brief Dynamically resolves `RtlVirtualUnwind2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlVirtualUnwind2, NativeError> ResolveRtlVirtualUnwind2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlVirtualUnwind2>(s_cache, ModuleNames::NtDll, "RtlVirtualUnwind2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlVirtualUnwind2(
    std::uint32_t handlerType,
    std::uint64_t imageBase,
    std::uint64_t controlPc,
    void* functionEntry,
    void* contextRecord,
    NtBoolean* machineFrameUnwound,
    void** handlerData,
    std::uint64_t* establisherFrame,
    void* contextPointers,
    std::uint64_t* lowLimit,
    std::uint64_t* highLimit,
    void* handlerRoutine,
    std::uint32_t unwindFlags) noexcept
{
    const auto fn = ResolveRtlVirtualUnwind2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handlerType, imageBase, controlPc, functionEntry, contextRecord, machineFrameUnwound, handlerData, establisherFrame, contextPointers, lowLimit, highLimit, handlerRoutine, unwindFlags);
}

/// @brief Exported ntdll routine `RtlWalkHeap` (clean-room binary inference, ordinal 1665, RVA 0x5FD60).
/// @param heap [out] Source type `PULONG64`.
/// @param outputValue64 [in,out] Source type `PULONG64`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!HeapWalk`
using TFnRtlWalkHeap = NtStatus(CBNT_NTAPI*)(std::uint64_t* heap, std::uint64_t* outputValue64);
/// @brief Dynamically resolves `RtlWalkHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWalkHeap, NativeError> ResolveRtlWalkHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWalkHeap>(s_cache, ModuleNames::NtDll, "RtlWalkHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWalkHeap(std::uint64_t* heap, std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveRtlWalkHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, outputValue64);
}

/// @brief Exported ntdll routine `RtlWeaklyEnumerateEntryHashTable` (clean-room binary inference, ordinal 1666, RVA 0x149250).
/// @param hashTable [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlWeaklyEnumerateEntryHashTable = void(CBNT_NTAPI*)(ULongPtr hashTable, ULongPtr count);
/// @brief Dynamically resolves `RtlWeaklyEnumerateEntryHashTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWeaklyEnumerateEntryHashTable, NativeError> ResolveRtlWeaklyEnumerateEntryHashTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWeaklyEnumerateEntryHashTable>(s_cache, ModuleNames::NtDll, "RtlWeaklyEnumerateEntryHashTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWeaklyEnumerateEntryHashTable(ULongPtr hashTable, ULongPtr count) noexcept
{
    const auto fn = ResolveRtlWeaklyEnumerateEntryHashTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hashTable, count);
    return {};
}

/// @brief Exported ntdll routine `RtlWriteMemoryStream` (manual-audited, ordinal 1693, RVA 0x139320).
/// @param stream [in,out] Source type `PVOID`.
/// @param pv [in] Source type `const void*`.
/// @param cb [in] Source type `ULONG`.
/// @param written [out,optional] Source type `PULONG`.
/// @return `std::int32_t`.
/// @note IStream::Write (SysWOW64 ret 10h).
using TFnRtlWriteMemoryStream = std::int32_t(CBNT_NTAPI*)(void* stream, const void* pv, std::uint32_t cb, std::uint32_t* written);
/// @brief Dynamically resolves `RtlWriteMemoryStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWriteMemoryStream, NativeError> ResolveRtlWriteMemoryStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWriteMemoryStream>(s_cache, ModuleNames::NtDll, "RtlWriteMemoryStream");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlWriteMemoryStream(void* stream, const void* pv, std::uint32_t cb, std::uint32_t* written) noexcept
{
    const auto fn = ResolveRtlWriteMemoryStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stream, pv, cb, written);
}

/// @brief Exported ntdll routine `RtlWriteNonVolatileMemory` (SDK-verified, ordinal 1694, RVA 0x14A6B0).
/// @param nvToken [in] Source type `PVOID`.
/// @param nvDestination [out] Source type `void*`.
/// @param source [in] Source type `const void*`.
/// @param size [in] Source type `SIZE_T`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`.
using TFnRtlWriteNonVolatileMemory = std::uint32_t(CBNT_NTAPI*)(
    void* nvToken,
    void* nvDestination,
    const void* source,
    SizeT size,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlWriteNonVolatileMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWriteNonVolatileMemory, NativeError> ResolveRtlWriteNonVolatileMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWriteNonVolatileMemory>(s_cache, ModuleNames::NtDll, "RtlWriteNonVolatileMemory");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlWriteNonVolatileMemory(
    void* nvToken,
    void* nvDestination,
    const void* source,
    SizeT size,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlWriteNonVolatileMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken, nvDestination, source, size, flags);
}

/// @brief Exported ntdll routine `RtlZeroHeap` (clean-room binary inference, ordinal 1698, RVA 0x1494E0).
/// @param heap [in,out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
using TFnRtlZeroHeap = NtStatus(CBNT_NTAPI*)(void* heap, ULongPtr parameter);
/// @brief Dynamically resolves `RtlZeroHeap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlZeroHeap, NativeError> ResolveRtlZeroHeap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlZeroHeap>(s_cache, ModuleNames::NtDll, "RtlZeroHeap");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlZeroHeap(void* heap, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlZeroHeap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(heap, parameter);
}

/// @brief Exported ntdll routine `RtlZeroMemory` (SDK-verified, ordinal 1699, RVA 0x100F10).
/// @param destination [out] Source type `PVOID`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtStatus`.
using TFnRtlZeroMemory = NtStatus(CBNT_NTAPI*)(void* destination, SizeT length);
/// @brief Dynamically resolves `RtlZeroMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlZeroMemory, NativeError> ResolveRtlZeroMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlZeroMemory>(s_cache, ModuleNames::NtDll, "RtlZeroMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlZeroMemory(void* destination, SizeT length) noexcept
{
    const auto fn = ResolveRtlZeroMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, length);
}

/// @brief Exported ntdll routine `RtlpNotOwnerCriticalSection` (clean-room binary inference, ordinal 1725, RVA 0x1D2B0).
/// @param criticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtQueryDebugFilterState`, `NtRaiseException`
using TFnRtlpNotOwnerCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection);
/// @brief Dynamically resolves `RtlpNotOwnerCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNotOwnerCriticalSection, NativeError> ResolveRtlpNotOwnerCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNotOwnerCriticalSection>(s_cache, ModuleNames::NtDll, "RtlpNotOwnerCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpNotOwnerCriticalSection(RtlCriticalSection* criticalSection) noexcept
{
    const auto fn = ResolveRtlpNotOwnerCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

/// @brief Exported ntdll routine `RtlpUnWaitCriticalSection` (clean-room binary inference, ordinal 1742, RVA 0x13FFB0).
/// @param criticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtSetEventEx`
using TFnRtlpUnWaitCriticalSection = NtStatus(CBNT_NTAPI*)(RtlCriticalSection* criticalSection);
/// @brief Dynamically resolves `RtlpUnWaitCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpUnWaitCriticalSection, NativeError> ResolveRtlpUnWaitCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpUnWaitCriticalSection>(s_cache, ModuleNames::NtDll, "RtlpUnWaitCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpUnWaitCriticalSection(RtlCriticalSection* criticalSection) noexcept
{
    const auto fn = ResolveRtlpUnWaitCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

/// @brief Exported ntdll routine `RtlpWaitForCriticalSection` (manual-audited, ordinal 1744, RVA 0xFA5F0).
/// @param criticalSection [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlpWaitForCriticalSection = NtStatus(CBNT_NTAPI*)(void* criticalSection);
/// @brief Dynamically resolves `RtlpWaitForCriticalSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpWaitForCriticalSection, NativeError> ResolveRtlpWaitForCriticalSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpWaitForCriticalSection>(s_cache, ModuleNames::NtDll, "RtlpWaitForCriticalSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpWaitForCriticalSection(void* criticalSection) noexcept
{
    const auto fn = ResolveRtlpWaitForCriticalSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(criticalSection);
}

} // namespace CbNt::Native
