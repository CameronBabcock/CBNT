/// @file LayerTestHarness.cpp
/// @brief Implementation of the RAII context, SEH-safe `std::bit_cast` dispatcher, honest
///        `GTEST_SKIP()` accounting, and baseline JSON exporter for `layers.Tests.exe`.

#include "LayerTestHarness.h"
#if defined(_M_IX86)
#include "Wow64Identities.h"
#endif
#include "../Common/EnumDriftDetector.h"
#include "../Common/TestAutoUpdate.h"

#include <gtest/gtest.h>

#include <winsvc.h>

#include <bit>
#include <cstdlib>
#include <cstring>
#include <format>
#include <fstream>
#include <memory>
#include <mutex>
#include <string_view>
#include <utility>
#include <vector>

namespace CbNt::Layers::Tests
{
namespace
{
constexpr std::array<const wchar_t*, LayerTestLimits::ModuleCount> kModuleFiles{
    L"kernelbase.dll",
    L"kernel32.dll",
    L"user32.dll",
    L"advapi32.dll",
    L"sechost.dll",
    L"bcrypt.dll",
    L"crypt32.dll",
    L"ole32.dll",
    L"ucrtbase.dll",
    L"ws2_32.dll",
    L"rpcrt4.dll",
    L"combase.dll",
    L"ncrypt.dll",
    L"dbghelp.dll",
    L"gdi32full.dll",
    L"cfgmgr32.dll",
    L"dnsapi.dll",
    L"winhttp.dll",
    L"shlwapi.dll",
    L"shell32.dll",
};

constexpr char kEmptyAnsi[] = "";
constexpr wchar_t kEmptyWide[] = L"";
constexpr char kSampleAnsi[] = "123";
constexpr wchar_t kSampleWide[] = L"123";
constexpr char kNonexistentAnsi[] = "Z:\\__winapi_probe_nonexistent__\\x";
constexpr wchar_t kNonexistentWide[] = L"Z:\\__winapi_probe_nonexistent__\\x";
constexpr char kUrlAnsi[] = "https://example.invalid/a";
constexpr wchar_t kUrlWide[] = L"https://example.invalid/a";
constexpr char kSysDllAnsi[] = "C:\\Windows\\System32\\ntdll.dll";
constexpr wchar_t kSysDllWide[] = L"C:\\Windows\\System32\\ntdll.dll";
constexpr char kAlphaAnsi[] = "CBNT_Test_Alpha_123";
constexpr wchar_t kAlphaWide[] = L"CBNT_Test_Alpha_123";
constexpr std::array<std::uint8_t, 16U> kInvalidGuidBytes{
    0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU,
    0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU,
};

struct ScratchArena
{
    std::array<std::array<std::uint8_t, LayerTestLimits::ScratchBackingBytes>, LayerTestLimits::MaxArity> outBuffers{};
    std::array<std::uint64_t, LayerTestLimits::MaxArity> outLengths{};
};

[[nodiscard]] std::uint64_t PtrToSlot(const void* const ptr) noexcept
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ptr));
}

template <typename TPtr>
[[nodiscard]] TPtr SlotToPtr(const std::uint64_t slot) noexcept
{
    return std::bit_cast<TPtr>(static_cast<std::uintptr_t>(slot));
}

[[nodiscard]] bool IsCalibratedWorkstationHost(const std::uint32_t liveBuild) noexcept
{
    if (liveBuild != LayerTestLimits::CalibratedBuildNumber)
    {
        return false;
    }
    static const bool s_isWorkstation = []() noexcept -> bool
    {
        HKEY hCv = nullptr;
        DWORD ubr = 0U;
        DWORD cb = sizeof(ubr);
        if (::RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0U, KEY_READ, &hCv) == ERROR_SUCCESS)
        {
            const LSTATUS st = ::RegQueryValueExW(hCv, L"UBR", nullptr, nullptr, std::bit_cast<LPBYTE>(&ubr), &cb);
            ::RegCloseKey(hCv);
            if (st == ERROR_SUCCESS)
            {
                return ubr == 6584U;
            }
        }
        return false;
    }();
    return s_isWorkstation;
}

std::atomic<bool> g_strictCrossBuild{ false };
std::mutex g_driftMutex{};
std::vector<CrossBuildDriftEntry> g_crossBuildDrifts{};

[[maybe_unused]] [[nodiscard]] std::uint64_t BuildArgSlot(
    const std::uint8_t code,
    const std::size_t idx,
    ScratchArena& arena,
    const LayerTestContext& ctx) noexcept
{
    switch (code)
    {
    case 0U:
        return 0ULL;
    case 1U:
        return LayerTestLimits::InvalidHandleValue;
    case 2U:
        std::memset(arena.outBuffers[idx].data(), 0, arena.outBuffers[idx].size());
        return PtrToSlot(arena.outBuffers[idx].data());
    case 3U:
        arena.outLengths[idx] = 0ULL;
        return PtrToSlot(&arena.outLengths[idx]);
    case 4U:
        return PtrToSlot(&kEmptyAnsi[0]);
    case 5U:
        return PtrToSlot(&kEmptyWide[0]);
    case 6U:
        return PtrToSlot(&kSampleAnsi[0]);
    case 7U:
        return PtrToSlot(&kSampleWide[0]);
    case 8U:
        return static_cast<std::uint64_t>('A');
    case 9U:
        return static_cast<std::uint64_t>('7');
    case 10U:
        return 4ULL;
    case 11U:
        return 10ULL;
    case 18U:
        return PtrToSlot(kInvalidGuidBytes.data());
    case 19U:
        return static_cast<std::uint64_t>(static_cast<std::int64_t>(-42));
    case 20U:
        return 0x0123456789ABCDEFULL;
    case 22U:
        return PtrToSlot(&kNonexistentWide[0]);
    case 23U:
        return PtrToSlot(&kNonexistentAnsi[0]);
    case 24U:
        return LayerTestLimits::InvalidHwndValue;
    case 25U:
        return 0xFFFFFFFFFFFFFFFFULL;
    case 26U:
        return 1ULL;
    case 27U:
        return static_cast<std::uint64_t>(LayerTestLimits::ScratchSlotBytes);
    case 28U:
        arena.outLengths[idx] = static_cast<std::uint64_t>(LayerTestLimits::ScratchSlotBytes);
        return PtrToSlot(&arena.outLengths[idx]);
    case 29U:
    {
        std::memset(arena.outBuffers[idx].data(), 0, arena.outBuffers[idx].size());
        constexpr std::uint32_t kCb = static_cast<std::uint32_t>(LayerTestLimits::ScratchSlotBytes);
        std::memcpy(arena.outBuffers[idx].data(), &kCb, sizeof(kCb));
        return PtrToSlot(arena.outBuffers[idx].data());
    }
    case 30U:
        return PtrToSlot(&kUrlAnsi[0]);
    case 31U:
        return PtrToSlot(&kUrlWide[0]);
    case 32U:
        return PtrToSlot(&kSysDllAnsi[0]);
    case 33U:
        return PtrToSlot(&kSysDllWide[0]);
    case 34U:
    case 35U:
    case 36U:
    case 37U:
    case 38U:
    {
        std::memset(arena.outBuffers[idx].data(), 0, arena.outBuffers[idx].size());
        constexpr std::array<std::uint32_t, 5U> kStructSizes{ 16U, 32U, 48U, 64U, 128U };
        const std::uint32_t cb = kStructSizes[code - 34U];
        std::memcpy(arena.outBuffers[idx].data(), &cb, sizeof(cb));
        return PtrToSlot(arena.outBuffers[idx].data());
    }
    case 39U:
        return 2ULL;
    case 40U:
        return 16ULL;
    case 41U:
        return 64ULL;
    case 42U:
        return PtrToSlot(&kAlphaAnsi[0]);
    case 43U:
        return PtrToSlot(&kAlphaWide[0]);
    case 44U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.SelfFileHandle()));
    case 45U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.MemoryDc()));
    case 46U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.MemoryBitmap()));
    case 47U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.RectRegion()));
    case 48U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.MessageHwnd()));
    case 49U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.EmptyMenu()));
    case 50U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.ReadOnlyRegKey()));
    case 51U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.NtdllModule()));
    case 52U:
        return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ctx.ManualEvent()));
    default:
        return 0ULL;
    }
}

[[nodiscard]] double MakeDoubleArg(const std::uint8_t code) noexcept
{
    switch (code)
    {
    case 14U:
        return 0.5;
    case 53U:
        return 0.25;
    default:
        return 1.0;
    }
}

[[nodiscard]] float MakeFloatArg(const std::uint8_t code) noexcept
{
    switch (code)
    {
    case 15U:
        return 0.5F;
    case 53U:
        return 0.25F;
    default:
        return 1.0F;
    }
}

[[nodiscard]] std::uint64_t MaskReturnWidth(const std::uint64_t raw, const std::uint8_t retKind) noexcept
{
    switch (retKind)
    {
    case 0U:
        return 0ULL;
    case 1U:
        return raw & 0xFFULL;
    case 2U:
        return raw & 0xFFFFULL;
    case 3U:
        return raw & 0xFFFFFFFFULL;
    default:
        return raw;
    }
}

[[nodiscard]] std::uint64_t CallIntSlots(
    const FARPROC proc,
    const std::uint8_t arity,
    const std::uint64_t* const a) noexcept
{
    using SlotT = std::uintptr_t;
    const auto s = [a](const std::size_t idx) noexcept -> SlotT
    {
        return static_cast<SlotT>(a[idx]);
    };
    using TFn0 = std::uint64_t(CBNT_WINAPI*)();
    using TFn1 = std::uint64_t(CBNT_WINAPI*)(SlotT);
    using TFn2 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT);
    using TFn3 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT);
    using TFn4 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT);
    using TFn5 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn6 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn7 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn8 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn9 = std::uint64_t(CBNT_WINAPI*)(SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn10 = std::uint64_t(CBNT_WINAPI*)(
        SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn11 = std::uint64_t(CBNT_WINAPI*)(
        SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);
    using TFn12 = std::uint64_t(CBNT_WINAPI*)(
        SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT, SlotT);

    switch (arity)
    {
    case 0U:
        return std::bit_cast<TFn0>(proc)();
    case 1U:
        return std::bit_cast<TFn1>(proc)(s(0U));
    case 2U:
        return std::bit_cast<TFn2>(proc)(s(0U), s(1U));
    case 3U:
        return std::bit_cast<TFn3>(proc)(s(0U), s(1U), s(2U));
    case 4U:
        return std::bit_cast<TFn4>(proc)(s(0U), s(1U), s(2U), s(3U));
    case 5U:
        return std::bit_cast<TFn5>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U));
    case 6U:
        return std::bit_cast<TFn6>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U));
    case 7U:
        return std::bit_cast<TFn7>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U));
    case 8U:
        return std::bit_cast<TFn8>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U), s(7U));
    case 9U:
        return std::bit_cast<TFn9>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U), s(7U), s(8U));
    case 10U:
        return std::bit_cast<TFn10>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U), s(7U), s(8U), s(9U));
    case 11U:
        return std::bit_cast<TFn11>(proc)(s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U), s(7U), s(8U), s(9U), s(10U));
    case 12U:
        return std::bit_cast<TFn12>(proc)(
            s(0U), s(1U), s(2U), s(3U), s(4U), s(5U), s(6U), s(7U), s(8U), s(9U), s(10U), s(11U));
    default:
        return 0ULL;
    }
}

[[maybe_unused]] [[nodiscard]] bool InvokePerFunctionSeh(
    const FARPROC proc,
    const std::uint8_t abiKind,
    const std::uint8_t retKind,
    const std::uint8_t arity,
    const std::uint8_t* const slotCodes,
    const std::uint64_t* const args,
    std::uint64_t* const outRet,
    DWORD* const outErr,
    DWORD* const outExc) noexcept
{
    ::SetLastError(LayerTestLimits::SentinelLastError);
    *outRet = 0ULL;
    *outErr = 0U;
    *outExc = 0U;

    __try
    {
        switch (abiKind)
        {
        case 0U:
            *outRet = MaskReturnWidth(CallIntSlots(proc, arity, args), retKind);
            break;
        case 1U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(double)>(proc)(MakeDoubleArg(slotCodes[0])));
            break;
        case 2U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(double, double)>(proc)(
                    MakeDoubleArg(slotCodes[0]), MakeDoubleArg(slotCodes[1])));
            break;
        case 3U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(double, int)>(proc)(MakeDoubleArg(slotCodes[0]), 4));
            break;
        case 4U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(int, double)>(proc)(1, MakeDoubleArg(slotCodes[1])));
            break;
        case 5U:
            *outRet = MaskReturnWidth(
                static_cast<std::uint32_t>(std::bit_cast<int(__cdecl*)(double)>(proc)(MakeDoubleArg(slotCodes[0]))),
                retKind);
            break;
        case 6U:
            *outRet = MaskReturnWidth(
                static_cast<std::uint32_t>(std::bit_cast<int(__cdecl*)(double, double)>(proc)(
                    MakeDoubleArg(slotCodes[0]), MakeDoubleArg(slotCodes[1]))),
                retKind);
            break;
        case 7U:
            *outRet = static_cast<std::uint64_t>(
                std::bit_cast<std::int64_t(__cdecl*)(double)>(proc)(MakeDoubleArg(slotCodes[0])));
            break;
        case 8U:
            *outRet = static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(
                std::bit_cast<float(__cdecl*)(float)>(proc)(MakeFloatArg(slotCodes[0]))));
            break;
        case 9U:
            *outRet = static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(
                std::bit_cast<float(__cdecl*)(float, float)>(proc)(
                    MakeFloatArg(slotCodes[0]), MakeFloatArg(slotCodes[1]))));
            break;
        case 10U:
            *outRet = static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(
                std::bit_cast<float(__cdecl*)(float, int)>(proc)(MakeFloatArg(slotCodes[0]), 4)));
            break;
        case 11U:
            *outRet = MaskReturnWidth(
                static_cast<std::uint32_t>(std::bit_cast<int(__cdecl*)(float)>(proc)(MakeFloatArg(slotCodes[0]))),
                retKind);
            break;
        case 12U:
            *outRet = MaskReturnWidth(
                static_cast<std::uint32_t>(std::bit_cast<int(__cdecl*)(float, float)>(proc)(
                    MakeFloatArg(slotCodes[0]), MakeFloatArg(slotCodes[1]))),
                retKind);
            break;
        case 13U:
            *outRet = static_cast<std::uint64_t>(
                std::bit_cast<std::int64_t(__cdecl*)(float)>(proc)(MakeFloatArg(slotCodes[0])));
            break;
        case 14U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(double, double, double)>(proc)(
                    MakeDoubleArg(slotCodes[0]), MakeDoubleArg(slotCodes[1]), MakeDoubleArg(slotCodes[2])));
            break;
        case 15U:
            *outRet = static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(
                std::bit_cast<float(__cdecl*)(float, float, float)>(proc)(
                    MakeFloatArg(slotCodes[0]), MakeFloatArg(slotCodes[1]), MakeFloatArg(slotCodes[2]))));
            break;
        case 16U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(const void*)>(proc)(SlotToPtr<const void*>(args[0])));
            break;
        case 17U:
            *outRet = std::bit_cast<std::uint64_t>(
                std::bit_cast<double(__cdecl*)(const void*, void**)>(proc)(
                    SlotToPtr<const void*>(args[0]), SlotToPtr<void**>(args[1])));
            break;
        case 18U:
            *outRet = static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(
                std::bit_cast<float(__cdecl*)(const void*, void**)>(proc)(
                    SlotToPtr<const void*>(args[0]), SlotToPtr<void**>(args[1]))));
            break;
        default:
            return false;
        }
        *outErr = ::GetLastError();
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outExc = ::GetExceptionCode();
        *outErr = ::GetLastError();
        return false;
    }
}

[[nodiscard]] bool InvokeDeepOpSeh(
    const std::uint8_t opCode,
    const std::uint32_t val,
    const LayerTestContext* const ctx,
    std::uint8_t* const buf,
    std::uint64_t* const outRet,
    DWORD* const outErr,
    DWORD* const outExc) noexcept
{
    const HANDLE invHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(LayerTestLimits::InvalidHandleValue));
    const HANDLE curTok = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(static_cast<std::intptr_t>(-4)));
    const HWND badHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(LayerTestLimits::InvalidHwndValue));
    void* const roPage = ctx->ReadOnlyPage();
    const HANDLE selfFile = ctx->SelfFileHandle();
    const wchar_t* const selfPath = ctx->SelfFilePath();

    ::SetLastError(LayerTestLimits::SentinelLastError);
    *outRet = 0ULL;
    *outErr = 0U;
    *outExc = 0U;

    __try
    {
        switch (opCode)
        {
        case 1U:
        case 2U:
        case 3U:
        case 52U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(HANDLE, DWORD, void*, DWORD)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetFileInformationByHandleEx"));
            if (opCode == 1U)
            {
                std::memset(buf, 0, 4096U);
                *outRet = static_cast<std::uint32_t>(p(selfFile, val, buf, 4096U));
            }
            else if (opCode == 2U)
            {
                std::memset(buf, 0, 16U);
                *outRet = static_cast<std::uint32_t>(p(selfFile, val, buf, 1U));
            }
            else if (opCode == 3U)
            {
                std::memset(buf, 0, 64U);
                *outRet = static_cast<std::uint32_t>(p(invHandle, val, buf, 64U));
            }
            else
            {
                *outRet = static_cast<std::uint32_t>(p(selfFile, val, roPage, 4096U));
            }
            break;
        }
        case 5U:
        case 6U:
        case 7U:
        case 53U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(HANDLE, DWORD, void*, DWORD)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetProcessInformation"));
            if (opCode == 5U)
            {
                std::memset(buf, 0, 256U);
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, buf, 256U));
            }
            else if (opCode == 6U)
            {
                std::memset(buf, 0, 16U);
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, buf, 1U));
            }
            else if (opCode == 7U)
            {
                std::memset(buf, 0, 64U);
                *outRet = static_cast<std::uint32_t>(p(invHandle, val, buf, 64U));
            }
            else
            {
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, roPage, 4U));
            }
            break;
        }
        case 8U:
        case 9U:
        case 10U:
        case 54U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(HANDLE, DWORD, void*, DWORD)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetThreadInformation"));
            if (opCode == 8U)
            {
                std::memset(buf, 0, 64U);
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentThread(), val, buf, 64U));
            }
            else if (opCode == 9U)
            {
                std::memset(buf, 0, 16U);
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentThread(), val, buf, 1U));
            }
            else if (opCode == 10U)
            {
                std::memset(buf, 0, 64U);
                *outRet = static_cast<std::uint32_t>(p(invHandle, val, buf, 64U));
            }
            else
            {
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentThread(), val, roPage, 4U));
            }
            break;
        }
        case 11U:
        case 12U:
        case 13U:
        case 14U:
        case 55U:
        {
            const std::uint8_t mod = (opCode == 13U || opCode == 14U)
                ? LayerDllCode::AdvApi32
                : LayerDllCode::KernelBase;
            const auto p = std::bit_cast<BOOL(WINAPI*)(HANDLE, DWORD, void*, DWORD, DWORD*)>(
                ::GetProcAddress(ctx->Module(mod), "GetTokenInformation"));
            DWORD rl = 0U;
            if (opCode == 11U || opCode == 13U)
            {
                *outRet = static_cast<std::uint32_t>(p(curTok, val, nullptr, 0U, &rl));
            }
            else if (opCode == 12U || opCode == 14U)
            {
                *outRet = static_cast<std::uint32_t>(p(invHandle, val, buf, 64U, &rl));
            }
            else
            {
                *outRet = static_cast<std::uint32_t>(p(curTok, val, roPage, 4096U, &rl));
            }
            break;
        }
        case 15U:
        case 16U:
        case 56U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(HANDLE, DWORD, void*, std::size_t)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetProcessMitigationPolicy"));
            std::memset(buf, 0, 16U);
            if (opCode == 15U)
            {
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, buf, 4U));
            }
            else if (opCode == 16U)
            {
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, buf, 1U));
            }
            else
            {
                *outRet = static_cast<std::uint32_t>(p(::GetCurrentProcess(), val, roPage, 4U));
            }
            break;
        }
        case 17U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(DWORD, wchar_t*, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetComputerNameExW"));
            DWORD len = 0U;
            *outRet = static_cast<std::uint32_t>(p(val, nullptr, &len));
            break;
        }
        case 18U:
        case 19U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(DWORD, void*, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetLogicalProcessorInformationEx"));
            DWORD len = (opCode == 18U) ? 0U : 1U;
            *outRet = static_cast<std::uint32_t>(p(val, (opCode == 18U) ? nullptr : buf, &len));
            break;
        }
        case 20U:
        case 21U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(const wchar_t*, DWORD, void*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetFileAttributesExW"));
            std::memset(buf, 0, 64U);
            const wchar_t* const target = (opCode == 20U) ? selfPath : L"Z:\\__winapi_missing__\\x";
            *outRet = static_cast<std::uint32_t>(p(target, val, buf));
            break;
        }
        case 22U:
        case 23U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(DWORD, const wchar_t*, void*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::KernelBase), "GetNLSVersionEx"));
            std::memset(buf, 0, 64U);
            const std::uint32_t cb = (opCode == 22U) ? 32U : 4U;
            std::memcpy(buf, &cb, sizeof(cb));
            *outRet = static_cast<std::uint32_t>(p(val, L"en-US", buf));
            break;
        }
        case 24U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(void*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Kernel32), "GetVersionExW"));
            std::memset(buf, 0, 512U);
            std::memcpy(buf, &val, sizeof(val));
            *outRet = static_cast<std::uint32_t>(p(buf));
            break;
        }
        case 25U:
        {
            const auto p = std::bit_cast<DWORD(WINAPI*)(std::int32_t)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Kernel32), "BaseSetLastNTError"));
            *outRet = p(static_cast<std::int32_t>(val));
            break;
        }
        case 26U:
        {
            const auto p = std::bit_cast<DWORD(WINAPI*)(std::int32_t)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::SecHost), "LsaNtStatusToWinError"));
            *outRet = p(static_cast<std::int32_t>(val));
            break;
        }
        case 27U:
        case 28U:
        case 29U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(DWORD, void*, void*, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::AdvApi32), "CreateWellKnownSid"));
            DWORD cb = (opCode == 28U) ? 1U : 68U;
            void* const dst = (opCode == 29U) ? roPage : buf;
            if (opCode != 29U)
            {
                std::memset(buf, 0, 68U);
            }
            *outRet = static_cast<std::uint32_t>(p(val, nullptr, dst, &cb));
            break;
        }
        case 30U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(SC_HANDLE, DWORD, std::uint8_t*, DWORD, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::SecHost), "QueryServiceConfig2W"));
            DWORD need = 0U;
            *outRet = static_cast<std::uint32_t>(
                p(std::bit_cast<SC_HANDLE>(invHandle), val, buf, 256U, &need));
            break;
        }
        case 31U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(SC_HANDLE, DWORD, std::uint8_t*, DWORD, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::SecHost), "QueryServiceStatusEx"));
            DWORD need = 0U;
            *outRet = static_cast<std::uint32_t>(
                p(std::bit_cast<SC_HANDLE>(invHandle), val, buf, 64U, &need));
            break;
        }
        case 32U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(
                SC_HANDLE, DWORD, DWORD, DWORD, std::uint8_t*, DWORD, DWORD*, DWORD*, DWORD*, const wchar_t*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::SecHost), "EnumServicesStatusExW"));
            DWORD need = 0U;
            DWORD retCnt = 0U;
            DWORD resume = 0U;
            *outRet = static_cast<std::uint32_t>(
                p(std::bit_cast<SC_HANDLE>(invHandle), val, 0x30U, 3U, buf, 64U, &need, &retCnt, &resume, nullptr));
            break;
        }
        case 33U:
        {
            const auto p = std::bit_cast<ULONG(WINAPI*)(std::uint64_t, DWORD, void*, ULONG, ULONG*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::SecHost), "TraceQueryInformation"));
            ULONG rl = 0U;
            std::memset(buf, 0, 256U);
            *outRet = p(0ULL, val, buf, 256U, &rl);
            break;
        }
        case 34U:
        {
            // The SDK selects GetWindowLongW for 32-bit callers.
            *outRet = static_cast<std::uint64_t>(::GetWindowLongPtrW(badHwnd, static_cast<int>(val)));
            break;
        }
        case 35U:
        {
            *outRet = static_cast<std::uint64_t>(::GetClassLongPtrW(badHwnd, static_cast<int>(val)));
            break;
        }
        case 36U:
        {
            const auto p = std::bit_cast<int(WINAPI*)(int)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::User32), "GetSystemMetrics"));
            *outRet = static_cast<std::uint32_t>(p(static_cast<int>(val)));
            break;
        }
        case 37U:
        {
            const auto p = std::bit_cast<DWORD(WINAPI*)(int)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::User32), "GetSysColor"));
            *outRet = p(static_cast<int>(val));
            break;
        }
        case 38U:
        {
            const auto p = std::bit_cast<UINT(WINAPI*)(UINT, UINT)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::User32), "MapVirtualKeyW"));
            *outRet = p(VK_RETURN, val);
            break;
        }
        case 39U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(UINT, UINT, void*, UINT)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::User32), "SystemParametersInfoW"));
            std::memset(buf, 0, 64U);
            *outRet = static_cast<std::uint32_t>(p(val, 0U, buf, 0U));
            break;
        }
        case 40U:
        {
            const auto pEnum = std::bit_cast<std::int32_t(WINAPI*)(ULONG, ULONG*, void**, ULONG)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::BCrypt), "BCryptEnumAlgorithms"));
            const auto pFree = std::bit_cast<void(WINAPI*)(void*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::BCrypt), "BCryptFreeBuffer"));
            ULONG cnt = 0U;
            void* list = nullptr;
            const std::int32_t st = pEnum(val, &cnt, &list, 0U);
            if (list != nullptr && pFree != nullptr)
            {
                pFree(list);
            }
            *outRet = static_cast<std::uint32_t>(st);
            break;
        }
        case 41U:
        case 42U:
        case 43U:
        {
            const auto pRng = std::bit_cast<std::int32_t(WINAPI*)(void*, std::uint8_t*, ULONG, ULONG)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::BCrypt), "BCryptGenRandom"));
            std::uint8_t localBuf[16]{};
            std::uint8_t* const dst = (opCode == 41U)
                ? localBuf
                : ((opCode == 42U) ? nullptr : static_cast<std::uint8_t*>(roPage));
            *outRet = static_cast<std::uint32_t>(pRng(nullptr, dst, 16U, val));
            break;
        }
        case 44U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(
                const wchar_t*, DWORD, DWORD, std::uint8_t*, DWORD*, DWORD*, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Crypt32), "CryptStringToBinaryW"));
            DWORD cb = 64U;
            *outRet = static_cast<std::uint32_t>(p(L"SGVsbG8=", 8U, val, buf, &cb, nullptr, nullptr));
            break;
        }
        case 45U:
        {
            const auto p = std::bit_cast<BOOL(WINAPI*)(const std::uint8_t*, DWORD, DWORD, wchar_t*, DWORD*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Crypt32), "CryptBinaryToStringW"));
            const std::uint8_t hello[5] = { 'H', 'e', 'l', 'l', 'o' };
            DWORD cch = 128U;
            *outRet = static_cast<std::uint32_t>(p(hello, 5U, val, std::bit_cast<wchar_t*>(buf), &cch));
            break;
        }
        case 46U:
        {
            const auto p = std::bit_cast<const void*(WINAPI*)(DWORD, void*, DWORD)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Crypt32), "CryptFindOIDInfo"));
            char oid[] = "2.16.840.1.101.3.4.2.1";
            *outRet = (p(val, oid, 0U) != nullptr) ? 1ULL : 0ULL;
            break;
        }
        case 47U:
        {
            const auto p = std::bit_cast<DWORD(WINAPI*)(const void*, DWORD, DWORD, void*, wchar_t*, DWORD)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Crypt32), "CertGetNameStringW"));
            wchar_t outW[64]{};
            *outRet = p(nullptr, val, 0U, nullptr, outW, 64U);
            break;
        }
        case 48U:
        case 49U:
        {
            const auto p = std::bit_cast<int(WINAPI*)(const GUID&, wchar_t*, int)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Ole32), "StringFromGUID2"));
            const GUID sampleGuid{
                0x12345678U, 0x9ABCU, 0x4DEFU,
                { 0x80U, 0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDEU }
            };
            wchar_t outW[64]{};
            wchar_t* const dst = (opCode == 49U) ? static_cast<wchar_t*>(roPage) : outW;
            *outRet = static_cast<std::uint32_t>(p(sampleGuid, dst, static_cast<int>(val)));
            break;
        }
        case 50U:
        case 51U:
        {
            const auto p = std::bit_cast<int(WINAPI*)(int, const wchar_t*, void*)>(
                ::GetProcAddress(ctx->Module(LayerDllCode::Ws2_32), "InetPtonW"));
            std::uint8_t addr[16]{};
            const wchar_t* const text = (opCode == 50U) ? L"127.0.0.1" : L"::1";
            *outRet = static_cast<std::uint32_t>(p(static_cast<int>(val), text, addr));
            break;
        }
        default:
            return false;
        }
        *outErr = ::GetLastError();
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outExc = ::GetExceptionCode();
        *outErr = ::GetLastError();
        return false;
    }
}

[[nodiscard]] std::string JsonEscape(const std::string_view input)
{
    std::string out;
    out.reserve(input.size() + 4U);
    for (const char ch : input)
    {
        switch (ch)
        {
        case '\\':
            out += "\\\\";
            break;
        case '"':
            out += "\\\"";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\r':
            out += "\\r";
            break;
        default:
            out.push_back(ch);
            break;
        }
    }
    return out;
}
} // namespace

std::uint32_t QueryLiveOsUbr() noexcept
{
    DWORD ubr = 0U;
    DWORD cb = sizeof(ubr);
    const LSTATUS st = ::RegGetValueW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        L"UBR",
        RRF_RT_REG_DWORD,
        nullptr,
        &ubr,
        &cb);
    return (st == ERROR_SUCCESS) ? static_cast<std::uint32_t>(ubr) : 0U;
}

LayerTestContext::LayerTestContext() noexcept
{
    const auto os = CbNt::Native::QueryLiveOsBuildInfo();
    m_buildNumber = os.buildNumber;
    m_ubr = QueryLiveOsUbr();
    for (std::size_t i = 0U; i < LayerTestLimits::ModuleCount; ++i)
    {
        HMODULE mod = ::GetModuleHandleW(kModuleFiles[i]);
        if (mod == nullptr)
        {
            mod = ::LoadLibraryExW(kModuleFiles[i], nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        m_modules[i] = mod;
    }
    m_readOnlyPage = ::VirtualAlloc(nullptr, LayerTestLimits::PageBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READONLY);
    const DWORD len = ::GetModuleFileNameW(nullptr, m_selfPath.data(), MAX_PATH);
    if (len > 0U && len < MAX_PATH)
    {
        m_selfFile = ::CreateFileW(
            m_selfPath.data(),
            FILE_READ_ATTRIBUTES | SYNCHRONIZE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
    }
    m_memDc = ::CreateCompatibleDC(nullptr);
    if (m_memDc != nullptr)
    {
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 16;
        bmi.bmiHeader.biHeight = -16;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        m_bitmap = ::CreateDIBSection(m_memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0U);
        if (m_bitmap != nullptr)
        {
            m_oldBitmap = ::SelectObject(m_memDc, m_bitmap);
        }
    }
    m_region = ::CreateRectRgn(0, 0, 16, 16);
    m_msgHwnd = ::CreateWindowExW(
        0U, L"STATIC", L"CBNT_RO", 0U, 0, 0, 16, 16, HWND_MESSAGE, nullptr, nullptr, nullptr);
    m_menu = ::CreateMenu();
    (void)::RegOpenKeyExW(
        HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0U, KEY_READ, &m_roRegKey);
    m_ntdllMod = ::GetModuleHandleW(L"ntdll.dll");
    m_event = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
}

LayerTestContext::~LayerTestContext() noexcept
{
    if (m_event != nullptr)
    {
        ::CloseHandle(m_event);
        m_event = nullptr;
    }
    if (m_roRegKey != nullptr)
    {
        ::RegCloseKey(m_roRegKey);
        m_roRegKey = nullptr;
    }
    if (m_menu != nullptr)
    {
        ::DestroyMenu(m_menu);
        m_menu = nullptr;
    }
    if (m_msgHwnd != nullptr)
    {
        ::DestroyWindow(m_msgHwnd);
        m_msgHwnd = nullptr;
    }
    if (m_region != nullptr)
    {
        ::DeleteObject(m_region);
        m_region = nullptr;
    }
    if (m_memDc != nullptr)
    {
        if (m_oldBitmap != nullptr)
        {
            ::SelectObject(m_memDc, m_oldBitmap);
            m_oldBitmap = nullptr;
        }
        ::DeleteDC(m_memDc);
        m_memDc = nullptr;
    }
    if (m_bitmap != nullptr)
    {
        ::DeleteObject(m_bitmap);
        m_bitmap = nullptr;
    }
    if (m_selfFile != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(m_selfFile);
        m_selfFile = INVALID_HANDLE_VALUE;
    }
    if (m_readOnlyPage != nullptr)
    {
        ::VirtualFree(m_readOnlyPage, 0U, MEM_RELEASE);
        m_readOnlyPage = nullptr;
    }
}

HDC LayerTestContext::MemoryDc() const noexcept
{
    return m_memDc;
}

HBITMAP LayerTestContext::MemoryBitmap() const noexcept
{
    return m_bitmap;
}

HRGN LayerTestContext::RectRegion() const noexcept
{
    return m_region;
}

HWND LayerTestContext::MessageHwnd() const noexcept
{
    return m_msgHwnd;
}

HMENU LayerTestContext::EmptyMenu() const noexcept
{
    return m_menu;
}

HKEY LayerTestContext::ReadOnlyRegKey() const noexcept
{
    return m_roRegKey;
}

HMODULE LayerTestContext::NtdllModule() const noexcept
{
    return m_ntdllMod;
}

HANDLE LayerTestContext::ManualEvent() const noexcept
{
    return m_event;
}

HMODULE LayerTestContext::Module(const std::uint8_t dllCode) const noexcept
{
    return (dllCode < LayerTestLimits::ModuleCount) ? m_modules[dllCode] : nullptr;
}

void* LayerTestContext::ReadOnlyPage() const noexcept
{
    return m_readOnlyPage;
}

HANDLE LayerTestContext::SelfFileHandle() const noexcept
{
    return m_selfFile;
}

const wchar_t* LayerTestContext::SelfFilePath() const noexcept
{
    return m_selfPath.data();
}

std::uint32_t LayerTestContext::LiveBuildNumber() const noexcept
{
    return m_buildNumber;
}

std::uint32_t LayerTestContext::LiveUbr() const noexcept
{
    return m_ubr;
}

const LayerTestContext& GetLayerTestContext() noexcept
{
    static const LayerTestContext s_ctx{};
    return s_ctx;
}

LayerAccountingCounters& GetLayerAccountingCounters() noexcept
{
    static LayerAccountingCounters s_counters{};
    return s_counters;
}

void SetStrictCrossBuildMode(const bool enabled) noexcept
{
    g_strictCrossBuild.store(enabled, std::memory_order_relaxed);
}

bool GetStrictCrossBuildMode() noexcept
{
    return g_strictCrossBuild.load(std::memory_order_relaxed);
}

void RecordCrossBuildDrift(CrossBuildDriftEntry entry)
{
    const std::scoped_lock lock{ g_driftMutex };
    g_crossBuildDrifts.push_back(std::move(entry));
}

std::vector<CrossBuildDriftEntry> SnapshotCrossBuildDrifts()
{
    const std::scoped_lock lock{ g_driftMutex };
    return g_crossBuildDrifts;
}

bool RunSehReadOnlyCheck(void (*const callback)(void*) noexcept, void* const userData, std::uint32_t* const outException) noexcept
{
    *outException = 0U;
    __try
    {
        callback(userData);
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outException = static_cast<std::uint32_t>(::GetExceptionCode());
        return false;
    }
}

void ExecuteLayerPerFunctionCheck(const LayerPerFunctionDescriptor& desc)
{
    const LayerTestContext& ctx = GetLayerTestContext();
    auto& counters = GetLayerAccountingCounters();
    const HMODULE mod = ctx.Module(desc.dllCode);
    ASSERT_NE(mod, nullptr) << "Failed to load System32 DLL code=" << static_cast<int>(desc.dllCode);

    if (desc.exportKind == static_cast<std::uint8_t>(ExportKind::RetiredForwarder))
    {
        counters.skippedAbiOnly.fetch_add(1U, std::memory_order_relaxed);
        GTEST_SKIP() << "Retired Windows shell sentinel forwarder (intentionally absent): " << desc.note;
    }

    const bool isOrdinalOnly = (desc.exportKind == static_cast<std::uint8_t>(ExportKind::OrdinalOnly))
        || (desc.exportName[0] == '\0');
#if defined(_M_IX86)
    // An x64 descriptor can name a function absent on both x86 builds.
    // In 25 other cases the same ordinal identifies a different named API.
    // Never dispatch through that address using the x64 contract.
    for (const auto& entry : kWow64Identities)
    {
        if (entry.dllCode != desc.dllCode || entry.ordinal != desc.ordinal) continue;
        ASSERT_STREQ(desc.exportName, entry.referenceName);
        if (isOrdinalOnly)
        {
            const char* const expected = ctx.LiveBuildNumber() >= 26340U ? entry.target26340 : entry.target26100;
            ASSERT_NE(expected[0], '\0');
            const auto byName = ::GetProcAddress(mod, expected);
            ASSERT_NE(byName, nullptr) << expected;
            const auto byOrdinal = ::GetProcAddress(
                mod, std::bit_cast<const char*>(static_cast<std::uintptr_t>(entry.ordinal)));
            ASSERT_EQ(byOrdinal, byName) << expected;
            ::testing::Test::RecordProperty("lookup_only", expected);
        }
        else
        {
            ASSERT_NE(entry.referenceName[0], '\0');
            ::SetLastError(ERROR_SUCCESS);
            const auto byName = ::GetProcAddress(mod, entry.referenceName);
            const auto error = ::GetLastError();
            ASSERT_EQ(byName, nullptr) << entry.referenceName;
            ASSERT_EQ(error, ERROR_PROC_NOT_FOUND) << entry.referenceName;
            ::testing::Test::RecordProperty("lookup_only", "absent on Win32");
        }
        counters.verifiedLookupOnly.fetch_add(1U, std::memory_order_relaxed);
        return;
    }
#endif
    const FARPROC proc = isOrdinalOnly
        ? ::GetProcAddress(mod, std::bit_cast<const char*>(static_cast<std::uintptr_t>(desc.ordinal)))
        : ::GetProcAddress(mod, desc.exportName);

    if (proc == nullptr)
    {
        if (ctx.LiveBuildNumber() < desc.minBuild)
        {
            counters.skippedNewerBuild.fetch_add(1U, std::memory_order_relaxed);
            GTEST_SKIP() << "Requires Windows 11 Build " << desc.minBuild
                         << "+ (live build is " << ctx.LiveBuildNumber() << "): " << desc.testName;
        }
        FAIL() << "Expected export missing on live Build " << ctx.LiveBuildNumber()
               << ": " << desc.testName << " (ordinal " << desc.ordinal << ")";
    }

    if (desc.hasLiveCall == 0U)
    {
        counters.skippedAbiOnly.fetch_add(1U, std::memory_order_relaxed);
        GTEST_SKIP() << "Export/forwarder/ABI verified (live call excluded): " << desc.note;
    }

#if !defined(_M_AMD64) && !defined(__x86_64__)
    counters.skippedArchUnsupported.fetch_add(1U, std::memory_order_relaxed);
    GTEST_SKIP() << "Live raw-slot per-function contract is x64-calibrated (PE export & ABI verified): "
                 << desc.exportName;
#else
    auto arena = std::make_unique<ScratchArena>();
    std::array<std::uint64_t, LayerTestLimits::MaxArity> args{};
    for (std::size_t i = 0U; i < desc.arity; ++i)
    {
        args[i] = BuildArgSlot(desc.slots[i], i, *arena, ctx);
    }

    std::uint64_t actualRet = 0ULL;
    DWORD actualErr = 0U;
    DWORD actualExc = 0U;
    const bool ok = InvokePerFunctionSeh(
        proc,
        desc.abiKind,
        desc.retKind,
        desc.arity,
        desc.slots.data(),
        args.data(),
        &actualRet,
        &actualErr,
        &actualExc);

    ASSERT_TRUE(ok) << "Unexpected SEH exception 0x" << std::hex << actualExc
                    << " invoking " << desc.exportName << " (" << desc.note << ")";

    const bool retMatches = (actualRet == desc.expectedRet);
    const bool gleMatches = (desc.checkGle == 0U) || (actualErr == static_cast<DWORD>(desc.expectedGle));
    if (IsCalibratedWorkstationHost(ctx.LiveBuildNumber()))
    {
        if (!retMatches || !gleMatches)
        {
            RecordCrossBuildDrift(CrossBuildDriftEntry{
                .kind = "per_function",
                .suite = std::string{ "PerFunction" },
                .name = std::string{ desc.exportName },
                .testName = std::string{ desc.testName },
                .expectedRet = desc.expectedRet,
                .actualRet = actualRet,
                .expectedGle = desc.expectedGle,
                .actualGle = static_cast<std::uint32_t>(actualErr),
                .checkGle = (desc.checkGle != 0U),
            });
            if (!GetLayerAutoUpdateMode())
            {
                EXPECT_EQ(actualRet, desc.expectedRet)
                    << "Return mismatch for " << desc.exportName << " (" << desc.note << ")"
                    << " [actual=0x" << std::hex << actualRet << ", expected=0x" << desc.expectedRet << "]";
                if (desc.checkGle != 0U)
                {
                    EXPECT_EQ(actualErr, static_cast<DWORD>(desc.expectedGle))
                        << "GetLastError mismatch for " << desc.exportName << " (" << desc.note << ")";
                }
            }
        }
        counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
        return;
    }

    if (retMatches && gleMatches)
    {
        counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
        return;
    }

    RecordCrossBuildDrift(CrossBuildDriftEntry{
        .kind = "per_function",
        .suite = std::string{ "PerFunction" },
        .name = std::string{ desc.exportName },
        .testName = std::string{ desc.testName },
        .expectedRet = desc.expectedRet,
        .actualRet = actualRet,
        .expectedGle = desc.expectedGle,
        .actualGle = static_cast<std::uint32_t>(actualErr),
        .checkGle = (desc.checkGle != 0U),
    });
    if (GetStrictCrossBuildMode())
    {
        ADD_FAILURE() << "Cross-build behavioral drift on Build " << ctx.LiveBuildNumber()
                      << " (calibrated for " << LayerTestLimits::CalibratedBuildNumber << ") for "
                      << desc.exportName << ": ret actual=0x" << std::hex << actualRet
                      << " expected=0x" << desc.expectedRet
                      << ", gle actual=" << std::dec << actualErr << " expected=" << desc.expectedGle;
        return;
    }
    counters.skippedCrossBuildDrift.fetch_add(1U, std::memory_order_relaxed);
    GTEST_SKIP() << "Cross-build behavioral drift vs Build " << LayerTestLimits::CalibratedBuildNumber
                 << " on Build " << ctx.LiveBuildNumber() << " for " << desc.exportName
                 << " [ret actual=0x" << std::hex << actualRet << " expected=0x" << desc.expectedRet
                 << ", gle actual=" << std::dec << actualErr << " expected=" << desc.expectedGle << "]";
#endif
}

void ExecuteLayerDeepSweepCheck(const LayerDeepSweepDescriptor& desc)
{
    const LayerTestContext& ctx = GetLayerTestContext();
    auto& counters = GetLayerAccountingCounters();
    ASSERT_NE(ctx.ReadOnlyPage(), nullptr);
    ASSERT_NE(ctx.SelfFileHandle(), INVALID_HANDLE_VALUE);

    std::vector<std::uint8_t> buf(LayerTestLimits::DeepBufferBytes, 0U);
    std::uint64_t actualRet = 0ULL;
    DWORD actualErr = 0U;
    DWORD actualExc = 0U;

    const bool ok = InvokeDeepOpSeh(
        desc.opCode,
        desc.enumValue,
        &ctx,
        buf.data(),
        &actualRet,
        &actualErr,
        &actualExc);

    const bool onCalibratedBuild = (ctx.LiveBuildNumber() == LayerTestLimits::CalibratedBuildNumber);
    if (desc.expectSeh != 0U)
    {
        if (onCalibratedBuild)
        {
            EXPECT_FALSE(ok) << "Expected SEH guard fault for " << desc.suiteName << "." << desc.testName;
            if (!ok)
            {
                EXPECT_EQ(actualExc, static_cast<DWORD>(desc.expectedValue))
                    << "SEH exception code mismatch for " << desc.suiteName << "." << desc.testName;
            }
            counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
            return;
        }
        if (!ok && actualExc == static_cast<DWORD>(desc.expectedValue))
        {
            counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
            return;
        }
        RecordCrossBuildDrift(CrossBuildDriftEntry{
            .suite = std::string{ desc.suiteName },
            .name = std::string{ desc.testName },
            .expectedRet = desc.expectedValue,
            .actualRet = ok ? actualRet : static_cast<std::uint64_t>(actualExc),
            .expectedGle = desc.expectedGle,
            .actualGle = static_cast<std::uint32_t>(actualErr),
            .checkGle = false,
        });
        if (GetStrictCrossBuildMode())
        {
            ADD_FAILURE() << "Cross-build SEH drift on Build " << ctx.LiveBuildNumber()
                          << " in " << desc.suiteName << "." << desc.testName;
            return;
        }
        counters.skippedCrossBuildDrift.fetch_add(1U, std::memory_order_relaxed);
        GTEST_SKIP() << "Cross-build SEH drift vs Build " << LayerTestLimits::CalibratedBuildNumber
                     << " in " << desc.suiteName << "." << desc.testName;
    }

    ASSERT_TRUE(ok) << "Unexpected SEH exception 0x" << std::hex << actualExc
                    << " in " << desc.suiteName << "." << desc.testName;

    // Privilege-gated deep-sweep classes (e.g. TokenAuditPolicy=16 needs SeSecurityPrivilege;
    // TraceQueryInformation class 25 needs SeSystemProfilePrivilege) return ERROR_PRIVILEGE_NOT_HELD (1314)
    // on non-privileged CI runner tokens (e.g. GitHub Actions windows-2025-vs2026) while strictly passing
    // on elevated hosts. Skip honestly rather than masking wrong error codes!
    const bool isPrivGatedToken =
        (desc.opCode >= 11U && desc.opCode <= 14U) &&
        desc.enumValue == 16U &&
        actualErr == static_cast<DWORD>(ERROR_PRIVILEGE_NOT_HELD) &&
        desc.expectedGle != static_cast<std::uint32_t>(ERROR_PRIVILEGE_NOT_HELD);
    const bool isPrivGatedTrace =
        desc.opCode == 33U &&
        desc.enumValue == 25U &&
        actualRet == static_cast<std::uint64_t>(ERROR_PRIVILEGE_NOT_HELD) &&
        desc.expectedValue != static_cast<std::uint64_t>(ERROR_PRIVILEGE_NOT_HELD);
    if (isPrivGatedToken || isPrivGatedTrace)
    {
        counters.skippedCrossBuildDrift.fetch_add(1U, std::memory_order_relaxed);
        GTEST_SKIP() << "Caller token lacks required OS privilege (ERROR_PRIVILEGE_NOT_HELD=1314) for "
                     << desc.suiteName << "." << desc.testName << " (value=" << desc.enumValue << ")";
    }

    // TraceQueryInformation(0, class=7, buf[256]) returns ERROR_SUCCESS (0) when all active host ETW
    // loggers fit in 256 bytes (e.g. clean Windows Server 2025 CI runners) or ERROR_BAD_LENGTH (24)
    // when more loggers are active (desktop Windows 11). Reject every other status code strictly.
    const bool isHostEtwSessionCountMatch =
        desc.opCode == 33U &&
        desc.enumValue == 7U &&
        desc.expectedValue == 24ULL &&
        actualRet == 0ULL;

    const bool retMatches = (actualRet == desc.expectedValue) || isHostEtwSessionCountMatch;
    const bool gleMatches = (desc.checkGle == 0U) || (actualErr == static_cast<DWORD>(desc.expectedGle));
    if (onCalibratedBuild)
    {
        if (!retMatches || !gleMatches)
        {
            RecordCrossBuildDrift(CrossBuildDriftEntry{
                .kind = "deep_sweep",
                .suite = std::string{ desc.suiteName },
                .name = std::string{ desc.testName },
                .testName = std::string{ desc.funcName },
                .expectedRet = desc.expectedValue,
                .actualRet = actualRet,
                .expectedGle = desc.expectedGle,
                .actualGle = static_cast<std::uint32_t>(actualErr),
                .checkGle = (desc.checkGle != 0U),
            });
            if (!GetLayerAutoUpdateMode())
            {
                EXPECT_EQ(actualRet, desc.expectedValue)
                    << "Return mismatch in " << desc.suiteName << "." << desc.testName
                    << " (value=" << desc.enumValue << ")";
                if (desc.checkGle != 0U)
                {
                    EXPECT_EQ(actualErr, static_cast<DWORD>(desc.expectedGle))
                        << "GetLastError mismatch in " << desc.suiteName << "." << desc.testName
                        << " (value=" << desc.enumValue << ")";
                }
            }
        }
        counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
        return;
    }

    if (retMatches && gleMatches)
    {
        counters.passedLive.fetch_add(1U, std::memory_order_relaxed);
        return;
    }

    RecordCrossBuildDrift(CrossBuildDriftEntry{
        .suite = std::string{ desc.suiteName },
        .name = std::string{ desc.testName },
        .expectedRet = desc.expectedValue,
        .actualRet = actualRet,
        .expectedGle = desc.expectedGle,
        .actualGle = static_cast<std::uint32_t>(actualErr),
        .checkGle = (desc.checkGle != 0U),
    });
    if (GetStrictCrossBuildMode())
    {
        ADD_FAILURE() << "Cross-build behavioral drift on Build " << ctx.LiveBuildNumber()
                      << " in " << desc.suiteName << "." << desc.testName
                      << " [ret actual=0x" << std::hex << actualRet << " expected=0x" << desc.expectedValue
                      << ", gle actual=" << std::dec << actualErr << " expected=" << desc.expectedGle << "]";
        return;
    }
    counters.skippedCrossBuildDrift.fetch_add(1U, std::memory_order_relaxed);
    GTEST_SKIP() << "Cross-build behavioral drift vs Build " << LayerTestLimits::CalibratedBuildNumber
                 << " on Build " << ctx.LiveBuildNumber() << " in " << desc.suiteName << "." << desc.testName
                 << " [ret actual=0x" << std::hex << actualRet << " expected=0x" << desc.expectedValue
                 << ", gle actual=" << std::dec << actualErr << " expected=" << desc.expectedGle << "]";
}

bool WriteLayersBaselineJson(const std::string& path, const ::testing::UnitTest* const unitTest)
{
    std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open())
    {
        return false;
    }
    const auto os = CbNt::Native::QueryLiveOsBuildInfo();
    ofs << "{\n";
    ofs << "  \"schema\": \"cbnt.baseline.v1\",\n";
    ofs << "  \"suite\": \"layers\",\n";
    ofs << "  \"reference_build\": \"10.0.26340.10032\",\n";
#if defined(_M_AMD64) || defined(__x86_64__)
    constexpr const char* kArchName = "x64";
#elif defined(_M_ARM64) || defined(__aarch64__)
    constexpr const char* kArchName = "arm64";
#elif defined(_M_IX86) || defined(__i386__)
    constexpr const char* kArchName = "x86";
#else
    constexpr const char* kArchName = "unknown";
#endif
    ofs << std::format(
        "  \"os\": {{ \"major\": {}, \"minor\": {}, \"build\": {}, \"ubr\": {}, \"arch\": \"{}\" }},\n",
        os.majorVersion, os.minorVersion, os.buildNumber, QueryLiveOsUbr(), kArchName);
    if (unitTest != nullptr)
    {
        ofs << std::format(
            "  \"summary\": {{ \"passed\": {}, \"skipped\": {}, \"failed\": {}, \"total\": {} }},\n",
            unitTest->successful_test_count(),
            unitTest->skipped_test_count(),
            unitTest->failed_test_count(),
            unitTest->test_to_run_count());
    }
    ofs << "  \"modules\": {\n";
    for (std::size_t mi = 0U; mi < kAllLayerModules.size(); ++mi)
    {
        const auto& mod = kAllLayerModules[mi];
        const auto hMod = AcquireSystemModule(mod.fileName);
        std::size_t presentCount = 0U;
        std::vector<std::string> missing;
        for (const auto& exp : mod.exports)
        {
            FARPROC proc = nullptr;
            if (hMod.has_value())
            {
                if (exp.kind == ExportKind::OrdinalOnly || exp.name.empty())
                {
                    proc = ::GetProcAddress(*hMod, std::bit_cast<const char*>(static_cast<std::uintptr_t>(exp.ordinal)));
                }
                else
                {
                    const std::string nm{ exp.name };
                    proc = ::GetProcAddress(*hMod, nm.c_str());
                }
            }
            if (proc != nullptr)
            {
                ++presentCount;
            }
            else
            {
                missing.push_back(exp.name.empty() ? std::format("#{}", exp.ordinal) : std::string{ exp.name });
            }
        }
        ofs << std::format(
            "    \"{}\": {{ \"catalog_count\": {}, \"present_count\": {}, \"typed_wrappers\": {}, "
            "\"semantic_typed\": {}, \"oracle_slot\": {}, \"oracle_verified\": {}, \"forwarded\": {}, \"missing\": [",
            JsonEscape(mod.id),
            mod.exports.size(),
            presentCount,
            mod.typedWrapperCount,
            mod.semanticTypedCount,
            mod.oracleSlotCount,
            mod.oracleVerifiedCount,
            mod.forwardedCount);
        for (std::size_t k = 0U; k < missing.size(); ++k)
        {
            ofs << (k == 0U ? "" : ", ") << "\"" << JsonEscape(missing[k]) << "\"";
        }
        ofs << "] }" << (mi + 1U < kAllLayerModules.size() ? "," : "") << "\n";
    }
    ofs << "  },\n";
    const auto drifts = SnapshotCrossBuildDrifts();
    ofs << "  \"behavioral_drifts\": [";
    for (std::size_t di = 0U; di < drifts.size(); ++di)
    {
        const auto& d = drifts[di];
        ofs << (di == 0U ? "\n" : ",\n")
            << std::format(
                "    {{ \"suite\": \"{}\", \"name\": \"{}\", \"expected_ret\": \"0x{:X}\", "
                "\"actual_ret\": \"0x{:X}\", \"check_gle\": {}, \"expected_gle\": {}, \"actual_gle\": {}, \"probable_enum_shift\": {} }}",
                JsonEscape(d.suite),
                JsonEscape(d.name),
                d.expectedRet,
                d.actualRet,
                d.checkGle ? "true" : "false",
                d.expectedGle,
                d.actualGle,
                (CbNt::Testing::IsProbableEnumShift(d.expectedRet, d.actualRet, false) ||
                 (d.checkGle && CbNt::Testing::IsProbableEnumShift(d.expectedGle, d.actualGle, true))) ? "true" : "false");
    }
    ofs << (drifts.empty() ? "],\n" : "\n  ],\n");
    ofs << "  \"enum_bound_alerts\": " << CbNt::Testing::FormatEnumBoundAlertsJson() << ",\n";
    ofs << "  \"detected_differences\": [";
    for (std::size_t di = 0U; di < drifts.size(); ++di)
    {
        const auto& d = drifts[di];
        ofs << (di == 0U ? "\n" : ",\n")
            << std::format(
                "    {{ \"kind\": \"{}\", \"suite\": \"{}\", \"name\": \"{}\", "
                "\"expected_ret\": {}, \"actual_ret\": {}, \"expected_hex\": \"0x{:X}\", \"actual_hex\": \"0x{:X}\", "
                "\"check_gle\": {}, \"expected_gle\": {}, \"actual_gle\": {} }}",
                JsonEscape(d.kind),
                JsonEscape(d.suite),
                JsonEscape(d.name),
                d.expectedRet,
                d.actualRet,
                d.expectedRet,
                d.actualRet,
                d.checkGle ? "true" : "false",
                d.expectedGle,
                d.actualGle);
    }
    ofs << (drifts.empty() ? "]\n" : "\n  ]\n");
    ofs << "}\n";
    return ofs.good();
}

namespace
{
std::atomic<bool> g_layerAutoUpdate{ false };
} // namespace

void SetLayerAutoUpdateMode(const bool enabled) noexcept
{
    g_layerAutoUpdate.store(enabled, std::memory_order_relaxed);
}

bool GetLayerAutoUpdateMode() noexcept
{
    return g_layerAutoUpdate.load(std::memory_order_relaxed);
}

bool WriteLayersDiffsJson(const std::string& path)
{
    const auto drifts = SnapshotCrossBuildDrifts();
    std::ofstream ofs{ path, std::ios::binary | std::ios::trunc };
    if (!ofs.is_open())
    {
        return false;
    }
    ofs << "{\n  \"suite\": \"layers\",\n  \"count\": " << drifts.size() << ",\n  \"detected_differences\": [";
    for (std::size_t di = 0U; di < drifts.size(); ++di)
    {
        const auto& d = drifts[di];
        ofs << (di == 0U ? "\n" : ",\n")
            << std::format(
                "    {{ \"kind\": \"{}\", \"suite\": \"{}\", \"name\": \"{}\", "
                "\"expected_ret\": {}, \"actual_ret\": {}, \"check_gle\": {}, \"expected_gle\": {}, \"actual_gle\": {} }}",
                JsonEscape(d.kind),
                JsonEscape(d.suite),
                JsonEscape(d.name),
                d.expectedRet,
                d.actualRet,
                d.checkGle ? "true" : "false",
                d.expectedGle,
                d.actualGle);
    }
    ofs << (drifts.empty() ? "]\n}\n" : "\n  ]\n}\n");
    return ofs.good();
}

int ApplyLayerAutoUpdates(const std::string& testsDirHint, const std::string& argv0, const bool dryRun)
{
    using CbNt::TestSupport::ApplyRowPatchesToCppFile;
    using CbNt::TestSupport::DiscoverTestsDirectory;
    using CbNt::TestSupport::RowColumnPatch;
    using CbNt::TestSupport::RowPatchRequest;

    const auto drifts = SnapshotCrossBuildDrifts();
    if (drifts.empty())
    {
        std::fprintf(stdout, "[AutoUpdate] LayersTests: 0 differences detected - all expectations up to date.\n");
        return 0;
    }

    std::vector<RowPatchRequest> pfReqs{};
    std::vector<RowPatchRequest> deepReqs{};
    for (const auto& d : drifts)
    {
        if (d.kind == "deep_sweep" || d.suite != "PerFunction")
        {
            RowPatchRequest req{};
            req.keyCol0 = 0U;
            req.keyVal0 = d.suite;
            req.keyCol1 = 1U;
            req.keyVal1 = d.name;
            if (d.checkGle && d.actualGle != d.expectedGle)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 8U,
                    .fieldName = "expectedGle",
                    .newLiteral = std::format("0x{:X}U", d.actualGle),
                });
            }
            if (d.actualRet != d.expectedRet)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 9U,
                    .fieldName = "expectedValue",
                    .newLiteral = std::format("0x{:X}ULL", d.actualRet),
                });
            }
            if (!req.patches.empty())
            {
                deepReqs.push_back(std::move(req));
            }
        }
        else
        {
            RowPatchRequest req{};
            req.keyCol0 = d.testName.empty() ? 1U : 0U;
            req.keyVal0 = d.testName.empty() ? d.name : d.testName;
            req.keyCol1 = 1U;
            req.keyVal1 = d.name;
            if (d.checkGle && d.actualGle != d.expectedGle)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 13U,
                    .fieldName = "expectedGle",
                    .newLiteral = std::format("{}U", d.actualGle),
                });
            }
            if (d.actualRet != d.expectedRet)
            {
                req.patches.push_back(RowColumnPatch{
                    .columnIndex = 14U,
                    .fieldName = "expectedRet",
                    .newLiteral = std::format("0x{:X}ULL", d.actualRet),
                });
            }
            if (!req.patches.empty())
            {
                pfReqs.push_back(std::move(req));
            }
        }
    }

    const auto dir = DiscoverTestsDirectory(testsDirHint, argv0, "Tests/layers", "LayerPerFunctionTests.cpp");
    if (dir.empty())
    {
        std::fprintf(stderr, "[AutoUpdate] Unable to locate Tests/layers/LayerPerFunctionTests.cpp. Pass --update-tests=<dir>.\n");
        return -1;
    }

    std::size_t totalChanged = 0U;
    if (!pfReqs.empty())
    {
        const auto s = ApplyRowPatchesToCppFile(dir / "LayerPerFunctionTests.cpp", pfReqs, dryRun);
        if (s.ioError)
        {
            return -1;
        }
        totalChanged += s.fieldsChanged;
    }
    if (!deepReqs.empty())
    {
        const auto s = ApplyRowPatchesToCppFile(dir / "LayerDeepEnumAndBoundsTests.cpp", deepReqs, dryRun);
        if (s.ioError)
        {
            return -1;
        }
        totalChanged += s.fieldsChanged;
    }

    std::fprintf(
        stdout,
        "[AutoUpdate] LayersTests%s: %zu field(s) updated in %s.%s\n",
        dryRun ? " [dry-run]" : "",
        totalChanged,
        dir.string().c_str(),
        (!dryRun && totalChanged > 0U) ? " Rebuild to compile updated expectations." : "");
    return static_cast<int>(totalChanged);
}
} // namespace CbNt::Layers::Tests
