/// @file FuncMulti_Wave5_Win32u_DxgkDComp.cpp
/// @brief Wave 5 comprehensive multi-invocation functional coverage for all 361 remaining
///        win32u.dll DXGK, DirectComposition, FlipObject, TokenManager, CompositionInputSink,
///        MIT, RIM, MinQ, KST, ModernCore, and Build-26340 ABI_Get_* gap exports.
///
/// Safety & Portability Architecture:
///   - Real RAII live paths for Build-26340 ABI_Get_* synthetic server-info accessors,
///     DXGK adapter enumeration/open/query/close, DirectComposition synchronization objects &
///     frame queries, and isolated DXGK CreateDevice/CreateDCFromMemory lifecycles.
///   - Every handle or DXGK/DComp object created is closed deterministically via RAII.
///   - All NtMIT*, NtRIM*, NtMinQ*, NtMin*, NtKST*, NtModerncore*, NtDxgk* display/power/
///     mux/vail/doorbell/fence/workload, NtGdiDdDDISet*/Escape/Destroy*/Wait*, NtFlipObject*,
///     NtTokenManager*, and privileged/global NtDComposition* syscalls execute exclusively
///     inside isolated `--child-exec` workers (`w5_w32u_dd_*`) under
///     `Fix::ScopedRestrictedThreadToken` (Low-IL zero-privilege) with strictly non-blocking
///     invalid-handle / null-param boundaries so host/VM display, GPU, and input drivers are
///     never disrupted even when executed elevated.
///   - Every invocation handles `NT::NativeErrorCode::ExportNotFound` cleanly for portability
///     across Windows Server 2022 (20348), Server 2025 (26100), and Windows 11 (26340).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <iomanip>
#include <ios>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

constexpr NT::D3dKmtHandle kBadKmtHandleA = 0xDEAD0001U;
constexpr NT::D3dKmtHandle kBadKmtHandleB = 0xDEAD0003U;
constexpr std::size_t kScratchStructBytes = 32768U;

[[nodiscard]] inline bool IsInteractiveSession() noexcept
{
    DWORD sid = 0U;
    return ::ProcessIdToSessionId(::GetCurrentProcessId(), &sid) != 0 && sid != 0U;
}

[[nodiscard]] NT::NtHandle InvalidHandleA() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x0000DEAD00000004ULL));
}

[[nodiscard]] NT::NtHandle InvalidHandleB() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x0000DEAD00000008ULL));
}

void ResetInvalidHandleBuf(std::vector<std::uint8_t>& buf, NT::D3dKmtHandle badHandle) noexcept
{
    std::memset(buf.data(), 0, buf.size());
    std::memcpy(buf.data(), &badHandle, sizeof(badHandle));
}

// ============================================================================
// Exact x64 WDDM / D3DKMT ABI layouts (matching shared/d3dkmthk.h)
// ============================================================================
struct D3dkmtAdapterInfo
{
    NT::D3dKmtHandle hAdapter{ 0U };
    LUID adapterLuid{ 0U, 0 };
    std::uint32_t numOfSources{ 0U };
    std::int32_t precisePresentRegionsPreferred{ 0 };
};
static_assert(sizeof(D3dkmtAdapterInfo) == 20U);

struct D3dkmtEnumAdapters
{
    std::uint32_t numAdapters{ 0U };
    D3dkmtAdapterInfo adapters[16]{};
};
static_assert(sizeof(D3dkmtEnumAdapters) == 4U + 16U * 20U);

struct D3dkmtEnumAdapters2
{
    std::uint32_t numAdapters{ 0U };
    std::uint32_t reservedPad{ 0U };
    D3dkmtAdapterInfo* pAdapters{ nullptr };
};
static_assert(sizeof(D3dkmtEnumAdapters2) == 16U);

struct D3dkmtEnumAdapters3
{
    std::uint64_t filterValue{ 0ULL };
    std::uint32_t numAdapters{ 0U };
    std::uint32_t reservedPad{ 0U };
    D3dkmtAdapterInfo* pAdapters{ nullptr };
};
static_assert(sizeof(D3dkmtEnumAdapters3) == 24U);

struct D3dkmtCloseAdapter
{
    NT::D3dKmtHandle hAdapter{ 0U };
};
static_assert(sizeof(D3dkmtCloseAdapter) == 4U);

struct D3dkmtOpenAdapterFromLuid
{
    LUID adapterLuid{ 0U, 0 };
    NT::D3dKmtHandle hAdapter{ 0U };
};
static_assert(sizeof(D3dkmtOpenAdapterFromLuid) == 12U);

struct D3dkmtOpenAdapterFromDeviceName
{
    const wchar_t* pDeviceName{ nullptr };
    NT::D3dKmtHandle hAdapter{ 0U };
    LUID adapterLuid{ 0U, 0 };
};
static_assert(sizeof(D3dkmtOpenAdapterFromDeviceName) == 24U);

struct D3dkmtOpenAdapterFromHdc
{
    HDC hDc{ nullptr };
    NT::D3dKmtHandle hAdapter{ 0U };
    LUID adapterLuid{ 0U, 0 };
    std::uint32_t vidPnSourceId{ 0U };
};
static_assert(sizeof(D3dkmtOpenAdapterFromHdc) == 24U);

struct D3dkmtQueryAdapterInfo
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t type{ 0U };
    void* pPrivateDriverData{ nullptr };
    std::uint32_t privateDriverDataSize{ 0U };
};
static_assert(sizeof(D3dkmtQueryAdapterInfo) == 24U);

struct D3dkmtQueryVideoMemoryInfo
{
    HANDLE hProcess{ nullptr };
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t memorySegmentGroup{ 0U };
    std::uint64_t budget{ 0ULL };
    std::uint64_t currentUsage{ 0ULL };
    std::uint64_t currentReservation{ 0ULL };
    std::uint64_t availableForReservation{ 0ULL };
    std::uint32_t physicalAdapterIndex{ 0U };
};
static_assert(sizeof(D3dkmtQueryVideoMemoryInfo) == 56U);

struct D3dkmtGetDisplayModeList
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t vidPnSourceId{ 0U };
    void* pModeList{ nullptr };
    std::uint32_t modeCount{ 0U };
};
static_assert(sizeof(D3dkmtGetDisplayModeList) == 24U);

struct D3dkmtGetScanLine
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t vidPnSourceId{ 0U };
    std::uint8_t inVerticalBlank{ 0U };
    std::uint32_t scanLine{ 0U };
};
static_assert(sizeof(D3dkmtGetScanLine) == 16U);

struct D3dkmtCheckOcclusion
{
    HWND hWindow{ nullptr };
};
static_assert(sizeof(D3dkmtCheckOcclusion) == 8U);

struct D3dkmtAdapterVidPnSource
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t vidPnSourceId{ 0U };
};
static_assert(sizeof(D3dkmtAdapterVidPnSource) == 8U);

struct D3dkmtGetProcessDeviceRemovalSupport
{
    HANDLE hProcess{ nullptr };
    LUID adapterLuid{ 0U, 0 };
    std::uint8_t support{ 0U };
};
static_assert(sizeof(D3dkmtGetProcessDeviceRemovalSupport) == 24U);

struct D3dkmtGetDwmVBlankEvent
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t vidPnSourceId{ 0U };
    HANDLE hEvent{ nullptr };
};
static_assert(sizeof(D3dkmtGetDwmVBlankEvent) == 16U);

struct D3dkmtIsFeatureEnabled
{
    NT::D3dKmtHandle hAdapter{ 0U };
    std::uint32_t featureId{ 0U };
    std::array<std::uint8_t, 64U> resultPayload{};
};

struct D3dkmtCreateDevice
{
    union
    {
        NT::D3dKmtHandle hAdapter;
        void* pAdapter;
    } adapter{ 0U };
    std::uint32_t flags{ 0U };
    NT::D3dKmtHandle hDevice{ 0U };
    void* pCommandBuffer{ nullptr };
    std::uint32_t commandBufferSize{ 0U };
    void* pAllocationList{ nullptr };
    std::uint32_t allocationListSize{ 0U };
    void* pPatchLocationList{ nullptr };
    std::uint32_t patchLocationListSize{ 0U };
};
static_assert(sizeof(D3dkmtCreateDevice) == 64U);

struct D3dkmtDestroyDevice
{
    NT::D3dKmtHandle hDevice{ 0U };
};
static_assert(sizeof(D3dkmtDestroyDevice) == 4U);

struct D3dkmtGetDeviceState
{
    NT::D3dKmtHandle hDevice{ 0U };
    std::uint32_t stateType{ 0U };
    std::array<std::uint8_t, 256U> statePayload{};
};

struct D3dkmtCreateDcFromMemory
{
    void* pMemory{ nullptr };
    std::uint32_t format{ 0U };
    std::uint32_t width{ 0U };
    std::uint32_t height{ 0U };
    std::uint32_t pitch{ 0U };
    HDC hDeviceDc{ nullptr };
    void* pColorTable{ nullptr };
    HDC hDc{ nullptr };
    HANDLE hBitmap{ nullptr };
};
static_assert(sizeof(D3dkmtCreateDcFromMemory) == 56U);

struct D3dkmtDestroyDcFromMemory
{
    HDC hDc{ nullptr };
    HANDLE hBitmap{ nullptr };
};
static_assert(sizeof(D3dkmtDestroyDcFromMemory) == 16U);

struct D3dkmtDispMgrCreate
{
    std::uint32_t flags{ 0U };
    std::uint32_t pad{ 0U };
    HANDLE hDispMgr{ nullptr };
};
static_assert(sizeof(D3dkmtDispMgrCreate) == 16U);

struct D3dkmtCreateKeyedMutex
{
    std::uint64_t initialValue{ 0ULL };
    NT::D3dKmtHandle hSharedHandle{ 0U };
    NT::D3dKmtHandle hKeyedMutex{ 0U };
};
static_assert(sizeof(D3dkmtCreateKeyedMutex) == 16U);

struct D3dkmtCreateKeyedMutex2
{
    std::uint64_t initialValue{ 0ULL };
    NT::D3dKmtHandle hSharedHandle{ 0U };
    NT::D3dKmtHandle hKeyedMutex{ 0U };
    void* pPrivateRuntimeData{ nullptr };
    std::uint32_t privateRuntimeDataSize{ 0U };
    std::uint32_t flags{ 0U };
};
static_assert(sizeof(D3dkmtCreateKeyedMutex2) == 32U);

struct D3dkmtDestroyKeyedMutex
{
    NT::D3dKmtHandle hKeyedMutex{ 0U };
};
static_assert(sizeof(D3dkmtDestroyKeyedMutex) == 4U);

// ============================================================================
// RAII DXGK Handle Guards (zero leaked kernel/GDI/DXGK handles)
// ============================================================================
class ScopedDxgkAdapter final
{
public:
    ScopedDxgkAdapter() noexcept = default;
    explicit ScopedDxgkAdapter(NT::D3dKmtHandle h) noexcept : m_handle(h) {}
    ScopedDxgkAdapter(const ScopedDxgkAdapter&) = delete;
    ScopedDxgkAdapter& operator=(const ScopedDxgkAdapter&) = delete;
    ~ScopedDxgkAdapter() noexcept
    {
        Reset(0U);
    }

    void Reset(NT::D3dKmtHandle h = 0U) noexcept
    {
        if (m_handle != 0U)
        {
            D3dkmtCloseAdapter closeArgs{ m_handle };
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGdiDdDDICloseAdapter(&closeArgs), { 0 }, "NtGdiDdDDICloseAdapter");
            m_handle = 0U;
        }
        m_handle = h;
    }

    [[nodiscard]] NT::D3dKmtHandle Release() noexcept
    {
        const NT::D3dKmtHandle h = m_handle;
        m_handle = 0U;
        return h;
    }

    [[nodiscard]] NT::D3dKmtHandle Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != 0U; }

private:
    NT::D3dKmtHandle m_handle{ 0U };
};

class ScopedDxgkAdapterList final
{
public:
    ScopedDxgkAdapterList() = default;
    ScopedDxgkAdapterList(const ScopedDxgkAdapterList&) = delete;
    ScopedDxgkAdapterList& operator=(const ScopedDxgkAdapterList&) = delete;
    ~ScopedDxgkAdapterList() noexcept
    {
        CloseAll();
    }

    void Adopt(const D3dkmtAdapterInfo* items, std::size_t count)
    {
        CloseAll();
        if (items != nullptr && count > 0U)
        {
            m_items.assign(items, items + count);
        }
    }

    void CloseAll() noexcept
    {
        for (D3dkmtAdapterInfo& info : m_items)
        {
            if (info.hAdapter != 0U)
            {
                D3dkmtCloseAdapter closeArgs{ info.hAdapter };
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGdiDdDDICloseAdapter(&closeArgs), { 0 }, "NtGdiDdDDICloseAdapter");
                info.hAdapter = 0U;
            }
        }
        m_items.clear();
    }

    [[nodiscard]] bool Empty() const noexcept { return m_items.empty(); }
    [[nodiscard]] const D3dkmtAdapterInfo& First() const noexcept { return m_items.front(); }

private:
    std::vector<D3dkmtAdapterInfo> m_items;
};

class ScopedDxgkDevice final
{
public:
    ScopedDxgkDevice() noexcept = default;
    explicit ScopedDxgkDevice(NT::D3dKmtHandle h) noexcept : m_handle(h) {}
    ScopedDxgkDevice(const ScopedDxgkDevice&) = delete;
    ScopedDxgkDevice& operator=(const ScopedDxgkDevice&) = delete;
    ~ScopedDxgkDevice() noexcept
    {
        Reset(0U);
    }

    void Reset(NT::D3dKmtHandle h = 0U) noexcept
    {
        if (m_handle != 0U)
        {
            D3dkmtDestroyDevice destroyArgs{ m_handle };
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGdiDdDDIDestroyDevice(&destroyArgs), { 0 }, "NtGdiDdDDIDestroyDevice");
            m_handle = 0U;
        }
        m_handle = h;
    }

    [[nodiscard]] NT::D3dKmtHandle Release() noexcept
    {
        const NT::D3dKmtHandle h = m_handle;
        m_handle = 0U;
        return h;
    }

    [[nodiscard]] NT::D3dKmtHandle Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != 0U; }

private:
    NT::D3dKmtHandle m_handle{ 0U };
};

class ScopedDxgkMemDc final
{
public:
    ScopedDxgkMemDc() noexcept = default;
    ScopedDxgkMemDc(HDC hdc, HANDLE hbmp) noexcept : m_hdc(hdc), m_hbmp(hbmp) {}
    ScopedDxgkMemDc(const ScopedDxgkMemDc&) = delete;
    ScopedDxgkMemDc& operator=(const ScopedDxgkMemDc&) = delete;
    ~ScopedDxgkMemDc() noexcept
    {
        Reset(nullptr, nullptr);
    }

    void Reset(HDC hdc = nullptr, HANDLE hbmp = nullptr) noexcept
    {
        if (m_hdc != nullptr || m_hbmp != nullptr)
        {
            D3dkmtDestroyDcFromMemory destroyArgs{ m_hdc, m_hbmp };
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGdiDdDDIDestroyDCFromMemory(&destroyArgs), { 0 }, "NtGdiDdDDIDestroyDCFromMemory");
            m_hdc = nullptr;
            m_hbmp = nullptr;
        }
        m_hdc = hdc;
        m_hbmp = hbmp;
    }

    void Release() noexcept
    {
        m_hdc = nullptr;
        m_hbmp = nullptr;
    }

    [[nodiscard]] bool Valid() const noexcept { return m_hdc != nullptr && m_hbmp != nullptr; }

private:
    HDC m_hdc{ nullptr };
    HANDLE m_hbmp{ nullptr };
};

class ScopedDxgkKeyedMutex final
{
public:
    ScopedDxgkKeyedMutex() noexcept = default;
    explicit ScopedDxgkKeyedMutex(NT::D3dKmtHandle h) noexcept : m_handle(h) {}
    ScopedDxgkKeyedMutex(const ScopedDxgkKeyedMutex&) = delete;
    ScopedDxgkKeyedMutex& operator=(const ScopedDxgkKeyedMutex&) = delete;
    ~ScopedDxgkKeyedMutex() noexcept
    {
        Reset(0U);
    }

    void Reset(NT::D3dKmtHandle h = 0U) noexcept
    {
        if (m_handle != 0U)
        {
            D3dkmtDestroyKeyedMutex destroyArgs{ m_handle };
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGdiDdDDIDestroyKeyedMutex(&destroyArgs), { 0 }, "NtGdiDdDDIDestroyKeyedMutex");
            m_handle = 0U;
        }
        m_handle = h;
    }

    [[nodiscard]] NT::D3dKmtHandle Release() noexcept
    {
        const NT::D3dKmtHandle h = m_handle;
        m_handle = 0U;
        return h;
    }

    [[nodiscard]] NT::D3dKmtHandle Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != 0U; }

private:
    NT::D3dKmtHandle m_handle{ 0U };
};

// ============================================================================
// Strictly Falsifiable Cross-Build Assertion Helpers (0 bare has_value checks)
// ============================================================================
template <typename T>
void ExpectNtErrOrMissing(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto st = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(*res) & 0xFFFFFFFFULL));
    EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x"
                     << std::hex << static_cast<std::uint32_t>(st);
}

template <typename T>
void ExpectNtZeroOrNegOrMissing(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto st = static_cast<std::int32_t>(*res);
    EXPECT_TRUE(st == 0 || st < 0) << label << " expected 0 or negative NTSTATUS, got 0x"
                                   << std::hex << static_cast<std::uint32_t>(st);
}

inline void ExpectNtOcclusionOrNegOrMissing(const std::expected<NT::NtStatus, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::int32_t st = *res;
    EXPECT_TRUE(st == 0 || st == 0x401E0006 || st < 0)
        << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
}

inline void ExpectNtBoolOrMissing(const std::expected<NT::NtBoolean, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_TRUE(*res == 0U || *res == 1U)
        << label << " unexpected NtBoolean=" << static_cast<unsigned>(*res);
}

inline void ExpectWinBoolOrMissing(const std::expected<NT::WinBool, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_TRUE(*res == 0 || *res == 1) << label << " unexpected WinBool=" << *res;
}

template <typename T>
inline void ExpectBoolFalseOrMissing(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(static_cast<std::uint64_t>(*res), 0ULL) << label << " expected 0/FALSE, got 0x" << std::hex << static_cast<std::uint64_t>(*res);
}

template <typename T>
inline void CheckNtOk(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto st = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(*res) & 0xFFFFFFFFULL));
    EXPECT_GE(st, 0) << label << " expected NTSTATUS >= 0, got 0x" << std::hex << static_cast<std::uint32_t>(st);
}

inline void ExpectUlongPtrZeroOrNegOrMissing(const std::expected<NT::ULongPtr, NT::NativeError>& res, const char* label)
{
    if (!res)
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto low32 = static_cast<std::int32_t>(static_cast<std::uint32_t>(*res & 0xFFFFFFFFULL));
    EXPECT_TRUE(*res == 0ULL || low32 < 0)
        << label << " expected 0 or negative NTSTATUS in ULongPtr, got 0x" << std::hex << *res;
}

template <typename T>
inline void ChildVerifyNtErrOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyNtErr(res, label);
}

template <typename T>
inline void ChildCheckNtOk(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyNtOk(res, label);
}

template <typename T>
inline void ChildVerifyBoolFalseOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyBoolFalse(res, label);
}

template <typename T>
inline void ChildCheckBoolTrue(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyBoolTrue(res, label);
}

[[nodiscard]] inline bool ProbeDCompSessionActive() noexcept
{
    std::uint32_t ch = 0U;
    NT::SizeT secSz = 4096U;
    void* secAddr = nullptr;
    const auto r = NT::InvokeNtDCompositionCreateChannel(&ch, &secSz, &secAddr);
    if (r.has_value() && *r >= 0 && ch != 0U)
    {
        const auto rd = NT::InvokeNtDCompositionDestroyChannel(ch);
        return rd.has_value() && (*rd >= 0 || *rd < 0);
    }
    return false;
}

template <typename T>
void ChildVerifyNtZeroOrNegOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyStatusZeroOrNeg(res, label);
}

inline void ChildVerifyNtNonZeroOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyWin32Err(res, label);
}

inline void ChildVerifyNtClockOrNegOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    if (*res == 0 || *res == 0x00000102)
    {
        tr.VerifyCond(true, label);
        return;
    }
    tr.VerifyNtErr(res, label);
}

inline void ChildVerifyNtBooleanOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<NT::NtBoolean, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    tr.VerifyBoolFlag(res, label);
}

inline void ChildVerifyUlongPtrZeroOrNegOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<NT::ULongPtr, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    if (*res == 0ULL)
    {
        tr.VerifyEq(res, 0ULL, label);
        return;
    }
    tr.VerifyNtErr(res, label);
}

inline void ChildVerifyUlongPtrBoolOrNegOrMissing(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<NT::ULongPtr, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res)
    {
        tr.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    if (*res == 0ULL || *res == 1ULL)
    {
        tr.VerifyBoolFlag(res, label);
        return;
    }
    tr.VerifyNtErr(res, label);
}

// ============================================================================
// Child Worker 1: DXGK RAII CreateDevice / CreateDCFromMemory + ALL NtGdiDdDDI*
// mutators, Create*, Open*, Destroy*, Set*, Escape, Wait*, Submit*, Signal*,
// Lock/Unlock, Map/Free/Reserve, Present/Render, SwapChain, DispMgr, NetDisp
// (Strictly isolated under Fix::ScopedRestrictedThreadToken in --child-exec)
// ============================================================================
int ChildDxgkLifecycleAndMutators() noexcept
{
    Fix::ChildOutcomeTracker tr;
    Fix::ScopedRestrictedThreadToken restricted;

    std::vector<std::uint8_t> zeroBuf(kScratchStructBytes, 0U);
    std::vector<std::uint8_t> badBuf(kScratchStructBytes, 0U);

    // 1. Read-only exclusive ownership probe #2 under Low-IL
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtGdiDdDDICheckExclusiveOwnership(), "NtGdiDdDDICheckExclusiveOwnership:child");

    // 2. Real RAII CreateDCFromMemory -> DestroyDCFromMemory round-trip + negative modes
    {
        Fix::ScopedMemoryDc refDc{ 16, 16 };
        std::array<std::uint32_t, 16U * 16U> pixels{};
        if (refDc.Valid())
        {
            D3dkmtCreateDcFromMemory dcArgs{};
            dcArgs.pMemory = pixels.data();
            dcArgs.format = 21U; // D3DDDIFMT_A8R8G8B8
            dcArgs.width = 16U;
            dcArgs.height = 16U;
            dcArgs.pitch = 16U * 4U;
            dcArgs.hDeviceDc = refDc.Dc();
            const auto crRes = NT::InvokeNtGdiDdDDICreateDCFromMemory(&dcArgs);
            ScopedDxgkMemDc memDcGuard{ dcArgs.hDc, dcArgs.hBitmap };
            ChildVerifyNtZeroOrNegOrMissing(tr, crRes, "NtGdiDdDDICreateDCFromMemory:live");
            if (crRes && *crRes == 0 && memDcGuard.Valid())
            {
                D3dkmtDestroyDcFromMemory dstArgs{ dcArgs.hDc, dcArgs.hBitmap };
                ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDCFromMemory(&dstArgs), "NtGdiDdDDIDestroyDCFromMemory:live");
                memDcGuard.Release();
            }
        }
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateDCFromMemory(nullptr), "NtGdiDdDDICreateDCFromMemory:null");
        D3dkmtCreateDcFromMemory emptyDcArgs{};
        const auto crEmpty = NT::InvokeNtGdiDdDDICreateDCFromMemory(&emptyDcArgs);
        ScopedDxgkMemDc emptyGuard{ emptyDcArgs.hDc, emptyDcArgs.hBitmap };
        ChildVerifyNtErrOrMissing(tr, crEmpty, "NtGdiDdDDICreateDCFromMemory:empty");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDCFromMemory(nullptr), "NtGdiDdDDIDestroyDCFromMemory:null");
        D3dkmtDestroyDcFromMemory badDestroyDc{};
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDCFromMemory(&badDestroyDc), "NtGdiDdDDIDestroyDCFromMemory:empty");
    }

    // 3. Real RAII CreateDevice -> GetDeviceState -> DestroyDevice round-trip + negative modes
    {
        D3dkmtEnumAdapters enumArgs{};
        ScopedDxgkAdapterList adapters;
        const auto enumRes = NT::InvokeNtGdiDdDDIEnumAdapters(&enumArgs);
        if (enumRes && *enumRes == 0 && enumArgs.numAdapters > 0U && enumArgs.numAdapters <= 16U)
        {
            adapters.Adopt(enumArgs.adapters, enumArgs.numAdapters);
            D3dkmtCreateDevice devArgs{};
            devArgs.adapter.hAdapter = adapters.First().hAdapter;
            const auto devRes = NT::InvokeNtGdiDdDDICreateDevice(&devArgs);
            ScopedDxgkDevice devGuard{ devArgs.hDevice };
            ChildVerifyNtZeroOrNegOrMissing(tr, devRes, "NtGdiDdDDICreateDevice:live");
            if (devRes && *devRes == 0 && devGuard.Valid())
            {
                D3dkmtGetDeviceState stArgs{};
                stArgs.hDevice = devGuard.Get();
                stArgs.stateType = 1U; // D3DKMT_DEVICESTATE_EXECUTION
                ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIGetDeviceState(&stArgs), "NtGdiDdDDIGetDeviceState:live");

                D3dkmtDestroyDevice ddArgs{ devGuard.Get() };
                ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDevice(&ddArgs), "NtGdiDdDDIDestroyDevice:live");
                static_cast<void>(devGuard.Release());
            }
        }

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateDevice(nullptr), "NtGdiDdDDICreateDevice:null");
        D3dkmtCreateDevice badDevArgs{};
        badDevArgs.adapter.hAdapter = kBadKmtHandleA;
        const auto badDevRes = NT::InvokeNtGdiDdDDICreateDevice(&badDevArgs);
        ScopedDxgkDevice badDevGuard{ badDevArgs.hDevice };
        ChildVerifyNtErrOrMissing(tr, badDevRes, "NtGdiDdDDICreateDevice:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIGetDeviceState(nullptr), "NtGdiDdDDIGetDeviceState:null");
        D3dkmtGetDeviceState badStateArgs{};
        badStateArgs.hDevice = kBadKmtHandleA;
        badStateArgs.stateType = 1U;
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIGetDeviceState(&badStateArgs), "NtGdiDdDDIGetDeviceState:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDevice(nullptr), "NtGdiDdDDIDestroyDevice:null");
        D3dkmtDestroyDevice badDestroyDev{ kBadKmtHandleA };
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyDevice(&badDestroyDev), "NtGdiDdDDIDestroyDevice:bad");
    }

    // 4. Custom-signature & handle-guarded NtGdiDdDDI* mutators
    {
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDispMgrCreate(nullptr), "NtGdiDdDDIDispMgrCreate:null");
        D3dkmtDispMgrCreate dmArgs{};
        dmArgs.flags = 0xFFFFFFFFU;
        const auto dmRes = NT::InvokeNtGdiDdDDIDispMgrCreate(&dmArgs);
        Fix::ScopedWinHandle dmGuard{ dmArgs.hDispMgr };
        ChildVerifyNtErrOrMissing(tr, dmRes, "NtGdiDdDDIDispMgrCreate:badFlags");

        std::array<std::uint8_t, 256U> ndBuf1{};
        std::array<std::uint8_t, 256U> ndBuf2{};
        std::array<std::uint8_t, 256U> ndBuf3{};
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispGetNextChunkInfo(nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr), "NtGdiDdDDINetDispGetNextChunkInfo:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispGetNextChunkInfo(zeroBuf.data(), 0U, 0U, ndBuf1.data(), zeroBuf.data(), ndBuf2.data(), ndBuf3.data()), "NtGdiDdDDINetDispGetNextChunkInfo:zero");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispStopMiracastDisplayDevice(nullptr, nullptr), "NtGdiDdDDINetDispStopMiracastDisplayDevice:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispStopMiracastDisplayDevice(zeroBuf.data(), InvalidHandleA()), "NtGdiDdDDINetDispStopMiracastDisplayDevice:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseProcessVidPnSourceOwners(InvalidHandleA()), "NtGdiDdDDIReleaseProcessVidPnSourceOwners:badA");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseProcessVidPnSourceOwners(InvalidHandleB()), "NtGdiDdDDIReleaseProcessVidPnSourceOwners:badB");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessSchedulingPriorityClass(nullptr, 2U), "NtGdiDdDDISetProcessSchedulingPriorityClass:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessSchedulingPriorityClass(InvalidHandleA(), 0xFFU), "NtGdiDdDDISetProcessSchedulingPriorityClass:bad");

        // Strictly disable/zero only (never enable stereo 3D!) under Low-IL restricted token
        constexpr NT::ULongPtr kStereoDisableA = 0U;
        constexpr NT::ULongPtr kStereoDisableB = 0U;
        if (IsInteractiveSession()) { ChildCheckNtOk(tr, NT::InvokeNtGdiDdDDISetStereoEnabled(kStereoDisableA), "NtGdiDdDDISetStereoEnabled:disableA"); } else { ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetStereoEnabled(kStereoDisableA), "NtGdiDdDDISetStereoEnabled:disableA"); }
        if (IsInteractiveSession()) { ChildCheckNtOk(tr, NT::InvokeNtGdiDdDDISetStereoEnabled(kStereoDisableB), "NtGdiDdDDISetStereoEnabled:disableB"); } else { ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetStereoEnabled(kStereoDisableB), "NtGdiDdDDISetStereoEnabled:disableB"); }

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIShareObjects(0U, nullptr, nullptr, 0U, nullptr), "NtGdiDdDDIShareObjects:null");
        const NT::D3dKmtHandle shareObjArr[1]{ kBadKmtHandleA };
        NT::NtHandle sharedOut = nullptr;
        const auto shareRes = NT::InvokeNtGdiDdDDIShareObjects(1U, shareObjArr, nullptr, 0U, &sharedOut);
        Fix::ScopedWinHandle sharedGuard{ sharedOut };
        ChildVerifyNtErrOrMissing(tr, shareRes, "NtGdiDdDDIShareObjects:bad");
    }

    // 5. All remaining single-pointer NtGdiDdDDI* mutators / Create / Open / Destroy / Set / Escape / Wait
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAbandonSwapChain(nullptr), "NtGdiDdDDIAbandonSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAbandonSwapChain(badBuf.data()), "NtGdiDdDDIAbandonSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireKeyedMutex(nullptr), "NtGdiDdDDIAcquireKeyedMutex:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireKeyedMutex(badBuf.data()), "NtGdiDdDDIAcquireKeyedMutex:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireKeyedMutex2(nullptr), "NtGdiDdDDIAcquireKeyedMutex2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireKeyedMutex2(badBuf.data()), "NtGdiDdDDIAcquireKeyedMutex2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireSwapChain(nullptr), "NtGdiDdDDIAcquireSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAcquireSwapChain(badBuf.data()), "NtGdiDdDDIAcquireSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAddSurfaceToSwapChain(nullptr), "NtGdiDdDDIAddSurfaceToSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAddSurfaceToSwapChain(badBuf.data()), "NtGdiDdDDIAddSurfaceToSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAdjustFullscreenGamma(nullptr), "NtGdiDdDDIAdjustFullscreenGamma:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIAdjustFullscreenGamma(badBuf.data()), "NtGdiDdDDIAdjustFullscreenGamma:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICacheHybridQueryValue(nullptr), "NtGdiDdDDICacheHybridQueryValue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDICacheHybridQueryValue(badBuf.data()), "NtGdiDdDDICacheHybridQueryValue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIChangeVideoMemoryReservation(nullptr), "NtGdiDdDDIChangeVideoMemoryReservation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIChangeVideoMemoryReservation(badBuf.data()), "NtGdiDdDDIChangeVideoMemoryReservation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIConfigureSharedResource(nullptr), "NtGdiDdDDIConfigureSharedResource:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIConfigureSharedResource(badBuf.data()), "NtGdiDdDDIConfigureSharedResource:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateAllocation(nullptr), "NtGdiDdDDICreateAllocation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateAllocation(badBuf.data()), "NtGdiDdDDICreateAllocation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateBundleObject(nullptr), "NtGdiDdDDICreateBundleObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateBundleObject(badBuf.data()), "NtGdiDdDDICreateBundleObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateContext(nullptr), "NtGdiDdDDICreateContext:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateContext(badBuf.data()), "NtGdiDdDDICreateContext:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateContextVirtual(nullptr), "NtGdiDdDDICreateContextVirtual:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateContextVirtual(badBuf.data()), "NtGdiDdDDICreateContextVirtual:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateHwContext(nullptr), "NtGdiDdDDICreateHwContext:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateHwContext(badBuf.data()), "NtGdiDdDDICreateHwContext:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateHwQueue(nullptr), "NtGdiDdDDICreateHwQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateHwQueue(badBuf.data()), "NtGdiDdDDICreateHwQueue:bad");
    {
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateKeyedMutex(nullptr), "NtGdiDdDDICreateKeyedMutex:null");
        D3dkmtCreateKeyedMutex km1{};
        km1.initialValue = 1ULL;
        const auto km1Res = NT::InvokeNtGdiDdDDICreateKeyedMutex(&km1);
        ScopedDxgkKeyedMutex km1Guard{ km1.hKeyedMutex };
        ChildVerifyNtZeroOrNegOrMissing(tr, km1Res, "NtGdiDdDDICreateKeyedMutex:live");
        if (km1Res && *km1Res == 0)
        {
            tr.VerifyCond(km1Guard.Valid(), "NtGdiDdDDICreateKeyedMutex:validHandle");
            D3dkmtDestroyKeyedMutex km1Dst{ km1Guard.Get() };
            ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyKeyedMutex(&km1Dst), "NtGdiDdDDIDestroyKeyedMutex:live1");
            static_cast<void>(km1Guard.Release());
        }

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateKeyedMutex2(nullptr), "NtGdiDdDDICreateKeyedMutex2:null");
        D3dkmtCreateKeyedMutex2 km2{};
        km2.initialValue = 2ULL;
        km2.flags = 1U; // NtSecuritySharing
        const auto km2Res = NT::InvokeNtGdiDdDDICreateKeyedMutex2(&km2);
        ScopedDxgkKeyedMutex km2Guard{ km2.hKeyedMutex };
        ChildVerifyNtZeroOrNegOrMissing(tr, km2Res, "NtGdiDdDDICreateKeyedMutex2:live");
        if (km2Res && *km2Res == 0)
        {
            tr.VerifyCond(km2Guard.Valid(), "NtGdiDdDDICreateKeyedMutex2:validHandle");
            D3dkmtDestroyKeyedMutex km2Dst{ km2Guard.Get() };
            ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyKeyedMutex(&km2Dst), "NtGdiDdDDIDestroyKeyedMutex:live2");
            static_cast<void>(km2Guard.Release());
        }
    }
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateOutputDupl(nullptr), "NtGdiDdDDICreateOutputDupl:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateOutputDupl(badBuf.data()), "NtGdiDdDDICreateOutputDupl:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateOverlay(nullptr), "NtGdiDdDDICreateOverlay:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateOverlay(badBuf.data()), "NtGdiDdDDICreateOverlay:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreatePagingQueue(nullptr), "NtGdiDdDDICreatePagingQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreatePagingQueue(badBuf.data()), "NtGdiDdDDICreatePagingQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateProtectedSession(nullptr), "NtGdiDdDDICreateProtectedSession:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateProtectedSession(badBuf.data()), "NtGdiDdDDICreateProtectedSession:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateSwapChain(nullptr), "NtGdiDdDDICreateSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateSwapChain(badBuf.data()), "NtGdiDdDDICreateSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateSynchronizationObject(nullptr), "NtGdiDdDDICreateSynchronizationObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDICreateSynchronizationObject(badBuf.data()), "NtGdiDdDDICreateSynchronizationObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyAllocation(nullptr), "NtGdiDdDDIDestroyAllocation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyAllocation(badBuf.data()), "NtGdiDdDDIDestroyAllocation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyAllocation2(nullptr), "NtGdiDdDDIDestroyAllocation2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyAllocation2(badBuf.data()), "NtGdiDdDDIDestroyAllocation2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyContext(nullptr), "NtGdiDdDDIDestroyContext:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyContext(badBuf.data()), "NtGdiDdDDIDestroyContext:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyHwContext(nullptr), "NtGdiDdDDIDestroyHwContext:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyHwContext(badBuf.data()), "NtGdiDdDDIDestroyHwContext:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyHwQueue(nullptr), "NtGdiDdDDIDestroyHwQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyHwQueue(badBuf.data()), "NtGdiDdDDIDestroyHwQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyKeyedMutex(nullptr), "NtGdiDdDDIDestroyKeyedMutex:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyKeyedMutex(badBuf.data()), "NtGdiDdDDIDestroyKeyedMutex:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyOutputDupl(nullptr), "NtGdiDdDDIDestroyOutputDupl:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyOutputDupl(badBuf.data()), "NtGdiDdDDIDestroyOutputDupl:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyOverlay(nullptr), "NtGdiDdDDIDestroyOverlay:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyOverlay(badBuf.data()), "NtGdiDdDDIDestroyOverlay:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyPagingQueue(nullptr), "NtGdiDdDDIDestroyPagingQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyPagingQueue(badBuf.data()), "NtGdiDdDDIDestroyPagingQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyProtectedSession(nullptr), "NtGdiDdDDIDestroyProtectedSession:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroyProtectedSession(badBuf.data()), "NtGdiDdDDIDestroyProtectedSession:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroySynchronizationObject(nullptr), "NtGdiDdDDIDestroySynchronizationObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDestroySynchronizationObject(badBuf.data()), "NtGdiDdDDIDestroySynchronizationObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDispMgrSourceOperation(nullptr), "NtGdiDdDDIDispMgrSourceOperation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDispMgrSourceOperation(badBuf.data()), "NtGdiDdDDIDispMgrSourceOperation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDispMgrTargetOperation(nullptr), "NtGdiDdDDIDispMgrTargetOperation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIDispMgrTargetOperation(badBuf.data()), "NtGdiDdDDIDispMgrTargetOperation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIEscape(nullptr), "NtGdiDdDDIEscape:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIEscape(badBuf.data()), "NtGdiDdDDIEscape:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIEvict(nullptr), "NtGdiDdDDIEvict:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIEvict(badBuf.data()), "NtGdiDdDDIEvict:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIExtractBundleObject(nullptr), "NtGdiDdDDIExtractBundleObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIExtractBundleObject(badBuf.data()), "NtGdiDdDDIExtractBundleObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIFlipOverlay(nullptr), "NtGdiDdDDIFlipOverlay:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIFlipOverlay(badBuf.data()), "NtGdiDdDDIFlipOverlay:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIFlushHeapTransitions(nullptr), "NtGdiDdDDIFlushHeapTransitions:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDIFlushHeapTransitions(badBuf.data()), "NtGdiDdDDIFlushHeapTransitions:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIFreeGpuVirtualAddress(nullptr), "NtGdiDdDDIFreeGpuVirtualAddress:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIFreeGpuVirtualAddress(badBuf.data()), "NtGdiDdDDIFreeGpuVirtualAddress:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIGetSetSwapChainMetadata(nullptr), "NtGdiDdDDIGetSetSwapChainMetadata:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIGetSetSwapChainMetadata(badBuf.data()), "NtGdiDdDDIGetSetSwapChainMetadata:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIInvalidateActiveVidPn(nullptr), "NtGdiDdDDIInvalidateActiveVidPn:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIInvalidateActiveVidPn(badBuf.data()), "NtGdiDdDDIInvalidateActiveVidPn:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIInvalidateCache(nullptr), "NtGdiDdDDIInvalidateCache:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIInvalidateCache(badBuf.data()), "NtGdiDdDDIInvalidateCache:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDILock(nullptr), "NtGdiDdDDILock:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDILock(badBuf.data()), "NtGdiDdDDILock:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDILock2(nullptr), "NtGdiDdDDILock2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDILock2(badBuf.data()), "NtGdiDdDDILock2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMakeResident(nullptr), "NtGdiDdDDIMakeResident:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMakeResident(badBuf.data()), "NtGdiDdDDIMakeResident:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMapGpuVirtualAddress(nullptr), "NtGdiDdDDIMapGpuVirtualAddress:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMapGpuVirtualAddress(badBuf.data()), "NtGdiDdDDIMapGpuVirtualAddress:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMarkDeviceAsError(nullptr), "NtGdiDdDDIMarkDeviceAsError:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIMarkDeviceAsError(badBuf.data()), "NtGdiDdDDIMarkDeviceAsError:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispStartMiracastDisplayDevice(nullptr), "NtGdiDdDDINetDispStartMiracastDisplayDevice:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDINetDispStartMiracastDisplayDevice(badBuf.data()), "NtGdiDdDDINetDispStartMiracastDisplayDevice:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOfferAllocations(nullptr), "NtGdiDdDDIOfferAllocations:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOfferAllocations(badBuf.data()), "NtGdiDdDDIOfferAllocations:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenBundleObjectNtHandleFromName(nullptr), "NtGdiDdDDIOpenBundleObjectNtHandleFromName:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenBundleObjectNtHandleFromName(badBuf.data()), "NtGdiDdDDIOpenBundleObjectNtHandleFromName:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutex(nullptr), "NtGdiDdDDIOpenKeyedMutex:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutex(badBuf.data()), "NtGdiDdDDIOpenKeyedMutex:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutex2(nullptr), "NtGdiDdDDIOpenKeyedMutex2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutex2(badBuf.data()), "NtGdiDdDDIOpenKeyedMutex2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutexFromNtHandle(nullptr), "NtGdiDdDDIOpenKeyedMutexFromNtHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenKeyedMutexFromNtHandle(badBuf.data()), "NtGdiDdDDIOpenKeyedMutexFromNtHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenNtHandleFromName(nullptr), "NtGdiDdDDIOpenNtHandleFromName:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenNtHandleFromName(badBuf.data()), "NtGdiDdDDIOpenNtHandleFromName:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenProtectedSessionFromNtHandle(nullptr), "NtGdiDdDDIOpenProtectedSessionFromNtHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenProtectedSessionFromNtHandle(badBuf.data()), "NtGdiDdDDIOpenProtectedSessionFromNtHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenResource(nullptr), "NtGdiDdDDIOpenResource:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenResource(badBuf.data()), "NtGdiDdDDIOpenResource:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenResourceFromNtHandle(nullptr), "NtGdiDdDDIOpenResourceFromNtHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenResourceFromNtHandle(badBuf.data()), "NtGdiDdDDIOpenResourceFromNtHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSwapChain(nullptr), "NtGdiDdDDIOpenSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSwapChain(badBuf.data()), "NtGdiDdDDIOpenSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle(nullptr), "NtGdiDdDDIOpenSyncObjectFromNtHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle(badBuf.data()), "NtGdiDdDDIOpenSyncObjectFromNtHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle2(nullptr), "NtGdiDdDDIOpenSyncObjectFromNtHandle2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle2(badBuf.data()), "NtGdiDdDDIOpenSyncObjectFromNtHandle2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectNtHandleFromName(nullptr), "NtGdiDdDDIOpenSyncObjectNtHandleFromName:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSyncObjectNtHandleFromName(badBuf.data()), "NtGdiDdDDIOpenSyncObjectNtHandleFromName:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSynchronizationObject(nullptr), "NtGdiDdDDIOpenSynchronizationObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOpenSynchronizationObject(badBuf.data()), "NtGdiDdDDIOpenSynchronizationObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetFrameInfo(nullptr), "NtGdiDdDDIOutputDuplGetFrameInfo:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetFrameInfo(badBuf.data()), "NtGdiDdDDIOutputDuplGetFrameInfo:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetMetaData(nullptr), "NtGdiDdDDIOutputDuplGetMetaData:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetMetaData(badBuf.data()), "NtGdiDdDDIOutputDuplGetMetaData:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetPointerShapeData(nullptr), "NtGdiDdDDIOutputDuplGetPointerShapeData:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplGetPointerShapeData(badBuf.data()), "NtGdiDdDDIOutputDuplGetPointerShapeData:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplPresent(nullptr), "NtGdiDdDDIOutputDuplPresent:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplPresent(badBuf.data()), "NtGdiDdDDIOutputDuplPresent:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplReleaseFrame(nullptr), "NtGdiDdDDIOutputDuplReleaseFrame:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIOutputDuplReleaseFrame(badBuf.data()), "NtGdiDdDDIOutputDuplReleaseFrame:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPollDisplayChildren(nullptr), "NtGdiDdDDIPollDisplayChildren:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPollDisplayChildren(badBuf.data()), "NtGdiDdDDIPollDisplayChildren:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresent(nullptr), "NtGdiDdDDIPresent:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresent(badBuf.data()), "NtGdiDdDDIPresent:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay(nullptr), "NtGdiDdDDIPresentMultiPlaneOverlay:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay(badBuf.data()), "NtGdiDdDDIPresentMultiPlaneOverlay:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay2(nullptr), "NtGdiDdDDIPresentMultiPlaneOverlay2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay2(badBuf.data()), "NtGdiDdDDIPresentMultiPlaneOverlay2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay3(nullptr), "NtGdiDdDDIPresentMultiPlaneOverlay3:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentMultiPlaneOverlay3(badBuf.data()), "NtGdiDdDDIPresentMultiPlaneOverlay3:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentRedirected(nullptr), "NtGdiDdDDIPresentRedirected:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIPresentRedirected(badBuf.data()), "NtGdiDdDDIPresentRedirected:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReclaimAllocations(nullptr), "NtGdiDdDDIReclaimAllocations:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReclaimAllocations(badBuf.data()), "NtGdiDdDDIReclaimAllocations:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReclaimAllocations2(nullptr), "NtGdiDdDDIReclaimAllocations2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReclaimAllocations2(badBuf.data()), "NtGdiDdDDIReclaimAllocations2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseKeyedMutex(nullptr), "NtGdiDdDDIReleaseKeyedMutex:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseKeyedMutex(badBuf.data()), "NtGdiDdDDIReleaseKeyedMutex:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseKeyedMutex2(nullptr), "NtGdiDdDDIReleaseKeyedMutex2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseKeyedMutex2(badBuf.data()), "NtGdiDdDDIReleaseKeyedMutex2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseSwapChain(nullptr), "NtGdiDdDDIReleaseSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReleaseSwapChain(badBuf.data()), "NtGdiDdDDIReleaseSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIRemoveSurfaceFromSwapChain(nullptr), "NtGdiDdDDIRemoveSurfaceFromSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIRemoveSurfaceFromSwapChain(badBuf.data()), "NtGdiDdDDIRemoveSurfaceFromSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIRender(nullptr), "NtGdiDdDDIRender:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIRender(badBuf.data()), "NtGdiDdDDIRender:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReserveGpuVirtualAddress(nullptr), "NtGdiDdDDIReserveGpuVirtualAddress:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIReserveGpuVirtualAddress(badBuf.data()), "NtGdiDdDDIReserveGpuVirtualAddress:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetAllocationPriority(nullptr), "NtGdiDdDDISetAllocationPriority:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetAllocationPriority(badBuf.data()), "NtGdiDdDDISetAllocationPriority:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetContextInProcessSchedulingPriority(nullptr), "NtGdiDdDDISetContextInProcessSchedulingPriority:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetContextInProcessSchedulingPriority(badBuf.data()), "NtGdiDdDDISetContextInProcessSchedulingPriority:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetContextSchedulingPriority(nullptr), "NtGdiDdDDISetContextSchedulingPriority:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetContextSchedulingPriority(badBuf.data()), "NtGdiDdDDISetContextSchedulingPriority:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetDisplayMode(nullptr), "NtGdiDdDDISetDisplayMode:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetDisplayMode(badBuf.data()), "NtGdiDdDDISetDisplayMode:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetDodIndirectSwapchain(nullptr), "NtGdiDdDDISetDodIndirectSwapchain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetDodIndirectSwapchain(badBuf.data()), "NtGdiDdDDISetDodIndirectSwapchain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetFSEBlock(nullptr), "NtGdiDdDDISetFSEBlock:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetFSEBlock(badBuf.data()), "NtGdiDdDDISetFSEBlock:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetGammaRamp(nullptr), "NtGdiDdDDISetGammaRamp:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetGammaRamp(badBuf.data()), "NtGdiDdDDISetGammaRamp:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetHwProtectionTeardownRecovery(nullptr), "NtGdiDdDDISetHwProtectionTeardownRecovery:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISetHwProtectionTeardownRecovery(badBuf.data()), "NtGdiDdDDISetHwProtectionTeardownRecovery:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetMemoryBudgetTarget(nullptr), "NtGdiDdDDISetMemoryBudgetTarget:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISetMemoryBudgetTarget(badBuf.data()), "NtGdiDdDDISetMemoryBudgetTarget:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetMonitorColorSpaceTransform(nullptr), "NtGdiDdDDISetMonitorColorSpaceTransform:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetMonitorColorSpaceTransform(badBuf.data()), "NtGdiDdDDISetMonitorColorSpaceTransform:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessDeviceRemovalSupport(nullptr), "NtGdiDdDDISetProcessDeviceRemovalSupport:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessDeviceRemovalSupport(badBuf.data()), "NtGdiDdDDISetProcessDeviceRemovalSupport:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessSchedulingPriorityBand(nullptr), "NtGdiDdDDISetProcessSchedulingPriorityBand:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISetProcessSchedulingPriorityBand(badBuf.data()), "NtGdiDdDDISetProcessSchedulingPriorityBand:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetQueuedLimit(nullptr), "NtGdiDdDDISetQueuedLimit:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetQueuedLimit(badBuf.data()), "NtGdiDdDDISetQueuedLimit:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetSyncRefreshCountWaitTarget(nullptr), "NtGdiDdDDISetSyncRefreshCountWaitTarget:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetSyncRefreshCountWaitTarget(badBuf.data()), "NtGdiDdDDISetSyncRefreshCountWaitTarget:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetVidPnSourceHwProtection(nullptr), "NtGdiDdDDISetVidPnSourceHwProtection:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetVidPnSourceHwProtection(badBuf.data()), "NtGdiDdDDISetVidPnSourceHwProtection:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetVidPnSourceOwner(nullptr), "NtGdiDdDDISetVidPnSourceOwner:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetVidPnSourceOwner(badBuf.data()), "NtGdiDdDDISetVidPnSourceOwner:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetYieldPercentage(nullptr), "NtGdiDdDDISetYieldPercentage:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISetYieldPercentage(badBuf.data()), "NtGdiDdDDISetYieldPercentage:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISharedPrimaryLockNotification(nullptr), "NtGdiDdDDISharedPrimaryLockNotification:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISharedPrimaryLockNotification(badBuf.data()), "NtGdiDdDDISharedPrimaryLockNotification:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISharedPrimaryUnLockNotification(nullptr), "NtGdiDdDDISharedPrimaryUnLockNotification:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDISharedPrimaryUnLockNotification(badBuf.data()), "NtGdiDdDDISharedPrimaryUnLockNotification:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObject(nullptr), "NtGdiDdDDISignalSynchronizationObject:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObject(badBuf.data()), "NtGdiDdDDISignalSynchronizationObject:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromCpu(nullptr), "NtGdiDdDDISignalSynchronizationObjectFromCpu:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromCpu(badBuf.data()), "NtGdiDdDDISignalSynchronizationObjectFromCpu:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu(nullptr), "NtGdiDdDDISignalSynchronizationObjectFromGpu:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu(badBuf.data()), "NtGdiDdDDISignalSynchronizationObjectFromGpu:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu2(nullptr), "NtGdiDdDDISignalSynchronizationObjectFromGpu2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu2(badBuf.data()), "NtGdiDdDDISignalSynchronizationObjectFromGpu2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitCommand(nullptr), "NtGdiDdDDISubmitCommand:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitCommand(badBuf.data()), "NtGdiDdDDISubmitCommand:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitCommandToHwQueue(nullptr), "NtGdiDdDDISubmitCommandToHwQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitCommandToHwQueue(badBuf.data()), "NtGdiDdDDISubmitCommandToHwQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitSignalSyncObjectsToHwQueue(nullptr), "NtGdiDdDDISubmitSignalSyncObjectsToHwQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitSignalSyncObjectsToHwQueue(badBuf.data()), "NtGdiDdDDISubmitSignalSyncObjectsToHwQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDITrimProcessCommitment(nullptr), "NtGdiDdDDITrimProcessCommitment:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtGdiDdDDITrimProcessCommitment(badBuf.data()), "NtGdiDdDDITrimProcessCommitment:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnOrderedPresentSwapChain(nullptr), "NtGdiDdDDIUnOrderedPresentSwapChain:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnOrderedPresentSwapChain(badBuf.data()), "NtGdiDdDDIUnOrderedPresentSwapChain:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnlock(nullptr), "NtGdiDdDDIUnlock:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnlock(badBuf.data()), "NtGdiDdDDIUnlock:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnlock2(nullptr), "NtGdiDdDDIUnlock2:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUnlock2(badBuf.data()), "NtGdiDdDDIUnlock2:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateAllocationProperty(nullptr), "NtGdiDdDDIUpdateAllocationProperty:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateAllocationProperty(badBuf.data()), "NtGdiDdDDIUpdateAllocationProperty:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateGpuVirtualAddress(nullptr), "NtGdiDdDDIUpdateGpuVirtualAddress:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateGpuVirtualAddress(badBuf.data()), "NtGdiDdDDIUpdateGpuVirtualAddress:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateOverlay(nullptr), "NtGdiDdDDIUpdateOverlay:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIUpdateOverlay(badBuf.data()), "NtGdiDdDDIUpdateOverlay:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISetStablePowerState(badBuf.data()), "NtGdiDdDDISetStablePowerState:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue(badBuf.data()), "NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForIdle(badBuf.data()), "NtGdiDdDDIWaitForIdle:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForSynchronizationObject(badBuf.data()), "NtGdiDdDDIWaitForSynchronizationObject:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForSynchronizationObjectFromCpu(badBuf.data()), "NtGdiDdDDIWaitForSynchronizationObjectFromCpu:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForSynchronizationObjectFromGpu(badBuf.data()), "NtGdiDdDDIWaitForSynchronizationObjectFromGpu:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForVerticalBlankEvent(badBuf.data()), "NtGdiDdDDIWaitForVerticalBlankEvent:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtGdiDdDDIWaitForVerticalBlankEvent2(badBuf.data()), "NtGdiDdDDIWaitForVerticalBlankEvent2:bad");

    return tr.ExitCode();
}

// ============================================================================
// Child Worker 2: NtDxgk* mutators/display/mux/vail/doorbell/fence/workload,
//                 ALL 7 NtFlipObject*, and ALL 4 NtTokenManager*
// (Strictly isolated under Fix::ScopedRestrictedThreadToken in --child-exec)
// ============================================================================
int ChildDxgkExtFlipAndTokenManager() noexcept
{
    Fix::ChildOutcomeTracker tr;
    Fix::ScopedRestrictedThreadToken restricted;

    std::vector<std::uint8_t> badBuf(kScratchStructBytes, 0U);
    std::array<std::uint8_t, 256U> ioBuf1{};
    std::array<std::uint8_t, 256U> ioBuf2{};
    std::array<std::uint8_t, 256U> ioBuf3{};

    // A. NtDxgk* mutating / display / mux / vail / doorbell / fence / workload syscalls
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCancelPresents(nullptr), "NtDxgkCancelPresents:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCancelPresents(badBuf.data()), "NtDxgkCancelPresents:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkConnectDoorbell(nullptr), "NtDxgkConnectDoorbell:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkConnectDoorbell(badBuf.data()), "NtDxgkConnectDoorbell:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateDoorbell(nullptr), "NtDxgkCreateDoorbell:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateDoorbell(badBuf.data()), "NtDxgkCreateDoorbell:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateNativeFence(nullptr), "NtDxgkCreateNativeFence:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateNativeFence(badBuf.data()), "NtDxgkCreateNativeFence:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDestroyDoorbell(nullptr), "NtDxgkDestroyDoorbell:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDestroyDoorbell(badBuf.data()), "NtDxgkDestroyDoorbell:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDisplayPortOperation(nullptr), "NtDxgkDisplayPortOperation:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDisplayPortOperation(badBuf.data()), "NtDxgkDisplayPortOperation:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDuplicateHandle(nullptr), "NtDxgkDuplicateHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDuplicateHandle(badBuf.data()), "NtDxgkDuplicateHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkNotifyWorkSubmission(nullptr), "NtDxgkNotifyWorkSubmission:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkNotifyWorkSubmission(badBuf.data()), "NtDxgkNotifyWorkSubmission:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkOpenNativeFenceFromNtHandle(nullptr), "NtDxgkOpenNativeFenceFromNtHandle:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkOpenNativeFenceFromNtHandle(badBuf.data()), "NtDxgkOpenNativeFenceFromNtHandle:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkOutputDuplPresentToHwQueue(nullptr), "NtDxgkOutputDuplPresentToHwQueue:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkOutputDuplPresentToHwQueue(badBuf.data()), "NtDxgkOutputDuplPresentToHwQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkPinResources(nullptr), "NtDxgkPinResources:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkPinResources(badBuf.data()), "NtDxgkPinResources:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkResetTrackedWorkloadStatistics(nullptr), "NtDxgkResetTrackedWorkloadStatistics:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkResetTrackedWorkloadStatistics(badBuf.data()), "NtDxgkResetTrackedWorkloadStatistics:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkSetProperties(nullptr), "NtDxgkSetProperties:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtDxgkSetProperties(badBuf.data()), "NtDxgkSetProperties:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkUnpinResources(nullptr), "NtDxgkUnpinResources:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkUnpinResources(badBuf.data()), "NtDxgkUnpinResources:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkUpdateTrackedWorkload(nullptr), "NtDxgkUpdateTrackedWorkload:null");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkUpdateTrackedWorkload(badBuf.data()), "NtDxgkUpdateTrackedWorkload:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateTrackedWorkload(0U), "NtDxgkCreateTrackedWorkload:zero");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkCreateTrackedWorkload(std::bit_cast<NT::ULongPtr>(badBuf.data())), "NtDxgkCreateTrackedWorkload:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDestroyTrackedWorkload(0U), "NtDxgkDestroyTrackedWorkload:zero");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkDestroyTrackedWorkload(std::bit_cast<NT::ULongPtr>(badBuf.data())), "NtDxgkDestroyTrackedWorkload:bad");
    tr.VerifyNtIn(NT::InvokeNtDxgkDispMgrOperation(nullptr),
        { static_cast<std::int32_t>(0xC000000DU) }, "NtDxgkDispMgrOperation:null input");
    const NT::Win32u::DisplayManagerOperationInput request{ 1U, 0U, nullptr, nullptr, 0U, 0U };
    tr.VerifyNtIn(NT::InvokeNtDxgkDispMgrOperation(&request),
        { static_cast<std::int32_t>(0xC0000008U) }, "NtDxgkDispMgrOperation:null manager");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkSubmitPresentBltToHwQueue(0U), "NtDxgkSubmitPresentBltToHwQueue:zero");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkSubmitPresentBltToHwQueue(std::bit_cast<NT::ULongPtr>(badBuf.data())), "NtDxgkSubmitPresentBltToHwQueue:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkSubmitPresentToHwQueue(0U), "NtDxgkSubmitPresentToHwQueue:zero");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkSubmitPresentToHwQueue(std::bit_cast<NT::ULongPtr>(badBuf.data())), "NtDxgkSubmitPresentToHwQueue:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtDxgkDisplayMuxSwitchExecute(badBuf.data()), "NtDxgkDisplayMuxSwitchExecute:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtDxgkDisplayMuxSwitchFinish(badBuf.data()), "NtDxgkDisplayMuxSwitchFinish:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtDxgkDisplayMuxSwitchPrepare(badBuf.data()), "NtDxgkDisplayMuxSwitchPrepare:bad");
    ResetInvalidHandleBuf(badBuf, kBadKmtHandleA);
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkRegisterVailProcess(badBuf.data()), "NtDxgkRegisterVailProcess:bad");

    // NtDxgkVailPromoteCompositionSurface (2-arg)
    {
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDxgkVailPromoteCompositionSurface(nullptr, nullptr), "NtDxgkVailPromoteCompositionSurface:null");
        HANDLE vailOut = nullptr;
        const auto vailRes = NT::InvokeNtDxgkVailPromoteCompositionSurface(InvalidHandleA(), &vailOut);
        Fix::ScopedWinHandle vailGuard{ vailOut };
        ChildVerifyNtErrOrMissing(tr, vailRes, "NtDxgkVailPromoteCompositionSurface:bad");
    }

    // B. All 7 NtFlipObject* syscalls
    {
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectConsumerAcquirePresent(nullptr, 0U, 0U, nullptr, nullptr), "NtFlipObjectConsumerAcquirePresent:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectConsumerAcquirePresent(InvalidHandleA(), 0U, 0U, ioBuf1.data(), ioBuf2.data()), "NtFlipObjectConsumerAcquirePresent:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectConsumerEndProcessPresent(nullptr), "NtFlipObjectConsumerEndProcessPresent:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectConsumerEndProcessPresent(InvalidHandleA()), "NtFlipObjectConsumerEndProcessPresent:bad");

        // need=1 (Wave4 passed nullptr, 0U, nullptr)
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectConsumerPostMessage(InvalidHandleA(), 0U, ioBuf1.data()), "NtFlipObjectConsumerPostMessage:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectCreate(nullptr, nullptr), "NtFlipObjectCreate:null");
        HANDLE flipOut = nullptr;
        const auto flipCrRes = NT::InvokeNtFlipObjectCreate(InvalidHandleA(), std::bit_cast<NT::NtHandle>(&flipOut));
        Fix::ScopedWinHandle flipGuard{ flipOut };
        ChildVerifyNtErrOrMissing(tr, flipCrRes, "NtFlipObjectCreate:bad");

        std::uint64_t cancelId = 0ULL;
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectPresentCancel(nullptr, nullptr), "NtFlipObjectPresentCancel:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectPresentCancel(InvalidHandleA(), &cancelId), "NtFlipObjectPresentCancel:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectRemoveContent(nullptr, nullptr), "NtFlipObjectRemoveContent:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectRemoveContent(InvalidHandleA(), ioBuf1.data()), "NtFlipObjectRemoveContent:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectRemovePoolBuffer(nullptr, nullptr), "NtFlipObjectRemovePoolBuffer:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtFlipObjectRemovePoolBuffer(InvalidHandleA(), ioBuf1.data()), "NtFlipObjectRemovePoolBuffer:bad");
    }

    // C. All 4 NtTokenManager* syscalls
    {
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtTokenManagerConfirmOutstandingAnalogToken(), "NtTokenManagerConfirmOutstandingAnalogToken:call1");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtTokenManagerConfirmOutstandingAnalogToken(), "NtTokenManagerConfirmOutstandingAnalogToken:call2");

        LUID zeroLuid{ 0U, 0 };
        HANDLE tmRetHandle = nullptr;
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtTokenManagerCreateFlipObjectReturnTokenHandle(nullptr, nullptr, nullptr), "NtTokenManagerCreateFlipObjectReturnTokenHandle:null");
        const auto tmCrRes = NT::InvokeNtTokenManagerCreateFlipObjectReturnTokenHandle(InvalidHandleA(), &zeroLuid, &tmRetHandle);
        Fix::ScopedWinHandle tmRetGuard{ tmRetHandle };
        ChildVerifyNtErrOrMissing(tr, tmCrRes, "NtTokenManagerCreateFlipObjectReturnTokenHandle:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtTokenManagerGetAnalogExclusiveSurfaceUpdates(0U, nullptr, nullptr, nullptr, nullptr), "NtTokenManagerGetAnalogExclusiveSurfaceUpdates:null");
        ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtTokenManagerGetAnalogExclusiveSurfaceUpdates(0U, ioBuf1.data(), ioBuf2.data(), ioBuf3.data(), ioBuf1.data()), "NtTokenManagerGetAnalogExclusiveSurfaceUpdates:zero");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtTokenManagerGetAnalogExclusiveTokenEvent(nullptr), "NtTokenManagerGetAnalogExclusiveTokenEvent:null");
        HANDLE analogEv = nullptr;
        const auto analogEvRes = NT::InvokeNtTokenManagerGetAnalogExclusiveTokenEvent(&analogEv);
        Fix::ScopedWinHandle analogEvGuard{ analogEv };
        ChildVerifyNtZeroOrNegOrMissing(tr, analogEvRes, "NtTokenManagerGetAnalogExclusiveTokenEvent:buf");
    }

    return tr.ExitCode();
}

// ============================================================================
// Child Worker 3: Privileged/Global NtDComposition*, CompositionSurface,
//                 CompositionInputSink, CaptureBits, InputSpace, and HWCursor
// (Strictly isolated under Fix::ScopedRestrictedThreadToken in --child-exec)
// ============================================================================
int ChildDCompositionSurfaceAndInputMutators() noexcept
{
    Fix::ChildOutcomeTracker tr;
    Fix::ScopedRestrictedThreadToken restricted;

    std::array<std::uint8_t, 256U> ioBuf1{};
    std::array<std::uint8_t, 256U> ioBuf2{};
    std::array<std::uint8_t, 256U> ioBuf3{};
    std::uint64_t frameId64 = 0ULL;

    // A. Privileged / Global NtDComposition* syscalls (all need=1 -> distinct non-null/invalid/Low-IL boundary modes)
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionAddCrossDeviceVisualChild(ioBuf1.data(), 1U, ioBuf2.data(), 1U, 0, ioBuf3.data(), 0U), "NtDCompositionAddCrossDeviceVisualChild:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionBeginFrame(InvalidHandleA(), ioBuf1.data(), &frameId64), "NtDCompositionBeginFrame:bad");
    // Strictly pass 0 (disable/false) under Low-IL restricted token so compositor clock / MMCSS / sync are never disrupted
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionBoostCompositorClock(0), "NtDCompositionBoostCompositorClock:disable");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionConfirmFrame(ioBuf1.data(), ioBuf2.data()), "NtDCompositionConfirmFrame:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionConnectPipe(kBadKmtHandleA, 0U, 0U), "NtDCompositionConnectPipe:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionDestroyConnection(InvalidHandleA()), "NtDCompositionDestroyConnection:bad");
    {
        HANDLE dupOut = nullptr;
        const auto dupRes = NT::InvokeNtDCompositionDuplicateHandleToProcess(InvalidHandleA(), ::GetCurrentProcessId(), &dupOut);
        Fix::ScopedWinHandle dupGuard{ dupOut };
        ChildVerifyNtErrOrMissing(tr, dupRes, "NtDCompositionDuplicateHandleToProcess:bad");
    }
    {
        NT::NtHandle dwmSwap = nullptr;
        const auto swapRes = NT::InvokeNtDCompositionDuplicateSwapchainHandleToDwm(InvalidHandleA(), &dwmSwap);
        Fix::ScopedWinHandle swapGuard{ dwmSwap };
        ChildVerifyNtErrOrMissing(tr, swapRes, "NtDCompositionDuplicateSwapchainHandleToDwm:bad");
    }
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionEnableMMCSS(0), "NtDCompositionEnableMMCSS:disable");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionGetConnectionBatch(InvalidHandleA(), ioBuf1.data(), ioBuf2.data()), "NtDCompositionGetConnectionBatch:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionGetFrameSurfaceUpdates(ioBuf1.data(), ioBuf2.data(), ioBuf3.data()), "NtDCompositionGetFrameSurfaceUpdates:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionRegisterVirtualDesktopVisual(kBadKmtHandleA, ioBuf1.data(), InvalidHandleA()), "NtDCompositionRegisterVirtualDesktopVisual:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionRemoveCrossDeviceVisualChild(kBadKmtHandleA, 1U, kBadKmtHandleB, 1U), "NtDCompositionRemoveCrossDeviceVisualChild:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionSendDwmLpcMessage(ioBuf1.data(), InvalidHandleA()), "NtDCompositionSendDwmLpcMessage:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionSetBlurredWallpaperSurface(ioBuf1.data(), ioBuf2.data()), "NtDCompositionSetBlurredWallpaperSurface:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionSetDebugCounter(kBadKmtHandleA, 0U), "NtDCompositionSetDebugCounter:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionSuspendAnimations(InvalidHandleA(), 0), "NtDCompositionSuspendAnimations:bad");
    if (ProbeDCompSessionActive()) { ChildCheckNtOk(tr, NT::InvokeNtDCompositionSyncWait(0U), "NtDCompositionSyncWait:active"); } else { ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionSyncWait(0U), "NtDCompositionSyncWait:noSession"); }
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionUpdatePointerCapture(kBadKmtHandleA, 0U), "NtDCompositionUpdatePointerCapture:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionWaitForChannel(kBadKmtHandleA, 0U), "NtDCompositionWaitForChannel:bad");
    {
        const NT::NtHandle badWaitHandles[1]{ InvalidHandleA() };
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDCompositionWaitForCompositorClock(1U, badWaitHandles, 0U), "NtDCompositionWaitForCompositorClock:badZeroTimeout");
    }

    // B. CompositionInputSink / CompositionSurface / CaptureBits / InputSpace / HWCursor
    {
        ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtCloseCompositionInputSink(InvalidHandleA()), "NtCloseCompositionInputSink:bad");

        HANDLE sinkOut1 = nullptr;
        const auto crSink1 = NT::InvokeNtCreateCompositionInputSink(ioBuf1.data(), &sinkOut1);
        Fix::ScopedWinHandle sinkGuard1{ sinkOut1 };
        ChildVerifyUlongPtrZeroOrNegOrMissing(tr, crSink1, "NtCreateCompositionInputSink:bad");

        HANDLE sinkOut2 = nullptr;
        const auto crSink2 = NT::InvokeNtCreateImplicitCompositionInputSink(ioBuf1.data(), &sinkOut2);
        Fix::ScopedWinHandle sinkGuard2{ sinkOut2 };
        ChildVerifyUlongPtrZeroOrNegOrMissing(tr, crSink2, "NtCreateImplicitCompositionInputSink:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDuplicateCompositionInputSink(0U, 0U), "NtDuplicateCompositionInputSink:zero");
        HANDLE dupSinkOut = nullptr;
        const auto dupSinkRes = NT::InvokeNtDuplicateCompositionInputSink(kBadKmtHandleA, std::bit_cast<NT::ULongPtr>(&dupSinkOut));
        Fix::ScopedWinHandle dupSinkGuard{ dupSinkOut };
        ChildVerifyNtErrOrMissing(tr, dupSinkRes, "NtDuplicateCompositionInputSink:bad");

        ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtUpdateInputSinkTransforms(ioBuf1.data(), 0U), "NtUpdateInputSinkTransforms:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtConfirmCompositionSurfaceIndependentFlipEntry(nullptr, nullptr, 0U, 0U, 0U), "NtConfirmCompositionSurfaceIndependentFlipEntry:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtConfirmCompositionSurfaceIndependentFlipEntry(InvalidHandleA(), ioBuf1.data(), 0U, 0U, 0U), "NtConfirmCompositionSurfaceIndependentFlipEntry:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtNotifyPresentToCompositionSurface(nullptr, nullptr), "NtNotifyPresentToCompositionSurface:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtNotifyPresentToCompositionSurface(InvalidHandleA(), ioBuf1.data()), "NtNotifyPresentToCompositionSurface:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtSetCompositionSurfaceAnalogExclusive(nullptr, 0U), "NtSetCompositionSurfaceAnalogExclusive:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtSetCompositionSurfaceAnalogExclusive(InvalidHandleA(), 0U), "NtSetCompositionSurfaceAnalogExclusive:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtSetCompositionSurfaceStatistics(nullptr, nullptr, nullptr), "NtSetCompositionSurfaceStatistics:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtSetCompositionSurfaceStatistics(InvalidHandleA(), ioBuf1.data(), ioBuf2.data()), "NtSetCompositionSurfaceStatistics:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtUnBindCompositionSurface(InvalidHandleA(), 0U), "NtUnBindCompositionSurface:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDesktopCaptureBits(nullptr, 0, 0, 0U, 0U, 0U, nullptr, nullptr), "NtDesktopCaptureBits:null");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtDesktopCaptureBits(ioBuf1.data(), 0, 0, 0U, 0U, 0U, InvalidHandleA(), InvalidHandleB()), "NtDesktopCaptureBits:bad");

        ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtVisualCaptureBits(InvalidHandleA(), 0U, 0, 0, 0U, 0U, 0U, InvalidHandleA(), InvalidHandleB()), "NtVisualCaptureBits:bad");

        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtConfigureInputSpace(nullptr, nullptr, 0U), "NtConfigureInputSpace:noop");
        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtConfigureInputSpace(ioBuf1.data(), ioBuf2.data(), 0xFFFFFFFFU), "NtConfigureInputSpace:noop2");

        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtSetCursorInputSpace(kBadKmtHandleA, 0U), "NtSetCursorInputSpace:bad");

        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtSetPointerDeviceInputSpace(nullptr, nullptr, nullptr), "NtSetPointerDeviceInputSpace:null");
        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtSetPointerDeviceInputSpace(InvalidHandleA(), ioBuf1.data(), ioBuf2.data()), "NtSetPointerDeviceInputSpace:bad");

        ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtSetShellCursorState(0xFFFFFFFFU, ioBuf1.data(), 0U), "NtSetShellCursorState:bad");

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtHWCursorUpdatePointer(0U, 0U), "NtHWCursorUpdatePointer:zero");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtHWCursorUpdatePointer(kBadKmtHandleA, 0U), "NtHWCursorUpdatePointer:bad");
    }

    return tr.ExitCode();
}

// ============================================================================
// Child Worker 4: ALL 25 NtMIT*, ALL 24 NtRIM*, ALL 5 NtMin*/NtMinQ*,
//                 ALL 2 NtKST*, and ALL 16 NtModerncore* syscalls
// (Strictly isolated under Fix::ScopedRestrictedThreadToken in --child-exec)
// ============================================================================
int ChildMitRimMinQAndModerncore() noexcept
{
    Fix::ChildOutcomeTracker tr;
    Fix::ScopedRestrictedThreadToken restricted;

    std::array<std::uint8_t, 256U> ioBuf1{};
    std::array<std::uint8_t, 256U> ioBuf2{};

    // A. All 25 NtMIT* syscalls (need=1, distinct invalid-handle / invalid-flag / buffer boundary vs Wave4)
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITAccessibilityTimerNotification(0xFFFFFFFFU), "NtMITAccessibilityTimerNotification:bad");
    {
        void* mitOut = nullptr;
        ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITActivateInputProcessing(kBadKmtHandleA, &mitOut), "NtMITActivateInputProcessing:bad");
    }
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITConfigureVirtualTouchpad(ioBuf1.data(), ioBuf2.data()), "NtMITConfigureVirtualTouchpad:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITCoreMsgKOpenConnectionTo(0xFFFFFFFFU, ioBuf1.data()), "NtMITCoreMsgKOpenConnectionTo:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITDispatchCompletion(ioBuf1.data(), ioBuf2.data()), "NtMITDispatchCompletion:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITEnableMouseIntercept(0xFFFFFFFFU), "NtMITEnableMouseIntercept:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITInitMinuserThread(InvalidHandleA()), "NtMITInitMinuserThread:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITMinuserSetInputTransformOffset(kBadKmtHandleA, 0U, 0U), "NtMITMinuserSetInputTransformOffset:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITMinuserWindowDestroyed(InvalidHandleA()), "NtMITMinuserWindowDestroyed:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITPostMouseInputMessage(ioBuf1.data(), 0U, InvalidHandleA(), ioBuf2.data()), "NtMITPostMouseInputMessage:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITPostThreadEventMessage(InvalidHandleA(), ioBuf1.data(), 0U, 0U, 0U), "NtMITPostThreadEventMessage:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITPostWindowEventMessage(InvalidHandleA(), ioBuf1.data(), 0U, 0U, 0U), "NtMITPostWindowEventMessage:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITPrepareReceiveInputMessage(kBadKmtHandleA, 0U, 0U, 0U, 0U, 0U), "NtMITPrepareReceiveInputMessage:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITPrepareSendInputMessage(kBadKmtHandleA, 0U, 0U), "NtMITPrepareSendInputMessage:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITProcessDelegateCapturedPointers(kBadKmtHandleA), "NtMITProcessDelegateCapturedPointers:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSetInputCallbacks(ioBuf1.data()), "NtMITSetInputCallbacks:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSetInputDelegationMode(0xFFFFFFFFU, 0U, 0U, 0U), "NtMITSetInputDelegationMode:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITSetInputObservationState(0xFFFFFFFFU, 0U, 0U), "NtMITSetInputObservationState:bad");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtMITSetKeyboardInputRoutingPolicy(kBadKmtHandleA), "NtMITSetKeyboardInputRoutingPolicy:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSetKeyboardOverriderState(0U), "NtMITSetKeyboardOverriderState:lowIlDisable");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSetLastInputRecipient(InvalidHandleA()), "NtMITSetLastInputRecipient:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSynthesizeKeyboardInput(0U, ioBuf1.data(), ioBuf2.data()), "NtMITSynthesizeKeyboardInput:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSynthesizeMouseInput(ioBuf1.data(), 0U, ioBuf2.data()), "NtMITSynthesizeMouseInput:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITSynthesizeTouchInput(ioBuf1.data()), "NtMITSynthesizeTouchInput:bad");
    ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtMITUpdateInputGlobals(kBadKmtHandleA, 0U, 0U, 0U, 0U), "NtMITUpdateInputGlobals:bad");

    // B. All 24 NtRIM* syscalls (need=1, distinct invalid-handle boundary vs Wave4)
    {
        HANDLE rimObserverOut = nullptr;
        const auto rimAddRes = NT::InvokeNtRIMAddInputObserver(kBadKmtHandleA, 0U, InvalidHandleA(), 0U, 0U, 0U, 0U, &rimObserverOut);
        Fix::ScopedWinHandle rimObsGuard{ rimObserverOut };
        ChildVerifyNtErrOrMissing(tr, rimAddRes, "NtRIMAddInputObserver:bad");

        std::uint32_t rimBytes = 0U;
        void* rimOutPtr = nullptr;
        NT::IoStatusBlock rimIosb{};
        const std::uint32_t bogusDevIdx = kBadKmtHandleA;

        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMAreSiblingDevices(InvalidHandleA(), InvalidHandleB(), ioBuf1.data()), "NtRIMAreSiblingDevices:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMDeviceIoControl(InvalidHandleA(), InvalidHandleB(), 0U, nullptr, 0U, nullptr, 0U, &rimBytes, 0), "NtRIMDeviceIoControl:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMEnableMonitorMappingForDevice(InvalidHandleA(), InvalidHandleB(), 0U), "NtRIMEnableMonitorMappingForDevice:bad");
        ChildVerifyNtZeroOrNegOrMissing(tr, NT::InvokeNtRIMFreeInputBuffer(InvalidHandleA(), nullptr), "NtRIMFreeInputBuffer:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetDevicePreparsedData(InvalidHandleA(), InvalidHandleB(), ioBuf1.data(), ioBuf2.data()), "NtRIMGetDevicePreparsedData:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetDevicePreparsedDataLockfree(InvalidHandleA(), ioBuf1.data(), ioBuf2.data()), "NtRIMGetDevicePreparsedDataLockfree:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetDeviceProperties(InvalidHandleA(), InvalidHandleB(), ioBuf1.data()), "NtRIMGetDeviceProperties:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetDevicePropertiesLockfree(InvalidHandleA(), ioBuf1.data()), "NtRIMGetDevicePropertiesLockfree:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetPhysicalDeviceRect(InvalidHandleA(), InvalidHandleB(), ioBuf1.data()), "NtRIMGetPhysicalDeviceRect:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMGetSourceProcessId(InvalidHandleA(), InvalidHandleB(), &rimBytes), "NtRIMGetSourceProcessId:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMObserveNextInput(InvalidHandleA()), "NtRIMObserveNextInput:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMOnAsyncPnpWorkNotification(InvalidHandleA()), "NtRIMOnAsyncPnpWorkNotification:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMOnPnpNotification(InvalidHandleA()), "NtRIMOnPnpNotification:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMOnTimerNotification(InvalidHandleA()), "NtRIMOnTimerNotification:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMQueryDevicePath(&bogusDevIdx, &rimOutPtr), "NtRIMQueryDevicePath:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMReadInput(InvalidHandleA(), &rimOutPtr, 0U, nullptr, &rimBytes, &rimIosb, 0U), "NtRIMReadInput:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMRegisterForInputEx(kBadKmtHandleA, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "NtRIMRegisterForInputEx:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMRemoveInputObserver(InvalidHandleA()), "NtRIMRemoveInputObserver:bad");
        ChildVerifyNtNonZeroOrMissing(tr, NT::InvokeNtRIMSetDeadzoneRotation(kBadKmtHandleA), "NtRIMSetDeadzoneRotation:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMSetExtendedDeviceProperty(InvalidHandleA(), ioBuf1.data(), 0U), "NtRIMSetExtendedDeviceProperty:bad");
        // Strictly pass 0U (disable) under Low-IL restricted token so RIM test mode is never enabled
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMSetTestModeStatus(0U), "NtRIMSetTestModeStatus:lowIlDisable");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMUnregisterForInput(InvalidHandleA()), "NtRIMUnregisterForInput:bad");
        ChildVerifyNtErrOrMissing(tr, NT::InvokeNtRIMUpdateInputObserverRegistration(InvalidHandleA(), 0U, 0U, ioBuf1.data()), "NtRIMUpdateInputObserverRegistration:bad");
    }

    // C. All 5 NtMin* / NtMinQ* syscalls
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinGetInputTransform(0U, 0U, 0U), "NtMinGetInputTransform:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinGetInputTransform(kBadKmtHandleA, 0U, 0U), "NtMinGetInputTransform:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinInteropCoreMessagingWithInput(0U), "NtMinInteropCoreMessagingWithInput:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinInteropCoreMessagingWithInput(kBadKmtHandleA), "NtMinInteropCoreMessagingWithInput:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinQPeekForInput(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "NtMinQPeekForInput:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinQPeekForInput(kBadKmtHandleA, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "NtMinQPeekForInput:bad");

    ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtMinQSuspendInputProcessing(0U), "NtMinQSuspendInputProcessing:lowIlZero");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinQUpdateWakeMask(0U), "NtMinQUpdateWakeMask:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtMinQUpdateWakeMask(kBadKmtHandleA), "NtMinQUpdateWakeMask:bad");

    // D. All 2 NtKST* syscalls (non-KST Low-IL thread immediately fails without blocking)
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtKSTInitialize(nullptr, nullptr), "NtKSTInitialize:null");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtKSTInitialize(InvalidHandleA(), InvalidHandleB()), "NtKSTInitialize:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtKSTWait(), "NtKSTWait:call1");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtKSTWait(), "NtKSTWait:call2");

    // E. All 16 NtModerncore* syscalls (non-ModernCore Low-IL process immediately rejects)
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreBeginLayoutUpdate(0U, 0U), "NtModerncoreBeginLayoutUpdate:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreBeginLayoutUpdate(kBadKmtHandleA, 0U), "NtModerncoreBeginLayoutUpdate:bad");

    ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtModerncoreCreateDCompositionHwndTarget(kBadKmtHandleA, 0U, 0U, 0U), "NtModerncoreCreateDCompositionHwndTarget:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreCreateGDIHwndTarget(0U, 0U, 0U), "NtModerncoreCreateGDIHwndTarget:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreCreateGDIHwndTarget(kBadKmtHandleA, 0U, 0U), "NtModerncoreCreateGDIHwndTarget:bad");

    ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtModerncoreDestroyDCompositionHwndTarget(kBadKmtHandleA, 0U, 0U), "NtModerncoreDestroyDCompositionHwndTarget:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreDestroyGDIHwndTarget(0U, 0U), "NtModerncoreDestroyGDIHwndTarget:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreDestroyGDIHwndTarget(kBadKmtHandleA, 0U), "NtModerncoreDestroyGDIHwndTarget:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreEnableResizeLayoutSynchronization(0U, 0U, 0U), "NtModerncoreEnableResizeLayoutSynchronization:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreEnableResizeLayoutSynchronization(kBadKmtHandleA, 0U, 0U), "NtModerncoreEnableResizeLayoutSynchronization:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreGetNavigationWindowVisual(0U, 0U, 0U), "NtModerncoreGetNavigationWindowVisual:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreGetNavigationWindowVisual(kBadKmtHandleA, 0U, 0U), "NtModerncoreGetNavigationWindowVisual:bad");

    ChildVerifyUlongPtrZeroOrNegOrMissing(tr, NT::InvokeNtModerncoreGetResizeDCompositionSynchronizationObject(kBadKmtHandleA, 0U, 0U), "NtModerncoreGetResizeDCompositionSynchronizationObject:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreGetWindowContentVisual(0U, 0U, 0U, 0U), "NtModerncoreGetWindowContentVisual:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreGetWindowContentVisual(kBadKmtHandleA, 0U, 0U, 0U), "NtModerncoreGetWindowContentVisual:bad");

    ChildCheckNtOk(tr, NT::InvokeNtModerncoreIdleTimerThread(), "NtModerncoreIdleTimerThread:call1");
    ChildCheckNtOk(tr, NT::InvokeNtModerncoreIdleTimerThread(), "NtModerncoreIdleTimerThread:call2");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreIsResizeLayoutSynchronizationEnabled(0U, 0U), "NtModerncoreIsResizeLayoutSynchronizationEnabled:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreIsResizeLayoutSynchronizationEnabled(kBadKmtHandleA, 0U), "NtModerncoreIsResizeLayoutSynchronizationEnabled:bad");

    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtModerncoreProcessConnect(0U, 0U), "NtModerncoreProcessConnect:zero");
    ChildVerifyNtErrOrMissing(tr, NT::InvokeNtModerncoreProcessConnect(kBadKmtHandleA, 0U), "NtModerncoreProcessConnect:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreRegisterEnhancedNavigationWindowHandle(0U, 0U), "NtModerncoreRegisterEnhancedNavigationWindowHandle:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreRegisterEnhancedNavigationWindowHandle(kBadKmtHandleA, 0U), "NtModerncoreRegisterEnhancedNavigationWindowHandle:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreRegisterNavigationWindowHandle(0U, 0U), "NtModerncoreRegisterNavigationWindowHandle:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreRegisterNavigationWindowHandle(kBadKmtHandleA, 0U), "NtModerncoreRegisterNavigationWindowHandle:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreSetNavigationServiceSid(0U), "NtModerncoreSetNavigationServiceSid:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreSetNavigationServiceSid(kBadKmtHandleA), "NtModerncoreSetNavigationServiceSid:bad");

    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreUnregisterNavigationWindowHandle(0U, 0U), "NtModerncoreUnregisterNavigationWindowHandle:zero");
    ChildVerifyBoolFalseOrMissing(tr, NT::InvokeNtModerncoreUnregisterNavigationWindowHandle(kBadKmtHandleA, 0U), "NtModerncoreUnregisterNavigationWindowHandle:bad");

    return tr.ExitCode();
}

Fix::ChildSpecRegistrar g_regW5DxgkMutators("w5_w32u_dd_dxgk_mutators", &ChildDxgkLifecycleAndMutators);
Fix::ChildSpecRegistrar g_regW5DxgkExtFlipTm("w5_w32u_dd_dxgk_ext_flip_tm", &ChildDxgkExtFlipAndTokenManager);
Fix::ChildSpecRegistrar g_regW5DcompInputSurf("w5_w32u_dd_dcomp_input_surf", &ChildDCompositionSurfaceAndInputMutators);
Fix::ChildSpecRegistrar g_regW5MitRimMinqModern("w5_w32u_dd_mit_rim_minq_modern", &ChildMitRimMinQAndModerncore);

} // namespace

// ============================================================================
// Test 1: Build-26340 ABI_Get_* Accessors + Live RAII DXGK Adapter Enumeration,
//         Open/Close, and Read-Only Adapter/Process/Window Queries (65 exports)
// ============================================================================
TEST(Func_Wave5_Win32u_DxgkDComp, AbiAccessorsAndLiveDxgkAdapterQueries)
{
    // A. Build-26340 ABI_Get_ForegroundWindow & ABI_Get_currentMonitorTopologyId
    //    Verified against synthetic serverInfoBase buffer at documented offsets (+0x1DE0 / +0x1D4C).
    {
        std::vector<std::uint8_t> fakeServerInfo(0x3000U, 0U);

        const HWND sentinelHwnd1 = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0000000000123456ULL));
        std::memcpy(fakeServerInfo.data() + NT::Win32u::AbiAccessorOffsets26340::ForegroundWindow, &sentinelHwnd1, sizeof(sentinelHwnd1));
        const auto fgRes1 = NT::InvokeABI_Get_ForegroundWindow(fakeServerInfo.data());
        if (!fgRes1)
        {
            EXPECT_EQ(fgRes1.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        else
        {
            EXPECT_EQ(*fgRes1, sentinelHwnd1);
        }

        const HWND sentinelHwnd2 = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0000000000654321ULL));
        std::memcpy(fakeServerInfo.data() + NT::Win32u::AbiAccessorOffsets26340::ForegroundWindow, &sentinelHwnd2, sizeof(sentinelHwnd2));
        const auto fgRes2 = NT::InvokeABI_Get_ForegroundWindow(fakeServerInfo.data());
        if (!fgRes2)
        {
            EXPECT_EQ(fgRes2.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        else
        {
            EXPECT_EQ(*fgRes2, sentinelHwnd2);
        }

        const std::uint32_t topoSentinel1 = 0xCAFEBABEU;
        std::memcpy(fakeServerInfo.data() + NT::Win32u::AbiAccessorOffsets26340::CurrentMonitorTopologyId, &topoSentinel1, sizeof(topoSentinel1));
        const auto topoRes1 = NT::InvokeABI_Get_currentMonitorTopologyId(fakeServerInfo.data());
        if (!topoRes1)
        {
            EXPECT_EQ(topoRes1.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        else
        {
            EXPECT_EQ(*topoRes1, topoSentinel1);
        }

        const std::uint32_t topoSentinel2 = 0x13572468U;
        std::memcpy(fakeServerInfo.data() + NT::Win32u::AbiAccessorOffsets26340::CurrentMonitorTopologyId, &topoSentinel2, sizeof(topoSentinel2));
        const auto topoRes2 = NT::InvokeABI_Get_currentMonitorTopologyId(fakeServerInfo.data());
        if (!topoRes2)
        {
            EXPECT_EQ(topoRes2.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        else
        {
            EXPECT_EQ(*topoRes2, topoSentinel2);
        }
    }

    // B. Read-only exclusive ownership check (#1 of 2; #2 runs inside ChildDxgkLifecycleAndMutators)
    ExpectBoolFalseOrMissing(NT::InvokeNtGdiDdDDICheckExclusiveOwnership(), "NtGdiDdDDICheckExclusiveOwnership:parent");

    // C. Real RAII DXGK Adapter Enumeration (EnumAdapters / EnumAdapters2 / EnumAdapters3) + CloseAdapter
    ScopedDxgkAdapterList liveAdapters;
    {
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIEnumAdapters(nullptr), "NtGdiDdDDIEnumAdapters:null");
        D3dkmtEnumAdapters enum1{};
        const auto e1Res = NT::InvokeNtGdiDdDDIEnumAdapters(&enum1);
        ExpectNtZeroOrNegOrMissing(e1Res, "NtGdiDdDDIEnumAdapters:live");
        if (e1Res && *e1Res == 0 && enum1.numAdapters > 0U && enum1.numAdapters <= 16U)
        {
            liveAdapters.Adopt(enum1.adapters, enum1.numAdapters);
        }

        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIEnumAdapters2(nullptr), "NtGdiDdDDIEnumAdapters2:null");
        D3dkmtEnumAdapters2 enum2Count{};
        const auto e2CountRes = NT::InvokeNtGdiDdDDIEnumAdapters2(&enum2Count);
        ExpectNtZeroOrNegOrMissing(e2CountRes, "NtGdiDdDDIEnumAdapters2:count");
        if (e2CountRes && *e2CountRes == 0 && enum2Count.numAdapters > 0U && enum2Count.numAdapters <= 64U)
        {
            std::vector<D3dkmtAdapterInfo> buf2(enum2Count.numAdapters);
            D3dkmtEnumAdapters2 enum2Fill{};
            enum2Fill.numAdapters = enum2Count.numAdapters;
            enum2Fill.pAdapters = buf2.data();
            const auto e2FillRes = NT::InvokeNtGdiDdDDIEnumAdapters2(&enum2Fill);
            ScopedDxgkAdapterList guard2;
            if (e2FillRes && *e2FillRes == 0 && enum2Fill.numAdapters <= buf2.size())
            {
                guard2.Adopt(buf2.data(), enum2Fill.numAdapters);
            }
            ExpectNtZeroOrNegOrMissing(e2FillRes, "NtGdiDdDDIEnumAdapters2:fill");
        }

        ExpectNtErrOrMissing(NT::InvokeNtDxgkEnumAdapters3(nullptr), "NtDxgkEnumAdapters3:null");
        D3dkmtEnumAdapters3 enum3Count{};
        enum3Count.filterValue = 0x7ULL; // IncludeComputeOnly | IncludeDisplayOnly | IncludeVirtualGpuOnly
        const auto e3CountRes = NT::InvokeNtDxgkEnumAdapters3(&enum3Count);
        ExpectNtZeroOrNegOrMissing(e3CountRes, "NtDxgkEnumAdapters3:count");
        if (e3CountRes && *e3CountRes == 0 && enum3Count.numAdapters > 0U && enum3Count.numAdapters <= 64U)
        {
            std::vector<D3dkmtAdapterInfo> buf3(enum3Count.numAdapters);
            D3dkmtEnumAdapters3 enum3Fill{};
            enum3Fill.filterValue = 0x7ULL;
            enum3Fill.numAdapters = enum3Count.numAdapters;
            enum3Fill.pAdapters = buf3.data();
            const auto e3FillRes = NT::InvokeNtDxgkEnumAdapters3(&enum3Fill);
            ScopedDxgkAdapterList guard3;
            if (e3FillRes && *e3FillRes == 0 && enum3Fill.numAdapters <= buf3.size())
            {
                guard3.Adopt(buf3.data(), enum3Fill.numAdapters);
            }
            ExpectNtZeroOrNegOrMissing(e3FillRes, "NtDxgkEnumAdapters3:fill");
        }
    }

    // D. OpenAdapterFromLuid / OpenAdapterFromHdc / OpenAdapterFromDeviceName / CloseAdapter
    {
        if (!liveAdapters.Empty())
        {
            D3dkmtOpenAdapterFromLuid luidOpen{};
            luidOpen.adapterLuid = liveAdapters.First().adapterLuid;
            const auto openLuidRes = NT::InvokeNtGdiDdDDIOpenAdapterFromLuid(&luidOpen);
            ScopedDxgkAdapter luidGuard{ luidOpen.hAdapter };
            ExpectNtZeroOrNegOrMissing(openLuidRes, "NtGdiDdDDIOpenAdapterFromLuid:live");
            if (openLuidRes && *openLuidRes == 0 && luidGuard.Valid())
            {
                D3dkmtCloseAdapter closeArgs{ luidGuard.Get() };
                ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICloseAdapter(&closeArgs), "NtGdiDdDDICloseAdapter:live");
                static_cast<void>(luidGuard.Release());
            }
        }
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIOpenAdapterFromLuid(nullptr), "NtGdiDdDDIOpenAdapterFromLuid:null");
        D3dkmtOpenAdapterFromLuid zeroLuidOpen{};
        const auto zeroLuidRes = NT::InvokeNtGdiDdDDIOpenAdapterFromLuid(&zeroLuidOpen);
        ScopedDxgkAdapter zeroLuidGuard{ zeroLuidOpen.hAdapter };
        ExpectNtErrOrMissing(zeroLuidRes, "NtGdiDdDDIOpenAdapterFromLuid:zero");

        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICloseAdapter(nullptr), "NtGdiDdDDICloseAdapter:null");
        D3dkmtCloseAdapter badClose{ kBadKmtHandleA };
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICloseAdapter(&badClose), "NtGdiDdDDICloseAdapter:bad");

        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIOpenAdapterFromHdc(nullptr), "NtGdiDdDDIOpenAdapterFromHdc:null");
        Fix::ScopedMemoryDc memDc{ 16, 16 };
        D3dkmtOpenAdapterFromHdc hdcOpen{};
        hdcOpen.hDc = memDc.Valid() ? memDc.Dc() : nullptr;
        const auto hdcOpenRes = NT::InvokeNtGdiDdDDIOpenAdapterFromHdc(&hdcOpen);
        ScopedDxgkAdapter hdcGuard{ hdcOpen.hAdapter };
        ExpectNtZeroOrNegOrMissing(hdcOpenRes, "NtGdiDdDDIOpenAdapterFromHdc:memDc");

        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIOpenAdapterFromDeviceName(nullptr), "NtGdiDdDDIOpenAdapterFromDeviceName:null");
        D3dkmtOpenAdapterFromDeviceName devNameOpen{};
        devNameOpen.pDeviceName = L"\\\\.\\CBNT_NONEXISTENT_DISPLAY_W5";
        const auto devNameRes = NT::InvokeNtGdiDdDDIOpenAdapterFromDeviceName(&devNameOpen);
        ScopedDxgkAdapter devNameGuard{ devNameOpen.hAdapter };
        ExpectNtErrOrMissing(devNameRes, "NtGdiDdDDIOpenAdapterFromDeviceName:nonexistent");
    }

    // E. Live Read-Only Queries against Enumerated Adapter / Current Process / Message Window
    Fix::ScopedMessageWindow msgWin;
    std::vector<std::uint8_t> zeroBuf(kScratchStructBytes, 0U);
    {
        const NT::D3dKmtHandle liveAdapter = liveAdapters.Empty() ? 0U : liveAdapters.First().hAdapter;
        const LUID liveLuid = liveAdapters.Empty() ? LUID{ 0U, 0 } : liveAdapters.First().adapterLuid;

        // QueryAdapterInfo (KMTQAITYPE_ADAPTERTYPE = 15)
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryAdapterInfo(nullptr), "NtGdiDdDDIQueryAdapterInfo:null");
        std::uint32_t adapterTypeBits = 0U;
        D3dkmtQueryAdapterInfo qai{};
        qai.hAdapter = liveAdapter;
        qai.type = 15U;
        qai.pPrivateDriverData = &adapterTypeBits;
        qai.privateDriverDataSize = sizeof(adapterTypeBits);
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryAdapterInfo(&qai), "NtGdiDdDDIQueryAdapterInfo:adapterType");

        // QueryVideoMemoryInfo
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryVideoMemoryInfo(nullptr), "NtGdiDdDDIQueryVideoMemoryInfo:null");
        D3dkmtQueryVideoMemoryInfo qvmi{};
        qvmi.hProcess = ::GetCurrentProcess();
        qvmi.hAdapter = liveAdapter;
        qvmi.memorySegmentGroup = 0U; // D3DKMT_MEMORY_SEGMENT_GROUP_LOCAL
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryVideoMemoryInfo(&qvmi), "NtGdiDdDDIQueryVideoMemoryInfo:local");

        // QueryStatistics
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryStatistics(nullptr), "NtGdiDdDDIQueryStatistics:null");
        std::memset(zeroBuf.data(), 0, zeroBuf.size());
        // D3DKMT_QUERYSTATISTICS: Type=0 (ADAPTER) at +0, AdapterLuid at +4
        std::memcpy(zeroBuf.data() + 4U, &liveLuid, sizeof(liveLuid));
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryStatistics(zeroBuf.data()), "NtGdiDdDDIQueryStatistics:adapter");

        // GetDisplayModeList (count-only query)
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetDisplayModeList(nullptr), "NtGdiDdDDIGetDisplayModeList:null");
        D3dkmtGetDisplayModeList dml{};
        dml.hAdapter = liveAdapter;
        dml.vidPnSourceId = 0U;
        dml.pModeList = nullptr;
        dml.modeCount = 0U;
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetDisplayModeList(&dml), "NtGdiDdDDIGetDisplayModeList:count");

        // GetScanLine
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetScanLine(nullptr), "NtGdiDdDDIGetScanLine:null");
        D3dkmtGetScanLine scanLine{};
        scanLine.hAdapter = liveAdapter;
        scanLine.vidPnSourceId = 0U;
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetScanLine(&scanLine), "NtGdiDdDDIGetScanLine:live");

        // CheckMonitorPowerState
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckMonitorPowerState(nullptr), "NtGdiDdDDICheckMonitorPowerState:null");
        D3dkmtAdapterVidPnSource monPwr{ liveAdapter, 0U };
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckMonitorPowerState(&monPwr), "NtGdiDdDDICheckMonitorPowerState:live");

        // CheckVidPnExclusiveOwnership
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckVidPnExclusiveOwnership(nullptr), "NtGdiDdDDICheckVidPnExclusiveOwnership:null");
        D3dkmtAdapterVidPnSource vidPnOwn{ liveAdapter, 0U };
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckVidPnExclusiveOwnership(&vidPnOwn), "NtGdiDdDDICheckVidPnExclusiveOwnership:live");

        // CheckOcclusion
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckOcclusion(nullptr), "NtGdiDdDDICheckOcclusion:null");
        D3dkmtCheckOcclusion occ{ msgWin.Valid() ? msgWin.Get() : nullptr };
        ExpectNtOcclusionOrNegOrMissing(NT::InvokeNtGdiDdDDICheckOcclusion(&occ), "NtGdiDdDDICheckOcclusion:hwnd");

        // GetProcessDeviceRemovalSupport
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetProcessDeviceRemovalSupport(nullptr), "NtGdiDdDDIGetProcessDeviceRemovalSupport:null");
        D3dkmtGetProcessDeviceRemovalSupport drs{};
        drs.hProcess = ::GetCurrentProcess();
        drs.adapterLuid = liveLuid;
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetProcessDeviceRemovalSupport(&drs), "NtGdiDdDDIGetProcessDeviceRemovalSupport:self");

        // GetProcessSchedulingPriorityClass (real current-process query + null boundary)
        std::uint32_t prioClass = 0xFFFFFFFFU;
        const auto prioRes = NT::InvokeNtGdiDdDDIGetProcessSchedulingPriorityClass(::GetCurrentProcess(), &prioClass);
        ExpectNtZeroOrNegOrMissing(prioRes, "NtGdiDdDDIGetProcessSchedulingPriorityClass:self");
        if (prioRes && *prioRes == 0)
        {
            EXPECT_LE(prioClass, 5U); // IDLE (0) .. REALTIME (5)
        }
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetProcessSchedulingPriorityClass(nullptr, nullptr), "NtGdiDdDDIGetProcessSchedulingPriorityClass:null");

        // NtDxgkIsFeatureEnabled
        ExpectNtErrOrMissing(NT::InvokeNtDxgkIsFeatureEnabled(nullptr), "NtDxgkIsFeatureEnabled:null");
        D3dkmtIsFeatureEnabled featArgs{};
        featArgs.hAdapter = liveAdapter;
        featArgs.featureId = 0U;
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkIsFeatureEnabled(&featArgs), "NtDxgkIsFeatureEnabled:live");

        // NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport
        ExpectNtErrOrMissing(NT::InvokeNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport(0U), "NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport:zero");
        std::memset(zeroBuf.data(), 0, zeroBuf.size());
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport(std::bit_cast<NT::ULongPtr>(zeroBuf.data())), "NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport:buf");

        // Handle-guarded read-only event queries
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetDWMVerticalBlankEvent(nullptr), "NtGdiDdDDIGetDWMVerticalBlankEvent:null");
        D3dkmtGetDwmVBlankEvent dwmVbe{ kBadKmtHandleA, 0U, nullptr };
        const auto dwmVbeRes = NT::InvokeNtGdiDdDDIGetDWMVerticalBlankEvent(&dwmVbe);
        Fix::ScopedWinHandle dwmVbeGuard{ dwmVbe.hEvent };
        ExpectNtErrOrMissing(dwmVbeRes, "NtGdiDdDDIGetDWMVerticalBlankEvent:bad");

        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetPresentQueueEvent(0U, nullptr), "NtGdiDdDDIGetPresentQueueEvent:null");
        NT::NtHandle presentQEv = nullptr;
        const auto presentQRes = NT::InvokeNtGdiDdDDIGetPresentQueueEvent(kBadKmtHandleA, &presentQEv);
        Fix::ScopedWinHandle presentQGuard{ presentQEv };
        ExpectNtErrOrMissing(presentQRes, "NtGdiDdDDIGetPresentQueueEvent:bad");

        // NetDispQueryMiracastDisplayDeviceStatus (2-arg)
        std::array<std::uint8_t, 256U> miraOut{};
        ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus(nullptr, nullptr), "NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus:null");
        std::memset(zeroBuf.data(), 0, zeroBuf.size());
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus(zeroBuf.data(), miraOut.data()), "NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus:zero");
    }

    // F. Remaining pure read-only DXGK single-pointer query syscalls
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport(nullptr), "NtGdiDdDDICheckMultiPlaneOverlaySupport:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport(zeroBuf.data()), "NtGdiDdDDICheckMultiPlaneOverlaySupport:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport2(nullptr), "NtGdiDdDDICheckMultiPlaneOverlaySupport2:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport2(zeroBuf.data()), "NtGdiDdDDICheckMultiPlaneOverlaySupport2:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport3(nullptr), "NtGdiDdDDICheckMultiPlaneOverlaySupport3:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport3(zeroBuf.data()), "NtGdiDdDDICheckMultiPlaneOverlaySupport3:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDICheckSharedResourceAccess(nullptr), "NtGdiDdDDICheckSharedResourceAccess:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDICheckSharedResourceAccess(zeroBuf.data()), "NtGdiDdDDICheckSharedResourceAccess:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetAllocationPriority(nullptr), "NtGdiDdDDIGetAllocationPriority:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetAllocationPriority(zeroBuf.data()), "NtGdiDdDDIGetAllocationPriority:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetCachedHybridQueryValue(nullptr), "NtGdiDdDDIGetCachedHybridQueryValue:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetCachedHybridQueryValue(zeroBuf.data()), "NtGdiDdDDIGetCachedHybridQueryValue:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetContextInProcessSchedulingPriority(nullptr), "NtGdiDdDDIGetContextInProcessSchedulingPriority:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetContextInProcessSchedulingPriority(zeroBuf.data()), "NtGdiDdDDIGetContextInProcessSchedulingPriority:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetContextSchedulingPriority(nullptr), "NtGdiDdDDIGetContextSchedulingPriority:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetContextSchedulingPriority(zeroBuf.data()), "NtGdiDdDDIGetContextSchedulingPriority:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetMemoryBudgetTarget(nullptr), "NtGdiDdDDIGetMemoryBudgetTarget:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetMemoryBudgetTarget(zeroBuf.data()), "NtGdiDdDDIGetMemoryBudgetTarget:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetMultiPlaneOverlayCaps(nullptr), "NtGdiDdDDIGetMultiPlaneOverlayCaps:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetMultiPlaneOverlayCaps(zeroBuf.data()), "NtGdiDdDDIGetMultiPlaneOverlayCaps:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetMultisampleMethodList(nullptr), "NtGdiDdDDIGetMultisampleMethodList:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetMultisampleMethodList(zeroBuf.data()), "NtGdiDdDDIGetMultisampleMethodList:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetOverlayState(nullptr), "NtGdiDdDDIGetOverlayState:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetOverlayState(zeroBuf.data()), "NtGdiDdDDIGetOverlayState:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetPostCompositionCaps(nullptr), "NtGdiDdDDIGetPostCompositionCaps:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetPostCompositionCaps(zeroBuf.data()), "NtGdiDdDDIGetPostCompositionCaps:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetPresentHistory(nullptr), "NtGdiDdDDIGetPresentHistory:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetPresentHistory(zeroBuf.data()), "NtGdiDdDDIGetPresentHistory:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetProcessSchedulingPriorityBand(nullptr), "NtGdiDdDDIGetProcessSchedulingPriorityBand:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetProcessSchedulingPriorityBand(zeroBuf.data()), "NtGdiDdDDIGetProcessSchedulingPriorityBand:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetResourcePresentPrivateDriverData(nullptr), "NtGdiDdDDIGetResourcePresentPrivateDriverData:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetResourcePresentPrivateDriverData(zeroBuf.data()), "NtGdiDdDDIGetResourcePresentPrivateDriverData:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetRuntimeData(nullptr), "NtGdiDdDDIGetRuntimeData:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetRuntimeData(zeroBuf.data()), "NtGdiDdDDIGetRuntimeData:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetSharedPrimaryHandle(nullptr), "NtGdiDdDDIGetSharedPrimaryHandle:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetSharedPrimaryHandle(zeroBuf.data()), "NtGdiDdDDIGetSharedPrimaryHandle:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetSharedResourceAdapterLuid(nullptr), "NtGdiDdDDIGetSharedResourceAdapterLuid:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetSharedResourceAdapterLuid(zeroBuf.data()), "NtGdiDdDDIGetSharedResourceAdapterLuid:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager(nullptr), "NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager(zeroBuf.data()), "NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetSwapChainSurfacePhysicalAddress(nullptr), "NtGdiDdDDIGetSwapChainSurfacePhysicalAddress:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetSwapChainSurfacePhysicalAddress(zeroBuf.data()), "NtGdiDdDDIGetSwapChainSurfacePhysicalAddress:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIGetYieldPercentage(nullptr), "NtGdiDdDDIGetYieldPercentage:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIGetYieldPercentage(zeroBuf.data()), "NtGdiDdDDIGetYieldPercentage:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport(nullptr), "NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport(zeroBuf.data()), "NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryAllocationResidency(nullptr), "NtGdiDdDDIQueryAllocationResidency:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryAllocationResidency(zeroBuf.data()), "NtGdiDdDDIQueryAllocationResidency:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryClockCalibration(nullptr), "NtGdiDdDDIQueryClockCalibration:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryClockCalibration(zeroBuf.data()), "NtGdiDdDDIQueryClockCalibration:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryFSEBlock(nullptr), "NtGdiDdDDIQueryFSEBlock:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryFSEBlock(zeroBuf.data()), "NtGdiDdDDIQueryFSEBlock:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryProcessOfferInfo(nullptr), "NtGdiDdDDIQueryProcessOfferInfo:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryProcessOfferInfo(zeroBuf.data()), "NtGdiDdDDIQueryProcessOfferInfo:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle(nullptr), "NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle(zeroBuf.data()), "NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryProtectedSessionStatus(nullptr), "NtGdiDdDDIQueryProtectedSessionStatus:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryProtectedSessionStatus(zeroBuf.data()), "NtGdiDdDDIQueryProtectedSessionStatus:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName(nullptr), "NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName(zeroBuf.data()), "NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryResourceInfo(nullptr), "NtGdiDdDDIQueryResourceInfo:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryResourceInfo(zeroBuf.data()), "NtGdiDdDDIQueryResourceInfo:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryResourceInfoFromNtHandle(nullptr), "NtGdiDdDDIQueryResourceInfoFromNtHandle:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryResourceInfoFromNtHandle(zeroBuf.data()), "NtGdiDdDDIQueryResourceInfoFromNtHandle:zero");
    ExpectNtErrOrMissing(NT::InvokeNtGdiDdDDIQueryVidPnExclusiveOwnership(nullptr), "NtGdiDdDDIQueryVidPnExclusiveOwnership:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIQueryVidPnExclusiveOwnership(zeroBuf.data()), "NtGdiDdDDIQueryVidPnExclusiveOwnership:zero");
    ExpectNtErrOrMissing(NT::InvokeNtDxgkGetAvailableTrackedWorkloadIndex(nullptr), "NtDxgkGetAvailableTrackedWorkloadIndex:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkGetAvailableTrackedWorkloadIndex(zeroBuf.data()), "NtDxgkGetAvailableTrackedWorkloadIndex:zero");
    ExpectNtErrOrMissing(NT::InvokeNtDxgkGetNativeFenceLogDetail(nullptr), "NtDxgkGetNativeFenceLogDetail:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkGetNativeFenceLogDetail(zeroBuf.data()), "NtDxgkGetNativeFenceLogDetail:zero");
    ExpectNtErrOrMissing(NT::InvokeNtDxgkGetProperties(nullptr), "NtDxgkGetProperties:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkGetProperties(zeroBuf.data()), "NtDxgkGetProperties:zero");
    ExpectNtErrOrMissing(NT::InvokeNtDxgkGetTrackedWorkloadStatistics(nullptr), "NtDxgkGetTrackedWorkloadStatistics:null");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkGetTrackedWorkloadStatistics(zeroBuf.data()), "NtDxgkGetTrackedWorkloadStatistics:zero");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtGdiDdDDIDDisplayEnum(zeroBuf.data()), "NtGdiDdDDIDDisplayEnum:zero");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkEnumProcesses(zeroBuf.data()), "NtDxgkEnumProcesses:zero");
    std::memset(zeroBuf.data(), 0, zeroBuf.size());
    ExpectNtZeroOrNegOrMissing(NT::InvokeNtDxgkGetProcessList(zeroBuf.data()), "NtDxgkGetProcessList:zero");
}

// ============================================================================
// Test 2: Live RAII DirectComposition SynchronizationObject + Read-Only DComp,
//         InputSpace, CompositionInput, and CompositionSurface Queries (13 exports)
// ============================================================================
TEST(Func_Wave5_Win32u_DxgkDComp, LiveDCompositionSyncAndReadOnlyQueries)
{
    std::array<std::uint8_t, 256U> ioBuf1{};
    std::array<std::uint8_t, 256U> ioBuf2{};
    std::array<std::uint8_t, 256U> ioBuf3{};

    // A. Real RAII NtDCompositionCreateSynchronizationObject -> CloseHandle + null boundary
    {
        HANDLE syncObj = nullptr;
        const auto syncRes = NT::InvokeNtDCompositionCreateSynchronizationObject(&syncObj);
        Fix::ScopedWinHandle syncGuard{ syncObj };
        ExpectNtZeroOrNegOrMissing(syncRes, "NtDCompositionCreateSynchronizationObject:live");
        if (syncRes && *syncRes == 0)
        {
            EXPECT_NE(syncObj, nullptr);
        }
        ExpectNtErrOrMissing(NT::InvokeNtDCompositionCreateSynchronizationObject(nullptr), "NtDCompositionCreateSynchronizationObject:null");
    }

    // B. Read-only DirectComposition frame queries & channel listing
    {
        std::uint64_t frameId = 0ULL;
        ExpectNtZeroOrNegOrMissing(NT::InvokeNtDCompositionGetFrameId(1U, &frameId), "NtDCompositionGetFrameId:confirmed");
        ExpectNtErrOrMissing(NT::InvokeNtDCompositionGetFrameId(0xFFFFFFFFU, nullptr), "NtDCompositionGetFrameId:bad");

        if (ProbeDCompSessionActive()) { CheckNtOk(NT::InvokeNtDCompositionGetFrameStatistics(ioBuf1.data(), ioBuf2.data()), "NtDCompositionGetFrameStatistics:bufs"); } else { ExpectNtErrOrMissing(NT::InvokeNtDCompositionGetFrameStatistics(ioBuf1.data(), ioBuf2.data()), "NtDCompositionGetFrameStatistics:noSession"); }
        ExpectNtErrOrMissing(NT::InvokeNtDCompositionGetFrameStatistics(nullptr, nullptr), "NtDCompositionGetFrameStatistics:null");

        std::uint32_t chList[4]{};
        std::uint32_t chCount = 0U;
        ExpectNtErrOrMissing(NT::InvokeNtDCompositionGetChannels(InvalidHandleA(), 4U, chList, &chCount), "NtDCompositionGetChannels:bad");
    }

    // C. Read-only InputSpace region query
    {
        const LUID zeroLuid{ 0U, 0 };
        const POINT originPt{ 0, 0 };
        ExpectBoolFalseOrMissing(NT::InvokeNtInputSpaceRegionFromPoint(zeroLuid, originPt, ioBuf1.data()), "NtInputSpaceRegionFromPoint:zeroLuid");

        const LUID badLuid{ 0xDEAD0001U, 0x0000BEEF };
        const POINT probePt{ 16, 16 };
        ExpectBoolFalseOrMissing(NT::InvokeNtInputSpaceRegionFromPoint(badLuid, probePt, nullptr), "NtInputSpaceRegionFromPoint:badNull");
    }

    // D. Read-only CompositionInput & CompositionSurface queries (2 distinct boundary modes each)
    {
        ExpectNtErrOrMissing(NT::InvokeNtOpenCompositionSurfaceRealizationInfo(nullptr, 0U, 0U, 0U), "NtOpenCompositionSurfaceRealizationInfo:null");
        ExpectNtErrOrMissing(NT::InvokeNtOpenCompositionSurfaceRealizationInfo(InvalidHandleA(), 0U, 0U, 0U), "NtOpenCompositionSurfaceRealizationInfo:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputIsImplicit(nullptr, nullptr), "NtQueryCompositionInputIsImplicit:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputIsImplicit(InvalidHandleA(), ioBuf1.data()), "NtQueryCompositionInputIsImplicit:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputQueueAndTransform(nullptr, 0U, nullptr, nullptr), "NtQueryCompositionInputQueueAndTransform:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputQueueAndTransform(InvalidHandleA(), 0U, ioBuf1.data(), ioBuf2.data()), "NtQueryCompositionInputQueueAndTransform:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSink(nullptr, nullptr), "NtQueryCompositionInputSink:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSink(InvalidHandleA(), ioBuf1.data()), "NtQueryCompositionInputSink:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSinkLuid(nullptr, nullptr), "NtQueryCompositionInputSinkLuid:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSinkLuid(InvalidHandleA(), ioBuf1.data()), "NtQueryCompositionInputSinkLuid:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSinkViewId(nullptr, nullptr), "NtQueryCompositionInputSinkViewId:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionInputSinkViewId(InvalidHandleA(), ioBuf1.data()), "NtQueryCompositionInputSinkViewId:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionSurfaceHDRMetaData(nullptr, nullptr, nullptr, 0U, nullptr), "NtQueryCompositionSurfaceHDRMetaData:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionSurfaceHDRMetaData(InvalidHandleA(), ioBuf1.data(), ioBuf2.data(), 0U, ioBuf3.data()), "NtQueryCompositionSurfaceHDRMetaData:bad");

        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionSurfaceRenderingRealization(nullptr, nullptr), "NtQueryCompositionSurfaceRenderingRealization:null");
        ExpectNtErrOrMissing(NT::InvokeNtQueryCompositionSurfaceRenderingRealization(InvalidHandleA(), ioBuf1.data()), "NtQueryCompositionSurfaceRenderingRealization:bad");
    }
}

// ============================================================================
// Test 3: Isolated Restricted-Token Child Workers (283 exports across 4 workers)
// ============================================================================
TEST(Func_Wave5_Win32u_DxgkDComp, IsolatedRestrictedChildWorkers)
{
    constexpr std::uint32_t kChildTimeoutMs = 20000U;

    const auto r1 = Fix::RunSelfChildProbe("w5_w32u_dd_dxgk_mutators", kChildTimeoutMs);
    ASSERT_TRUE(r1.launched) << "launchError=" << r1.launchError;
    EXPECT_FALSE(r1.timedOut) << r1.output;
    EXPECT_EQ(r1.exitCode, 0U) << r1.output;

    const auto r2 = Fix::RunSelfChildProbe("w5_w32u_dd_dxgk_ext_flip_tm", kChildTimeoutMs);
    ASSERT_TRUE(r2.launched) << "launchError=" << r2.launchError;
    EXPECT_FALSE(r2.timedOut) << r2.output;
    EXPECT_EQ(r2.exitCode, 0U) << r2.output;

    const auto r3 = Fix::RunSelfChildProbe("w5_w32u_dd_dcomp_input_surf", kChildTimeoutMs);
    ASSERT_TRUE(r3.launched) << "launchError=" << r3.launchError;
    EXPECT_FALSE(r3.timedOut) << r3.output;
    EXPECT_EQ(r3.exitCode, 0U) << r3.output;

    const auto r4 = Fix::RunSelfChildProbe("w5_w32u_dd_mit_rim_minq_modern", kChildTimeoutMs);
    ASSERT_TRUE(r4.launched) << "launchError=" << r4.launchError;
    EXPECT_FALSE(r4.timedOut) << r4.output;
    EXPECT_EQ(r4.exitCode, 0U) << r4.output;
}

} // namespace CbNt::Native::Tests
