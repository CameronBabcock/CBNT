// clang-format off
/// @file LayerDeepEnumAndBoundsTests.cpp
/// @brief Auto-generated Tier 3 (`--mode=deep`) Google Test suite executing:
///          - 1056 live-calibrated enum sweeps (`0..max+5`, `UINT32_MAX`) & `PAGE_READONLY`/bounds
///            matrix checks across 35 suites covering all 10 intermediate DLL layers.
///          - Deterministic NIST FIPS 180-4 / RFC 1321 / RFC 4122, Base64/Hex/OID round-trip,
///            cross-layer parity (`kernel32 == kernelbase`, `advapi32 == sechost`), UTF-8 codepage,
///            DPI + variadic `wsprintf`, UCRT ASCII `0..127` ctype, IEEE-754 math, `FComplex`/`DComplex`
///            & `div`/`lldiv` aggregate ABI, `strtol` base matrix, and OneCore `_o_*` alias parity.

#include "LayerTestHarness.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <string>
#include <string_view>

namespace CbNt::Layers::Tests
{
namespace
{
class LayerDeepSweepTestCase : public ::testing::Test
{
public:
    explicit LayerDeepSweepTestCase(const LayerDeepSweepDescriptor& descriptor) noexcept
        : m_descriptor{ descriptor }
    {
    }

    void TestBody() override
    {
        ExecuteLayerDeepSweepCheck(m_descriptor);
    }

private:
    const LayerDeepSweepDescriptor& m_descriptor;
};

const std::array<LayerDeepSweepDescriptor, 1056U> s_deepSweepEntries{{
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_0", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_0", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_0", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x0U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_1", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_1", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x1U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_1", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x1U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_2", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_2", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_2", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x2U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_3", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_3", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_3", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_4", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_4", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_4", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_5", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_5", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_5", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_6", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_6", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_6", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_7", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x7U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_7", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x7U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_7", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x7U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_8", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x8U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_8", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x8U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_8", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x8U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_9", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x9U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_9", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x9U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_9", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x9U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_10", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xAU, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_10", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xAU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_10", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xAU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_11", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xBU, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_11", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xBU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_11", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xBU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_12", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_12", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_12", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_13", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_13", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xDU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_13", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xDU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_14", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xEU, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_14", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xEU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_14", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xEU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_15", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xFU, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_15", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xFU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_15", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xFU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_16", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x10U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_16", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x10U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_16", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x10U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_17", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x11U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_17", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x11U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_17", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x11U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_18", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x12U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_18", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x12U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_18", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x12U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_19", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x13U, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_19", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x13U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_19", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x13U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_20", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x14U, 0x5U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_20", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_20", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_21", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_21", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_21", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_22", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x16U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_22", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x16U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_22", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x16U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_23", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x17U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_23", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x17U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_23", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x17U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_24", "GetFileInformationByHandleEx", 1U, 0U, 0U, 0U, 0x18U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_24", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x18U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_24", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x18U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_25", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x19U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_25", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x19U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_25", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x19U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_26", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x1AU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_26", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x1AU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_26", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x1AU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_27", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x1BU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_27", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x1BU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_27", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x1BU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_28", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x1CU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_28", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x1CU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_28", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x1CU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_29", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0x1DU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_29", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0x1DU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_29", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0x1DU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "ValidBuf4K_UINT32_MAX", "GetFileInformationByHandleEx", 1U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "Undersized1B_UINT32_MAX", "GetFileInformationByHandleEx", 2U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileInfoEx", "InvalidHandle_UINT32_MAX", "GetFileInformationByHandleEx", 3U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Bounds", "GetFileInformationByHandleEx_ReadOnlyOut_0", "GetFileInformationByHandleEx", 52U, 0U, 1U, 0U, 0x0U, 0x3E6U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_0", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_0", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_0", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_1", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_1", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_1", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_2", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_2", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_2", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_3", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x3U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_3", "GetProcessInformation", 6U, 0U, 0U, 0U, 0x3U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_3", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x3U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_4", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x4U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_4", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x4U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_4", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x4U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_5", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_5", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_5", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_6", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_6", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_6", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_7", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x7U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_7", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x7U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_7", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x7U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_8", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x8U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_8", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x8U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_8", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x8U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_9", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x9U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_9", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x9U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_9", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x9U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_10", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_10", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_10", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_11", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xBU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_11", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xBU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_11", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xBU, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_12", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_12", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_12", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_13", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_13", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_13", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_14", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_14", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_14", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_15", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_15", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_15", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_16", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x10U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_16", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x10U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_16", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x10U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_17", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x11U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_17", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x11U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_17", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x11U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_18", "GetProcessInformation", 5U, 0U, 1U, 0U, 0x12U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_18", "GetProcessInformation", 6U, 0U, 1U, 0U, 0x12U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_18", "GetProcessInformation", 7U, 0U, 1U, 0U, 0x12U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "ValidBuf256_UINT32_MAX", "GetProcessInformation", 5U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "Undersized1B_UINT32_MAX", "GetProcessInformation", 6U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ProcInfo", "InvalidHandle_UINT32_MAX", "GetProcessInformation", 7U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Bounds", "GetProcessInformation_ReadOnlyOut_0", "GetProcessInformation", 53U, 0U, 1U, 0U, 0x0U, 0x3E6U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_0", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_0", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_0", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x0U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_1", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x1U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_1", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x1U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_1", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x1U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_2", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_2", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_2", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x2U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_3", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x3U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_3", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x3U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_3", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x3U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_4", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_4", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_4", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_5", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_5", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_5", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_6", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_6", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_6", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_7", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x7U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_7", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x7U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_7", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x7U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_8", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x8U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_8", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x8U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_8", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x8U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_9", "GetThreadInformation", 8U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_9", "GetThreadInformation", 9U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_9", "GetThreadInformation", 10U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_10", "GetThreadInformation", 8U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_10", "GetThreadInformation", 9U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_10", "GetThreadInformation", 10U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "ValidBuf64_UINT32_MAX", "GetThreadInformation", 8U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "Undersized1B_UINT32_MAX", "GetThreadInformation", 9U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ThreadInfo", "InvalidHandle_UINT32_MAX", "GetThreadInformation", 10U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Bounds", "GetThreadInformation_ReadOnlyOut_0", "GetThreadInformation", 54U, 0U, 1U, 0U, 0x0U, 0x3E6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_0", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_0", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_1", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_1", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_2", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_2", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_3", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x3U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_3", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x3U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_4", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_4", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x4U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_5", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x5U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_5", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x5U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_6", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x6U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_6", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x6U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_7", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x7U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_7", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x7U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_8", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x8U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_8", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x8U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_9", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_9", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x9U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_10", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xAU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_10", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xAU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_11", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xBU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_11", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xBU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_12", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xCU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_12", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xCU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_13", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xDU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_13", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xDU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_14", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_14", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_15", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xFU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_15", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xFU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_16", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x10U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_16", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x10U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_17", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x11U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_17", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x11U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_18", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x12U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_18", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x12U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_19", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x13U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_19", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x13U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_20", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_20", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_21", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x15U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_21", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x15U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_22", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x16U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_22", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x16U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_23", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x17U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_23", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x17U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_24", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x18U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_24", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x18U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_25", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x19U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_25", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x19U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_26", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1AU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_26", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1AU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_27", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1BU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_27", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1BU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_28", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1CU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_28", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1CU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_29", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1DU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_29", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1DU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_30", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1EU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_30", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1EU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_31", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x1FU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_31", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x1FU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_32", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x20U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_32", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x20U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_33", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x21U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_33", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x21U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_34", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x22U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_34", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x22U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_35", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x23U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_35", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x23U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_36", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x24U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_36", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x24U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_37", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x25U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_37", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x25U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_38", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x26U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_38", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x26U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_39", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x27U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_39", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x27U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_40", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x28U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_40", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x28U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_41", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x29U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_41", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x29U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_42", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2AU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_42", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2AU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_43", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2BU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_43", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2BU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_44", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2CU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_44", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2CU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_45", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2DU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_45", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2DU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_46", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2EU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_46", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2EU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_47", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x2FU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_47", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x2FU, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_48", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x30U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_48", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x30U, 0x6U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_49", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x31U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_49", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x31U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_50", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x32U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_50", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x32U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_51", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x33U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_51", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x33U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_52", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x34U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_52", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x34U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_53", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x35U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_53", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x35U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_54", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x36U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_54", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x36U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_55", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x37U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_55", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x37U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_56", "GetTokenInformation", 11U, 0U, 1U, 0U, 0x38U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_56", "GetTokenInformation", 12U, 0U, 1U, 0U, 0x38U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "ZeroLenCurToken_UINT32_MAX", "GetTokenInformation", 11U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_TokenInfo", "InvalidHandle_UINT32_MAX", "GetTokenInformation", 12U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Bounds", "GetTokenInformation_ReadOnlyOut_1", "GetTokenInformation", 55U, 0U, 1U, 0U, 0x1U, 0x3E6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_0", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_0", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_1", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_1", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_2", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_2", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_3", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x3U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_3", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x3U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_4", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_4", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x4U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_5", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x5U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_5", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x5U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_6", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x6U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_6", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x6U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_7", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x7U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_7", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x7U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_8", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x8U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_8", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x8U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_9", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_9", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x9U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_10", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xAU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_10", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xAU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_11", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xBU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_11", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xBU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_12", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xCU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_12", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xCU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_13", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xDU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_13", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xDU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_14", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_14", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_15", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xFU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_15", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xFU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_16", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x10U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_16", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x10U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_17", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x11U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_17", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x11U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_18", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x12U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_18", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x12U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_19", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x13U, 0x18U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_19", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x13U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_20", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_20", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x14U, 0x18U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_21", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x15U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_21", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x15U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_22", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x16U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_22", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x16U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_23", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x17U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_23", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x17U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_24", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x18U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_24", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x18U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_25", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x19U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_25", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x19U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_26", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1AU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_26", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1AU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_27", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1BU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_27", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1BU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_28", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1CU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_28", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1CU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_29", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1DU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_29", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1DU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_30", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1EU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_30", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1EU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_31", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x1FU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_31", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x1FU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_32", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x20U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_32", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x20U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_33", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x21U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_33", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x21U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_34", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x22U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_34", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x22U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_35", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x23U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_35", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x23U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_36", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x24U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_36", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x24U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_37", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x25U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_37", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x25U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_38", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x26U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_38", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x26U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_39", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x27U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_39", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x27U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_40", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x28U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_40", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x28U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_41", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x29U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_41", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x29U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_42", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2AU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_42", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2AU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_43", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2BU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_43", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2BU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_44", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2CU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_44", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2CU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_45", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2DU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_45", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2DU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_46", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2EU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_46", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2EU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_47", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x2FU, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_47", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x2FU, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_48", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x30U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_48", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x30U, 0x6U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_49", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x31U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_49", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x31U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_50", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x32U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_50", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x32U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_51", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x33U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_51", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x33U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_52", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x34U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_52", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x34U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_53", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x35U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_53", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x35U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_54", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x36U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_54", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x36U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_55", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x37U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_55", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x37U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_56", "GetTokenInformation", 13U, 0U, 1U, 0U, 0x38U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_56", "GetTokenInformation", 14U, 0U, 1U, 0U, 0x38U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "ZeroLenCurToken_UINT32_MAX", "GetTokenInformation", 13U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_TokenInfo", "InvalidHandle_UINT32_MAX", "GetTokenInformation", 14U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_0", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_0", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x0U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_1", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_1", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_2", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_2", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x2U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_3", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x3U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_3", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_4", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x4U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_4", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_5", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_5", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_6", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x6U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_6", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_7", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x7U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_7", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x7U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_8", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x8U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_8", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x8U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_9", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x9U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_9", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_10", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xAU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_10", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_11", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xBU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_11", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xBU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_12", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xCU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_12", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_13", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xDU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_13", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_14", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xEU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_14", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_15", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0xFU, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_15", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_16", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x10U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_16", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x10U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_17", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x11U, 0x32U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_17", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x11U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_18", "GetProcessMitigationPolicy", 15U, 0U, 0U, 0U, 0x12U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_18", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x12U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_19", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x13U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_19", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x13U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_20", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x14U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_20", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x14U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_21", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_21", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_22", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x16U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_22", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x16U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_23", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x17U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_23", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x17U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_24", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x18U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_24", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x18U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_25", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x19U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_25", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x19U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_26", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0x1AU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_26", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0x1AU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Size4B_UINT32_MAX", "GetProcessMitigationPolicy", 15U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Mitigation", "Undersized1B_UINT32_MAX", "GetProcessMitigationPolicy", 16U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_Bounds", "GetProcessMitigationPolicy_ReadOnlyOut_1", "GetProcessMitigationPolicy", 56U, 1U, 0U, 0U, 0x1U, 0x0U, 0xC0000005ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_0", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x0U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_1", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x1U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_2", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x2U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_3", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x3U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_4", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x4U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_5", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x5U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_6", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x6U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_7", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x7U, 0xEAU, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_8", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x8U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_9", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0x9U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_10", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0xAU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_11", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0xBU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_12", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0xCU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_13", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0xDU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_ComputerName", "ZeroLen_UINT32_MAX", "GetComputerNameExW", 17U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_0", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x0U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_0", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x0U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_1", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_1", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_2", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x2U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_2", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x2U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_3", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x3U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_3", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x3U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_4", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_4", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_5", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x5U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_5", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x5U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_6", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x6U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_6", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x6U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_7", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x7U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_7", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x7U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_8", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x8U, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_8", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x8U, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_9", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0x9U, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_9", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0x9U, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_10", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0xAU, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_10", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0xAU, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_65535", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0xFFFFU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_65535", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0xFFFFU, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "ZeroLen_UINT32_MAX", "GetLogicalProcessorInformationEx", 18U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_LogProc", "Undersized1B_UINT32_MAX", "GetLogicalProcessorInformationEx", 19U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x1FU, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_0", "GetFileAttributesExW", 20U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_0", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x0U, 0x3U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_1", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_1", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x1U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_2", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x2U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_2", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x2U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_3", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_3", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x3U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_4", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_4", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x4U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_5", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_5", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x5U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_6", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_6", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0x6U, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "SelfExe_UINT32_MAX", "GetFileAttributesExW", 20U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_FileAttrEx", "Nonexistent_UINT32_MAX", "GetFileAttributesExW", 21U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_0", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x0U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_0", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x0U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_1", "GetNLSVersionEx", 22U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_1", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_2", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x2U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_2", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x2U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_3", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x3U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_3", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x3U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_4", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x4U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_4", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_5", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x5U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_5", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x5U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_6", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x6U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_6", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x6U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_7", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x7U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_7", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x7U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_8", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0x8U, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_8", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0x8U, 0x7AU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "EnUs32B_UINT32_MAX", "GetNLSVersionEx", 22U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x3ECU, 0x0ULL },
    { "Deep_KernelBase_NlsVersion", "BadSize4B_UINT32_MAX", "GetNLSVersionEx", 23U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_0", "GetVersionExW", 24U, 0U, 1U, 0U, 0x0U, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_4", "GetVersionExW", 24U, 0U, 1U, 0U, 0x4U, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_148", "GetVersionExW", 24U, 0U, 1U, 0U, 0x94U, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_276", "GetVersionExW", 24U, 0U, 0U, 0U, 0x114U, 0x0U, 0x1ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_284", "GetVersionExW", 24U, 0U, 0U, 0U, 0x11CU, 0x0U, 0x1ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_512", "GetVersionExW", 24U, 0U, 1U, 0U, 0x200U, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_VersionBounds", "CbSize_UINT32_MAX", "GetVersionExW", 24U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x7AU, 0x0ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_0", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x0U, 0x0U, 0x0ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_258", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x102U, 0x5B4U, 0x5B4ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_259", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x103U, 0x3E5U, 0x3E5ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_80000005", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x80000005U, 0xEAU, 0xEAULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_80000006", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x80000006U, 0x12U, 0x12ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_8000001A", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x8000001AU, 0x103U, 0x103ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000001", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000001U, 0x1FU, 0x1FULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000002", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000002U, 0x1U, 0x1ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000003", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000003U, 0x57U, 0x57ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000004", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000004U, 0x18U, 0x18ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000005", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000005U, 0x3E6U, 0x3E6ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000008", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000008U, 0x6U, 0x6ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000000D", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000000DU, 0x57U, 0x57ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000000F", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000000FU, 0x2U, 0x2ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000010", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000010U, 0x1U, 0x1ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000011", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000011U, 0x26U, 0x26ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000017", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000017U, 0x8U, 0x8ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000022", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000022U, 0x5U, 0x5ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000023", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000023U, 0x7AU, 0x7AULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000024", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000024U, 0x6U, 0x6ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000033", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000033U, 0x7BU, 0x7BULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000034", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000034U, 0x2U, 0x2ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000035", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000035U, 0xB7U, 0xB7ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000039", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000039U, 0xA1U, 0xA1ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000003A", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000003AU, 0x3U, 0x3ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000003B", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000003BU, 0xA1U, 0xA1ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000043", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000043U, 0x20U, 0x20ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000061", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000061U, 0x522U, 0x522ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000006D", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000006DU, 0x52EU, 0x52EULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000071", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000071U, 0x532U, 0x532ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000078", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000078U, 0x539U, 0x539ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000079", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000079U, 0x53AU, 0x53AULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000007C", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000007CU, 0x3F0U, 0x3F0ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000007F", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000007FU, 0x70U, 0x70ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000095", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000095U, 0x216U, 0x216ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000009A", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000009AU, 0x5AAU, 0x5AAULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C00000A5", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC00000A5U, 0x542U, 0x542ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C00000BB", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC00000BBU, 0x32U, 0x32ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000120", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000120U, 0x3E3U, 0x3E3ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000135", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000135U, 0x7EU, 0x7EULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000139", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000139U, 0x7FU, 0x7FULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000014B", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000014BU, 0x6DU, 0x6DULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000234", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000234U, 0x775U, 0x775ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_80000002", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0x80000002U, 0x3E6U, 0x3E6ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C0000077", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC0000077U, 0x538U, 0x538ULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000FFFE", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000FFFEU, 0x13DU, 0x13DULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_Hex_C000FFFF", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xC000FFFFU, 0x13DU, 0x13DULL },
    { "Deep_Kernel32_NtStatusMap", "MapAndSetGle_UINT32_MAX", "BaseSetLastNTError", 25U, 0U, 1U, 0U, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_0", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_1", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_2", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_3", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_4", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x4U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_5", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_6", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x6U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_7", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x7U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_8", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x8U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_9", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x9U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_10", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xAU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_11", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xBU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_12", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xCU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_13", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xDU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_14", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xEU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_15", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0xFU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_16", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x10U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_17", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x11U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_18", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x12U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_19", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x13U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_20", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x14U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_21", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x15U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_22", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x16U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_23", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x17U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_24", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x18U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_25", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x19U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_26", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1AU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_27", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1BU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_28", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1CU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_29", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1DU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_30", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1EU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_31", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x1FU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_32", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x20U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_33", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x21U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_34", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x22U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_35", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x23U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_36", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x24U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_37", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x25U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_38", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x26U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_39", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x27U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_40", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x28U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_41", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x29U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_42", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2AU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_43", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2BU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_44", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2CU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_45", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2DU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_46", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2EU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_47", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x2FU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_48", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x30U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_49", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x31U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_50", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x32U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_51", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x33U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_52", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x34U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_53", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x35U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_54", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x36U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_55", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x37U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_56", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x38U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_57", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x39U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_58", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3AU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_59", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3BU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_60", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3CU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_61", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3DU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_62", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3EU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_63", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x3FU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_64", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x40U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_65", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x41U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_66", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x42U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_67", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x43U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_68", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x44U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_69", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x45U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_70", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x46U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_71", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x47U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_72", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x48U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_73", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x49U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_74", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x4AU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_75", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x4BU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_76", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x4CU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_77", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x4DU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_78", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x4EU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_79", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x4FU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_80", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x50U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_81", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x51U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_82", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x52U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_83", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x53U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_84", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x54U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_85", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x55U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_86", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x56U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_87", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x57U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_88", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x58U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_89", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x59U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_90", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5AU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_91", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5BU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_92", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5CU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_93", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5DU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_94", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5EU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_95", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x5FU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_96", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x60U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_97", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x61U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_98", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x62U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_99", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x63U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_100", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x64U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_101", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x65U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_102", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x66U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_103", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x67U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_104", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x68U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_105", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x69U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_106", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x6AU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_107", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x6BU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_108", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x6CU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_109", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x6DU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_110", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x6EU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_111", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x6FU, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_112", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x70U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_113", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x71U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_114", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x72U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_115", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x73U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_116", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x74U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_117", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x75U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_118", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x76U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_119", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x77U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_120", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x78U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_121", "CreateWellKnownSid", 27U, 0U, 0U, 0U, 0x79U, 0x0U, 0x1ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_122", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7AU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_123", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7BU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_124", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7CU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_125", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7DU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_126", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7EU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_127", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x7FU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_128", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x80U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_129", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x81U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_130", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0x82U, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_WellKnownSid", "NullDomainBuf68_UINT32_MAX", "CreateWellKnownSid", 27U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_AdvApi32_Bounds", "Undersized1B_1", "CreateWellKnownSid", 28U, 0U, 1U, 0U, 0x1U, 0x7AU, 0x0ULL },
    { "Deep_AdvApi32_Bounds", "ReadOnlyOut_1", "CreateWellKnownSid", 29U, 1U, 0U, 0U, 0x1U, 0x0U, 0xC0000005ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_0", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x0U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_1", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x1U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_2", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x2U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_3", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x3U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_4", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x4U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_5", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x5U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_6", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x6U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_7", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x7U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_8", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x8U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_9", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x9U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_10", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xAU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_11", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xBU, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_12", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xCU, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_13", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xDU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_14", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xEU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_15", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xFU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_16", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0x10U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceCfg2", "InvalidHandle_UINT32_MAX", "QueryServiceConfig2W", 30U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_0", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x0U, 0x6U, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_1", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x1U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_2", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x2U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_3", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x3U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_4", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x4U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_5", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x5U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_6", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0x6U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_ServiceStatus", "InvalidHandle_UINT32_MAX", "QueryServiceStatusEx", 31U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_0", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x0U, 0x6U, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_1", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x1U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_2", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x2U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_3", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x3U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_4", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x4U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_5", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x5U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_6", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0x6U, 0x7CU, 0x0ULL },
    { "Deep_SecHost_EnumServices", "InvalidHandle_UINT32_MAX", "EnumServicesStatusExW", 32U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x7CU, 0x0ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_0", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x0U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_1", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_2", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x2U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_3", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x3U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_4", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x4U, 0x0U, 0x1069ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_5", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x5U, 0x0U, 0x18ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_6", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x6U, 0x0U, 0x7AULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_7", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x7U, 0x0U, 0x18ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_8", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x8U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_9", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x9U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_10", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xAU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_11", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xBU, 0x0U, 0x18ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_12", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xCU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_13", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xDU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_14", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xEU, 0x0U, 0x57ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_15", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xFU, 0x0U, 0x18ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_16", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x10U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_17", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x11U, 0x0U, 0x0ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_18", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x12U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_19", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x13U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_20", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x14U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_21", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x15U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_22", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x16U, 0x0U, 0x57ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_23", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x17U, 0x0U, 0x57ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_24", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x18U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_25", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x19U, 0x0U, 0x0ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_26", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1AU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_27", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1BU, 0x0U, 0x0ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_28", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1CU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_29", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1DU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_30", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1EU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_31", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x1FU, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_32", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x20U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_33", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x21U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_34", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0x22U, 0x0U, 0x32ULL },
    { "Deep_SecHost_TraceInfo", "ZeroTraceId_UINT32_MAX", "TraceQueryInformation", 33U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x32ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE2", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE2U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE2", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE2U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE3", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE3U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE3", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE3U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE4", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE4U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE4", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE4U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE5", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE5U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE5", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE5U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE6", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE6U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE6", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE6U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE7", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE7U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE7", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE7U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE8", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE8U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE8", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE8U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFE9", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFE9U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFE9", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFE9U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFEA", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFEAU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFEA", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFEAU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFEB", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFEBU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFEB", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFEBU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFEC", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFECU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFEC", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFECU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFED", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFEDU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFED", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFEDU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFEE", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFEEU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFEE", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFEEU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFEF", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFEFU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFEF", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFEFU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF0", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF0U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF0", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF0U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF1", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF1U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF1", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF1U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF2", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF2U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF2", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF2U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF3", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF3U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF3", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF3U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF4", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF4U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF4", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF4U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF5", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF5U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF5", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF5U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF6", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF6U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF6", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF6U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF7", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF7U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF7", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF7U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF8", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF8U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF8", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF8U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFF9", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFF9U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFF9", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFF9U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFFA", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFAU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFFA", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFAU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFFB", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFBU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFFB", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFBU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFFC", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFCU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFFC", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFCU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFFD", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFDU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFFD", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFDU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_Hex_FFFFFFFE", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFEU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_Hex_FFFFFFFE", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFEU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_UINT32_MAX", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_UINT32_MAX", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_0", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x0U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_0", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x0U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_1", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x1U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_1", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x1U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_2", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x2U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_2", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x2U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_3", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x3U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_3", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x3U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_4", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x4U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_4", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x4U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_5", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x5U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_5", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x5U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_6", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x6U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_6", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x6U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_7", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x7U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_7", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x7U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_8", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x8U, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_8", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x8U, 0x578U, 0x0ULL },
    { "Deep_User32_WindowLong", "InvalidHwnd_INT32_MAX", "GetWindowLongPtrW", 34U, 0U, 1U, 0U, 0x7FFFFFFFU, 0x578U, 0x0ULL },
    { "Deep_User32_ClassLong", "InvalidHwnd_INT32_MAX", "GetClassLongPtrW", 35U, 0U, 1U, 0U, 0x7FFFFFFFU, 0x578U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_Hex_FFFFFFFE", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0xFFFFFFFEU, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_UINT32_MAX", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_101", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x65U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_102", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x66U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_103", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x67U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_104", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x68U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_105", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x69U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_110", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x6EU, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_1000", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x3E8U, 0x0U, 0x0ULL },
    { "Deep_User32_SysMetricsOor", "OutOfRange_INT32_MAX", "GetSystemMetrics", 36U, 0U, 0U, 0U, 0x7FFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_Hex_FFFFFFFE", "GetSysColor", 37U, 0U, 0U, 0U, 0xFFFFFFFEU, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_UINT32_MAX", "GetSysColor", 37U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_31", "GetSysColor", 37U, 0U, 0U, 0U, 0x1FU, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_32", "GetSysColor", 37U, 0U, 0U, 0U, 0x20U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_33", "GetSysColor", 37U, 0U, 0U, 0U, 0x21U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_34", "GetSysColor", 37U, 0U, 0U, 0U, 0x22U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_35", "GetSysColor", 37U, 0U, 0U, 0U, 0x23U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_36", "GetSysColor", 37U, 0U, 0U, 0U, 0x24U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_100", "GetSysColor", 37U, 0U, 0U, 0U, 0x64U, 0x0U, 0x0ULL },
    { "Deep_User32_SysColorOor", "OutOfRange_INT32_MAX", "GetSysColor", 37U, 0U, 0U, 0U, 0x7FFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_0", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1CULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_1", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x1U, 0x0U, 0xBBULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_2", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x2U, 0x0U, 0xDULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_3", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x3U, 0x0U, 0xBBULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_4", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x4U, 0x0U, 0x1CULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_5", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x5U, 0x0U, 0x0ULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_6", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x6U, 0x0U, 0x0ULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_7", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x7U, 0x0U, 0x0ULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_8", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0x8U, 0x0U, 0x0ULL },
    { "Deep_User32_MapVirtualKey", "VkReturn_UINT32_MAX", "MapVirtualKeyW", 38U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32752", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF0U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32753", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF1U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32754", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF2U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32755", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF3U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32756", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF4U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_32757", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0x7FF5U, 0x57U, 0x0ULL },
    { "Deep_User32_SpiOor", "OutOfRange_UINT32_MAX", "SystemParametersInfoW", 39U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_0", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x0U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_1", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x1U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_2", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x2U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_3", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x3U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_4", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x4U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_5", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x5U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_6", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x6U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_7", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x7U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_8", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x8U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_9", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0x9U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_10", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0xAU, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_11", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0xBU, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_12", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0xCU, 0x0U, 0x0ULL },
    { "Deep_BCrypt_EnumAlgs", "OpMask_UINT32_MAX", "BCryptEnumAlgorithms", 40U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0xC000000DULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_0", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x0U, 0x0U, 0xC0000008ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_1", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x1U, 0x0U, 0xC0000008ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_2", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x2U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_3", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x3U, 0x0U, 0x0ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_4", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x4U, 0x0U, 0xC0000008ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_5", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x5U, 0x0U, 0xC0000008ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_6", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x6U, 0x0U, 0xC000000DULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_7", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x7U, 0x0U, 0xC000000DULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_8", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0x8U, 0x0U, 0xC0000008ULL },
    { "Deep_BCrypt_GenRandomFlags", "Buf16_UINT32_MAX", "BCryptGenRandom", 41U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0xC000000DULL },
    { "Deep_BCrypt_Bounds", "NullBufLen16_2", "BCryptGenRandom", 42U, 0U, 0U, 0U, 0x2U, 0x0U, 0xC000000DULL },
    { "Deep_BCrypt_Bounds", "ReadOnlyOut_2", "BCryptGenRandom", 43U, 1U, 0U, 0U, 0x2U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_0", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x0U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_1", "CryptStringToBinaryW", 44U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_2", "CryptStringToBinaryW", 44U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_3", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x3U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_4", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x4U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_5", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x5U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_6", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x6U, 0xDU, 0x1ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_7", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x7U, 0xDU, 0x1ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_8", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x8U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_9", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x9U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_10", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xAU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_11", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xBU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_12", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xCU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_13", "CryptStringToBinaryW", 44U, 0U, 0U, 0U, 0xDU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_14", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xEU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_15", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xFU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_16", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x10U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_17", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x11U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_18", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0x12U, 0xDU, 0x0ULL },
    { "Deep_Crypt32_StrToBin", "Base64Hello_UINT32_MAX", "CryptStringToBinaryW", 44U, 0U, 1U, 0U, 0xFFFFFFFFU, 0xDU, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_0", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_1", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_2", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_3", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x3U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_4", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x4U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_5", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x5U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_6", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x6U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_7", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x7U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_8", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x8U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_9", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0x9U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_10", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0xAU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_11", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0xBU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_12", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0xCU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_13", "CryptBinaryToStringW", 45U, 0U, 0U, 0U, 0xDU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_14", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0xEU, 0x57U, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_15", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0xFU, 0x57U, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_16", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0x10U, 0x57U, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_17", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0x11U, 0x57U, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_18", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0x12U, 0x57U, 0x0ULL },
    { "Deep_Crypt32_BinToStr", "Hello5B_UINT32_MAX", "CryptBinaryToStringW", 45U, 0U, 1U, 0U, 0xFFFFFFFFU, 0x57U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_0", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x0U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_1", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x1U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_2", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x2U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_3", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x3U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_4", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x4U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_5", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x5U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_6", "CryptFindOIDInfo", 46U, 1U, 0U, 0U, 0x6U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_7", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x7U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_8", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x8U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_9", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0x9U, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_10", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0xAU, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_11", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0xBU, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_12", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0xCU, 0x0U, 0x0ULL },
    { "Deep_Crypt32_FindOidInfo", "Sha256Oid_UINT32_MAX", "CryptFindOIDInfo", 46U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x0ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_0", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0x0U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_1", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x1U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_2", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x2U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_3", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x3U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_4", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x4U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_5", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x5U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_6", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x6U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_7", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x7U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_8", "CertGetNameStringW", 47U, 1U, 0U, 0U, 0x8U, 0x0U, 0xC0000005ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_9", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0x9U, 0x0U, 0x1ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_10", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0xAU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_11", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0xBU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_12", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0xCU, 0x0U, 0x1ULL },
    { "Deep_Crypt32_CertNameStr", "NullCtx_UINT32_MAX", "CertGetNameStringW", 47U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0x1ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_0", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x0U, 0x0U, 0x0ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_1", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x1U, 0x0U, 0x0ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_16", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x10U, 0x0U, 0x0ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_37", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x25U, 0x0U, 0x0ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_38", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x26U, 0x0U, 0x0ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_39", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x27U, 0x0U, 0x27ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_40", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x28U, 0x0U, 0x27ULL },
    { "Deep_Ole32_StringFromGuid2", "BufLen_64", "StringFromGUID2", 48U, 0U, 0U, 0U, 0x40U, 0x0U, 0x27ULL },
    { "Deep_Ole32_Bounds", "ReadOnlyOut_39", "StringFromGUID2", 49U, 1U, 0U, 0U, 0x27U, 0x0U, 0xC0000005ULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_0", "InetPtonW", 50U, 0U, 0U, 0U, 0x0U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_0", "InetPtonW", 51U, 0U, 0U, 0U, 0x0U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_1", "InetPtonW", 50U, 0U, 0U, 0U, 0x1U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_1", "InetPtonW", 51U, 0U, 0U, 0U, 0x1U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_2", "InetPtonW", 50U, 0U, 0U, 0U, 0x2U, 0x0U, 0x1ULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_2", "InetPtonW", 51U, 0U, 0U, 0U, 0x2U, 0x0U, 0x0ULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_10", "InetPtonW", 50U, 0U, 0U, 0U, 0xAU, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_10", "InetPtonW", 51U, 0U, 0U, 0U, 0xAU, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_23", "InetPtonW", 50U, 0U, 0U, 0U, 0x17U, 0x0U, 0x0ULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_23", "InetPtonW", 51U, 0U, 0U, 0U, 0x17U, 0x0U, 0x1ULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_32", "InetPtonW", 50U, 0U, 0U, 0U, 0x20U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_32", "InetPtonW", 51U, 0U, 0U, 0U, 0x20U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_99", "InetPtonW", 50U, 0U, 0U, 0U, 0x63U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_99", "InetPtonW", 51U, 0U, 0U, 0U, 0x63U, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_INT32_MAX", "InetPtonW", 50U, 0U, 0U, 0U, 0x7FFFFFFFU, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_INT32_MAX", "InetPtonW", 51U, 0U, 0U, 0U, 0x7FFFFFFFU, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV4_UINT32_MAX", "InetPtonW", 50U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0xFFFFFFFFULL },
    { "Deep_Ws2_32_InetPtonW", "LoopbackV6_UINT32_MAX", "InetPtonW", 51U, 0U, 0U, 0U, 0xFFFFFFFFU, 0x0U, 0xFFFFFFFFULL },
}};
} // namespace

// ---------------------------------------------------------------------------
// Tier 3 Deterministic NIST / RFC / Round-Trip / Bounds / Cross-Layer Parity
// ---------------------------------------------------------------------------

namespace
{
[[nodiscard]] std::int32_t ComputeBCryptDigest(
    const wchar_t* const algId,
    const std::string_view input,
    std::uint8_t* const digest,
    const std::uint32_t digestLen) noexcept
{
    void* alg = nullptr;
    const auto oSt = BCrypt::InvokeBCryptOpenAlgorithmProvider(&alg, algId, nullptr, 0U);
    if (!oSt.has_value() || *oSt != 0 || alg == nullptr)
    {
        return oSt.has_value() ? *oSt : -1;
    }
    std::array<std::uint8_t, 64U> mutableMsg{};
    const std::uint32_t len = static_cast<std::uint32_t>(input.size());
    if (len > 0U && len <= mutableMsg.size())
    {
        std::memcpy(mutableMsg.data(), input.data(), len);
    }
    const auto hSt = BCrypt::InvokeBCryptHash(alg, nullptr, 0U, mutableMsg.data(), len, digest, digestLen);
    static_cast<void>(BCrypt::InvokeBCryptCloseAlgorithmProvider(alg, 0U));
    return hSt.has_value() ? *hSt : -1;
}
} // namespace

TEST(Deep_BCrypt_NistKat, Sha256EmptyAndAbcMatchFips180_4)
{
    constexpr std::array<std::uint8_t, 32U> kSha256Empty{
        0xE3U, 0xB0U, 0xC4U, 0x42U, 0x98U, 0xFCU, 0x1CU, 0x14U,
        0x9AU, 0xFBU, 0xF4U, 0xC8U, 0x99U, 0x6FU, 0xB9U, 0x24U,
        0x27U, 0xAEU, 0x41U, 0xE4U, 0x64U, 0x9BU, 0x93U, 0x4CU,
        0xA4U, 0x95U, 0x99U, 0x1BU, 0x78U, 0x52U, 0xB8U, 0x55U,
    };
    constexpr std::array<std::uint8_t, 32U> kSha256Abc{
        0xBAU, 0x78U, 0x16U, 0xBFU, 0x8FU, 0x01U, 0xCFU, 0xEAU,
        0x41U, 0x41U, 0x40U, 0xDEU, 0x5DU, 0xAEU, 0x22U, 0x23U,
        0xB0U, 0x03U, 0x61U, 0xA3U, 0x96U, 0x17U, 0x7AU, 0x9CU,
        0xB4U, 0x10U, 0xFFU, 0x61U, 0xF2U, 0x00U, 0x15U, 0xADU,
    };
    std::array<std::uint8_t, 32U> out{};
    EXPECT_EQ(ComputeBCryptDigest(L"SHA256", "", out.data(), 32U), 0);
    EXPECT_EQ(out, kSha256Empty);
    EXPECT_EQ(ComputeBCryptDigest(L"SHA256", "abc", out.data(), 32U), 0);
    EXPECT_EQ(out, kSha256Abc);
    // Undersized output buffer must fail with STATUS_INVALID_PARAMETER (0xC000000D)
    EXPECT_EQ(ComputeBCryptDigest(L"SHA256", "abc", out.data(), 16U), static_cast<std::int32_t>(0xC000000DL));
}

TEST(Deep_BCrypt_NistKat, Sha512AndMd5AbcMatchStandardVectors)
{
    constexpr std::array<std::uint8_t, 16U> kMd5Abc{
        0x90U, 0x01U, 0x50U, 0x98U, 0x3CU, 0xD2U, 0x4FU, 0xB0U,
        0xD6U, 0x96U, 0x3FU, 0x7DU, 0x28U, 0xE1U, 0x7FU, 0x72U,
    };
    std::array<std::uint8_t, 16U> md5Out{};
    EXPECT_EQ(ComputeBCryptDigest(L"MD5", "abc", md5Out.data(), 16U), 0);
    EXPECT_EQ(md5Out, kMd5Abc);

    constexpr std::array<std::uint8_t, 64U> kSha512Abc{
        0xDDU, 0xAFU, 0x35U, 0xA1U, 0x93U, 0x61U, 0x7AU, 0xBAU,
        0xCCU, 0x41U, 0x73U, 0x49U, 0xAEU, 0x20U, 0x41U, 0x31U,
        0x12U, 0xE6U, 0xFAU, 0x4EU, 0x89U, 0xA9U, 0x7EU, 0xA2U,
        0x0AU, 0x9EU, 0xEEU, 0xE6U, 0x4BU, 0x55U, 0xD3U, 0x9AU,
        0x21U, 0x92U, 0x99U, 0x2AU, 0x27U, 0x4FU, 0xC1U, 0xA8U,
        0x36U, 0xBAU, 0x3CU, 0x23U, 0xA3U, 0xFEU, 0xEBU, 0xBDU,
        0x45U, 0x4DU, 0x44U, 0x23U, 0x64U, 0x3CU, 0xE8U, 0x0EU,
        0x2AU, 0x9AU, 0xC9U, 0x4FU, 0xA5U, 0x4CU, 0xA4U, 0x9FU,
    };
    std::array<std::uint8_t, 64U> sha512Out{};
    EXPECT_EQ(ComputeBCryptDigest(L"SHA512", "abc", sha512Out.data(), 64U), 0);
    EXPECT_EQ(sha512Out, kSha512Abc);
}

TEST(Deep_BCrypt_Properties, AlgorithmMatrixAndPropertyBounds)
{
    struct AlgExpect
    {
        const wchar_t* id;
        const wchar_t* prop;
        std::uint32_t expectedVal;
    };
    constexpr std::array<AlgExpect, 6U> kCases{{
        { L"SHA1", L"HashDigestLength", 20U },
        { L"SHA256", L"HashDigestLength", 32U },
        { L"SHA384", L"HashDigestLength", 48U },
        { L"SHA512", L"HashDigestLength", 64U },
        { L"MD5", L"HashDigestLength", 16U },
        { L"AES", L"BlockLength", 16U },
    }};
    for (const auto& tc : kCases)
    {
        void* alg = nullptr;
        const auto oSt = BCrypt::InvokeBCryptOpenAlgorithmProvider(&alg, tc.id, nullptr, 0U);
        ASSERT_TRUE(oSt.has_value());
        ASSERT_EQ(*oSt, 0) << tc.id;
        std::uint32_t propVal = 0U;
        std::uint32_t cbRes = 0U;
        const auto pSt = BCrypt::InvokeBCryptGetProperty(
            alg, tc.prop, std::bit_cast<std::uint8_t*>(&propVal), sizeof(propVal), &cbRes, 0U);
        ASSERT_TRUE(pSt.has_value());
        EXPECT_EQ(*pSt, 0);
        EXPECT_EQ(cbRes, 4U);
        EXPECT_EQ(propVal, tc.expectedVal);

        // Undersized buffer (1 byte) -> STATUS_BUFFER_TOO_SMALL (0xC0000023)
        std::uint8_t tiny = 0U;
        const auto smallSt = BCrypt::InvokeBCryptGetProperty(alg, tc.prop, &tiny, 1U, &cbRes, 0U);
        ASSERT_TRUE(smallSt.has_value());
        EXPECT_EQ(*smallSt, static_cast<std::int32_t>(0xC0000023L));

        // Unknown property -> STATUS_NOT_SUPPORTED (0xC00000BB)
        const auto badSt = BCrypt::InvokeBCryptGetProperty(
            alg, L"__NoSuchProp__", std::bit_cast<std::uint8_t*>(&propVal), sizeof(propVal), &cbRes, 0U);
        ASSERT_TRUE(badSt.has_value());
        EXPECT_EQ(*badSt, static_cast<std::int32_t>(0xC00000BBL));

        static_cast<void>(BCrypt::InvokeBCryptCloseAlgorithmProvider(alg, 0U));
    }
    void* badAlg = nullptr;
    const auto invSt = BCrypt::InvokeBCryptOpenAlgorithmProvider(&badAlg, L"__INVALID_ALG_PROBE__", nullptr, 0U);
    ASSERT_TRUE(invSt.has_value());
    EXPECT_LT(*invSt, 0);
    EXPECT_EQ(badAlg, nullptr);

    std::uint8_t fipsEnabled = 0xFFU;
    const auto fSt = BCrypt::InvokeBCryptGetFipsAlgorithmMode(&fipsEnabled);
    ASSERT_TRUE(fSt.has_value());
    EXPECT_EQ(*fSt, 0);
    EXPECT_LE(fipsEnabled, 1U);
}

TEST(Deep_Crypt32_RoundTrip, Base64AndHexAndOidRoundTrip)
{
    constexpr std::array<std::uint8_t, 8U> kPayload{ 0x00U, 0x11U, 0x22U, 0x33U, 0xAAU, 0xBBU, 0xCCU, 0xFFU };
    constexpr std::uint32_t kCryptStringBase64NoCrlf = 0x40000001U;
    constexpr std::uint32_t kCryptStringHexRawNoCrlf = 0x4000000CU;

    for (const std::uint32_t fmt : { kCryptStringBase64NoCrlf, kCryptStringHexRawNoCrlf })
    {
        std::uint32_t cch = 0U;
        const auto szOk = Crypt32::InvokeCryptBinaryToStringW(
            kPayload.data(), static_cast<std::uint32_t>(kPayload.size()), fmt, nullptr, &cch);
        ASSERT_TRUE(szOk.has_value() && *szOk != 0);
        std::wstring encoded(cch, L'\0');
        const auto encOk = Crypt32::InvokeCryptBinaryToStringW(
            kPayload.data(), static_cast<std::uint32_t>(kPayload.size()), fmt, encoded.data(), &cch);
        ASSERT_TRUE(encOk.has_value() && *encOk != 0);

        std::array<std::uint8_t, 16U> decoded{};
        std::uint32_t cbDec = static_cast<std::uint32_t>(decoded.size());
        const auto decOk = Crypt32::InvokeCryptStringToBinaryW(
            encoded.c_str(), cch, fmt & 0xFFFFU, decoded.data(), &cbDec, nullptr, nullptr);
        ASSERT_TRUE(decOk.has_value() && *decOk != 0);
        EXPECT_EQ(cbDec, kPayload.size());
        EXPECT_EQ(std::memcmp(decoded.data(), kPayload.data(), kPayload.size()), 0);
    }

    // Legacy CryptoAPI ALG_ID <-> OID round-trip (MD2/MD4/MD5/SHA1)
    constexpr std::array<std::uint32_t, 4U> kAlgIds{ 0x00008001U, 0x00008002U, 0x00008003U, 0x00008004U };
    for (const std::uint32_t algId : kAlgIds)
    {
        const auto oid = Crypt32::InvokeCertAlgIdToOID(algId);
        ASSERT_TRUE(oid.has_value() && *oid != nullptr) << "algId=0x" << std::hex << algId;
        const auto back = Crypt32::InvokeCertOIDToAlgId(*oid);
        ASSERT_TRUE(back.has_value());
        EXPECT_EQ(*back, algId);
    }
    // CNG SHA-256 (0x800C) is outside legacy CertAlgIdToOID table (use CryptFindOIDInfo instead)
    const auto sha256Legacy = Crypt32::InvokeCertAlgIdToOID(0x0000800CU);
    ASSERT_TRUE(sha256Legacy.has_value());
    EXPECT_EQ(*sha256Legacy, nullptr);
    const auto badOid = Crypt32::InvokeCertOIDToAlgId("1.2.3.4.5.6.999999");
    ASSERT_TRUE(badOid.has_value());
    EXPECT_EQ(*badOid, 0U);
}

TEST(Deep_Ole32_GuidMatrix, CreateFormatParseAndInvalidStrings)
{
    GUID g1{};
    GUID g2{};
    ASSERT_EQ(*Ole32::InvokeCoCreateGuid(&g1), 0);
    ASSERT_EQ(*Ole32::InvokeCoCreateGuid(&g2), 0);
    EXPECT_NE(std::memcmp(&g1, &g2, sizeof(GUID)), 0);
    // RFC 4122 version 4 nibble
    EXPECT_EQ((g1.Data3 >> 12U) & 0xFU, 4U);

    wchar_t text[64]{};
    ASSERT_EQ(*Ole32::InvokeStringFromGUID2(&g1, text, 64), 39);
    GUID parsed{};
    ASSERT_EQ(*Ole32::InvokeCLSIDFromString(text, &parsed), 0);
    EXPECT_EQ(std::memcmp(&g1, &parsed, sizeof(GUID)), 0);

    // Malformed strings must fail with CO_E_CLASSSTRING (0x800401F3)
    for (const wchar_t* bad : { L"", L"not-a-guid", L"{1234}", L"{ZZZZZZZZ-0000-0000-0000-000000000000}" })
    {
        const auto hr = Ole32::InvokeCLSIDFromString(bad, &parsed);
        ASSERT_TRUE(hr.has_value());
        EXPECT_LT(*hr, 0) << bad;
    }
}

TEST(Deep_Ws2_32_ByteOrderAndAddress, EndianAndIpV4V6RoundTrip)
{
    constexpr std::array<std::uint16_t, 7U> kTestPorts{
        0x0000U, 0x0001U, 0x00FFU, 0xFF00U, 0x1234U, 0xABCDU, 0xFFFFU,
    };
    for (const std::uint16_t v : kTestPorts)
    {
        const auto net = Ws2_32::Invokehtons(v);
        ASSERT_TRUE(net.has_value());
        EXPECT_EQ(*net, static_cast<std::uint16_t>((v >> 8U) | (v << 8U)));
        EXPECT_EQ(*Ws2_32::Invokentohs(*net), v);
    }
    for (const std::uint32_t v : { 0x00000000U, 0x01020304U, 0xDEADBEEFU, 0xFFFFFFFFU })
    {
        const auto net = Ws2_32::Invokehtonl(v);
        ASSERT_TRUE(net.has_value());
        EXPECT_EQ(*Ws2_32::Invokentohl(*net), v);
    }

    // AF_INET = 2, AF_INET6 = 23 round-trip (RFC 5737 TEST-NET-1 & RFC 3849 documentation prefixes)
    std::array<std::uint8_t, 4U> ipv4{};
    ASSERT_EQ(*Ws2_32::InvokeInetPtonW(2, L"192.0.2.1", ipv4.data()), 1);
    EXPECT_EQ(ipv4[0], 192U);
    EXPECT_EQ(ipv4[1], 0U);
    EXPECT_EQ(ipv4[2], 2U);
    EXPECT_EQ(ipv4[3], 1U);
    wchar_t outV4[32]{};
    ASSERT_NE(*Ws2_32::InvokeInetNtopW(2, ipv4.data(), outV4, 32U), nullptr);
    EXPECT_STREQ(outV4, L"192.0.2.1");

    std::array<std::uint8_t, 16U> ipv6{};
    ASSERT_EQ(*Ws2_32::InvokeInetPtonW(23, L"2001:db8::1", ipv6.data()), 1);
    EXPECT_EQ(ipv6[0], 0x20U);
    EXPECT_EQ(ipv6[1], 0x01U);
    EXPECT_EQ(ipv6[15], 0x01U);
    wchar_t outV6[64]{};
    ASSERT_NE(*Ws2_32::InvokeInetNtopW(23, ipv6.data(), outV6, 64U), nullptr);
    EXPECT_STREQ(outV6, L"2001:db8::1");

    // Malformed address returns 0
    EXPECT_EQ(*Ws2_32::InvokeInetPtonW(2, L"999.999.999.999", ipv4.data()), 0);
}

TEST(Deep_CrossLayerParity, Kernel32MatchesKernelBaseOnProcessorFeaturesAndMitigations)
{
    for (std::uint32_t pf = 0U; pf <= 75U; ++pf)
    {
        const auto kb = KernelBase::InvokeIsProcessorFeaturePresent(pf);
        const auto k32 = Kernel32::InvokeIsProcessorFeaturePresent(pf);
        ASSERT_TRUE(kb.has_value() && k32.has_value());
        EXPECT_EQ(*kb, *k32) << "ProcessorFeature=" << pf;
    }
    EXPECT_EQ(*KernelBase::InvokeIsProcessorFeaturePresent(0xFFFFFFFFU), 0);
    EXPECT_EQ(*Kernel32::InvokeIsProcessorFeaturePresent(0xFFFFFFFFU), 0);

    for (std::uint32_t pol = 0U; pol <= 26U; ++pol)
    {
        std::array<std::uint8_t, 16U> b1{};
        std::array<std::uint8_t, 16U> b2{};
        const auto r1 = KernelBase::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), pol, b1.data(), 4U);
        const auto r2 = Kernel32::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), pol, b2.data(), 4U);
        ASSERT_TRUE(r1.has_value() && r2.has_value());
        EXPECT_EQ(*r1, *r2) << "MitigationPolicy=" << pol;
        if (*r1 != 0)
        {
            EXPECT_EQ(b1, b2) << "MitigationPolicy data=" << pol;
        }
    }
}

TEST(Deep_CrossLayerParity, AdvApi32MatchesSecHostOnNtStatusAndSddl)
{
    constexpr std::array<std::uint32_t, 12U> kStatuses{
        0x00000000U, 0xC0000001U, 0xC0000002U, 0xC0000005U, 0xC0000008U, 0xC000000DU,
        0xC0000017U, 0xC0000022U, 0xC0000023U, 0xC0000034U, 0xC0000061U, 0xC00000BBU,
    };
    for (const std::uint32_t st : kStatuses)
    {
        const auto s32 = static_cast<std::int32_t>(st);
        const auto eK32 = Kernel32::InvokeBaseSetLastNTError(s32);
        const auto eAdv = AdvApi32::InvokeLsaNtStatusToWinError(s32);
        ASSERT_TRUE(eK32.has_value() && eAdv.has_value());
        EXPECT_EQ(*eK32, *eAdv) << "NTSTATUS=0x" << std::hex << st;
    }

    // Valid SDDL SID round-trip & AdvApi32 == SecHost parity (LocalSystem S-1-5-18)
    void* sid = nullptr;
    void* sidSec = nullptr;
    ASSERT_NE(*AdvApi32::InvokeConvertStringSidToSidW(L"S-1-5-18", &sid), 0);
    ASSERT_NE(*SecHost::InvokeConvertStringSidToSidW(L"S-1-5-18", &sidSec), 0);
    ASSERT_NE(sid, nullptr);
    ASSERT_NE(sidSec, nullptr);
    EXPECT_NE(*AdvApi32::InvokeEqualSid(sid, sidSec), 0);
    EXPECT_NE(*AdvApi32::InvokeIsValidSid(sid), 0);
    wchar_t* strSid = nullptr;
    ASSERT_NE(*SecHost::InvokeConvertSidToStringSidW(sid, &strSid), 0);
    ASSERT_NE(strSid, nullptr);
    EXPECT_STREQ(strSid, L"S-1-5-18");
    ::LocalFree(strSid);
    ::LocalFree(sidSec);
    ::LocalFree(sid);

    // Malformed SDDL SID rejected
    void* badSid = nullptr;
    EXPECT_EQ(*AdvApi32::InvokeConvertStringSidToSidW(L"NOT-A-SID", &badSid), 0);
    EXPECT_EQ(badSid, nullptr);
}

TEST(Deep_KernelBase_CodePageMatrix, Utf8WideCharRoundTripAndBadCodePage)
{
    const char* const utf8 = "Hello CBNT 26340!";
    const int len = static_cast<int>(std::strlen(utf8));
    wchar_t wide[64]{};
    const auto wLen = KernelBase::InvokeMultiByteToWideChar(65001U, 0U, utf8, len, wide, 64);
    ASSERT_TRUE(wLen.has_value());
    EXPECT_EQ(*wLen, len);
    char back[64]{};
    const auto aLen = KernelBase::InvokeWideCharToMultiByte(65001U, 0U, wide, *wLen, back, 64, nullptr, nullptr);
    ASSERT_TRUE(aLen.has_value());
    EXPECT_EQ(*aLen, len);
    EXPECT_EQ(std::memcmp(utf8, back, static_cast<std::size_t>(len)), 0);

    // Invalid code page fails with ERROR_INVALID_PARAMETER (87)
    ::SetLastError(0U);
    EXPECT_EQ(*KernelBase::InvokeMultiByteToWideChar(999999U, 0U, utf8, len, wide, 64), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));
}

TEST(Deep_User32_DpiAndVariadic, MetricsForDpiAndWsprintfVariants)
{
    const auto ctx = User32::InvokeGetThreadDpiAwarenessContext();
    ASSERT_TRUE(ctx.has_value());
    EXPECT_NE(*ctx, nullptr);
    EXPECT_NE(*User32::InvokeAreDpiAwarenessContextsEqual(*ctx, *ctx), 0);

    const auto m96 = User32::InvokeGetSystemMetricsForDpi(2, 96U);
    const auto m192 = User32::InvokeGetSystemMetricsForDpi(2, 192U);
    ASSERT_TRUE(m96.has_value() && m192.has_value());
    EXPECT_GT(*m96, 0);
    EXPECT_GE(*m192, *m96);
    // Out-of-range metric at DPI 96 returns 0
    EXPECT_EQ(*User32::InvokeGetSystemMetricsForDpi(9999, 96U), 0);

    char aBuf[64]{};
    EXPECT_EQ(*User32::InvokewsprintfA(aBuf, "%s:%04X", "WIN", 0x26U), 8);
    EXPECT_STREQ(aBuf, "WIN:0026");
}

TEST(Deep_UcrtBase_CtypeMatrix, FullAscii0To127AndEofDeterminism)
{
    for (int ch = -1; ch <= 127; ++ch)
    {
        const bool isDigit = (ch >= '0' && ch <= '9');
        const bool isUpper = (ch >= 'A' && ch <= 'Z');
        const bool isLower = (ch >= 'a' && ch <= 'z');
        const bool isAlpha = isUpper || isLower;
        EXPECT_EQ((*UcrtBase::Invokeisdigit(ch)) != 0, isDigit) << "ch=" << ch;
        EXPECT_EQ((*UcrtBase::Invokeisupper(ch)) != 0, isUpper) << "ch=" << ch;
        EXPECT_EQ((*UcrtBase::Invokeislower(ch)) != 0, isLower) << "ch=" << ch;
        EXPECT_EQ((*UcrtBase::Invokeisalpha(ch)) != 0, isAlpha) << "ch=" << ch;
        EXPECT_EQ((*UcrtBase::Invokeisalnum(ch)) != 0, isAlpha || isDigit) << "ch=" << ch;
        EXPECT_EQ(*UcrtBase::Invoketolower(ch), isUpper ? (ch + 32) : ch) << "ch=" << ch;
        EXPECT_EQ(*UcrtBase::Invoketoupper(ch), isLower ? (ch - 32) : ch) << "ch=" << ch;
    }
}

TEST(Deep_UcrtBase_MathIeee754, SpecialValuesZeroNegZeroInfNan)
{
    const double posInf = std::numeric_limits<double>::infinity();
    const double negInf = -posInf;
    const double qNan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_DOUBLE_EQ(*UcrtBase::Invokesqrt(9.0), 3.0);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokesqrt(0.0), 0.0);
    EXPECT_TRUE(std::isnan(*UcrtBase::Invokesqrt(-1.0)));
    EXPECT_TRUE(std::isinf(*UcrtBase::Invokesqrt(posInf)));
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokefabs(-42.5), 42.5);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokefabs(negInf), posInf);
    EXPECT_TRUE(std::isnan(*UcrtBase::Invokefabs(qNan)));
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokefloor(2.75), 2.0);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokefloor(-2.25), -3.0);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokeceil(2.25), 3.0);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokeceil(-2.75), -2.0);
    if constexpr (sizeof(void*) == 8U)
    {
        EXPECT_FLOAT_EQ(*UcrtBase::Invokeceilf(2.1F), 3.0F);
        EXPECT_FLOAT_EQ(*UcrtBase::Invokefloorf(2.9F), 2.0F);
    }
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokehypot(3.0, 4.0), 5.0);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invokepow(2.0, 10.0), 1024.0);
}

TEST(Deep_UcrtBase_AggregateAbi, ComplexAndDivAndByteswapAndStrtolBases)
{
    // Verify 16-byte DComplex and 8-byte FComplex sret/register return ABI
    const auto d1 = *UcrtBase::Invoke_Cbuild(3.0, 2.0);
    const auto d2 = *UcrtBase::Invoke_Cbuild(1.0, 4.0);
    const auto dProd = *UcrtBase::Invoke_Cmulcc(d1, d2);
    EXPECT_DOUBLE_EQ(dProd.val[0], -5.0);  // 3*1 - 2*4
    EXPECT_DOUBLE_EQ(dProd.val[1], 14.0);  // 3*4 + 2*1

    const auto f1 = *UcrtBase::Invoke_FCbuild(2.0F, 5.0F);
    const auto f2 = *UcrtBase::Invoke_FCbuild(3.0F, -1.0F);
    const auto fProd = *UcrtBase::Invoke_FCmulcc(f1, f2);
    EXPECT_FLOAT_EQ(fProd.val[0], 11.0F);  // 2*3 - 5*(-1)
    EXPECT_FLOAT_EQ(fProd.val[1], 13.0F);  // 2*(-1) + 5*3

    // Verify std::div_t / std::lldiv_t / std::imaxdiv_t ABI
    const auto dv = *UcrtBase::Invokediv(17, 5);
    EXPECT_EQ(dv.quot, 3);
    EXPECT_EQ(dv.rem, 2);
    const auto lldv = *UcrtBase::Invokelldiv(10000000007LL, 1000000000LL);
    EXPECT_EQ(lldv.quot, 10LL);
    EXPECT_EQ(lldv.rem, 7LL);

    // Byteswap intrinsics
    EXPECT_EQ(*UcrtBase::Invoke_byteswap_ushort(0x1234U), 0x3412U);
    EXPECT_EQ(*UcrtBase::Invoke_byteswap_ulong(0x12345678U), 0x78563412U);
    EXPECT_EQ(*UcrtBase::Invoke_byteswap_uint64(0x0123456789ABCDEFULL), 0xEFCDAB8967452301ULL);

    // strtol base matrix (valid bases + invalid bases 1 and 37)
    char* end = nullptr;
    EXPECT_EQ(*UcrtBase::Invokestrtol("1010", &end, 2), 10);
    EXPECT_EQ(*UcrtBase::Invokestrtol("77", &end, 8), 63);
    EXPECT_EQ(*UcrtBase::Invokestrtol("-42", &end, 10), -42);
    EXPECT_EQ(*UcrtBase::Invokestrtol("0x2A", &end, 0), 42);
    EXPECT_EQ(*UcrtBase::Invokestrtol("1Z", &end, 36), 71);
    EXPECT_EQ(*UcrtBase::Invokestrtol("10", &end, 1), 0);
    EXPECT_EQ(*UcrtBase::Invokestrtol("10", &end, 37), 0);
}

TEST(Deep_UcrtBase_OneCoreParity, OPrefixedExportsMatchBaseExports)
{
    EXPECT_EQ(*UcrtBase::Invoke_o_mbstrlen("HelloWorld"), *UcrtBase::Invokestrlen("HelloWorld"));
    EXPECT_EQ(*UcrtBase::Invokewcslen(L"Windows11"), 9U);
    EXPECT_DOUBLE_EQ(*UcrtBase::Invoke_o_sqrt(2.0), *UcrtBase::Invokesqrt(2.0));
    EXPECT_DOUBLE_EQ(*UcrtBase::Invoke_o_sin(1.25), *UcrtBase::Invokesin(1.25));
    EXPECT_DOUBLE_EQ(*UcrtBase::Invoke_o_cos(1.25), *UcrtBase::Invokecos(1.25));
    EXPECT_EQ(*UcrtBase::Invoke_o_tolower('Q'), *UcrtBase::Invoketolower('Q'));
    EXPECT_EQ(*UcrtBase::Invoke_o_toupper('q'), *UcrtBase::Invoketoupper('q'));
    EXPECT_EQ(*UcrtBase::Invoke_o_isdigit('9'), *UcrtBase::Invokeisdigit('9'));
    EXPECT_EQ(*UcrtBase::Invoke_o_isalpha('Z'), *UcrtBase::Invokeisalpha('Z'));
    char* e1 = nullptr;
    char* e2 = nullptr;
    EXPECT_EQ(*UcrtBase::Invoke_o_strtol("0xCAFE", &e1, 16), *UcrtBase::Invokestrtol("0xCAFE", &e2, 16));
}

void RegisterAllLayerDeepSweepTests()
{
    for (const LayerDeepSweepDescriptor& row : s_deepSweepEntries)
    {
        ::testing::RegisterTest(
            row.suiteName,
            row.testName,
            nullptr,
            nullptr,
            __FILE__,
            __LINE__,
            [&row]() -> ::testing::Test* { return new LayerDeepSweepTestCase{ row }; });
    }
}
} // namespace CbNt::Layers::Tests
// clang-format on
