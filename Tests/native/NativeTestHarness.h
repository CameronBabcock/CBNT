#pragma once

/// @file NativeTestHarness.h
/// @brief Shared RAII fixture context, descriptor layouts, and execution helpers for the
///        3-tier C++23 native Windows API Google Test suite (`Light_*`, `PerFunction_*`, `Deep_*`).

#include <Windows.h>

#include "Native/WindowsNative.h"
#include "CBNT/Common.h"

#include <array>
#include <string>
#include <vector>
#include <optional>
#include <cstddef>
#include <cstdint>
#include <span>

namespace CbNt::Native::Tests
{
/// @brief Maximum x64 argument slot count across all audited NT, Win32k/DXGK, and ntdll exports.
struct TestLimits
{
    constexpr static std::size_t MaxArity = 17U;
    constexpr static std::size_t ScratchSlotBytes = 256U;
    constexpr static std::size_t OutBufferAllocBytes = 65536U;
    constexpr static std::uint32_t QueryBufferBytes = 4096U;
    constexpr static std::size_t PageBufferBytes = 4096U;
    constexpr static std::size_t AclBufferBytes = 128U;
    constexpr static std::size_t TempPathCapacity = 260U;
    constexpr static std::size_t ValueNameCapacity = 32U;
    constexpr static std::size_t FakeServerInfoBytes = 0x2800U;
    constexpr static std::uint32_t SmallQueryBytes = 256U;
    constexpr static std::uint32_t MiniQueryBytes = 64U;
    constexpr static std::uint32_t AlpcMessageBytes = 64U;
    constexpr static std::uint32_t AclRevision = 2U;
    constexpr static std::uint32_t ObjCaseInsensitive = 0x40U;
    constexpr static std::uint32_t DirQuerySingleRestart = 3U;
    constexpr static std::uint32_t WnfProcessDataScope = 3U;
    constexpr static std::uint32_t NlsCodePage1252 = 1252U;
    constexpr static std::uint32_t VolatileCreateOption = 1U;
    constexpr static std::uint32_t DebugKillOnClose = 1U;
    constexpr static std::uint32_t SampleAtom = 0xC001U;
    constexpr static std::uint32_t SampleInteger = 42U;
    constexpr static std::uint32_t SampleTopoSentinel = 0x13572468U;
    constexpr static std::uint32_t SampleCbWndSentinel = 0x00000042U;
    constexpr static std::uint64_t SampleWnfName = 0x41C6013DA3BC0875ULL;
    constexpr static std::uint64_t SampleHwndSentinel = 0x00000000CAFEBABEULL;
    constexpr static std::uintptr_t AbiSentinelBase = 0x0000100000000000ULL;
    constexpr static std::uint32_t SolidBrushColor = 0x00112233U;
    constexpr static std::int32_t RegionExtent = 16;
    constexpr static std::int32_t SemaphoreMaxCount = 10;
    constexpr static std::uint32_t IoCompletionConcurrency = 1U;
};

/// @brief Boundary probe sentinels used in safe non-destructive kernel and user-mode tests.
struct TestSentinels
{
    constexpr static std::uint64_t InvalidHandle = 0x12345678ULL;
    constexpr static std::uint64_t KernelProbeAddress = 0xFFFF800000000000ULL;
    constexpr static std::uint64_t UndersizedLength = 1ULL;
    constexpr static std::uint64_t OversizedLength = 0xFFFFFFFFULL;
    constexpr static std::uint64_t ExtremeCoord = 0x08000000ULL;
    constexpr static std::uint32_t UnwrittenRetLen32 = 0xDEADBEEFU;
    constexpr static std::uint64_t UnwrittenRetLen64 = 0xDEADBEEF12345678ULL;
    constexpr static std::uint16_t NoSsn = 0xFFFFU;
    constexpr static std::uint16_t NoWow32Ret = 0xFFFFU;
    constexpr static std::uint64_t CurrentProcess = 0xFFFFFFFFFFFFFFFFULL;
    constexpr static std::uint64_t CurrentThread = 0xFFFFFFFFFFFFFFFEULL;
};

/// @brief Source DLL selectors stored inside compact test descriptor tables.
struct TestDllCode
{
    constexpr static std::uint8_t NtDll = 0U;
    constexpr static std::uint8_t Win32u = 1U;
};

/// @brief Return-value bit-width masking codes matching x64 ABI zero/register conventions.
struct TestReturnWidth
{
    constexpr static std::uint8_t Void = 0U;
    constexpr static std::uint8_t Bits8 = 1U;
    constexpr static std::uint8_t Bits16 = 2U;
    constexpr static std::uint8_t Bits32 = 4U;
    constexpr static std::uint8_t Bits64 = 8U;
};

/// @brief Compact argument synthesis token IDs interpreted by `ExecuteRawVector()`.
struct TestArgToken
{
    constexpr static std::uint8_t LiteralZero = 0U;
    constexpr static std::uint8_t InvalidHandle = 1U;
    constexpr static std::uint8_t KernelPointer = 2U;
    constexpr static std::uint8_t ScratchAligned = 3U;
    constexpr static std::uint8_t ScratchUnaligned = 4U;
    constexpr static std::uint8_t UndersizedLen = 5U;
    constexpr static std::uint8_t OversizedLen = 6U;
    constexpr static std::uint8_t ExtremeCoord = 7U;
    constexpr static std::uint8_t ZeroTimeoutPtr = 8U;
    constexpr static std::uint8_t RetLen32Ptr = 9U;
    constexpr static std::uint8_t OutHandlePtr = 10U;
    constexpr static std::uint8_t EnumPlus5Lit = 11U;
    constexpr static std::uint8_t ExtraLit = 12U;
    constexpr static std::uint8_t EmptyWideStr = 13U;
    constexpr static std::uint8_t EmptyAnsiStr = 14U;
    constexpr static std::uint8_t EmptyUnicodeStr = 15U;
    constexpr static std::uint8_t EmptyAnsiString = 16U;
    constexpr static std::uint8_t IoStatusPtr = 17U;
    constexpr static std::uint8_t PrivateHeap = 35U;
};

/// @brief Expected export / stub category for `PerFunction_*` verification.
struct TestExportKind
{
    constexpr static std::uint8_t DirectSyscall = 0U;
    constexpr static std::uint8_t JmpThunkSyscall = 1U;
    constexpr static std::uint8_t FailFastTombstone = 2U;
    constexpr static std::uint8_t AbiAccessor = 3U;
    constexpr static std::uint8_t DataExport = 4U;
    constexpr static std::uint8_t FunctionExport = 5U;
    constexpr static std::uint8_t OrdinalOnlyExport = 6U;
    constexpr static std::uint8_t MathDoubleExport = 7U;
};

/// @brief Out-of-range assertion policy for `Deep_EnumSweep_*` tests.
struct TestOorPolicy
{
    constexpr static std::uint8_t InRange = 0U;
    constexpr static std::uint8_t RejectNonSuccessNtStatus = 1U;
    constexpr static std::uint8_t RejectZeroWin32u = 2U;
    constexpr static std::uint8_t DefaultZeroInterval = 3U;
    constexpr static std::uint8_t ExactStatusOnly = 4U;
};

/// @brief Bitflags inside descriptor records.
struct TestFlags
{
    constexpr static std::uint8_t None = 0U;
    constexpr static std::uint8_t ReturnsGdiObject = 1U;
    constexpr static std::uint8_t UseEnumHandler = 2U;
};

/// @brief Per-export contract descriptor used by `PerFunction_*` (4,078 entries).
struct PerFunctionDescriptor
{
    const char* name;
    std::uint16_t ordinal;
    std::uint16_t expectedSsn;
    std::uint16_t expectedWow32Ret;
    std::uint8_t dllCode;
    std::uint8_t exportKind;
    std::uint8_t hasLiveCall;
    std::uint8_t arity;
    std::uint8_t retWidth;
    std::uint8_t flags;
    std::uint8_t detRet;
    std::uint32_t outHandleMask;
    std::uint64_t extraLit;
    std::uint64_t expectedRet;
    std::array<std::uint8_t, TestLimits::MaxArity> argTokens;
    const char* safetyNote;
};

/// @brief Single `(function, enumValue)` sweep descriptor used by `Deep_EnumSweep_*`.
struct EnumSweepDescriptor
{
    const char* funcName;
    const char* enumName;
    const char* memberName;
    std::uint32_t handlerId;
    std::uint32_t enumVal;
    std::uint8_t dllCode;
    std::uint8_t oorPolicy;
    std::uint8_t detRet;
    std::uint8_t detRetLen;
    std::uint64_t expectedRet;
    std::uint64_t expectedRetLen;
};

/// @brief Single boundary-vector descriptor used by `Deep_NtBounds`, `Deep_Win32kBounds`, and `Deep_NtDllBounds`.
struct BoundsDescriptor
{
    const char* funcName;
    const char* vectorName;
    std::uint8_t dllCode;
    std::uint8_t arity;
    std::uint8_t retWidth;
    std::uint8_t flags;
    std::uint8_t detRet;
    std::uint32_t outHandleMask;
    std::uint64_t extraLit;
    std::uint64_t expectedRet;
    std::array<std::uint8_t, TestLimits::MaxArity> argTokens;
};

/// @brief Minimal ABI-compatible counted UTF-16 string passed to raw syscall/ntdll slots.
struct RawUnicodeString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};

/// @brief Minimal ABI-compatible counted ANSI string passed to raw ntdll slots.
struct RawAnsiString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    char* buffer{ nullptr };
};

/// @brief Minimal ABI-compatible `OBJECT_ATTRIBUTES` passed to raw NT syscall slots.
struct RawObjectAttributes
{
    std::uint32_t length{ 0U };
    HANDLE rootDirectory{ nullptr };
    RawUnicodeString* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};

/// @brief Minimal ABI-compatible `IO_STATUS_BLOCK`.
struct RawIoStatusBlock
{
    std::uintptr_t status{ 0U };
    std::uintptr_t information{ 0U };
};

/// @brief RAII owner for `VirtualAlloc(..., MEM_COMMIT | MEM_RESERVE, ...)` regions.
class UniqueVirtualBuffer final
{
public:
    UniqueVirtualBuffer() noexcept = default;
    explicit UniqueVirtualBuffer(std::size_t bytes) noexcept;
    ~UniqueVirtualBuffer() noexcept;

    UniqueVirtualBuffer(const UniqueVirtualBuffer&) = delete;
    UniqueVirtualBuffer& operator=(const UniqueVirtualBuffer&) = delete;
    UniqueVirtualBuffer(UniqueVirtualBuffer&& other) noexcept;
    UniqueVirtualBuffer& operator=(UniqueVirtualBuffer&& other) noexcept;

    [[nodiscard]] void* Get() const noexcept
    {
        return m_ptr;
    }

    [[nodiscard]] std::byte* Bytes() const noexcept
    {
        return static_cast<std::byte*>(m_ptr);
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_size;
    }

    void Reset() noexcept;

private:
    void* m_ptr{ nullptr };
    std::size_t m_size{ 0U };
};

/// @brief RAII owner for a Win32 kernel `HANDLE` closed via `CloseHandle`.
class UniqueWinHandle final
{
public:
    UniqueWinHandle() noexcept = default;
    explicit UniqueWinHandle(HANDLE handle) noexcept;
    ~UniqueWinHandle() noexcept;

    UniqueWinHandle(const UniqueWinHandle&) = delete;
    UniqueWinHandle& operator=(const UniqueWinHandle&) = delete;
    UniqueWinHandle(UniqueWinHandle&& other) noexcept;
    UniqueWinHandle& operator=(UniqueWinHandle&& other) noexcept;

    [[nodiscard]] HANDLE Get() const noexcept
    {
        return m_handle;
    }

    [[nodiscard]] HANDLE* Put() noexcept
    {
        Reset();
        return &m_handle;
    }

    [[nodiscard]] bool IsValid() const noexcept
    {
        return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
    }

    void Reset(HANDLE next = nullptr) noexcept;

private:
    HANDLE m_handle{ nullptr };
};

/// @brief RAII owner for a private heap created via `ntdll!RtlCreateHeap`.
class UniqueRtlHeap final
{
public:
    UniqueRtlHeap() noexcept = default;
    explicit UniqueRtlHeap(HANDLE heap, FARPROC destroyProc) noexcept;
    ~UniqueRtlHeap() noexcept;

    UniqueRtlHeap(const UniqueRtlHeap&) = delete;
    UniqueRtlHeap& operator=(const UniqueRtlHeap&) = delete;
    UniqueRtlHeap(UniqueRtlHeap&& other) noexcept;
    UniqueRtlHeap& operator=(UniqueRtlHeap&& other) noexcept;

    [[nodiscard]] HANDLE Get() const noexcept
    {
        return m_heap;
    }

    void Reset() noexcept;

private:
    HANDLE m_heap{ nullptr };
    FARPROC m_destroyProc{ nullptr };
};

/// @brief RAII owner for a minimal snapshot created via `ntdll!PssNtCaptureSnapshot`.
class UniquePssSnapshot final
{
public:
    UniquePssSnapshot() noexcept = default;
    explicit UniquePssSnapshot(HANDLE snapshot, FARPROC freeProc) noexcept;
    ~UniquePssSnapshot() noexcept;

    UniquePssSnapshot(const UniquePssSnapshot&) = delete;
    UniquePssSnapshot& operator=(const UniquePssSnapshot&) = delete;
    UniquePssSnapshot(UniquePssSnapshot&& other) noexcept;
    UniquePssSnapshot& operator=(UniquePssSnapshot&& other) noexcept;

    [[nodiscard]] HANDLE Get() const noexcept
    {
        return m_snapshot;
    }

    void Reset() noexcept;

private:
    HANDLE m_snapshot{ nullptr };
    FARPROC m_freeProc{ nullptr };
};

/// @brief RAII owner for a worker factory shut down via `NtShutdownWorkerFactory` before closing.
class UniqueWorkerFactory final
{
public:
    UniqueWorkerFactory() noexcept = default;
    explicit UniqueWorkerFactory(HANDLE factory, FARPROC shutdownProc) noexcept;
    ~UniqueWorkerFactory() noexcept;

    UniqueWorkerFactory(const UniqueWorkerFactory&) = delete;
    UniqueWorkerFactory& operator=(const UniqueWorkerFactory&) = delete;
    UniqueWorkerFactory(UniqueWorkerFactory&& other) noexcept;
    UniqueWorkerFactory& operator=(UniqueWorkerFactory&& other) noexcept;

    [[nodiscard]] HANDLE Get() const noexcept
    {
        return m_factory;
    }

    void Reset() noexcept;

private:
    HANDLE m_factory{ nullptr };
    FARPROC m_shutdownProc{ nullptr };
};

/// @brief RAII owner for dynamically resolved GDI object (`gdi32!DeleteObject`).
class UniqueDynamicGdiObject final
{
public:
    UniqueDynamicGdiObject() noexcept = default;
    explicit UniqueDynamicGdiObject(HGDIOBJ obj, FARPROC deleteProc) noexcept;
    ~UniqueDynamicGdiObject() noexcept;

    UniqueDynamicGdiObject(const UniqueDynamicGdiObject&) = delete;
    UniqueDynamicGdiObject& operator=(const UniqueDynamicGdiObject&) = delete;
    UniqueDynamicGdiObject(UniqueDynamicGdiObject&& other) noexcept;
    UniqueDynamicGdiObject& operator=(UniqueDynamicGdiObject&& other) noexcept;

    [[nodiscard]] HGDIOBJ Get() const noexcept
    {
        return m_obj;
    }

    void Reset() noexcept;

private:
    HGDIOBJ m_obj{ nullptr };
    FARPROC m_deleteProc{ nullptr };
};

/// @brief RAII owner for dynamically resolved memory DC (`gdi32!DeleteDC`).
class UniqueDynamicMemDc final
{
public:
    UniqueDynamicMemDc() noexcept = default;
    explicit UniqueDynamicMemDc(HDC dc, FARPROC deleteDcProc) noexcept;
    ~UniqueDynamicMemDc() noexcept;

    UniqueDynamicMemDc(const UniqueDynamicMemDc&) = delete;
    UniqueDynamicMemDc& operator=(const UniqueDynamicMemDc&) = delete;
    UniqueDynamicMemDc(UniqueDynamicMemDc&& other) noexcept;
    UniqueDynamicMemDc& operator=(UniqueDynamicMemDc&& other) noexcept;

    [[nodiscard]] HDC Get() const noexcept
    {
        return m_dc;
    }

    void Reset() noexcept;

private:
    HDC m_dc{ nullptr };
    FARPROC m_deleteDcProc{ nullptr };
};

/// @brief RAII owner for dynamically resolved window DC (`user32!ReleaseDC`).
class UniqueDynamicScreenDc final
{
public:
    UniqueDynamicScreenDc() noexcept = default;
    explicit UniqueDynamicScreenDc(HDC dc, FARPROC releaseDcProc) noexcept;
    ~UniqueDynamicScreenDc() noexcept;

    UniqueDynamicScreenDc(const UniqueDynamicScreenDc&) = delete;
    UniqueDynamicScreenDc& operator=(const UniqueDynamicScreenDc&) = delete;
    UniqueDynamicScreenDc(UniqueDynamicScreenDc&& other) noexcept;
    UniqueDynamicScreenDc& operator=(UniqueDynamicScreenDc&& other) noexcept;

    [[nodiscard]] HDC Get() const noexcept
    {
        return m_dc;
    }

    void Reset() noexcept;

private:
    HDC m_dc{ nullptr };
    FARPROC m_releaseDcProc{ nullptr };
};

/// @brief Strict-RAII read-only file-mapped view of an on-disk 32-bit SysWOW64 PE32 DLL.
class SysWow64ImageView final
{
public:
    SysWow64ImageView() noexcept = default;
    ~SysWow64ImageView() noexcept;

    SysWow64ImageView(const SysWow64ImageView&) = delete;
    SysWow64ImageView& operator=(const SysWow64ImageView&) = delete;
    SysWow64ImageView(SysWow64ImageView&&) = delete;
    SysWow64ImageView& operator=(SysWow64ImageView&&) = delete;

    void OpenReadOnly(const wchar_t* path) noexcept;
    void Reset() noexcept;

    [[nodiscard]] bool IsOpen() const noexcept { return m_view != nullptr && m_fileSize > 0U; }

    /// @brief If `exportName` is a standard WOW64 syscall stub or trivial direct `ret [imm16]`,
    ///        returns its exact callee stack-cleanup byte count from the live PE32 file.
    [[nodiscard]] std::optional<std::uint16_t> TryDecodeStubRetBytes(const char* exportName) const noexcept;

    /// @brief Scans up to `maxBytes` of an exported x86 routine for an exact `ret imm16` opcode (`C2 lo hi`).
    [[nodiscard]] bool ExportContainsRetImm16(const char* exportName, std::uint16_t imm16, std::size_t maxBytes = 256U) const noexcept;

private:
    [[nodiscard]] std::optional<std::size_t> FindExportFileOffset(const char* exportName) const noexcept;

    HANDLE m_file{ INVALID_HANDLE_VALUE };
    HANDLE m_mapping{ nullptr };
    const std::uint8_t* m_view{ nullptr };
    std::size_t m_fileSize{ 0U };
};

/// @brief Shared read-only and ephemeral RAII fixture handles for `PerFunction_*` and `Deep_*`.
class NativeTestFixtures final
{
public:
    NativeTestFixtures() noexcept = default;
    ~NativeTestFixtures() noexcept = default;

    NativeTestFixtures(const NativeTestFixtures&) = delete;
    NativeTestFixtures& operator=(const NativeTestFixtures&) = delete;
    NativeTestFixtures(NativeTestFixtures&&) = delete;
    NativeTestFixtures& operator=(NativeTestFixtures&&) = delete;

    /// @brief Initializes all loaded modules and read-only/ephemeral kernel handles once.
    void Initialize() noexcept;

    [[nodiscard]] HMODULE NtDll() const noexcept { return m_ntDll; }
    [[nodiscard]] HMODULE Win32u() const noexcept { return m_win32u.Get(); }
    [[nodiscard]] FARPROC ResolveNt(const char* name) const noexcept;
    [[nodiscard]] std::optional<std::uint16_t> TryDecodeLiveWow32StubRetBytes(std::uint8_t dllCode, const char* name) const noexcept;
    [[nodiscard]] bool LiveWow32ExportContainsRetImm16(std::uint8_t dllCode, const char* name, std::uint16_t imm16, std::size_t maxBytes = 256U) const noexcept;
    [[nodiscard]] FARPROC ResolveWin32u(const char* name) const noexcept;
    [[nodiscard]] FARPROC ResolveByCode(std::uint8_t dllCode, const char* name) const noexcept;
    [[nodiscard]] FARPROC DeleteGdiObjectProc() const noexcept { return m_pfnDeleteObject; }
    [[nodiscard]] HWND DesktopWindow() const noexcept;
    [[nodiscard]] bool IsTargetBuild26340() const noexcept { return m_isBuild26340; }

    [[nodiscard]] HANDLE ProcReadOnly() const noexcept { return m_procRo.Get(); }
    [[nodiscard]] HANDLE ThreadReadOnly() const noexcept { return m_threadRo.Get(); }
    [[nodiscard]] HANDLE TokenReadOnly() const noexcept { return m_tokenRo.Get(); }
    [[nodiscard]] HANDLE TokenDuplicate() const noexcept { return m_tokenDup.Get(); }
    [[nodiscard]] HANDLE Event() const noexcept { return m_event.Get(); }
    [[nodiscard]] HANDLE Mutant() const noexcept { return m_mutant.Get(); }
    [[nodiscard]] HANDLE Semaphore() const noexcept { return m_semaphore.Get(); }
    [[nodiscard]] HANDLE Timer() const noexcept { return m_timer.Get(); }
    [[nodiscard]] HANDLE Section() const noexcept { return m_section.Get(); }
    [[nodiscard]] HANDLE IoCompletion() const noexcept { return m_ioComp.Get(); }
    [[nodiscard]] HANDLE Job() const noexcept { return m_job.Get(); }
    [[nodiscard]] HANDLE DebugObj() const noexcept { return m_debugObj.Get(); }
    [[nodiscard]] HANDLE AlpcPort() const noexcept { return m_alpcPort.Get(); }
    [[nodiscard]] HANDLE SymLink() const noexcept { return m_symLink.Get(); }
    [[nodiscard]] HANDLE KeyReadOnly() const noexcept { return m_keyRo.Get(); }
    [[nodiscard]] HANDLE FileReadOnly() const noexcept { return m_fileRo.Get(); }
    [[nodiscard]] HANDLE DirFile() const noexcept { return m_dirFile.Get(); }
    [[nodiscard]] HANDLE WorkerFactory() const noexcept { return m_workerFactory.Get(); }
    [[nodiscard]] HANDLE TxManager() const noexcept { return m_txManager.Get(); }
    [[nodiscard]] HANDLE Transaction() const noexcept { return m_tx.Get(); }
    [[nodiscard]] HANDLE ResourceManager() const noexcept { return m_rm.Get(); }
    [[nodiscard]] HANDLE Enlistment() const noexcept { return m_enlistment.Get(); }
    [[nodiscard]] HANDLE PssSnapshot() const noexcept { return m_pss.Get(); }
    [[nodiscard]] HANDLE PrivateHeap() const noexcept { return m_heap.Get(); }
    [[nodiscard]] HANDLE WindowStation() const noexcept { return m_winsta; }
    [[nodiscard]] HDC MemoryDc() const noexcept { return m_memDc.Get(); }
    [[nodiscard]] void* PageBuffer() const noexcept { return m_pageBuf.Get(); }
    [[nodiscard]] std::byte* OutBuffer() const noexcept { return m_outBuf.Bytes(); }
    [[nodiscard]] const std::byte* AclBuffer() const noexcept { return m_aclBuf.data(); }
    [[nodiscard]] const RawObjectAttributes* TempFileObjAttr() const noexcept { return &m_tempFileOa; }
    [[nodiscard]] const RawUnicodeString* ValueNameUnicode() const noexcept { return &m_valNameUs; }

private:
    HMODULE m_ntDll{ nullptr };
    CbNt::ScopedModule m_user32{};
    CbNt::ScopedModule m_gdi32{};
    CbNt::ScopedModule m_win32u{};
    CbNt::ScopedModule m_advapi32{};
    FARPROC m_pfnDeleteObject{ nullptr };
    FARPROC m_pfnGetDesktopWindow{ nullptr };
    bool m_isBuild26340{ false };

    UniqueVirtualBuffer m_outBuf{};
    UniqueVirtualBuffer m_pageBuf{};
    UniqueWinHandle m_procRo{};
    UniqueWinHandle m_threadRo{};
    UniqueWinHandle m_tokenRo{};
    UniqueWinHandle m_tokenDup{};
    UniqueWinHandle m_event{};
    UniqueWinHandle m_mutant{};
    UniqueWinHandle m_semaphore{};
    UniqueWinHandle m_timer{};
    UniqueWinHandle m_section{};
    UniqueWinHandle m_ioComp{};
    UniqueWinHandle m_job{};
    UniqueWinHandle m_debugObj{};
    UniqueWinHandle m_alpcPort{};
    UniqueWinHandle m_symLink{};
    UniqueWinHandle m_keyRo{};
    UniqueWinHandle m_fileRo{};
    UniqueWinHandle m_dirFile{};
    UniqueWorkerFactory m_workerFactory{};
    UniqueWinHandle m_txManager{};
    UniqueWinHandle m_tx{};
    UniqueWinHandle m_rm{};
    UniqueWinHandle m_enlistment{};
    UniquePssSnapshot m_pss{};
    UniqueRtlHeap m_heap{};
    HANDLE m_winsta{ nullptr };
    UniqueDynamicScreenDc m_screenDc{};
    UniqueDynamicMemDc m_memDc{};
    UniqueDynamicGdiObject m_rgn{};
    UniqueDynamicGdiObject m_brush{};

    alignas(16) std::array<std::byte, TestLimits::AclBufferBytes> m_aclBuf{};
    std::array<wchar_t, TestLimits::TempPathCapacity> m_tempFileNtPath{};
    RawUnicodeString m_tempFileUs{};
    RawObjectAttributes m_tempFileOa{};
    std::array<wchar_t, TestLimits::ValueNameCapacity> m_valNameBuf{};
    RawUnicodeString m_valNameUs{};
    SysWow64ImageView m_wow32NtDll{};
    SysWow64ImageView m_wow32Win32u{};
};

/// @brief Scope-bound lifetime guard that registers `NativeTestFixtures` for the duration of `RUN_ALL_TESTS()`.
class SharedFixturesScope final
{
public:
    explicit SharedFixturesScope(bool initializeNow) noexcept;
    ~SharedFixturesScope() noexcept;

    SharedFixturesScope(const SharedFixturesScope&) = delete;
    SharedFixturesScope& operator=(const SharedFixturesScope&) = delete;
    SharedFixturesScope(SharedFixturesScope&&) = delete;
    SharedFixturesScope& operator=(SharedFixturesScope&&) = delete;

private:
    NativeTestFixtures m_fixtures{};
    bool m_active{ false };
};

/// @brief Returns the active shared fixtures instance (initialized lazily if accessed outside `SharedFixturesScope`).
[[nodiscard]] const NativeTestFixtures& GetSharedFixtures() noexcept;

/// @brief Masks an x64 raw `RAX` value to the function's declared return width.
[[nodiscard]] std::uint64_t MaskReturnValue(std::uint64_t rawValue, std::uint8_t retWidth) noexcept;

/// @brief Executes a single `PerFunction_*` contract test.
void ExecutePerFunctionCheck(const PerFunctionDescriptor& desc);

/// @brief Executes a single `Deep_EnumSweep_*` test including strict out-of-range checks.
void ExecuteEnumSweepCheck(const EnumSweepDescriptor& desc);

/// @brief Executes a single `Deep_*Bounds` multi-vector test.
void ExecuteBoundsCheck(const BoundsDescriptor& desc);

/// @brief Registers all 4,078 `PerFunction_*` Google Test cases.
void RegisterPerFunctionTests();
void RegisterNativeMultiModeTests();

/// @brief Registers all `Deep_EnumSweep_*`, `Deep_NtBounds`, `Deep_Win32kBounds`, and `Deep_NtDllBounds` cases.
void RegisterDeepEnumAndBoundsTests();

/// @brief Recorded contract difference observed during live `native.Tests` execution.
struct NativeDetectedDiff
{
    std::string kind{};
    std::string name{};
    std::string caseName{};
    std::string extraKey{};
    std::uint8_t dllCode{ 0U };
    std::uint64_t expectedRet{ 0ULL };
    std::uint64_t actualRet{ 0ULL };
    bool retChanged{ false };
    bool retLenChanged{ false };
    std::uint64_t expectedRetLen{ 0ULL };
    std::uint64_t actualRetLen{ 0ULL };
};

/// @brief Controls opt-in `--update-tests` auto-update recording mode.
void SetNativeAutoUpdateMode(bool enabled) noexcept;

/// @brief Returns whether `--update-tests` mode is enabled.
[[nodiscard]] bool GetNativeAutoUpdateMode() noexcept;

/// @brief Records a detected difference in a thread-safe ledger for baseline export and `--update-tests`.
void RecordNativeDetectedDiff(NativeDetectedDiff entry);

/// @brief Returns a thread-safe snapshot of all detected contract differences.
[[nodiscard]] std::vector<NativeDetectedDiff> SnapshotNativeDetectedDiffs();

/// @brief Writes detected differences to a compact JSON file (`--export-diffs`).
[[nodiscard]] bool WriteNativeDiffsJson(const std::string& path);

/// @brief Atomically patches matching rows in `PerFunctionTests.cpp` and `DeepEnumAndBoundsTests.cpp`.
/// @return Total number of fields changed (or that would change under `dryRun`). Returns `-1` on I/O error.
[[nodiscard]] int ApplyNativeAutoUpdates(
    const std::string& testsDirHint,
    const std::string& argv0,
    bool dryRun,
    bool updateSsn);

/// @brief Registers typed `double` boundary tests for all 11 floating-point `ntdll.dll` CRT math exports.
void RegisterNtDllMathBoundsTests();
} // namespace CbNt::Native::Tests
