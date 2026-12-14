#pragma once

/// @file LayerTestHarness.h
/// @brief Shared RAII fixture context, compact descriptor tables, and SEH-safe execution helpers
///        for the 3-tier C++23 above-NTDLL intermediate layer Google Test suite
///        (`Light_*`, `PerFunction_*`, `Deep_*`).

#include "Layers/WindowsLayers.h"
#include "Native/NtCommon.h"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace testing
{
class UnitTest;
}

namespace CbNt::Layers::Tests
{
/// @brief Fixed capacity constants shared across all above-NTDLL test descriptors.
struct LayerTestLimits
{
    constexpr static std::size_t ModuleCount = 20U;
    constexpr static std::size_t MaxArity = 12U;
    constexpr static std::size_t ScratchSlotBytes = 256U;
    constexpr static std::size_t ScratchBackingBytes = 4096U;
    constexpr static std::size_t PageBytes = 4096U;
    constexpr static std::size_t DeepBufferBytes = 65536U;
    constexpr static std::uint32_t CalibratedBuildNumber = 26100U;
    constexpr static std::uint32_t SentinelLastError = 0x0BADF00DU;
    constexpr static std::uint64_t InvalidHandleValue = 0x12345678ULL;
    constexpr static std::uint64_t InvalidHwndValue = 0x00000000CAFEBABEULL;
};

/// @brief Compact DLL index codes corresponding to `CbNt::Layers::kAllLayerModules`.
struct LayerDllCode
{
    constexpr static std::uint8_t KernelBase = 0U;
    constexpr static std::uint8_t Kernel32 = 1U;
    constexpr static std::uint8_t User32 = 2U;
    constexpr static std::uint8_t AdvApi32 = 3U;
    constexpr static std::uint8_t SecHost = 4U;
    constexpr static std::uint8_t BCrypt = 5U;
    constexpr static std::uint8_t Crypt32 = 6U;
    constexpr static std::uint8_t Ole32 = 7U;
    constexpr static std::uint8_t UcrtBase = 8U;
    constexpr static std::uint8_t Ws2_32 = 9U;
    constexpr static std::uint8_t RpcRt4 = 10U;
    constexpr static std::uint8_t ComBase = 11U;
    constexpr static std::uint8_t NCrypt = 12U;
    constexpr static std::uint8_t DbgHelp = 13U;
    constexpr static std::uint8_t Gdi32Full = 14U;
    constexpr static std::uint8_t CfgMgr32 = 15U;
    constexpr static std::uint8_t DnsApi = 16U;
    constexpr static std::uint8_t WinHttp = 17U;
    constexpr static std::uint8_t ShlwApi = 18U;
    constexpr static std::uint8_t Shell32 = 19U;
};

/// @brief Descriptor for one Tier 2 per-export verification test (1 per export, 14,764 total).
struct LayerPerFunctionDescriptor
{
    const char* testName;
    const char* exportName;
    std::uint16_t ordinal;
    std::uint8_t dllCode;
    std::uint8_t exportKind;
    std::uint32_t minBuild;
    std::int16_t sysWow64RetBytes;
    std::uint8_t hasTypedWrapper;
    std::uint8_t hasLiveCall;
    std::uint8_t abiKind;
    std::uint8_t retKind;
    std::uint8_t arity;
    std::uint8_t checkGle;
    std::uint32_t expectedGle;
    std::uint64_t expectedRet;
    std::array<std::uint8_t, LayerTestLimits::MaxArity> slots;
    const char* note;
};

/// @brief Descriptor for one Tier 3 live-calibrated enum-sweep or bounds matrix test case.
struct LayerDeepSweepDescriptor
{
    const char* suiteName;
    const char* testName;
    const char* funcName;
    std::uint8_t opCode;
    std::uint8_t expectSeh;
    std::uint8_t checkGle;
    std::uint8_t reserved;
    std::uint32_t enumValue;
    std::uint32_t expectedGle;
    std::uint64_t expectedValue;
};

/// @brief Recorded behavioral drift when running on a Windows build other than `CalibratedBuildNumber`.
struct CrossBuildDriftEntry
{
    std::string kind{ "per_function" };
    std::string suite;
    std::string name;
    std::string testName{};
    std::uint64_t expectedRet{ 0ULL };
    std::uint64_t actualRet{ 0ULL };
    std::uint32_t expectedGle{ 0U };
    std::uint32_t actualGle{ 0U };
    bool checkGle{ false };
};

/// @brief Honest test-execution accounting counters displayed at runner exit.
struct LayerAccountingCounters
{
    std::atomic<std::uint32_t> passedLive{ 0U };
    std::atomic<std::uint32_t> verifiedLookupOnly{ 0U };
    std::atomic<std::uint32_t> skippedAbiOnly{ 0U };
    std::atomic<std::uint32_t> skippedNewerBuild{ 0U };
    std::atomic<std::uint32_t> skippedCrossBuildDrift{ 0U };
    std::atomic<std::uint32_t> skippedArchUnsupported{ 0U };
};

/// @brief Process-lifetime RAII fixture providing preloaded System32 modules, a PAGE_READONLY
///        guard page, and a read-only handle to the running test executable.
class LayerTestContext
{
public:
    LayerTestContext() noexcept;
    ~LayerTestContext() noexcept;

    LayerTestContext(const LayerTestContext&) = delete;
    LayerTestContext& operator=(const LayerTestContext&) = delete;
    LayerTestContext(LayerTestContext&&) = delete;
    LayerTestContext& operator=(LayerTestContext&&) = delete;

    [[nodiscard]] HMODULE Module(std::uint8_t dllCode) const noexcept;
    [[nodiscard]] void* ReadOnlyPage() const noexcept;
    [[nodiscard]] HANDLE SelfFileHandle() const noexcept;
    [[nodiscard]] const wchar_t* SelfFilePath() const noexcept;
    [[nodiscard]] HDC MemoryDc() const noexcept;
    [[nodiscard]] HBITMAP MemoryBitmap() const noexcept;
    [[nodiscard]] HRGN RectRegion() const noexcept;
    [[nodiscard]] HWND MessageHwnd() const noexcept;
    [[nodiscard]] HMENU EmptyMenu() const noexcept;
    [[nodiscard]] HKEY ReadOnlyRegKey() const noexcept;
    [[nodiscard]] HMODULE NtdllModule() const noexcept;
    [[nodiscard]] HANDLE ManualEvent() const noexcept;
    [[nodiscard]] std::uint32_t LiveBuildNumber() const noexcept;
    [[nodiscard]] std::uint32_t LiveUbr() const noexcept;

private:
    std::array<HMODULE, LayerTestLimits::ModuleCount> m_modules{};
    void* m_readOnlyPage{ nullptr };
    HANDLE m_selfFile{ INVALID_HANDLE_VALUE };
    HDC m_memDc{ nullptr };
    HBITMAP m_bitmap{ nullptr };
    HGDIOBJ m_oldBitmap{ nullptr };
    HRGN m_region{ nullptr };
    HWND m_msgHwnd{ nullptr };
    HMENU m_menu{ nullptr };
    HKEY m_roRegKey{ nullptr };
    HMODULE m_ntdllMod{ nullptr };
    HANDLE m_event{ nullptr };
    std::array<wchar_t, MAX_PATH> m_selfPath{};
    std::uint32_t m_buildNumber{ 0U };
    std::uint32_t m_ubr{ 0U };
};

/// @brief Returns the singleton RAII test context for the runner process.
[[nodiscard]] const LayerTestContext& GetLayerTestContext() noexcept;

/// @brief Returns mutable honest accounting counters for summary output.
[[nodiscard]] LayerAccountingCounters& GetLayerAccountingCounters() noexcept;

/// @brief Controls whether cross-build behavioral drifts fail (`--strict-cross-build`) instead of skipping honestly.
void SetStrictCrossBuildMode(bool enabled) noexcept;

/// @brief Returns whether `--strict-cross-build` mode is enabled.
[[nodiscard]] bool GetStrictCrossBuildMode() noexcept;

/// @brief Records a cross-build behavioral drift entry for JSON baseline export.
void RecordCrossBuildDrift(CrossBuildDriftEntry entry);

/// @brief Returns a thread-safe snapshot of recorded cross-build behavioral drifts.
[[nodiscard]] std::vector<CrossBuildDriftEntry> SnapshotCrossBuildDrifts();

/// @brief Queries Windows Update Build Revision (UBR) from HKLM CurrentVersion.
[[nodiscard]] std::uint32_t QueryLiveOsUbr() noexcept;

/// @brief Executes one Tier 2 per-function check with honest GTEST_SKIP() when live invocation is excluded.
void ExecuteLayerPerFunctionCheck(const LayerPerFunctionDescriptor& desc);

/// @brief Executes one Tier 3 calibrated enum-sweep or PAGE_READONLY bounds check.
void ExecuteLayerDeepSweepCheck(const LayerDeepSweepDescriptor& desc);

/// @brief Registers all 14,764 Tier 2 `PerFunction_*` Google Tests.
void RegisterAllLayerPerFunctionTests();

/// @brief Registers all additional verified multi-mode Tier 2B Google Tests across all 20 DLLs.
void RegisterAllLayerMultiModeTests();

/// @brief Registers all Tier 3 `Deep_*` calibrated enum-sweep and bounds Google Tests.
void RegisterAllLayerDeepSweepTests();

/// @brief Exports a cross-version comparable baseline JSON (`cbnt.baseline.v1`, suite `layers`).
void SetLayerAutoUpdateMode(bool enabled) noexcept;
[[nodiscard]] bool GetLayerAutoUpdateMode() noexcept;
[[nodiscard]] bool WriteLayersDiffsJson(const std::string& path);
[[nodiscard]] int ApplyLayerAutoUpdates(const std::string& testsDirHint, const std::string& argv0, bool dryRun);
[[nodiscard]] bool WriteLayersBaselineJson(const std::string& path, const ::testing::UnitTest* unitTest);

/// @brief SEH-isolated invocation wrapper for a raw zero-argument void* function check (used in Tier 3).
[[nodiscard]] bool RunSehReadOnlyCheck(void (*callback)(void*) noexcept, void* userData, std::uint32_t* outException) noexcept;
} // namespace CbNt::Layers::Tests
