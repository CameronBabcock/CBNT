/// @file ModulesConsumerTests.cpp
/// @brief Google Tests verifying `import cbnt;` in strict ISO C++23 with zero macro leakage,
///        strong distinct Windows handle typing, Ring -1 / VTL1 / Ring 0 / Build Drift catalogs,
///        and all 20 intermediate layer DLL modules.

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <type_traits>

import cbnt;

unsigned long PureModuleVerifyLiveCalls(unsigned long long* outTick, void** outNamedObjDir, unsigned long* outCrc32);

namespace
{
// Verify distinct <Windows.h> DECLARE_HANDLE types are preserved (not erased to interchangeable void*)
static_assert(!std::is_same_v<
    CbNt::Layers::User32::TFnGetWindowLongPtrW,
    std::intptr_t(__stdcall*)(void*, std::int32_t)>);
static_assert(!std::is_same_v<
    CbNt::Layers::AdvApi32::TFnRegCloseKey,
    std::int32_t(__stdcall*)(void*)>);
static_assert(!std::is_same_v<
    CbNt::Layers::SecHost::TFnCloseServiceHandle,
    std::int32_t(__stdcall*)(void*)>);

// Verify O(log N) constexpr binary search works at compile time on sorted kExports
static_assert(CbNt::Layers::FindExportByName(
    CbNt::Layers::KernelBase::kExports, "CreateFileW") != nullptr);
static_assert(CbNt::Layers::FindExportByName(
    CbNt::Layers::KernelBase::kExports, "__DefinitelyNotExported__") == nullptr);

TEST(Cpp23Modules, PureZeroIncludeTranslationUnitHasZeroMacroLeakageAndWorksLive)
{
    unsigned long long tick = 0ULL;
    void* dir = nullptr;
    unsigned long crc = 0UL;
    const unsigned long build = PureModuleVerifyLiveCalls(&tick, &dir, &crc);
    EXPECT_GE(build, 19041UL);
    EXPECT_GT(tick, 0ULL);
    EXPECT_NE(dir, nullptr);
    // Standard IEEE 802.3 CRC-32("123456789") == 0xCBF43926
    EXPECT_EQ(crc, 0xCBF43926UL);
}

TEST(Cpp23Modules, UmbrellaModuleExposesNativeAndAll20IntermediateLayers)
{
    EXPECT_EQ(CbNt::Layers::kAllLayerModules.size(), 20U);
    EXPECT_EQ(CbNt::Layers::kTotalLayerExports, 14764U);
    EXPECT_EQ(CbNt::Layers::kTotalCallableExports, 14483U);
    EXPECT_EQ(CbNt::Layers::kTotalTypedWrappers, 14483U);
    EXPECT_EQ(CbNt::Layers::kTotalSemanticTypedWrappers, 14483U);
    EXPECT_EQ(CbNt::Layers::kTotalOracleSlotWrappers, 0U);
    EXPECT_EQ(CbNt::Layers::kTotalDataExports, 17U);
    EXPECT_EQ(CbNt::Layers::kTotalRetiredForwarders, 264U);
    EXPECT_EQ(CbNt::Layers::kTotalUntypedExports, 0U);

    constexpr auto makeSysTime = []<typename T>(CbNt::Native::NtStatus(__stdcall*)(T*)) noexcept -> T
    {
        return {};
    };
    auto sysTime = makeSysTime(CbNt::Native::TFnNtQuerySystemTime{});
    const auto st = CbNt::Native::InvokeNtQuerySystemTime(&sysTime);
    ASSERT_TRUE(st.has_value());
    EXPECT_GE(*st, 0);
    EXPECT_GT(sysTime.QuadPart, 0LL);

    std::array<std::uint8_t, 16U> rnd{};
    const auto rngSt = CbNt::Layers::BCrypt::InvokeBCryptGenRandom(nullptr, rnd.data(), 16U, 2U);
    ASSERT_TRUE(rngSt.has_value());
    EXPECT_EQ(*rngSt, CbNt::Native::NtStatusCode::Success);
}

TEST(Cpp23Modules, RingMinus1Vtl1KernelDriftAndExpandedLayerCatalogsAccessibleViaModule)
{
    namespace Build = CbNt::Native::Builds::Win11_26340_10032;

    // Hyper-V Ring -1 hypercalls + codecs + typed TLFS structs + vid extended hypercalls
    constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0011U, true, 0U, 0U);
    static_assert(ctl.CallCode() == 0x0011U && ctl.IsFast());
    static_assert(sizeof(CbNt::Native::HvInputPostMessageDirect) == 280U);
    static_assert(sizeof(CbNt::Native::HvInputGetVpCpuidValues) == 24U);
    const auto* hvMap = Build::FindHypercallByCode(Build::HypercallCode::HvCallMapVpStatePage);
    ASSERT_NE(hvMap, nullptr);
    EXPECT_EQ(hvMap->code, 0x00E1U);
    EXPECT_NE(Build::FindHypercallByName("HvCallAddPhysicalMemory"), nullptr);
    EXPECT_EQ(Build::FindHypercallByName("HvCallAddPhysicalMemory")->code, 0x00BCU);
    EXPECT_NE(Build::FindHypercallByName("HvCallRemovePhysicalMemory"), nullptr);
    EXPECT_EQ(Build::FindHypercallByName("HvCallRemovePhysicalMemory")->code, 0x00F7U);
    EXPECT_NE(Build::FindHypercallByName("HvCallPinGpaPageRanges"), nullptr);
    EXPECT_NE(Build::FindExtendedHypercallByCode(0x8001U), nullptr);

    // VTL1 secure calls & syscalls + VslSecureCallPacket
    static_assert(sizeof(CbNt::Native::VslSecureCallPacket) == 0x68U);
    static_assert(sizeof(CbNt::Native::KsecureFaultInformation) == 24U);
    EXPECT_NE(Build::FindSecureCallById(Build::SecureCallId::SecureCallInitSystem), nullptr);
    EXPECT_NE(Build::FindSecureCallByName("SecureCallInitSystem"), nullptr);
    EXPECT_NE(Build::FindVtl1SyscallByName("NtClose"), nullptr);
    EXPECT_NE(Build::FindVtl1SyscallBySsn(Build::Vtl1Ssn::NtClose), nullptr);

    // ntdll globals & internal routines
    EXPECT_NE(Build::FindNtDllGlobalByName("LdrSystemDllInitBlock"), nullptr);
    EXPECT_NE(Build::FindNtDllInternalByName(Build::NtDllInternals[0].name), nullptr);

    // VTL1 IUM trustlet & SKCI catalogs
    EXPECT_EQ(Build::IumSummary::TotalExports, 91U);
    ASSERT_NE(Build::FindIumSyscallBySsn(Build::IumSsn::IumCrypto), nullptr);
    EXPECT_EQ(Build::FindIumSyscallByName("IumCreateSecureSection")->ssn, 0x08000003U);
    EXPECT_NE(Build::FindIumBaseExportByName("IsSecureProcess"), nullptr);
    EXPECT_NE(Build::FindIumCryptExportByName("iumCryptEncodeObject"), nullptr);
    EXPECT_NE(Build::FindSkciExportByName("SkciInitialize"), nullptr);

    // Ring 0 ntoskrnl.exe export catalog
    EXPECT_EQ(Build::KernelExportsSummary::TotalExports, 3398U);
    const auto* hal = Build::FindKernelExportByName("HalDispatchTable");
    ASSERT_NE(hal, nullptr);
    EXPECT_TRUE(hal->isData);
    EXPECT_NE(Build::FindKernelExportByName("ExAllocatePool2"), nullptr);

    // Multi-build drift (24H2 26100 -> 26H2 26340) + ARM64 SDK parity
    EXPECT_EQ(Build::BuildDriftSummary::HypercallAbiDiffs, 0U);
    EXPECT_EQ(Build::BuildDriftSummary::IumSyscallsRenumbered, 0U);
    EXPECT_GT(Build::BuildDriftSummary::Win32kSyscallsRenumbered, 1000U);
    EXPECT_NE(Build::FindArm64LibParity("ntdll.lib"), nullptr);

    // All 10 newly added intermediate layer modules
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::RpcRt4::kExports, "UuidCreate"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::ComBase::kExports, "CoInitializeEx"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::NCrypt::kExports, "NCryptOpenStorageProvider"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::DbgHelp::kExports, "SymInitializeW"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::Gdi32Full::kExports, "CreateCompatibleDC"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::CfgMgr32::kExports, "CM_Locate_DevNodeW"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::DnsApi::kExports, "DnsQuery_W"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::WinHttp::kExports, "WinHttpOpen"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::ShlwApi::kExports, "PathFileExistsW"), nullptr);
    EXPECT_NE(CbNt::Layers::FindExportByName(CbNt::Layers::Shell32::kExports, "CommandLineToArgvW"), nullptr);

    // Newly binary-proved hypercalls (0x00C2 DispatchVp, 0x00EE UpdatePerformanceStateCountersForLp) & status/string helpers
    EXPECT_EQ(Build::HypercallsSummary::NamedHypercalls, 218U);
    EXPECT_EQ(Build::HypercallsSummary::SlotOnlyCount, 3U);
    static_assert(sizeof(CbNt::Native::HvInputDispatchVp) == 32U);
    static_assert(sizeof(CbNt::Native::HvOutputDispatchVp) == 8U);
    static_assert(sizeof(CbNt::Native::HvInputUpdatePerformanceStateCountersForLp) == 8U);
    EXPECT_EQ(Build::FindHypercallByCode(0x00C2U)->name, "HvCallDispatchVp");
    EXPECT_EQ(Build::FindHypercallByCode(0x00EEU)->name, "HvCallUpdatePerformanceStateCountersForLp");
    EXPECT_EQ(CbNt::Native::NtStatusToString(CbNt::Native::NtStatusCode::AccessDenied), "AccessDenied");
    EXPECT_EQ(CbNt::Native::HvStatusToString(CbNt::Native::HvStatusCode::InvalidPartitionId), "InvalidPartitionId");
    wchar_t ntBuf[] = L"\\Device\\Null";
    const auto us = CbNt::Native::MakeUnicodeString(ntBuf);
    EXPECT_EQ(CbNt::Native::UnicodeStringToView(us), L"\\Device\\Null");
    const auto* retiredExp = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::ShlwApi::kExports, 13U);
    ASSERT_NE(retiredExp, nullptr);
    EXPECT_TRUE(CbNt::Layers::IsRetiredForwarder(*retiredExp));

    // Live typed extended-layer calls straight through `import cbnt;`
    const auto cmVer = CbNt::Layers::CfgMgr32::InvokeCM_Get_Version();
    ASSERT_TRUE(cmVer.has_value());
    EXPECT_GT(*cmVer, 0U);
    const auto whOk = CbNt::Layers::WinHttp::InvokeWinHttpCheckPlatform();
    ASSERT_TRUE(whOk.has_value());
    EXPECT_NE(*whOk, 0);
    const auto cmpRes = CbNt::Layers::ShlwApi::InvokeStrCmpLogicalW(L"v2", L"v10");
    ASSERT_TRUE(cmpRes.has_value());
    EXPECT_LT(*cmpRes, 0);
    std::array<std::uint8_t, 16U> rawUuid{};
    const auto uuidSt = CbNt::Layers::RpcRt4::InvokeUuidCreate(rawUuid.data());
    ASSERT_TRUE(uuidSt.has_value());
    EXPECT_TRUE(*uuidSt == 0 || *uuidSt == 1824);
}
} // namespace
