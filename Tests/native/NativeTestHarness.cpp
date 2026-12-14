/// @file NativeTestHarness.cpp
/// @brief Strict-RAII fixture lifecycle and table-driven test executors for `PerFunction_*` and `Deep_*`.

#include "NativeTestHarness.h"
#include "YieldStatus.h"
#include <Native/NtSyscallNumbers.h>
#include "../Common/TestAutoUpdate.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <fstream>
#include <mutex>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{
using TFnRaw0 = std::uint64_t(CBNT_NTAPI*)();
using TFnRaw1 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t);
using TFnRaw2 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t);
using TFnRaw3 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw4 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw5 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw6 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw7 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw8 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw9 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw10 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw11 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw12 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw13 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw14 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw15 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw16 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
using TFnRaw17 = std::uint64_t(CBNT_NTAPI*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);

using TFnGetDC = HDC(WINAPI*)(HWND);
using TFnReleaseDC = int(WINAPI*)(HWND, HDC);
using TFnGetDesktopWindow = HWND(WINAPI*)();
using TFnCreateCompatibleDC = HDC(WINAPI*)(HDC);
using TFnDeleteDC = BOOL(WINAPI*)(HDC);
using TFnCreateRectRgn = HRGN(WINAPI*)(int, int, int, int);
using TFnCreateSolidBrush = HBRUSH(WINAPI*)(COLORREF);
using TFnDeleteObject = BOOL(WINAPI*)(HGDIOBJ);
using TFnOpenProcessToken = BOOL(WINAPI*)(HANDLE, DWORD, PHANDLE);
using TFnMathUnary = double(__cdecl*)(double);
using TFnMathBinary = double(__cdecl*)(double, double);

struct AccessMasks
{
    constexpr static std::uint64_t DebugObjectAll = 0x001F000FULL;
    constexpr static std::uint64_t SymLinkAll = 0x000F0001ULL;
    constexpr static std::uint64_t WorkerFactoryAll = 0x000F00FFULL;
    constexpr static std::uint64_t TxManagerAll = 0x000F003FULL;
    constexpr static std::uint64_t TransactionAll = 0x001F003FULL;
    constexpr static std::uint64_t ResourceManagerAll = 0x000F007FULL;
    constexpr static std::uint64_t EnlistmentAll = 0x000F001FULL;
    constexpr static std::uint64_t EnlistmentNotifyPrePrepare = 0x1ULL;
};

[[nodiscard]] std::uint64_t PtrToU64(const void* ptr) noexcept
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ptr));
}

[[nodiscard]] void* U64ToPtr(std::uint64_t value) noexcept
{
    return std::bit_cast<void*>(static_cast<std::uintptr_t>(value));
}

[[nodiscard]] std::uint64_t InvokeRawSlots(
    FARPROC proc,
    std::uint8_t arity,
    std::span<const std::uint64_t, TestLimits::MaxArity> a) noexcept
{
    if (proc == nullptr)
    {
        return 0U;
    }
    switch (arity)
    {
    case 0U: return std::bit_cast<TFnRaw0>(proc)();
    case 1U: return std::bit_cast<TFnRaw1>(proc)(a[0]);
    case 2U: return std::bit_cast<TFnRaw2>(proc)(a[0], a[1]);
    case 3U: return std::bit_cast<TFnRaw3>(proc)(a[0], a[1], a[2]);
    case 4U: return std::bit_cast<TFnRaw4>(proc)(a[0], a[1], a[2], a[3]);
    case 5U: return std::bit_cast<TFnRaw5>(proc)(a[0], a[1], a[2], a[3], a[4]);
    case 6U: return std::bit_cast<TFnRaw6>(proc)(a[0], a[1], a[2], a[3], a[4], a[5]);
    case 7U: return std::bit_cast<TFnRaw7>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    case 8U: return std::bit_cast<TFnRaw8>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    case 9U: return std::bit_cast<TFnRaw9>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]);
    case 10U: return std::bit_cast<TFnRaw10>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]);
    case 11U: return std::bit_cast<TFnRaw11>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]);
    case 12U: return std::bit_cast<TFnRaw12>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]);
    case 13U: return std::bit_cast<TFnRaw13>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12]);
    case 14U: return std::bit_cast<TFnRaw14>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13]);
    case 15U: return std::bit_cast<TFnRaw15>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14]);
    case 16U: return std::bit_cast<TFnRaw16>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15]);
    case 17U: return std::bit_cast<TFnRaw17>(proc)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15], a[16]);
    default: return 0U;
    }
}

[[nodiscard]] std::uint64_t CallFixed(FARPROC proc, std::initializer_list<std::uint64_t> values) noexcept
{
    std::array<std::uint64_t, TestLimits::MaxArity> slots{};
    std::size_t idx = 0U;
    for (const std::uint64_t v : values)
    {
        if (idx >= slots.size())
        {
            break;
        }
        slots[idx++] = v;
    }
    return InvokeRawSlots(proc, static_cast<std::uint8_t>(idx), slots);
}

/// @brief RAII unmapper for views returned by `NtMapViewOfSection` / `NtGetNlsSectionPtr`.
class ScopedSectionView final
{
public:
    explicit ScopedSectionView(FARPROC unmapProc) noexcept
        : m_unmapProc{ unmapProc }
    {
    }

    ~ScopedSectionView() noexcept
    {
        if (m_base != nullptr && m_unmapProc != nullptr)
        {
            static_cast<void>(CallFixed(m_unmapProc, { TestSentinels::CurrentProcess, PtrToU64(m_base) }));
            m_base = nullptr;
        }
    }

    ScopedSectionView(const ScopedSectionView&) = delete;
    ScopedSectionView& operator=(const ScopedSectionView&) = delete;
    ScopedSectionView(ScopedSectionView&&) = delete;
    ScopedSectionView& operator=(ScopedSectionView&&) = delete;

    [[nodiscard]] void** Put() noexcept
    {
        return &m_base;
    }

private:
    void* m_base{ nullptr };
    FARPROC m_unmapProc{ nullptr };
};

/// @brief RAII deleter for temporary process-scoped WNF state names.
class ScopedWnfStateName final
{
public:
    explicit ScopedWnfStateName(FARPROC deleteProc) noexcept
        : m_deleteProc{ deleteProc }
    {
    }

    ~ScopedWnfStateName() noexcept
    {
        if (m_created && m_name != 0U && m_deleteProc != nullptr)
        {
            static_cast<void>(CallFixed(m_deleteProc, { PtrToU64(&m_name) }));
            m_name = 0U;
        }
    }

    ScopedWnfStateName(const ScopedWnfStateName&) = delete;
    ScopedWnfStateName& operator=(const ScopedWnfStateName&) = delete;
    ScopedWnfStateName(ScopedWnfStateName&&) = delete;
    ScopedWnfStateName& operator=(ScopedWnfStateName&&) = delete;

    [[nodiscard]] std::uint64_t* Ptr() noexcept { return &m_name; }
    void MarkCreated() noexcept { m_created = true; }

private:
    std::uint64_t m_name{ 0U };
    FARPROC m_deleteProc{ nullptr };
    bool m_created{ false };
};

const NativeTestFixtures* s_activeFixtures{ nullptr };

[[nodiscard]] std::uint64_t ExecuteRawVector(
    const NativeTestFixtures& f,
    FARPROC proc,
    std::uint8_t arity,
    std::uint8_t retWidth,
    std::uint8_t flags,
    std::uint32_t outHandleMask,
    std::uint64_t extraLit,
    const std::array<std::uint8_t, TestLimits::MaxArity>& argTokens) noexcept
{
    alignas(16) std::array<std::array<std::byte, TestLimits::ScratchSlotBytes>, TestLimits::MaxArity> scratch{};
    std::array<UniqueWinHandle, TestLimits::MaxArity> outHandles{};
    LARGE_INTEGER zeroTimeout{};
    std::uint32_t retLen32{ 0U };
    RawIoStatusBlock ioStatus{};
    std::array<wchar_t, 4U> emptyWide{};
    std::array<char, 4U> emptyAnsi{};
    RawUnicodeString emptyUs{ 0U, static_cast<std::uint16_t>(sizeof(wchar_t)), emptyWide.data() };
    RawAnsiString emptyAs{ 0U, static_cast<std::uint16_t>(sizeof(char)), emptyAnsi.data() };

    std::array<std::uint64_t, TestLimits::MaxArity> args{};
    const std::size_t count = (arity <= TestLimits::MaxArity) ? static_cast<std::size_t>(arity) : TestLimits::MaxArity;
    for (std::size_t i = 0U; i < count; ++i)
    {
        switch (argTokens[i])
        {
        case TestArgToken::LiteralZero: args[i] = 0ULL; break;
        case TestArgToken::InvalidHandle: args[i] = TestSentinels::InvalidHandle; break;
        case TestArgToken::KernelPointer: args[i] = TestSentinels::KernelProbeAddress; break;
        case TestArgToken::ScratchAligned: args[i] = PtrToU64(scratch[i].data()); break;
        case TestArgToken::ScratchUnaligned: args[i] = PtrToU64(scratch[i].data() + 1U); break;
        case TestArgToken::UndersizedLen: args[i] = TestSentinels::UndersizedLength; break;
        case TestArgToken::OversizedLen: args[i] = TestSentinels::OversizedLength; break;
        case TestArgToken::ExtremeCoord: args[i] = TestSentinels::ExtremeCoord; break;
        case TestArgToken::ZeroTimeoutPtr: args[i] = PtrToU64(&zeroTimeout); break;
        case TestArgToken::RetLen32Ptr: args[i] = PtrToU64(&retLen32); break;
        case TestArgToken::OutHandlePtr:
            args[i] = ((outHandleMask & (1U << i)) != 0U) ? PtrToU64(outHandles[i].Put()) : 0ULL;
            break;
        case TestArgToken::EnumPlus5Lit:
        case TestArgToken::ExtraLit:
            args[i] = extraLit;
            break;
        case TestArgToken::EmptyWideStr: args[i] = PtrToU64(emptyWide.data()); break;
        case TestArgToken::EmptyAnsiStr: args[i] = PtrToU64(emptyAnsi.data()); break;
        case TestArgToken::EmptyUnicodeStr: args[i] = PtrToU64(&emptyUs); break;
        case TestArgToken::EmptyAnsiString: args[i] = PtrToU64(&emptyAs); break;
        case TestArgToken::IoStatusPtr: args[i] = PtrToU64(&ioStatus); break;
        case TestArgToken::PrivateHeap: args[i] = PtrToU64(f.PrivateHeap()); break;
        default: args[i] = 0ULL; break;
        }
    }

    const std::uint64_t rawRet = InvokeRawSlots(proc, static_cast<std::uint8_t>(count), args);
    if ((flags & TestFlags::ReturnsGdiObject) != 0U && rawRet != 0U)
    {
        const UniqueDynamicGdiObject cleanup{ static_cast<HGDIOBJ>(U64ToPtr(rawRet)), f.DeleteGdiObjectProc() };
    }
    return MaskReturnValue(rawRet, retWidth);
}

struct EnumCallOutcome
{
    bool resolved{ false };
    std::uint64_t retVal{ 0U };
    std::uint64_t retLen{ 0U };
};

[[nodiscard]] EnumCallOutcome DispatchEnumHandler(
    const NativeTestFixtures& f,
    std::uint32_t handlerId,
    std::uint32_t enumVal) noexcept
{
    EnumCallOutcome out{};
    if (f.OutBuffer() == nullptr)
    {
        return out;
    }
    std::memset(f.OutBuffer(), 0, TestLimits::QueryBufferBytes);

    std::uint32_t retLen32 = TestSentinels::UnwrittenRetLen32;
    std::uint64_t retLen64 = TestSentinels::UnwrittenRetLen64;
    RawIoStatusBlock ios{};
    std::uint64_t inBuf{ 0U };
    std::uint64_t viewSize{ 0U };
    LARGE_INTEGER zeroTime{};

    const std::uint64_t v = enumVal;
    const std::uint64_t pOut = PtrToU64(f.OutBuffer());
    const std::uint64_t pRL32 = PtrToU64(&retLen32);
    const std::uint64_t pRL64 = PtrToU64(&retLen64);
    const std::uint64_t pIos = PtrToU64(&ios);
    const std::uint64_t bufSz = TestLimits::QueryBufferBytes;

    std::uint8_t retWidth = TestReturnWidth::Bits32;
    bool useRL64 = false;
    std::uint64_t raw = 0U;

    const auto callNt = [&](const char* name, std::initializer_list<std::uint64_t> args) noexcept
    {
        const FARPROC p = f.ResolveNt(name);
        if (p == nullptr)
        {
            return;
        }
        out.resolved = true;
        raw = CallFixed(p, args);
    };

    const auto callW32 = [&](const char* name, std::initializer_list<std::uint64_t> args) noexcept
    {
        const FARPROC p = f.ResolveWin32u(name);
        if (p == nullptr)
        {
            return;
        }
        out.resolved = true;
        raw = CallFixed(p, args);
    };

    switch (handlerId)
    {
    case 1U: callNt("NtQuerySystemInformation", { v, pOut, bufSz, pRL32 }); break;
    case 2U: callNt("NtQuerySystemInformationEx", { v, PtrToU64(&inBuf), sizeof(inBuf), pOut, bufSz, pRL32 }); break;
    case 3U: callNt("RtlGetNativeSystemInformation", { v, pOut, bufSz, pRL32 }); break;
    case 4U: callNt("NtSetSystemInformation", { v, 0U, 0U }); break;
    case 5U: callNt("NtQueryInformationProcess", { TestSentinels::CurrentProcess, v, pOut, bufSz, pRL32 }); break;
    case 6U: callNt("NtSetInformationProcess", { PtrToU64(f.ProcReadOnly()), v, 0U, 0U }); break;
    case 7U: callNt("NtQueryInformationThread", { TestSentinels::CurrentThread, v, pOut, bufSz, pRL32 }); break;
    case 8U: callNt("NtSetInformationThread", { PtrToU64(f.ThreadReadOnly()), v, 0U, 0U }); break;
    case 9U: callNt("NtQueryInformationToken", { PtrToU64(f.TokenReadOnly()), v, pOut, bufSz, pRL32 }); break;
    case 10U: callNt("NtSetInformationToken", { PtrToU64(f.TokenReadOnly()), v, 0U, 0U }); break;
    case 11U: callNt("NtQueryInformationJobObject", { PtrToU64(f.Job()), v, pOut, bufSz, pRL32 }); break;
    case 12U: callNt("NtSetInformationJobObject", { PtrToU64(f.Job()), v, 0U, 0U }); break;
    case 13U: callNt("NtQueryInformationFile", { PtrToU64(f.FileReadOnly()), pIos, pOut, bufSz, v }); break;
    case 14U: callNt("NtSetInformationFile", { PtrToU64(f.FileReadOnly()), pIos, 0U, 0U, v }); break;
    case 15U: callNt("NtQueryDirectoryFile", { PtrToU64(f.DirFile()), 0U, 0U, 0U, pIos, pOut, bufSz, v, 1U, 0U, 1U }); break;
    case 16U: callNt("NtQueryDirectoryFileEx", { PtrToU64(f.DirFile()), 0U, 0U, 0U, pIos, pOut, bufSz, v, TestLimits::DirQuerySingleRestart, 0U }); break;
    case 17U: callNt("NtQueryInformationByName", { PtrToU64(f.TempFileObjAttr()), pIos, pOut, bufSz, v }); break;
    case 18U:
    {
        std::uint8_t isPartial = 0U;
        callNt("RtlIsPartialPlaceholderFileInfo", { pOut, v, PtrToU64(&isPartial) });
        retLen32 = isPartial;
        break;
    }
    case 19U: callNt("NtQueryVolumeInformationFile", { PtrToU64(f.FileReadOnly()), pIos, pOut, bufSz, v }); break;
    case 20U: callNt("NtSetVolumeInformationFile", { PtrToU64(f.FileReadOnly()), pIos, 0U, 0U, v }); break;
    case 21U: useRL64 = true; callNt("NtQueryVirtualMemory", { TestSentinels::CurrentProcess, PtrToU64(f.PageBuffer()), v, pOut, bufSz, pRL64 }); break;
    case 22U: callNt("NtSetInformationVirtualMemory", { TestSentinels::CurrentProcess, v, 0U, 0U, 0U, 0U }); break;
    case 23U: useRL64 = true; callNt("NtQuerySection", { PtrToU64(f.Section()), v, pOut, bufSz, pRL64 }); break;
    case 24U:
    {
        ScopedSectionView view{ f.ResolveNt("NtUnmapViewOfSection") };
        callNt("NtMapViewOfSection", { PtrToU64(f.Section()), TestSentinels::CurrentProcess, PtrToU64(view.Put()), 0U, 0U, 0U, PtrToU64(&viewSize), v, 0U, PAGE_READONLY });
        break;
    }
    case 25U: callNt("NtQueryObject", { PtrToU64(f.Event()), v, pOut, bufSz, pRL32 }); break;
    case 26U: callNt("NtSetInformationObject", { PtrToU64(f.Event()), v, 0U, 0U }); break;
    case 27U: callNt("NtQueryKey", { PtrToU64(f.KeyReadOnly()), v, pOut, bufSz, pRL32 }); break;
    case 28U: callNt("NtEnumerateKey", { PtrToU64(f.KeyReadOnly()), 0U, v, pOut, bufSz, pRL32 }); break;
    case 29U: callNt("NtSetInformationKey", { PtrToU64(f.KeyReadOnly()), v, 0U, 0U }); break;
    case 30U: callNt("NtQueryValueKey", { PtrToU64(f.KeyReadOnly()), PtrToU64(f.ValueNameUnicode()), v, pOut, bufSz, pRL32 }); break;
    case 31U: callNt("NtEnumerateValueKey", { PtrToU64(f.KeyReadOnly()), 0U, v, pOut, bufSz, pRL32 }); break;
    case 32U: callNt("NtQueryEvent", { PtrToU64(f.Event()), v, pOut, bufSz, pRL32 }); break;
    case 33U:
    {
        UniqueWinHandle created{};
        callNt("NtCreateEvent", { PtrToU64(created.Put()), EVENT_ALL_ACCESS, 0U, v, 0U });
        break;
    }
    case 34U: callNt("NtQueryMutant", { PtrToU64(f.Mutant()), v, pOut, bufSz, pRL32 }); break;
    case 35U: callNt("NtQuerySemaphore", { PtrToU64(f.Semaphore()), v, pOut, bufSz, pRL32 }); break;
    case 36U: callNt("NtQueryTimer", { PtrToU64(f.Timer()), v, pOut, bufSz, pRL32 }); break;
    case 37U:
    {
        UniqueWinHandle created{};
        callNt("NtCreateTimer", { PtrToU64(created.Put()), TIMER_ALL_ACCESS, 0U, v });
        break;
    }
    case 38U: callNt("NtSetTimerEx", { PtrToU64(f.Timer()), v, 0U, 0U }); break;
    case 39U: callNt("NtQueryIoCompletion", { PtrToU64(f.IoCompletion()), v, pOut, bufSz, pRL32 }); break;
    case 40U: callNt("NtQueryInformationPort", { PtrToU64(f.AlpcPort()), v, pOut, bufSz, pRL32 }); break;
    case 41U: callNt("NtAlpcQueryInformation", { PtrToU64(f.AlpcPort()), v, pOut, bufSz, pRL32 }); break;
    case 42U: callNt("NtAlpcSetInformation", { PtrToU64(f.AlpcPort()), v, 0U, 0U }); break;
    case 43U:
    {
        std::array<std::byte, TestLimits::AlpcMessageBytes> msg{};
        callNt("NtAlpcQueryInformationMessage", { PtrToU64(f.AlpcPort()), PtrToU64(msg.data()), v, pOut, bufSz, pRL32 });
        break;
    }
    case 44U: callNt("NtQueryInformationWorkerFactory", { PtrToU64(f.WorkerFactory()), v, pOut, bufSz, pRL32 }); break;
    case 45U: callNt("NtSetInformationWorkerFactory", { PtrToU64(f.WorkerFactory()), v, 0U, 0U }); break;
    case 46U: callNt("NtQueryInformationAtom", { TestLimits::SampleAtom, v, pOut, bufSz, pRL32 }); break;
    case 47U: callNt("NtSetInformationDebugObject", { PtrToU64(f.DebugObj()), v, 0U, 0U, pRL32 }); break;
    case 48U: callNt("NtManageWobTicket", { v, pOut, TestLimits::MiniQueryBytes, pRL32 }); break;
    case 49U: callNt("NtManagePartition", { 0U, 0U, v, 0U, 0U }); break;
    case 50U: callNt("NtQueryIntervalProfile", { v, pRL32 }); break;
    case 51U:
    {
        const std::uint64_t wnfName = TestLimits::SampleWnfName;
        callNt("NtQueryWnfStateNameInformation", { PtrToU64(&wnfName), v, 0U, pOut, TestLimits::MiniQueryBytes });
        break;
    }
    case 52U:
    {
        SECURITY_QUALITY_OF_SERVICE sqos{ sizeof(sqos), SecurityImpersonation, SECURITY_STATIC_TRACKING, FALSE };
        RawObjectAttributes oa{ sizeof(RawObjectAttributes), nullptr, nullptr, 0U, nullptr, &sqos };
        UniqueWinHandle created{};
        callNt("NtDuplicateToken", { PtrToU64(f.TokenDuplicate()), TOKEN_QUERY, PtrToU64(&oa), 0U, v, PtrToU64(created.Put()) });
        break;
    }
    case 53U:
    {
        UniqueWinHandle created{};
        callNt("NtAllocateReserveObject", { PtrToU64(created.Put()), 0U, v });
        break;
    }
    case 54U:
    {
        const std::array<HANDLE, 1U> handles{ f.Event() };
        callNt("NtWaitForMultipleObjects", { 1U, PtrToU64(handles.data()), v, 0U, PtrToU64(&zeroTime) });
        break;
    }
    case 55U: callNt("NtNotifyChangeDirectoryFileEx", { PtrToU64(f.FileReadOnly()), 0U, 0U, 0U, pIos, pOut, TestLimits::SmallQueryBytes, 1U, 0U, v }); break;
    case 56U: callNt("NtSetInformationSymbolicLink", { PtrToU64(f.SymLink()), v, 0U, 0U }); break;
    case 57U: callNt("NtQueryInformationTransaction", { PtrToU64(f.Transaction()), v, pOut, bufSz, pRL32 }); break;
    case 58U: callNt("NtSetInformationTransaction", { PtrToU64(f.Transaction()), v, 0U, 0U }); break;
    case 59U: callNt("NtQueryInformationTransactionManager", { PtrToU64(f.TxManager()), v, pOut, bufSz, pRL32 }); break;
    case 60U: callNt("NtSetInformationTransactionManager", { PtrToU64(f.TxManager()), v, 0U, 0U }); break;
    case 61U: callNt("NtQueryInformationResourceManager", { PtrToU64(f.ResourceManager()), v, pOut, bufSz, pRL32 }); break;
    case 62U: callNt("NtSetInformationResourceManager", { PtrToU64(f.ResourceManager()), v, 0U, 0U }); break;
    case 63U: callNt("NtQueryInformationEnlistment", { PtrToU64(f.Enlistment()), v, pOut, bufSz, pRL32 }); break;
    case 64U: callNt("NtSetInformationEnlistment", { PtrToU64(f.Enlistment()), v, 0U, 0U }); break;
    case 65U: callNt("NtEnumerateTransactionObject", { PtrToU64(f.TxManager()), v, pOut, bufSz, pRL32 }); break;
    case 66U: callNt("NtChangeProcessState", { TestSentinels::InvalidHandle, TestSentinels::InvalidHandle, v, 0U, 0U, 0U }); break;
    case 67U: callNt("NtChangeThreadState", { TestSentinels::InvalidHandle, TestSentinels::InvalidHandle, v, 0U, 0U, 0U }); break;
    case 68U: callNt("NtVdmControl", { v, 0U }); break;
    case 69U: callNt("NtQueryInformationCpuPartition", { 0U, v, pOut, bufSz, pRL32 }); break;
    case 70U:
    {
        useRL64 = true;
        ScopedSectionView view{ f.ResolveNt("NtUnmapViewOfSection") };
        callNt("NtGetNlsSectionPtr", { v, TestLimits::NlsCodePage1252, 0U, PtrToU64(view.Put()), pRL64 });
        break;
    }
    case 71U: callNt("NtCompareSigningLevels", { v, 0U }); break;
    case 72U: callNt("NtPowerInformation", { v, 0U, 0U, pOut, bufSz }); break;
    case 73U: retLen32 = 0U; callNt("NtEnumerateSystemEnvironmentValuesEx", { v, 0U, pRL32 }); break;
    case 74U: callNt("NtQueryDebugFilterState", { 0U, v }); break;
    case 75U:
    {
        ScopedWnfStateName wnf{ f.ResolveNt("NtDeleteWnfStateName") };
        callNt("NtCreateWnfStateName", { PtrToU64(wnf.Ptr()), v, TestLimits::WnfProcessDataScope, 0U, 0U, TestLimits::MiniQueryBytes, 0U });
        if ((raw & 0xFFFFFFFFULL) == 0ULL)
        {
            wnf.MarkCreated();
        }
        break;
    }
    case 80U: retWidth = TestReturnWidth::Bits64; callW32("NtUserGetThreadState", { v }); break;
    case 81U: retWidth = TestReturnWidth::Bits64; callW32("NtUserQueryWindow", { PtrToU64(f.DesktopWindow()), v }); break;
    case 82U: callW32("NtUserGetObjectInformation", { PtrToU64(f.WindowStation()), v, pOut, TestLimits::SmallQueryBytes, pRL32 }); break;
    case 83U: callW32("NtUserQueryInformationThread", { TestSentinels::CurrentThread, v, pOut, pRL32 }); break;
    case 84U: callW32("NtGdiGetDeviceCaps", { PtrToU64(f.MemoryDc()), v }); break;
    case 90U:
    {
        std::uint32_t ws1 = 0U;
        std::uint32_t ws2 = 0U;
        callNt("RtlGetCompressionWorkSpaceSize", { v, PtrToU64(&ws1), PtrToU64(&ws2) });
        retLen32 = ws1;
        break;
    }
    case 91U:
    {
        std::array<wchar_t, 11U> text{ L'W', L'i', L'n', L'd', L'o', L'w', L's', L'A', L'P', L'I', L'\0' };
        RawUnicodeString us{ 20U, 22U, text.data() };
        std::uint32_t hashVal = 0U;
        callNt("RtlHashUnicodeString", { PtrToU64(&us), 0U, v, PtrToU64(&hashVal) });
        retLen32 = hashVal;
        break;
    }
    case 92U:
    {
        std::array<wchar_t, 5U> src{ L't', L'e', L's', L't', L'\0' };
        std::int32_t dstLen = static_cast<std::int32_t>(TestLimits::MiniQueryBytes);
        callNt("RtlNormalizeString", { v, PtrToU64(src.data()), 4U, pOut, PtrToU64(&dstLen) });
        retLen32 = static_cast<std::uint32_t>(dstLen);
        break;
    }
    case 93U:
    {
        std::array<wchar_t, 5U> src{ L't', L'e', L's', L't', L'\0' };
        std::uint8_t normalized = 0xAAU;
        callNt("RtlIsNormalizedString", { v, PtrToU64(src.data()), 4U, PtrToU64(&normalized) });
        retLen32 = normalized;
        break;
    }
    case 94U:
    {
        std::array<wchar_t, 5U> src{ L'1', L'0', L'1', L'0', L'\0' };
        RawUnicodeString us{ 8U, 10U, src.data() };
        std::uint32_t parsed = TestSentinels::UnwrittenRetLen32;
        callNt("RtlUnicodeStringToInteger", { PtrToU64(&us), v, PtrToU64(&parsed) });
        retLen32 = parsed;
        break;
    }
    case 95U:
    {
        std::array<wchar_t, TestLimits::MiniQueryBytes> dst{};
        RawUnicodeString us{ 0U, static_cast<std::uint16_t>(dst.size() * sizeof(wchar_t)), dst.data() };
        callNt("RtlIntegerToUnicodeString", { TestLimits::SampleInteger, v, PtrToU64(&us) });
        retLen32 = us.length;
        break;
    }
    case 96U: useRL64 = true; callNt("RtlQueryHeapInformation", { PtrToU64(f.PrivateHeap()), v, pOut, TestLimits::SmallQueryBytes, pRL64 }); break;
    case 97U: callNt("RtlQueryInformationAcl", { PtrToU64(f.AclBuffer()), pOut, TestLimits::MiniQueryBytes, v }); break;
    case 98U: callNt("RtlGetSystemGlobalData", { v, pOut, TestLimits::MiniQueryBytes }); break;
    case 99U: useRL64 = true; callNt("RtlQueryInformationActiveActivationContext", { v, pOut, TestLimits::SmallQueryBytes, pRL64 }); break;
    case 100U: callNt("PssNtQuerySnapshot", { PtrToU64(f.PssSnapshot()), v, pOut, TestLimits::SmallQueryBytes }); break;
    default: break;
    }

    out.retVal = MaskReturnValue(raw, retWidth);
    out.retLen = useRL64 ? retLen64 : static_cast<std::uint64_t>(retLen32);
    return out;
}

void VerifySingleAbiAccessor(std::string_view name)
{
    const auto* basePtr = std::bit_cast<const void*>(TestLimits::AbiSentinelBase);
    std::vector<std::byte> fakeServer(TestLimits::FakeServerInfoBytes, std::byte{ 0 });

    if (name == "ABI_Get_tooltipStrings")
    {
        const auto res = InvokeABI_Get_tooltipStrings(basePtr);
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*res) - TestLimits::AbiSentinelBase, Win32u::AbiAccessorOffsets26340::TooltipStrings);
        return;
    }
    if (name == "ABI_Get_apfnClientWorkerNtDll")
    {
        const auto res = InvokeABI_Get_apfnClientWorkerNtDll(basePtr);
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*res) - TestLimits::AbiSentinelBase, Win32u::AbiAccessorOffsets26340::ApfnClientWorkerNtDll);
        return;
    }
    if (name == "ABI_Get_DpiMetricsArray")
    {
        const auto res = InvokeABI_Get_DpiMetricsArray(basePtr);
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*res) - TestLimits::AbiSentinelBase, Win32u::AbiAccessorOffsets26340::DpiMetricsArray);
        return;
    }
    if (name == "ABI_Get_OemBitmapSetArray")
    {
        const auto res = InvokeABI_Get_OemBitmapSetArray(basePtr);
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*res) - TestLimits::AbiSentinelBase, Win32u::AbiAccessorOffsets26340::OemBitmapSetArray);
        return;
    }
    if (name == "ABI_Get_currentMonitorTopologyId")
    {
        const std::uint32_t expected = TestLimits::SampleTopoSentinel;
        std::memcpy(fakeServer.data() + Win32u::AbiAccessorOffsets26340::CurrentMonitorTopologyId, &expected, sizeof(expected));
        const auto res = InvokeABI_Get_currentMonitorTopologyId(fakeServer.data());
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(*res, expected);
        return;
    }
    if (name == "ABI_Get_cbwndExtraInternal")
    {
        const std::uint32_t expected = TestLimits::SampleCbWndSentinel;
        std::memcpy(fakeServer.data() + Win32u::AbiAccessorOffsets26340::CbwndExtraInternal, &expected, sizeof(expected));
        const auto res = InvokeABI_Get_cbwndExtraInternal(fakeServer.data());
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(*res, expected);
        return;
    }
    if (name == "ABI_Get_ForegroundWindow")
    {
        const std::uintptr_t expected = static_cast<std::uintptr_t>(TestLimits::SampleHwndSentinel);
        std::memcpy(fakeServer.data() + Win32u::AbiAccessorOffsets26340::ForegroundWindow, &expected, sizeof(expected));
        const auto res = InvokeABI_Get_ForegroundWindow(fakeServer.data());
        ASSERT_TRUE(res.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*res), expected);
    }
}

void VerifyMathExportSanity(FARPROC proc, std::string_view name)
{
    ASSERT_NE(proc, nullptr) << name;
    if (name == "atan" || name == "sin" || name == "tan" || name == "ceil" || name == "floor" || name == "fabs" || name == "sqrt")
    {
        const auto fn = std::bit_cast<TFnMathUnary>(proc);
        EXPECT_DOUBLE_EQ(fn(0.0), 0.0) << name;
    }
    else if (name == "cos")
    {
        const auto fn = std::bit_cast<TFnMathUnary>(proc);
        EXPECT_DOUBLE_EQ(fn(0.0), 1.0) << name;
    }
    else if (name == "log")
    {
        const auto fn = std::bit_cast<TFnMathUnary>(proc);
        EXPECT_DOUBLE_EQ(fn(1.0), 0.0) << name;
    }
    else if (name == "atan2")
    {
        const auto fn = std::bit_cast<TFnMathBinary>(proc);
        EXPECT_DOUBLE_EQ(fn(0.0, 1.0), 0.0) << name;
    }
    else if (name == "pow")
    {
        const auto fn = std::bit_cast<TFnMathBinary>(proc);
        EXPECT_DOUBLE_EQ(fn(2.0, 0.0), 1.0) << name;
    }
}

struct MathBoundCase
{
    const char* funcName;
    const char* vectorName;
    bool isBinary;
    double arg0;
    double arg1;
};

class MathBoundTestCase final : public ::testing::Test
{
public:
    explicit MathBoundTestCase(const MathBoundCase& testCase) noexcept
        : m_case{ testCase }
    {
    }

    void TestBody() override
    {
        const NativeTestFixtures& f = GetSharedFixtures();
        const FARPROC proc = f.ResolveNt(m_case.funcName);
        ASSERT_NE(proc, nullptr) << "Failed to resolve ntdll!" << m_case.funcName;

        double actual = 0.0;
        double reference = 0.0;
        const std::string_view fn{ m_case.funcName };
        if (m_case.isBinary)
        {
            const auto pfn = std::bit_cast<TFnMathBinary>(proc);
            actual = pfn(m_case.arg0, m_case.arg1);
            reference = (fn == "atan2") ? std::atan2(m_case.arg0, m_case.arg1) : std::pow(m_case.arg0, m_case.arg1);
        }
        else
        {
            const auto pfn = std::bit_cast<TFnMathUnary>(proc);
            actual = pfn(m_case.arg0);
            if (fn == "atan") { reference = std::atan(m_case.arg0); }
            else if (fn == "ceil") { reference = std::ceil(m_case.arg0); }
            else if (fn == "cos") { reference = std::cos(m_case.arg0); }
            else if (fn == "fabs") { reference = std::fabs(m_case.arg0); }
            else if (fn == "floor") { reference = std::floor(m_case.arg0); }
            else if (fn == "log") { reference = std::log(m_case.arg0); }
            else if (fn == "sin") { reference = std::sin(m_case.arg0); }
            else if (fn == "sqrt") { reference = std::sqrt(m_case.arg0); }
            else if (fn == "tan") { reference = std::tan(m_case.arg0); }
        }

        if (std::isnan(reference))
        {
            EXPECT_TRUE(std::isnan(actual)) << m_case.funcName << " [" << m_case.vectorName << "]";
        }
        else if (std::isinf(reference))
        {
            EXPECT_TRUE(std::isinf(actual)) << m_case.funcName << " [" << m_case.vectorName << "]";
            EXPECT_EQ(std::signbit(actual), std::signbit(reference)) << m_case.funcName << " [" << m_case.vectorName << "]";
        }
        else
        {
            EXPECT_DOUBLE_EQ(actual, reference) << m_case.funcName << " [" << m_case.vectorName << "]";
        }
    }

private:
    MathBoundCase m_case;
};
} // namespace

// ---------------------------------------------------------------------------
// RAII wrapper definitions (Rule of Five)
// ---------------------------------------------------------------------------

UniqueVirtualBuffer::UniqueVirtualBuffer(std::size_t bytes) noexcept
    : m_ptr{ ::VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) }
    , m_size{ (m_ptr != nullptr) ? bytes : 0U }
{
}

UniqueVirtualBuffer::~UniqueVirtualBuffer() noexcept
{
    Reset();
}

UniqueVirtualBuffer::UniqueVirtualBuffer(UniqueVirtualBuffer&& other) noexcept
    : m_ptr{ std::exchange(other.m_ptr, nullptr) }
    , m_size{ std::exchange(other.m_size, 0U) }
{
}

UniqueVirtualBuffer& UniqueVirtualBuffer::operator=(UniqueVirtualBuffer&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_ptr = std::exchange(other.m_ptr, nullptr);
        m_size = std::exchange(other.m_size, 0U);
    }
    return *this;
}

void UniqueVirtualBuffer::Reset() noexcept
{
    if (m_ptr != nullptr)
    {
        static_cast<void>(::VirtualFree(m_ptr, 0U, MEM_RELEASE));
        m_ptr = nullptr;
        m_size = 0U;
    }
}

UniqueWinHandle::UniqueWinHandle(HANDLE handle) noexcept
    : m_handle{ handle }
{
}

UniqueWinHandle::~UniqueWinHandle() noexcept
{
    Reset();
}

UniqueWinHandle::UniqueWinHandle(UniqueWinHandle&& other) noexcept
    : m_handle{ std::exchange(other.m_handle, nullptr) }
{
}

UniqueWinHandle& UniqueWinHandle::operator=(UniqueWinHandle&& other) noexcept
{
    if (this != &other)
    {
        Reset(std::exchange(other.m_handle, nullptr));
    }
    return *this;
}

void UniqueWinHandle::Reset(HANDLE next) noexcept
{
    if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
    {
        static_cast<void>(::CloseHandle(m_handle));
    }
    m_handle = next;
}

UniqueRtlHeap::UniqueRtlHeap(HANDLE heap, FARPROC destroyProc) noexcept
    : m_heap{ heap }
    , m_destroyProc{ destroyProc }
{
}

UniqueRtlHeap::~UniqueRtlHeap() noexcept
{
    Reset();
}

UniqueRtlHeap::UniqueRtlHeap(UniqueRtlHeap&& other) noexcept
    : m_heap{ std::exchange(other.m_heap, nullptr) }
    , m_destroyProc{ std::exchange(other.m_destroyProc, nullptr) }
{
}

UniqueRtlHeap& UniqueRtlHeap::operator=(UniqueRtlHeap&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_heap = std::exchange(other.m_heap, nullptr);
        m_destroyProc = std::exchange(other.m_destroyProc, nullptr);
    }
    return *this;
}

void UniqueRtlHeap::Reset() noexcept
{
    if (m_heap != nullptr && m_destroyProc != nullptr)
    {
        static_cast<void>(CallFixed(m_destroyProc, { PtrToU64(m_heap) }));
    }
    m_heap = nullptr;
    m_destroyProc = nullptr;
}

UniquePssSnapshot::UniquePssSnapshot(HANDLE snapshot, FARPROC freeProc) noexcept
    : m_snapshot{ snapshot }
    , m_freeProc{ freeProc }
{
}

UniquePssSnapshot::~UniquePssSnapshot() noexcept
{
    Reset();
}

UniquePssSnapshot::UniquePssSnapshot(UniquePssSnapshot&& other) noexcept
    : m_snapshot{ std::exchange(other.m_snapshot, nullptr) }
    , m_freeProc{ std::exchange(other.m_freeProc, nullptr) }
{
}

UniquePssSnapshot& UniquePssSnapshot::operator=(UniquePssSnapshot&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_snapshot = std::exchange(other.m_snapshot, nullptr);
        m_freeProc = std::exchange(other.m_freeProc, nullptr);
    }
    return *this;
}

void UniquePssSnapshot::Reset() noexcept
{
    if (m_snapshot != nullptr && m_freeProc != nullptr)
    {
        static_cast<void>(CallFixed(m_freeProc, { PtrToU64(m_snapshot) }));
    }
    m_snapshot = nullptr;
    m_freeProc = nullptr;
}

UniqueWorkerFactory::UniqueWorkerFactory(HANDLE factory, FARPROC shutdownProc) noexcept
    : m_factory{ factory }
    , m_shutdownProc{ shutdownProc }
{
}

UniqueWorkerFactory::~UniqueWorkerFactory() noexcept
{
    Reset();
}

UniqueWorkerFactory::UniqueWorkerFactory(UniqueWorkerFactory&& other) noexcept
    : m_factory{ std::exchange(other.m_factory, nullptr) }
    , m_shutdownProc{ std::exchange(other.m_shutdownProc, nullptr) }
{
}

UniqueWorkerFactory& UniqueWorkerFactory::operator=(UniqueWorkerFactory&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_factory = std::exchange(other.m_factory, nullptr);
        m_shutdownProc = std::exchange(other.m_shutdownProc, nullptr);
    }
    return *this;
}

void UniqueWorkerFactory::Reset() noexcept
{
    if (m_factory != nullptr)
    {
        if (m_shutdownProc != nullptr)
        {
            std::uint32_t pending = 0U;
            static_cast<void>(CallFixed(m_shutdownProc, { PtrToU64(m_factory), PtrToU64(&pending) }));
        }
        static_cast<void>(::CloseHandle(m_factory));
    }
    m_factory = nullptr;
    m_shutdownProc = nullptr;
}

UniqueDynamicGdiObject::UniqueDynamicGdiObject(HGDIOBJ obj, FARPROC deleteProc) noexcept
    : m_obj{ obj }
    , m_deleteProc{ deleteProc }
{
}

UniqueDynamicGdiObject::~UniqueDynamicGdiObject() noexcept
{
    Reset();
}

UniqueDynamicGdiObject::UniqueDynamicGdiObject(UniqueDynamicGdiObject&& other) noexcept
    : m_obj{ std::exchange(other.m_obj, nullptr) }
    , m_deleteProc{ std::exchange(other.m_deleteProc, nullptr) }
{
}

UniqueDynamicGdiObject& UniqueDynamicGdiObject::operator=(UniqueDynamicGdiObject&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_obj = std::exchange(other.m_obj, nullptr);
        m_deleteProc = std::exchange(other.m_deleteProc, nullptr);
    }
    return *this;
}

void UniqueDynamicGdiObject::Reset() noexcept
{
    if (m_obj != nullptr && m_deleteProc != nullptr)
    {
        static_cast<void>(std::bit_cast<TFnDeleteObject>(m_deleteProc)(m_obj));
    }
    m_obj = nullptr;
    m_deleteProc = nullptr;
}

UniqueDynamicMemDc::UniqueDynamicMemDc(HDC dc, FARPROC deleteDcProc) noexcept
    : m_dc{ dc }
    , m_deleteDcProc{ deleteDcProc }
{
}

UniqueDynamicMemDc::~UniqueDynamicMemDc() noexcept
{
    Reset();
}

UniqueDynamicMemDc::UniqueDynamicMemDc(UniqueDynamicMemDc&& other) noexcept
    : m_dc{ std::exchange(other.m_dc, nullptr) }
    , m_deleteDcProc{ std::exchange(other.m_deleteDcProc, nullptr) }
{
}

UniqueDynamicMemDc& UniqueDynamicMemDc::operator=(UniqueDynamicMemDc&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_dc = std::exchange(other.m_dc, nullptr);
        m_deleteDcProc = std::exchange(other.m_deleteDcProc, nullptr);
    }
    return *this;
}

void UniqueDynamicMemDc::Reset() noexcept
{
    if (m_dc != nullptr && m_deleteDcProc != nullptr)
    {
        static_cast<void>(std::bit_cast<TFnDeleteDC>(m_deleteDcProc)(m_dc));
    }
    m_dc = nullptr;
    m_deleteDcProc = nullptr;
}

UniqueDynamicScreenDc::UniqueDynamicScreenDc(HDC dc, FARPROC releaseDcProc) noexcept
    : m_dc{ dc }
    , m_releaseDcProc{ releaseDcProc }
{
}

UniqueDynamicScreenDc::~UniqueDynamicScreenDc() noexcept
{
    Reset();
}

UniqueDynamicScreenDc::UniqueDynamicScreenDc(UniqueDynamicScreenDc&& other) noexcept
    : m_dc{ std::exchange(other.m_dc, nullptr) }
    , m_releaseDcProc{ std::exchange(other.m_releaseDcProc, nullptr) }
{
}

UniqueDynamicScreenDc& UniqueDynamicScreenDc::operator=(UniqueDynamicScreenDc&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_dc = std::exchange(other.m_dc, nullptr);
        m_releaseDcProc = std::exchange(other.m_releaseDcProc, nullptr);
    }
    return *this;
}

void UniqueDynamicScreenDc::Reset() noexcept
{
    if (m_dc != nullptr && m_releaseDcProc != nullptr)
    {
        static_cast<void>(std::bit_cast<TFnReleaseDC>(m_releaseDcProc)(nullptr, m_dc));
    }
    m_dc = nullptr;
    m_releaseDcProc = nullptr;
}

// ---------------------------------------------------------------------------
// NativeTestFixtures
// ---------------------------------------------------------------------------

void NativeTestFixtures::Initialize() noexcept
{
    m_ntDll = ::GetModuleHandleW(L"ntdll.dll");
    m_wow32NtDll.OpenReadOnly(L"C:\\Windows\\SysWOW64\\ntdll.dll");
    m_wow32Win32u.OpenReadOnly(L"C:\\Windows\\SysWOW64\\win32u.dll");
    // user32.dll + gdi32.dll must initialize PEB->KernelCallbackTable before invoking Win32k syscalls.
    m_user32 = CbNt::ScopedModule{ ::LoadLibraryW(L"user32.dll"), true };
    m_gdi32 = CbNt::ScopedModule{ ::LoadLibraryW(L"gdi32.dll"), true };
    m_win32u = CbNt::ScopedModule{ ::LoadLibraryW(L"win32u.dll"), true };
    m_advapi32 = CbNt::ScopedModule{ ::LoadLibraryW(L"advapi32.dll"), true };

    const OsBuildInfo build = QueryLiveOsBuildInfo();
    m_isBuild26340 = (build.buildNumber == Builds::Win11_26340_10032::BuildIdentity::BuildNumber);

    m_outBuf = UniqueVirtualBuffer{ TestLimits::OutBufferAllocBytes };
    m_pageBuf = UniqueVirtualBuffer{ TestLimits::PageBufferBytes };

    m_procRo.Reset(::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId()));
    m_threadRo.Reset(::OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId()));

    if (m_advapi32.Get() != nullptr)
    {
        const FARPROC pOpenTok = ::GetProcAddress(m_advapi32.Get(), "OpenProcessToken");
        if (pOpenTok != nullptr)
        {
            const auto fnOpenTok = std::bit_cast<TFnOpenProcessToken>(pOpenTok);
            static_cast<void>(fnOpenTok(::GetCurrentProcess(), TOKEN_QUERY, m_tokenRo.Put()));
            static_cast<void>(fnOpenTok(::GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, m_tokenDup.Put()));
        }
    }

    m_event.Reset(::CreateEventW(nullptr, TRUE, FALSE, nullptr));
    m_mutant.Reset(::CreateMutexW(nullptr, FALSE, nullptr));
    m_semaphore.Reset(::CreateSemaphoreW(nullptr, 0, TestLimits::SemaphoreMaxCount, nullptr));
    m_timer.Reset(::CreateWaitableTimerW(nullptr, TRUE, nullptr));
    m_section.Reset(::CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, TestLimits::PageBufferBytes, nullptr));
    m_ioComp.Reset(::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, TestLimits::IoCompletionConcurrency));
    m_job.Reset(::CreateJobObjectW(nullptr, nullptr));

    if (const FARPROC p = ResolveNt("NtCreateDebugObject"); p != nullptr)
    {
        RawObjectAttributes oa{ sizeof(RawObjectAttributes), nullptr, nullptr, 0U, nullptr, nullptr };
        static_cast<void>(CallFixed(p, { PtrToU64(m_debugObj.Put()), AccessMasks::DebugObjectAll, PtrToU64(&oa), TestLimits::DebugKillOnClose }));
    }
    if (const FARPROC p = ResolveNt("NtAlpcCreatePort"); p != nullptr)
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_alpcPort.Put()), 0U, 0U }));
    }
    if (const FARPROC p = ResolveNt("NtCreateSymbolicLinkObject"); p != nullptr)
    {
        std::array<wchar_t, 13U> target{ L'\\', L'D', L'e', L'v', L'i', L'c', L'e', L'\\', L'N', L'u', L'l', L'l', L'\0' };
        RawUnicodeString us{ 24U, 26U, target.data() };
        RawObjectAttributes oa{ sizeof(RawObjectAttributes), nullptr, nullptr, 0U, nullptr, nullptr };
        static_cast<void>(CallFixed(p, { PtrToU64(m_symLink.Put()), AccessMasks::SymLinkAll, PtrToU64(&oa), PtrToU64(&us) }));
    }
    if (const FARPROC p = ResolveNt("NtOpenKey"); p != nullptr)
    {
        constexpr std::wstring_view kKeyPath = L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
        std::array<wchar_t, 72U> keyBuf{};
        std::memcpy(keyBuf.data(), kKeyPath.data(), kKeyPath.size() * sizeof(wchar_t));
        const auto byteLen = static_cast<std::uint16_t>(kKeyPath.size() * sizeof(wchar_t));
        RawUnicodeString us{ byteLen, static_cast<std::uint16_t>(byteLen + sizeof(wchar_t)), keyBuf.data() };
        RawObjectAttributes oa{ sizeof(RawObjectAttributes), nullptr, &us, TestLimits::ObjCaseInsensitive, nullptr, nullptr };
        static_cast<void>(CallFixed(p, { PtrToU64(m_keyRo.Put()), KEY_QUERY_VALUE | KEY_ENUMERATE_SUB_KEYS, PtrToU64(&oa) }));
    }

    constexpr std::wstring_view kValName = L"CurrentBuildNumber";
    std::memcpy(m_valNameBuf.data(), kValName.data(), kValName.size() * sizeof(wchar_t));
    m_valNameUs.length = static_cast<std::uint16_t>(kValName.size() * sizeof(wchar_t));
    m_valNameUs.maximumLength = static_cast<std::uint16_t>(m_valNameUs.length + sizeof(wchar_t));
    m_valNameUs.buffer = m_valNameBuf.data();

    // Ephemeral delete-on-close temp file in system temp directory.
    std::array<wchar_t, TestLimits::TempPathCapacity> tempDir{};
    const DWORD dirChars = ::GetTempPathW(static_cast<DWORD>(tempDir.size()), tempDir.data());
    if (dirChars > 0U && dirChars < tempDir.size() - 40U)
    {
        const std::wstring_view dirView{ tempDir.data(), dirChars };
        std::array<wchar_t, TestLimits::TempPathCapacity> winPath{};
        const auto winEnd = std::format_to_n(
            winPath.data(),
            winPath.size() - 1U,
            L"{}winapi_native_fix_{}.tmp",
            dirView,
            static_cast<std::uint32_t>(::GetCurrentProcessId()));
        *winEnd.out = L'\0';

        const UniqueWinHandle creator{
            ::CreateFileW(
                winPath.data(),
                GENERIC_READ | GENERIC_WRITE | DELETE,
                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                nullptr,
                CREATE_ALWAYS,
                FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE,
                nullptr)
        };
        if (creator.IsValid())
        {
            constexpr std::string_view kPayload = "WindowsAPIProbe";
            DWORD written = 0U;
            static_cast<void>(::WriteFile(creator.Get(), kPayload.data(), static_cast<DWORD>(kPayload.size()), &written, nullptr));
            m_fileRo.Reset(::CreateFileW(
                winPath.data(),
                FILE_READ_ATTRIBUTES | FILE_READ_DATA | SYNCHRONIZE,
                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                nullptr,
                OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL,
                nullptr));
        }

        const auto ntEnd = std::format_to_n(
            m_tempFileNtPath.data(),
            m_tempFileNtPath.size() - 1U,
            L"\\??\\{}",
            winPath.data());
        *ntEnd.out = L'\0';
        const auto ntChars = static_cast<std::size_t>(ntEnd.out - m_tempFileNtPath.data());
        m_tempFileUs.length = static_cast<std::uint16_t>(ntChars * sizeof(wchar_t));
        m_tempFileUs.maximumLength = static_cast<std::uint16_t>(m_tempFileUs.length + sizeof(wchar_t));
        m_tempFileUs.buffer = m_tempFileNtPath.data();
        m_tempFileOa = RawObjectAttributes{ sizeof(RawObjectAttributes), nullptr, &m_tempFileUs, TestLimits::ObjCaseInsensitive, nullptr, nullptr };

        m_dirFile.Reset(::CreateFileW(
            tempDir.data(),
            FILE_LIST_DIRECTORY | SYNCHRONIZE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_FLAG_BACKUP_SEMANTICS,
            nullptr));
    }

    if (const FARPROC p = ResolveNt("NtCreateWorkerFactory"); p != nullptr && m_ioComp.IsValid())
    {
        HANDLE rawWf = nullptr;
        static_cast<void>(CallFixed(p, {
            PtrToU64(&rawWf),
            AccessMasks::WorkerFactoryAll,
            0U,
            PtrToU64(m_ioComp.Get()),
            TestSentinels::CurrentProcess,
            std::bit_cast<std::uint64_t>(&::GetCurrentProcessId),
            0U, 0U, 0U, 0U
        }));
        m_workerFactory = UniqueWorkerFactory{ rawWf, ResolveNt("NtShutdownWorkerFactory") };
    }

    // Volatile in-memory KTM objects (no disk logs written).
    if (const FARPROC p = ResolveNt("NtCreateTransactionManager"); p != nullptr)
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_txManager.Put()), AccessMasks::TxManagerAll, 0U, 0U, TestLimits::VolatileCreateOption, 0U }));
    }
    if (const FARPROC p = ResolveNt("NtRecoverTransactionManager"); p != nullptr && m_txManager.IsValid())
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_txManager.Get()) }));
    }
    if (const FARPROC p = ResolveNt("NtCreateTransaction"); p != nullptr && m_txManager.IsValid())
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_tx.Put()), AccessMasks::TransactionAll, 0U, 0U, PtrToU64(m_txManager.Get()), 0U, 0U, 0U, 0U, 0U }));
    }
    if (const FARPROC p = ResolveNt("NtCreateResourceManager"); p != nullptr && m_txManager.IsValid())
    {
        GUID rmGuid{ 0x11223344U, 0x5566U, 0x7788U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        static_cast<void>(CallFixed(p, { PtrToU64(m_rm.Put()), AccessMasks::ResourceManagerAll, PtrToU64(m_txManager.Get()), PtrToU64(&rmGuid), 0U, TestLimits::VolatileCreateOption, 0U }));
    }
    if (const FARPROC p = ResolveNt("NtRecoverResourceManager"); p != nullptr && m_rm.IsValid())
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_rm.Get()) }));
    }
    if (const FARPROC p = ResolveNt("NtCreateEnlistment"); p != nullptr && m_rm.IsValid() && m_tx.IsValid())
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_enlistment.Put()), AccessMasks::EnlistmentAll, PtrToU64(m_rm.Get()), PtrToU64(m_tx.Get()), 0U, 0U, AccessMasks::EnlistmentNotifyPrePrepare, 0U }));
    }
    if (const FARPROC p = ResolveNt("PssNtCaptureSnapshot"); p != nullptr)
    {
        HANDLE rawPss = nullptr;
        static_cast<void>(CallFixed(p, { PtrToU64(&rawPss), TestSentinels::CurrentProcess, 0U, 0U }));
        m_pss = UniquePssSnapshot{ rawPss, ResolveNt("PssNtFreeSnapshot") };
    }
    if (const FARPROC p = ResolveNt("RtlCreateHeap"); p != nullptr)
    {
        const std::uint64_t rawHeap = CallFixed(p, { HEAP_GROWABLE, 0U, 0U, 0U, 0U, 0U });
        m_heap = UniqueRtlHeap{ static_cast<HANDLE>(U64ToPtr(rawHeap)), ResolveNt("RtlDestroyHeap") };
    }
    if (const FARPROC p = ResolveNt("RtlCreateAcl"); p != nullptr)
    {
        static_cast<void>(CallFixed(p, { PtrToU64(m_aclBuf.data()), m_aclBuf.size(), TestLimits::AclRevision }));
    }

    if (const FARPROC p = ResolveWin32u("NtUserGetProcessWindowStation"); p != nullptr)
    {
        m_winsta = static_cast<HANDLE>(U64ToPtr(CallFixed(p, {})));
    }
    if (m_user32.Get() != nullptr)
    {
        m_pfnGetDesktopWindow = ::GetProcAddress(m_user32.Get(), "GetDesktopWindow");
        const FARPROC pGetDc = ::GetProcAddress(m_user32.Get(), "GetDC");
        const FARPROC pRelDc = ::GetProcAddress(m_user32.Get(), "ReleaseDC");
        if (pGetDc != nullptr && pRelDc != nullptr)
        {
            m_screenDc = UniqueDynamicScreenDc{ std::bit_cast<TFnGetDC>(pGetDc)(nullptr), pRelDc };
        }
    }
    if (m_gdi32.Get() != nullptr)
    {
        m_pfnDeleteObject = ::GetProcAddress(m_gdi32.Get(), "DeleteObject");
        const FARPROC pCreateDc = ::GetProcAddress(m_gdi32.Get(), "CreateCompatibleDC");
        const FARPROC pDeleteDc = ::GetProcAddress(m_gdi32.Get(), "DeleteDC");
        const FARPROC pCreateRgn = ::GetProcAddress(m_gdi32.Get(), "CreateRectRgn");
        const FARPROC pCreateBrush = ::GetProcAddress(m_gdi32.Get(), "CreateSolidBrush");
        if (pCreateDc != nullptr && pDeleteDc != nullptr)
        {
            m_memDc = UniqueDynamicMemDc{ std::bit_cast<TFnCreateCompatibleDC>(pCreateDc)(m_screenDc.Get()), pDeleteDc };
        }
        if (pCreateRgn != nullptr && m_pfnDeleteObject != nullptr)
        {
            m_rgn = UniqueDynamicGdiObject{ std::bit_cast<TFnCreateRectRgn>(pCreateRgn)(0, 0, TestLimits::RegionExtent, TestLimits::RegionExtent), m_pfnDeleteObject };
        }
        if (pCreateBrush != nullptr && m_pfnDeleteObject != nullptr)
        {
            m_brush = UniqueDynamicGdiObject{ std::bit_cast<TFnCreateSolidBrush>(pCreateBrush)(TestLimits::SolidBrushColor), m_pfnDeleteObject };
        }
    }
}

FARPROC NativeTestFixtures::ResolveNt(const char* name) const noexcept
{
    if (m_ntDll == nullptr || name == nullptr)
    {
        return nullptr;
    }
    return ::GetProcAddress(m_ntDll, name);
}

FARPROC NativeTestFixtures::ResolveWin32u(const char* name) const noexcept
{
    if (m_win32u.Get() == nullptr || name == nullptr)
    {
        return nullptr;
    }
    return ::GetProcAddress(m_win32u.Get(), name);
}

FARPROC NativeTestFixtures::ResolveByCode(std::uint8_t dllCode, const char* name) const noexcept
{
    return (dllCode == TestDllCode::NtDll) ? ResolveNt(name) : ResolveWin32u(name);
}

HWND NativeTestFixtures::DesktopWindow() const noexcept
{
    if (m_pfnGetDesktopWindow == nullptr)
    {
        return nullptr;
    }
    return std::bit_cast<TFnGetDesktopWindow>(m_pfnGetDesktopWindow)();
}

SharedFixturesScope::SharedFixturesScope(bool initializeNow) noexcept
    : m_active{ initializeNow }
{
    if (m_active)
    {
        m_fixtures.Initialize();
        s_activeFixtures = &m_fixtures;
    }
}

SharedFixturesScope::~SharedFixturesScope() noexcept
{
    if (m_active && s_activeFixtures == &m_fixtures)
    {
        s_activeFixtures = nullptr;
    }
}

const NativeTestFixtures& GetSharedFixtures() noexcept
{
    if (s_activeFixtures != nullptr)
    {
        return *s_activeFixtures;
    }
    static NativeTestFixtures s_fallback{};
    static bool s_initialized = false;
    if (!s_initialized)
    {
        s_fallback.Initialize();
        s_initialized = true;
    }
    return s_fallback;
}

std::uint64_t MaskReturnValue(std::uint64_t rawValue, std::uint8_t retWidth) noexcept
{
    switch (retWidth)
    {
    case TestReturnWidth::Void: return 0ULL;
    case TestReturnWidth::Bits8: return rawValue & 0xFFULL;
    case TestReturnWidth::Bits16: return rawValue & 0xFFFFULL;
    case TestReturnWidth::Bits32: return rawValue & 0xFFFFFFFFULL;
    case TestReturnWidth::Bits64:
    default:
        return rawValue;
    }
}


// ===========================================================================
// Live on-disk SysWOW64 PE32 stub decoder (binary ground-truth oracle)
// ===========================================================================
namespace
{
template <typename T>
[[nodiscard]] bool ReadPodAt(const std::uint8_t* base, std::size_t size, std::size_t offset, T& out) noexcept
{
    if (base == nullptr || offset > size || (size - offset) < sizeof(T))
    {
        return false;
    }
    std::memcpy(&out, base + offset, sizeof(T));
    return true;
}
} // namespace

SysWow64ImageView::~SysWow64ImageView() noexcept
{
    Reset();
}

void SysWow64ImageView::Reset() noexcept
{
    if (m_view != nullptr)
    {
        ::UnmapViewOfFile(m_view);
        m_view = nullptr;
    }
    if (m_mapping != nullptr)
    {
        ::CloseHandle(m_mapping);
        m_mapping = nullptr;
    }
    if (m_file != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(m_file);
        m_file = INVALID_HANDLE_VALUE;
    }
    m_fileSize = 0U;
}

void SysWow64ImageView::OpenReadOnly(const wchar_t* path) noexcept
{
    Reset();
    if (path == nullptr)
    {
        return;
    }
    const HANDLE hFile = ::CreateFileW(
        path,
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return;
    }
    LARGE_INTEGER fileSize{};
    if (::GetFileSizeEx(hFile, &fileSize) == 0 || fileSize.QuadPart <= 0)
    {
        ::CloseHandle(hFile);
        return;
    }
    const HANDLE hMap = ::CreateFileMappingW(hFile, nullptr, PAGE_READONLY, 0U, 0U, nullptr);
    if (hMap == nullptr)
    {
        ::CloseHandle(hFile);
        return;
    }
    const void* view = ::MapViewOfFile(hMap, FILE_MAP_READ, 0U, 0U, 0U);
    if (view == nullptr)
    {
        ::CloseHandle(hMap);
        ::CloseHandle(hFile);
        return;
    }
    m_file = hFile;
    m_mapping = hMap;
    m_view = static_cast<const std::uint8_t*>(view);
    m_fileSize = static_cast<std::size_t>(fileSize.QuadPart);
}

std::optional<std::size_t> SysWow64ImageView::FindExportFileOffset(const char* exportName) const noexcept
{
    if (!IsOpen() || exportName == nullptr)
    {
        return std::nullopt;
    }
    std::uint32_t peOff = 0U;
    if (!ReadPodAt(m_view, m_fileSize, 0x3CU, peOff))
    {
        return std::nullopt;
    }
    std::uint32_t peSig = 0U;
    std::uint16_t numSecs = 0U;
    std::uint16_t optSize = 0U;
    std::uint16_t optMagic = 0U;
    if (!ReadPodAt(m_view, m_fileSize, peOff, peSig) || peSig != 0x00004550U ||
        !ReadPodAt(m_view, m_fileSize, static_cast<std::size_t>(peOff) + 6U, numSecs) ||
        !ReadPodAt(m_view, m_fileSize, static_cast<std::size_t>(peOff) + 20U, optSize) ||
        !ReadPodAt(m_view, m_fileSize, static_cast<std::size_t>(peOff) + 24U, optMagic) ||
        optMagic != 0x010BU)
    {
        return std::nullopt;
    }
    std::uint32_t expRva = 0U;
    std::uint32_t expSize = 0U;
    const std::size_t ddOff = static_cast<std::size_t>(peOff) + 24U + 96U;
    if (!ReadPodAt(m_view, m_fileSize, ddOff, expRva) ||
        !ReadPodAt(m_view, m_fileSize, ddOff + 4U, expSize) ||
        expRva == 0U)
    {
        return std::nullopt;
    }
    const std::size_t secTable = static_cast<std::size_t>(peOff) + 24U + static_cast<std::size_t>(optSize);
    const auto rvaToFile = [&](std::uint32_t rva) noexcept -> std::optional<std::size_t>
    {
        for (std::uint16_t i = 0U; i < numSecs; ++i)
        {
            const std::size_t sOff = secTable + static_cast<std::size_t>(i) * 40U;
            std::uint32_t vSize = 0U;
            std::uint32_t vAddr = 0U;
            std::uint32_t rSize = 0U;
            std::uint32_t rPtr = 0U;
            if (!ReadPodAt(m_view, m_fileSize, sOff + 8U, vSize) ||
                !ReadPodAt(m_view, m_fileSize, sOff + 12U, vAddr) ||
                !ReadPodAt(m_view, m_fileSize, sOff + 16U, rSize) ||
                !ReadPodAt(m_view, m_fileSize, sOff + 20U, rPtr))
            {
                return std::nullopt;
            }
            const std::uint32_t span = (vSize > rSize) ? vSize : rSize;
            if (rva >= vAddr && (rva - vAddr) < span)
            {
                const std::size_t off = static_cast<std::size_t>(rPtr) + static_cast<std::size_t>(rva - vAddr);
                if (off < m_fileSize)
                {
                    return off;
                }
            }
        }
        return std::nullopt;
    };

    const auto expOff = rvaToFile(expRva);
    if (!expOff)
    {
        return std::nullopt;
    }
    std::uint32_t numNames = 0U;
    std::uint32_t addrFuncsRva = 0U;
    std::uint32_t addrNamesRva = 0U;
    std::uint32_t addrOrdsRva = 0U;
    if (!ReadPodAt(m_view, m_fileSize, *expOff + 24U, numNames) ||
        !ReadPodAt(m_view, m_fileSize, *expOff + 28U, addrFuncsRva) ||
        !ReadPodAt(m_view, m_fileSize, *expOff + 32U, addrNamesRva) ||
        !ReadPodAt(m_view, m_fileSize, *expOff + 36U, addrOrdsRva))
    {
        return std::nullopt;
    }
    const auto afOff = rvaToFile(addrFuncsRva);
    const auto anOff = rvaToFile(addrNamesRva);
    const auto aoOff = rvaToFile(addrOrdsRva);
    if (!afOff || !anOff || !aoOff)
    {
        return std::nullopt;
    }

    // Export name pointer table is sorted lexicographically; binary search in O(log N).
    std::uint32_t lo = 0U;
    std::uint32_t hi = numNames;
    while (lo < hi)
    {
        const std::uint32_t mid = lo + (hi - lo) / 2U;
        std::uint32_t nameRva = 0U;
        if (!ReadPodAt(m_view, m_fileSize, *anOff + static_cast<std::size_t>(mid) * 4U, nameRva))
        {
            return std::nullopt;
        }
        const auto nameOff = rvaToFile(nameRva);
        if (!nameOff)
        {
            return std::nullopt;
        }
        const char* cur = std::bit_cast<const char*>(m_view + *nameOff);
        const std::size_t maxLen = m_fileSize - *nameOff;
        const std::size_t curLen = ::strnlen(cur, maxLen);
        if (curLen == maxLen)
        {
            return std::nullopt;
        }
        const int cmp = std::strcmp(cur, exportName);
        if (cmp == 0)
        {
            std::uint16_t ordIdx = 0U;
            std::uint32_t fnRva = 0U;
            if (!ReadPodAt(m_view, m_fileSize, *aoOff + static_cast<std::size_t>(mid) * 2U, ordIdx) ||
                !ReadPodAt(m_view, m_fileSize, *afOff + static_cast<std::size_t>(ordIdx) * 4U, fnRva))
            {
                return std::nullopt;
            }
            if (fnRva >= expRva && (fnRva - expRva) < expSize)
            {
                return std::nullopt; // forwarder
            }
            return rvaToFile(fnRva);
        }
        if (cmp < 0)
        {
            lo = mid + 1U;
        }
        else
        {
            hi = mid;
        }
    }
    return std::nullopt;
}

std::optional<std::uint16_t> SysWow64ImageView::TryDecodeStubRetBytes(const char* exportName) const noexcept
{
    const auto off = FindExportFileOffset(exportName);
    if (!off || *off >= m_fileSize)
    {
        return std::nullopt;
    }
    const std::size_t rem = m_fileSize - *off;
    const std::uint8_t* b = m_view + *off;
    // Standard WOW64 syscall stub: mov eax, ssn (B8 xx xx xx xx); mov edx, Wow64SystemServiceCall (BA ..); call edx (FF D2); ret [imm16]
    if (rem >= 13U && b[0] == 0xB8U && b[5] == 0xBAU && b[10] == 0xFFU && b[11] == 0xD2U)
    {
        if (b[12] == 0xC3U)
        {
            return std::uint16_t{ 0U };
        }
        if (b[12] == 0xC2U && rem >= 15U)
        {
            std::uint16_t imm = 0U;
            std::memcpy(&imm, b + 13U, sizeof(imm));
            return imm;
        }
    }
    if (b[0] == 0xC3U)
    {
        return std::uint16_t{ 0U };
    }
    if (b[0] == 0xC2U && rem >= 3U)
    {
        std::uint16_t imm = 0U;
        std::memcpy(&imm, b + 1U, sizeof(imm));
        return imm;
    }
    return std::nullopt;
}

bool SysWow64ImageView::ExportContainsRetImm16(const char* exportName, std::uint16_t imm16, std::size_t maxBytes) const noexcept
{
    const auto off = FindExportFileOffset(exportName);
    if (!off || *off >= m_fileSize)
    {
        return false;
    }
    const std::size_t rem = m_fileSize - *off;
    const std::size_t lim = (rem < maxBytes) ? rem : maxBytes;
    const std::uint8_t* b = m_view + *off;
    if (imm16 == 0U)
    {
        for (std::size_t i = 0U; i < lim; ++i)
        {
            if (b[i] == 0xC3U)
            {
                return true;
            }
        }
        return false;
    }
    const auto lo = static_cast<std::uint8_t>(imm16 & 0xFFU);
    const auto hi = static_cast<std::uint8_t>((imm16 >> 8U) & 0xFFU);
    for (std::size_t i = 0U; i + 2U < lim; ++i)
    {
        if (b[i] == 0xC2U && b[i + 1U] == lo && b[i + 2U] == hi)
        {
            return true;
        }
    }
    return false;
}

std::optional<std::uint16_t> NativeTestFixtures::TryDecodeLiveWow32StubRetBytes(std::uint8_t dllCode, const char* name) const noexcept
{
    const SysWow64ImageView& img = (dllCode == TestDllCode::NtDll) ? m_wow32NtDll : m_wow32Win32u;
    return img.TryDecodeStubRetBytes(name);
}

bool NativeTestFixtures::LiveWow32ExportContainsRetImm16(std::uint8_t dllCode, const char* name, std::uint16_t imm16, std::size_t maxBytes) const noexcept
{
    const SysWow64ImageView& img = (dllCode == TestDllCode::NtDll) ? m_wow32NtDll : m_wow32Win32u;
    return img.ExportContainsRetImm16(name, imm16, maxBytes);
}

namespace
{
void VerifyLiveSysWow64RetBytes(const NativeTestFixtures& f, const PerFunctionDescriptor& desc)
{
    if (desc.expectedWow32Ret == TestSentinels::NoWow32Ret || desc.exportKind == TestExportKind::OrdinalOnlyExport)
    {
        return;
    }
    const auto liveRet = f.TryDecodeLiveWow32StubRetBytes(desc.dllCode, desc.name);
    if (liveRet.has_value())
    {
        EXPECT_EQ(*liveRet, desc.expectedWow32Ret)
            << "Live SysWOW64 PE32 ret imm16 ABI mismatch for " << desc.name
            << " (live=" << *liveRet << "B, header/oracle=" << desc.expectedWow32Ret << "B)";
    }
}
} // namespace

void ExecutePerFunctionCheck(const PerFunctionDescriptor& desc)
{
    const NativeTestFixtures& f = GetSharedFixtures();
    const bool is26340 = f.IsTargetBuild26340();

    FARPROC proc = nullptr;
    if (desc.exportKind == TestExportKind::OrdinalOnlyExport)
    {
        const HMODULE mod = (desc.dllCode == TestDllCode::NtDll) ? f.NtDll() : f.Win32u();
        ASSERT_NE(mod, nullptr);
        const auto* ordinalToken = std::bit_cast<const char*>(static_cast<std::uintptr_t>(desc.ordinal));
        proc = ::GetProcAddress(mod, ordinalToken);
    }
    else
    {
        proc = f.ResolveByCode(desc.dllCode, desc.name);
    }

    if (is26340)
    {
        ASSERT_NE(proc, nullptr) << "Missing Build 26340 export: " << desc.name;
    }
    else if (proc == nullptr)
    {
        GTEST_SKIP() << "Export absent on this OS build: " << desc.name;
    }

    if (is26340)
    {
        VerifyLiveSysWow64RetBytes(f, desc);
    }

    const auto* codePtr = std::bit_cast<const void*>(proc);
    if (desc.exportKind == TestExportKind::DirectSyscall)
    {
        const auto stub = InspectSyscallStub(codePtr);
        ASSERT_TRUE(stub.has_value()) << desc.name;
        EXPECT_EQ(stub->kind, SyscallStubKind::DirectSyscall) << desc.name;
        if (is26340 && desc.expectedSsn != TestSentinels::NoSsn)
        {
            EXPECT_EQ(stub->ssn, desc.expectedSsn) << "SSN mismatch on Build 26340 for " << desc.name;
        }
    }
    else if (desc.exportKind == TestExportKind::JmpThunkSyscall)
    {
        const auto stub = InspectSyscallStub(codePtr);
        ASSERT_TRUE(stub.has_value()) << desc.name;
        EXPECT_TRUE(stub->kind == SyscallStubKind::JumpThunk || stub->kind == SyscallStubKind::DirectSyscall) << desc.name;
    }
    else if (desc.exportKind == TestExportKind::FailFastTombstone)
    {
        if (is26340)
        {
            const auto stub = InspectSyscallStub(codePtr);
            ASSERT_TRUE(stub.has_value()) << desc.name;
            EXPECT_EQ(stub->kind, SyscallStubKind::FailFastTombstone) << "Retired win32u tombstone must not be invoked: " << desc.name;
        }
        ::testing::Test::RecordProperty("abi_verified", "yes");
        ::testing::Test::RecordProperty("live_invoked", "no");
        ::testing::Test::RecordProperty("safety_exclusion", desc.safetyNote);
        GTEST_SKIP() << "ABI/tombstone verified (live call excluded): " << desc.safetyNote;
    }
    else if (desc.exportKind == TestExportKind::AbiAccessor)
    {
        if (is26340)
        {
            VerifySingleAbiAccessor(desc.name);
        }
        return;
    }
    else if (desc.exportKind == TestExportKind::MathDoubleExport)
    {
        VerifyMathExportSanity(proc, desc.name);
        return;
    }
    else if (desc.exportKind == TestExportKind::DataExport || desc.exportKind == TestExportKind::OrdinalOnlyExport)
    {
        ::testing::Test::RecordProperty("abi_verified", "yes");
        ::testing::Test::RecordProperty("live_invoked", "no");
        ::testing::Test::RecordProperty("safety_exclusion", desc.safetyNote);
        GTEST_SKIP() << "Export address verified (non-callable/ordinal excluded): " << desc.safetyNote;
    }

    if (desc.hasLiveCall == 0U)
    {
        ::testing::Test::RecordProperty("abi_verified", "yes");
        ::testing::Test::RecordProperty("live_invoked", "no");
        ::testing::Test::RecordProperty("safety_exclusion", desc.safetyNote);
        GTEST_SKIP() << "ABI/stub/SysWOW64 verified (live call excluded): " << desc.safetyNote;
    }

    if ((desc.flags & TestFlags::UseEnumHandler) != 0U)
    {
        const auto handlerId = static_cast<std::uint32_t>(desc.extraLit >> 32U);
        const auto enumVal = static_cast<std::uint32_t>(desc.extraLit & 0xFFFFFFFFULL);
        const EnumCallOutcome res = DispatchEnumHandler(f, handlerId, enumVal);
        ASSERT_TRUE(res.resolved) << desc.name;
        if (desc.detRet != 0U && res.retVal != desc.expectedRet)
        {
            RecordNativeDetectedDiff(NativeDetectedDiff{
                .kind = "per_function",
                .name = std::string{ desc.name },
                .dllCode = desc.dllCode,
                .expectedRet = desc.expectedRet,
                .actualRet = res.retVal,
                .retChanged = true,
            });
            if (is26340 && !GetNativeAutoUpdateMode())
            {
                EXPECT_EQ(res.retVal, desc.expectedRet)
                    << std::format("{} returned 0x{:X}, expected 0x{:X}", desc.name, res.retVal, desc.expectedRet);
            }
        }
        return;
    }

    const std::uint64_t actual = ExecuteRawVector(
        f,
        proc,
        desc.arity,
        desc.retWidth,
        desc.flags,
        desc.outHandleMask,
        desc.extraLit,
        desc.argTokens);

    if (IsYieldRequest(desc.name))
    {
        EXPECT_TRUE(IsYieldOutcome(actual)) << desc.name << " returned " << std::hex << actual;
        return;
    }
    if (desc.detRet != 0U && desc.retWidth != TestReturnWidth::Void
        && actual != desc.expectedRet)
    {
        RecordNativeDetectedDiff(NativeDetectedDiff{
            .kind = "per_function",
            .name = std::string{ desc.name },
            .dllCode = desc.dllCode,
            .expectedRet = desc.expectedRet,
            .actualRet = actual,
            .retChanged = true,
        });
        if (is26340 && !GetNativeAutoUpdateMode())
        {
            EXPECT_EQ(actual, desc.expectedRet)
                << std::format("{} returned 0x{:X}, expected 0x{:X}", desc.name, actual, desc.expectedRet);
        }
    }
}

void ExecuteEnumSweepCheck(const EnumSweepDescriptor& desc)
{
    const NativeTestFixtures& f = GetSharedFixtures();
    const bool is26340 = f.IsTargetBuild26340();

    const EnumCallOutcome res = DispatchEnumHandler(f, desc.handlerId, desc.enumVal);
    if (!res.resolved)
    {
        if (is26340)
        {
            FAIL() << "Failed to resolve " << desc.funcName;
        }
        GTEST_SKIP() << "Export absent on this OS build: " << desc.funcName;
    }

    if (desc.oorPolicy == TestOorPolicy::RejectNonSuccessNtStatus)
    {
        EXPECT_NE(res.retVal, 0ULL)
            << std::format("Out-of-range {}::{} ({}) unexpectedly returned STATUS_SUCCESS on {}!",
                desc.enumName, desc.memberName, desc.enumVal, desc.funcName);
    }
    else if (desc.oorPolicy == TestOorPolicy::RejectZeroWin32u)
    {
        EXPECT_EQ(res.retVal, 0ULL)
            << std::format("Out-of-range {}::{} ({}) unexpectedly returned non-zero 0x{:X} on {}!",
                desc.enumName, desc.memberName, desc.enumVal, res.retVal, desc.funcName);
    }
    else if (desc.oorPolicy == TestOorPolicy::DefaultZeroInterval)
    {
        EXPECT_EQ(res.retVal, 0ULL) << desc.funcName << " interval query failed for " << desc.enumVal;
        // On bare-metal CPUs with hardware PMU exposed, HalpProfileInterface dynamically registers
        // architectural PMC profile sources starting at ProfileMaximum + 1 (25), returning a non-zero
        // default cycle interval (e.g. 65536) where VMs without vPMU return 0. UINT32_MAX is always 0.
        if (desc.enumVal == 0xFFFFFFFFU)
        {
            EXPECT_EQ(res.retLen, 0ULL) << desc.funcName << " unexpected non-zero interval for UINT32_MAX source";
        }
    }

    const bool retDiff = (desc.detRet != 0U && res.retVal != desc.expectedRet);
    const bool lenDiff = (desc.detRetLen != 0U && res.retLen != desc.expectedRetLen);
    if (retDiff || lenDiff)
    {
        RecordNativeDetectedDiff(NativeDetectedDiff{
            .kind = "enum_sweep",
            .name = std::string{ desc.funcName },
            .caseName = std::string{ desc.memberName },
            .extraKey = std::string{ desc.enumName },
            .dllCode = desc.dllCode,
            .expectedRet = desc.expectedRet,
            .actualRet = res.retVal,
            .retChanged = retDiff,
            .retLenChanged = lenDiff,
            .expectedRetLen = desc.expectedRetLen,
            .actualRetLen = res.retLen,
        });
        if (is26340 && !GetNativeAutoUpdateMode())
        {
            if (retDiff)
            {
                EXPECT_EQ(res.retVal, desc.expectedRet)
                    << std::format("{}({}::{} = {}) returned 0x{:X}, expected 0x{:X}",
                        desc.funcName, desc.enumName, desc.memberName, desc.enumVal, res.retVal, desc.expectedRet);
            }
            if (lenDiff)
            {
                EXPECT_EQ(res.retLen, desc.expectedRetLen)
                    << std::format("{}({}::{} = {}) ReturnLength=0x{:X}, expected 0x{:X}",
                        desc.funcName, desc.enumName, desc.memberName, desc.enumVal, res.retLen, desc.expectedRetLen);
            }
        }
    }
}

void ExecuteBoundsCheck(const BoundsDescriptor& desc)
{
    const NativeTestFixtures& f = GetSharedFixtures();
    const bool is26340 = f.IsTargetBuild26340();

    const FARPROC proc = f.ResolveByCode(desc.dllCode, desc.funcName);
    if (proc == nullptr)
    {
        if (is26340)
        {
            FAIL() << "Failed to resolve " << desc.funcName;
        }
        GTEST_SKIP() << "Export absent on this OS build: " << desc.funcName;
    }

    const std::uint64_t actual = ExecuteRawVector(
        f,
        proc,
        desc.arity,
        desc.retWidth,
        desc.flags,
        desc.outHandleMask,
        desc.extraLit,
        desc.argTokens);

    if (IsYieldRequest(desc.funcName))
    {
        EXPECT_TRUE(IsYieldOutcome(actual)) << desc.funcName << " returned " << std::hex << actual;
        return;
    }
    if (desc.detRet != 0U && desc.retWidth != TestReturnWidth::Void
        && actual != desc.expectedRet)
    {
        RecordNativeDetectedDiff(NativeDetectedDiff{
            .kind = "bounds",
            .name = std::string{ desc.funcName },
            .caseName = std::string{ desc.vectorName },
            .dllCode = desc.dllCode,
            .expectedRet = desc.expectedRet,
            .actualRet = actual,
            .retChanged = true,
        });
        if (is26340 && !GetNativeAutoUpdateMode())
        {
            EXPECT_EQ(actual, desc.expectedRet)
                << std::format("{} [{}] returned 0x{:X}, expected 0x{:X}",
                    desc.funcName, desc.vectorName, actual, desc.expectedRet);
        }
    }
}

void RegisterNtDllMathBoundsTests()
{
    constexpr double kQNaN = std::numeric_limits<double>::quiet_NaN();
    constexpr double kInf = std::numeric_limits<double>::infinity();

    static const std::array<MathBoundCase, 55U> s_mathCases{{
        { "atan", "Zero", false, 0.0, 0.0 },
        { "atan", "One", false, 1.0, 0.0 },
        { "atan", "NegOne", false, -1.0, 0.0 },
        { "atan", "QuietNaN", false, kQNaN, 0.0 },
        { "atan", "PosInf", false, kInf, 0.0 },
        { "atan2", "ZeroOne", true, 0.0, 1.0 },
        { "atan2", "OneOne", true, 1.0, 1.0 },
        { "atan2", "NegOneOne", true, -1.0, 1.0 },
        { "atan2", "QuietNaN", true, kQNaN, 1.0 },
        { "atan2", "PosInfOne", true, kInf, 1.0 },
        { "ceil", "Zero", false, 0.0, 0.0 },
        { "ceil", "FracPos", false, 1.25, 0.0 },
        { "ceil", "FracNeg", false, -1.25, 0.0 },
        { "ceil", "QuietNaN", false, kQNaN, 0.0 },
        { "ceil", "PosInf", false, kInf, 0.0 },
        { "cos", "Zero", false, 0.0, 0.0 },
        { "cos", "One", false, 1.0, 0.0 },
        { "cos", "NegOne", false, -1.0, 0.0 },
        { "cos", "QuietNaN", false, kQNaN, 0.0 },
        { "cos", "PosInf", false, kInf, 0.0 },
        { "fabs", "Zero", false, 0.0, 0.0 },
        { "fabs", "One", false, 1.0, 0.0 },
        { "fabs", "NegOne", false, -1.0, 0.0 },
        { "fabs", "QuietNaN", false, kQNaN, 0.0 },
        { "fabs", "PosInf", false, kInf, 0.0 },
        { "floor", "Zero", false, 0.0, 0.0 },
        { "floor", "FracPos", false, 1.75, 0.0 },
        { "floor", "FracNeg", false, -1.75, 0.0 },
        { "floor", "QuietNaN", false, kQNaN, 0.0 },
        { "floor", "PosInf", false, kInf, 0.0 },
        { "log", "One", false, 1.0, 0.0 },
        { "log", "Zero", false, 0.0, 0.0 },
        { "log", "NegOne", false, -1.0, 0.0 },
        { "log", "QuietNaN", false, kQNaN, 0.0 },
        { "log", "PosInf", false, kInf, 0.0 },
        { "pow", "TwoZero", true, 2.0, 0.0 },
        { "pow", "TwoTen", true, 2.0, 10.0 },
        { "pow", "NegOneTwo", true, -1.0, 2.0 },
        { "pow", "QuietNaN", true, kQNaN, 2.0 },
        { "pow", "PosInfTwo", true, kInf, 2.0 },
        { "sin", "Zero", false, 0.0, 0.0 },
        { "sin", "One", false, 1.0, 0.0 },
        { "sin", "NegOne", false, -1.0, 0.0 },
        { "sin", "QuietNaN", false, kQNaN, 0.0 },
        { "sin", "PosInf", false, kInf, 0.0 },
        { "sqrt", "Zero", false, 0.0, 0.0 },
        { "sqrt", "Four", false, 4.0, 0.0 },
        { "sqrt", "NegOne", false, -1.0, 0.0 },
        { "sqrt", "QuietNaN", false, kQNaN, 0.0 },
        { "sqrt", "PosInf", false, kInf, 0.0 },
        { "tan", "Zero", false, 0.0, 0.0 },
        { "tan", "One", false, 1.0, 0.0 },
        { "tan", "NegOne", false, -1.0, 0.0 },
        { "tan", "QuietNaN", false, kQNaN, 0.0 },
        { "tan", "PosInf", false, kInf, 0.0 },
    }};

    for (const MathBoundCase& item : s_mathCases)
    {
        const std::string testName = std::format("{}_{}", item.funcName, item.vectorName);
        // GoogleTest::RegisterTest takes ownership of the returned fixture instance.
        ::testing::RegisterTest(
            "Deep_NtDllMathBounds",
            testName.c_str(),
            nullptr,
            nullptr,
            __FILE__,
            __LINE__,
            [&item]() -> ::testing::Test* { return new MathBoundTestCase{ item }; });
    }
}

namespace
{
std::atomic<bool> g_nativeAutoUpdate{ false };
std::mutex g_nativeDiffMutex{};
std::vector<NativeDetectedDiff> g_nativeDiffs{};

[[nodiscard]] std::string EscapeNativeJson(const std::string_view sv)
{
    std::string out{};
    out.reserve(sv.size() + 4U);
    for (const char ch : sv)
    {
        if (ch == '"' || ch == '\\')
        {
            out.push_back('\\');
            out.push_back(ch);
        }
        else if (static_cast<unsigned char>(ch) >= 0x20U)
        {
            out.push_back(ch);
        }
    }
    return out;
}
} // namespace

void SetNativeAutoUpdateMode(const bool enabled) noexcept
{
    g_nativeAutoUpdate.store(enabled, std::memory_order_relaxed);
}

bool GetNativeAutoUpdateMode() noexcept
{
    return g_nativeAutoUpdate.load(std::memory_order_relaxed);
}

void RecordNativeDetectedDiff(NativeDetectedDiff entry)
{
    const std::scoped_lock lock{ g_nativeDiffMutex };
    g_nativeDiffs.push_back(std::move(entry));
}

std::vector<NativeDetectedDiff> SnapshotNativeDetectedDiffs()
{
    const std::scoped_lock lock{ g_nativeDiffMutex };
    return g_nativeDiffs;
}

bool WriteNativeDiffsJson(const std::string& path)
{
    const auto diffs = SnapshotNativeDetectedDiffs();
    std::ofstream ofs{ path, std::ios::binary | std::ios::trunc };
    if (!ofs.is_open())
    {
        return false;
    }
    ofs << "{\n  \"suite\": \"native\",\n  \"count\": " << diffs.size() << ",\n  \"detected_differences\": [";
    for (std::size_t i = 0U; i < diffs.size(); ++i)
    {
        const auto& d = diffs[i];
        const char* fieldStr = (d.retChanged && d.retLenChanged)
            ? "expectedRet+expectedRetLen"
            : (d.retLenChanged ? "expectedRetLen" : (d.kind == "ssn" ? "expectedSsn" : "expectedRet"));
        ofs << (i == 0U ? "\n" : ",\n")
            << std::format(
                "    {{ \"kind\": \"{}\", \"name\": \"{}\", \"case\": \"{}\", \"field\": \"{}\", "
                "\"expected_ret\": {}, \"actual_ret\": {}, \"expected_hex\": \"0x{:X}\", \"actual_hex\": \"0x{:X}\", "
                "\"ret_len_changed\": {}, \"expected_ret_len\": {}, \"actual_ret_len\": {} }}",
                EscapeNativeJson(d.kind),
                EscapeNativeJson(d.name),
                EscapeNativeJson(d.caseName),
                fieldStr,
                d.expectedRet,
                d.actualRet,
                d.expectedRet,
                d.actualRet,
                d.retLenChanged ? "true" : "false",
                d.expectedRetLen,
                d.actualRetLen);
    }
    ofs << (diffs.empty() ? "]\n}\n" : "\n  ]\n}\n");
    return ofs.good();
}

int ApplyNativeAutoUpdates(
    const std::string& testsDirHint,
    const std::string& argv0,
    const bool dryRun,
    const bool updateSsn)
{
    using CbNt::TestSupport::ApplyRowPatchesToCppFile;
    using CbNt::TestSupport::DiscoverTestsDirectory;
    using CbNt::TestSupport::RowColumnPatch;
    using CbNt::TestSupport::RowPatchRequest;

    auto diffs = SnapshotNativeDetectedDiffs();
    std::vector<RowPatchRequest> pfReqs{};
    std::vector<RowPatchRequest> deepReqs{};

    for (const auto& d : diffs)
    {
        if (d.kind == "per_function" && d.retChanged)
        {
            RowPatchRequest req{};
            req.keyCol0 = 0U;
            req.keyVal0 = d.name;
            req.patches.push_back(RowColumnPatch{
                .columnIndex = 13U,
                .fieldName = "expectedRet",
                .newLiteral = std::format("0x{:X}ULL", d.actualRet),
            });
            pfReqs.push_back(std::move(req));
        }
        else if (d.kind == "enum_sweep")
        {
            RowPatchRequest req{};
            req.keyCol0 = 0U;
            req.keyVal0 = d.name;
            req.keyCol1 = 1U;
            req.keyVal1 = d.extraKey;
            req.keyCol2 = 2U;
            req.keyVal2 = d.caseName;
            if (d.retChanged)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 9U,
                    .fieldName = "expectedRet",
                    .newLiteral = std::format("0x{:X}ULL", d.actualRet),
                });
            }
            if (d.retLenChanged)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 10U,
                    .fieldName = "expectedRetLen",
                    .newLiteral = std::format("0x{:X}ULL", d.actualRetLen),
                });
            }
            if (!req.patches.empty())
            {
                deepReqs.push_back(std::move(req));
            }
        }
        else if (d.kind == "bounds" && d.retChanged)
        {
            RowPatchRequest req{};
            req.keyCol0 = 0U;
            req.keyVal0 = d.name;
            req.keyCol1 = 1U;
            req.keyVal1 = d.caseName;
            req.patches.push_back(RowColumnPatch{
                .columnIndex = 9U,
                .fieldName = "expectedRet",
                .newLiteral = std::format("0x{:X}ULL", d.actualRet),
            });
            deepReqs.push_back(std::move(req));
        }
    }

    if (updateSsn)
    {
        const HMODULE hNtdll = ::GetModuleHandleW(ModuleNames::NtDll);
        HMODULE hWin32u = ::GetModuleHandleW(ModuleNames::Win32u);
        if (hWin32u == nullptr)
        {
            hWin32u = ::LoadLibraryExW(ModuleNames::Win32u, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        auto scanTable = [&](HMODULE mod, const auto& table)
        {
            if (mod == nullptr)
            {
                return;
            }
            for (const SyscallReferenceEntry& e : table)
            {
                const std::string nm{ e.name };
                const FARPROC proc = ::GetProcAddress(mod, nm.c_str());
                if (proc == nullptr)
                {
                    continue;
                }
                const auto stub = InspectSyscallStub(std::bit_cast<const void*>(proc));
                if (stub.has_value() && stub->kind == SyscallStubKind::DirectSyscall && stub->ssn != e.ssn)
                {
                    RowPatchRequest req{};
                    req.keyCol0 = 0U;
                    req.keyVal0 = nm;
                    req.patches.push_back(RowColumnPatch{
                        .columnIndex = 2U,
                        .fieldName = "expectedSsn",
                        .newLiteral = std::format("{}U", stub->ssn),
                    });
                    pfReqs.push_back(std::move(req));
                }
            }
        };
        scanTable(hNtdll, CbNt::Native::Builds::Win11_26340_10032::NtSyscalls);
        scanTable(hWin32u, CbNt::Native::Builds::Win11_26340_10032::Win32kSyscalls);
    }

    if (pfReqs.empty() && deepReqs.empty())
    {
        std::fprintf(stdout, "[AutoUpdate] NativeTests: 0 differences detected - all expectations up to date.\n");
        return 0;
    }

    const auto dir = DiscoverTestsDirectory(testsDirHint, argv0, "Tests/native", "PerFunctionTests.cpp");
    if (dir.empty())
    {
        std::fprintf(stderr, "[AutoUpdate] Unable to locate Tests/native/PerFunctionTests.cpp. Pass --update-tests=<dir>.\n");
        return -1;
    }

    std::size_t totalChanged = 0U;
    if (!pfReqs.empty())
    {
        const auto s = ApplyRowPatchesToCppFile(dir / "PerFunctionTests.cpp", pfReqs, dryRun);
        if (s.ioError)
        {
            return -1;
        }
        totalChanged += s.fieldsChanged;
    }
    if (!deepReqs.empty())
    {
        const auto s = ApplyRowPatchesToCppFile(dir / "DeepEnumAndBoundsTests.cpp", deepReqs, dryRun);
        if (s.ioError)
        {
            return -1;
        }
        totalChanged += s.fieldsChanged;
    }

    std::fprintf(
        stdout,
        "[AutoUpdate] NativeTests%s: %zu field(s) updated in %s.%s\n",
        dryRun ? " [dry-run]" : "",
        totalChanged,
        dir.string().c_str(),
        (!dryRun && totalChanged > 0U) ? " Rebuild to compile updated expectations." : "");
    return static_cast<int>(totalChanged);
}

} // namespace CbNt::Native::Tests
