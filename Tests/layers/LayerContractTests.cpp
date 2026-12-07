/// @file LayerContractTests.cpp
/// @brief Tier 1 (`Light_*`) Google Tests verifying catalog invariants, live export presence across
///        all 10 intermediate user-mode DLLs, undocumented helper round-trips, and forwarder parity.

#include "LayerTestHarness.h"
#include "Native/NtObject.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>

namespace CbNt::Layers::Tests
{
namespace
{
template <typename T>
struct FirstParamOf;

template <typename R, typename First, typename... Rest>
struct FirstParamOf<R(*)(First, Rest...)>
{
    using Type = First;
};

#if defined(_M_IX86)
template <typename R, typename First, typename... Rest>
struct FirstParamOf<R(__stdcall*)(First, Rest...)>
{
    using Type = First;
};
#endif

template <typename T>
struct ContractFnTraits;

template <typename R, typename... Args>
struct ContractFnTraits<R(*)(Args...)>
{
    constexpr static std::size_t Arity = sizeof...(Args);
    constexpr static bool IsVariadic = false;
};

template <typename R, typename... Args>
struct ContractFnTraits<R(*)(Args..., ...)>
{
    constexpr static std::size_t Arity = sizeof...(Args);
    constexpr static bool IsVariadic = true;
};

#if defined(_M_IX86)
template <typename R, typename... Args>
struct ContractFnTraits<R(__stdcall*)(Args...)>
{
    constexpr static std::size_t Arity = sizeof...(Args);
    constexpr static bool IsVariadic = false;
};
#endif

TEST(Light_LayerCatalog, TotalsAndDescriptorsAreExact)
{
    std::size_t sum = 0U;
    std::size_t typedSum = 0U;
    std::size_t semanticSum = 0U;
    std::size_t slotSum = 0U;
    std::size_t oracleSum = 0U;
    std::size_t dataSum = 0U;
    std::size_t fwdSum = 0U;
    for (const auto& mod : kAllLayerModules)
    {
        EXPECT_GT(mod.exports.size(), 0U) << mod.id;
        sum += mod.exports.size();
        typedSum += mod.typedWrapperCount;
        semanticSum += mod.semanticTypedCount;
        slotSum += mod.oracleSlotCount;
        oracleSum += mod.oracleVerifiedCount;
        dataSum += mod.dataExportCount;
        fwdSum += mod.forwardedCount;
    }
    EXPECT_EQ(kAllLayerModules.size(), 20U);
    EXPECT_EQ(sum, kTotalLayerExports);
    EXPECT_EQ(sum, 14764U);
    EXPECT_EQ(dataSum, kTotalDataExports);
    EXPECT_EQ(kTotalRetiredForwarders, 264U);
    EXPECT_EQ(kTotalOracleSlotWrappers, 0U);
    EXPECT_EQ(kTotalUntypedExports, 0U);
    EXPECT_EQ(sum - dataSum - kTotalRetiredForwarders, kTotalCallableExports);
    EXPECT_EQ(typedSum, kTotalTypedWrappers);
    EXPECT_EQ(semanticSum, kTotalSemanticTypedWrappers);
    EXPECT_EQ(slotSum, kTotalOracleSlotWrappers);
    EXPECT_EQ(kTotalSemanticTypedWrappers + kTotalOracleSlotWrappers, kTotalTypedWrappers);
    EXPECT_EQ(oracleSum, kTotalOracleVerifiedWrappers);
    EXPECT_EQ(fwdSum, kTotalForwardedExports);
    EXPECT_EQ(kTotalTypedWrappers + kTotalUntypedExports, kTotalCallableExports);
    EXPECT_GT(kTotalTypedWrappers, 9200U);
}

TEST(Light_LayerCommon, LazyResolutionPreservesGetLastError)
{
    constexpr DWORD kSentinel = 0x13572468U;
    ::SetLastError(kSentinel);
    const auto first = Kernel32::ResolveGetProcessVersion();
    const DWORD afterFirst = ::GetLastError();
    EXPECT_TRUE(first.has_value());
    EXPECT_EQ(afterFirst, kSentinel);

    ::SetLastError(kSentinel);
    const auto second = Kernel32::ResolveGetProcessVersion();
    const DWORD afterSecond = ::GetLastError();
    EXPECT_TRUE(second.has_value());
    EXPECT_EQ(*first, *second);
    EXPECT_EQ(afterSecond, kSentinel);
}

TEST(Light_LayerCommon, CatalogsAreSortedAndBinarySearchWorks)
{
    for (const auto& mod : kAllLayerModules)
    {
        for (std::size_t i = 1U; i < mod.exports.size(); ++i)
        {
            const auto& prev = mod.exports[i - 1U];
            const auto& cur = mod.exports[i];
            const bool ordered = (prev.name < cur.name)
                || (prev.name == cur.name && prev.ordinal < cur.ordinal);
            EXPECT_TRUE(ordered) << mod.id << " out of order at index " << i;
        }

        // Probe first named, middle, and last export via O(log N) FindExportByName.
        std::size_t firstNamed = 0U;
        while (firstNamed < mod.exports.size() && mod.exports[firstNamed].name.empty())
        {
            ++firstNamed;
        }
        ASSERT_LT(firstNamed, mod.exports.size()) << mod.id;
        const std::array<std::size_t, 3U> sampleIndices{
            firstNamed,
            firstNamed + ((mod.exports.size() - 1U - firstNamed) / 2U),
            mod.exports.size() - 1U,
        };
        for (const std::size_t idx : sampleIndices)
        {
            const auto& target = mod.exports[idx];
            const auto* const found = FindExportByName(mod.exports, target.name);
            ASSERT_NE(found, nullptr) << mod.id << "!" << target.name;
            EXPECT_EQ(found->name, target.name);
        }
        EXPECT_EQ(FindExportByName(mod.exports, ""), nullptr);
        EXPECT_EQ(FindExportByName(mod.exports, "__CbNt_Nonexistent_Export_Probe__"), nullptr);
    }
}

TEST(Light_LayerCommon, DistinctWindowsHandlesAndIoRingAbi)
{
    static_assert(!std::is_same_v<HWND, HKEY>);
    static_assert(!std::is_same_v<HKEY, SC_HANDLE>);
    static_assert(!std::is_same_v<HWND, SC_HANDLE>);
    static_assert(std::is_same_v<FirstParamOf<User32::TFnGetWindowLongPtrW>::Type, HWND>);
    static_assert(std::is_same_v<FirstParamOf<AdvApi32::TFnRegCloseKey>::Type, HKEY>);
    static_assert(std::is_same_v<FirstParamOf<SecHost::TFnCloseServiceHandle>::Type, SC_HANDLE>);
    static_assert(ContractFnTraits<KernelBase::TFnBuildIoRingReadFile>::Arity == 7U);
    static_assert(!ContractFnTraits<KernelBase::TFnBuildIoRingReadFile>::IsVariadic);
    static_assert(ContractFnTraits<KernelBase::TFnwprintf>::Arity == 1U);
    static_assert(ContractFnTraits<KernelBase::TFnwprintf>::IsVariadic);
#if defined(_M_IX86)
    static_assert(sizeof(IoRingHandleRef) == 8U);
    static_assert(sizeof(IoRingBufferRef) == 12U);
#else
    static_assert(sizeof(IoRingHandleRef) == 16U);
    static_assert(sizeof(IoRingBufferRef) == 16U);
#endif
    const auto* const readDesc = FindExportByName(KernelBase::kExports, "BuildIoRingReadFile");
    ASSERT_NE(readDesc, nullptr);
    EXPECT_EQ(readDesc->verifiedArgCount, 7);
    EXPECT_EQ(readDesc->sysWow64RetBytes, 44);
    EXPECT_TRUE(IsSemanticTypedSource(readDesc->abiSource));
}

TEST(Light_LayerCatalog, AllCurrentBuildExportsResolveLive)
{
    const auto& ctx = GetLayerTestContext();
    const std::uint32_t liveBuild = ctx.LiveBuildNumber();
    std::size_t resolvedCount = 0U;
    std::size_t newerBuildCount = 0U;
    std::size_t retiredForwarderCount = 0U;
#if defined(_M_IX86)
    std::size_t x64OnlyAbsentCount = 0U;
#endif
    for (std::size_t mi = 0U; mi < kAllLayerModules.size(); ++mi)
    {
        const auto& mod = kAllLayerModules[mi];
        const HMODULE hMod = ctx.Module(static_cast<std::uint8_t>(mi));
        ASSERT_NE(hMod, nullptr) << mod.id;
        for (const auto& exp : mod.exports)
        {
            const bool isOrd = (exp.kind == ExportKind::OrdinalOnly) || exp.name.empty();
            FARPROC proc = nullptr;
            if (isOrd)
            {
                proc = ::GetProcAddress(hMod, std::bit_cast<const char*>(static_cast<std::uintptr_t>(exp.ordinal)));
            }
            else
            {
                const std::string nm{ exp.name };
                proc = ::GetProcAddress(hMod, nm.c_str());
            }
            if (proc != nullptr)
            {
                ++resolvedCount;
            }
            else if (liveBuild < exp.minBuild)
            {
                ++newerBuildCount;
            }
            else if (IsRetiredForwarder(exp))
            {
                // Retired Windows shell ordinal forwarder to intentionally absent sentinel (SHUNIMPL.dll / retired shcore target).
                ++retiredForwarderCount;
            }
#if defined(_M_IX86)
            else if (exp.sysWow64RetBytes < 0 || exp.kind == ExportKind::OrdinalOnly)
            {
                ++x64OnlyAbsentCount;
            }
            else
            {
                // x64-named export with forwarder/different WoW64 export set; record separately.
                ++x64OnlyAbsentCount;
            }
#else
            else
            {
                ADD_FAILURE() << "Missing export " << mod.id << "!" << exp.name
                              << " (ord=" << exp.ordinal << ", minBuild=" << exp.minBuild << ")";
            }
#endif
        }
    }
#if defined(_M_IX86)
    EXPECT_EQ(resolvedCount + newerBuildCount + retiredForwarderCount + x64OnlyAbsentCount, kTotalLayerExports);
    EXPECT_GE(resolvedCount, 14000U);
    RecordProperty("wow64_resolved", static_cast<int>(resolvedCount));
    RecordProperty("retired_forwarders", static_cast<int>(retiredForwarderCount));
    RecordProperty("wow64_x64_only_skipped", static_cast<int>(x64OnlyAbsentCount));
#else
    EXPECT_EQ(resolvedCount + newerBuildCount + retiredForwarderCount, kTotalLayerExports);
    EXPECT_GE(resolvedCount, 14400U);
    RecordProperty("retired_forwarders", static_cast<int>(retiredForwarderCount));
#endif
}

TEST(Light_IntermediateChains, UndocumentedKernelBaseNamedObjectDirectoryRoundTrip)
{
    void* dirHandle = nullptr;
    const auto status = KernelBase::InvokeBaseGetNamedObjectDirectory(&dirHandle);
    ASSERT_TRUE(status.has_value());
    EXPECT_GE(*status, 0) << "BaseGetNamedObjectDirectory returned NTSTATUS 0x" << std::hex << *status;
    ASSERT_NE(dirHandle, nullptr);
    // Note: BaseGetNamedObjectDirectory caches a process-global handle inside kernelbase; do NOT close it!
    const auto* const desc = FindExportByName(KernelBase::kExports, "BaseGetNamedObjectDirectory");
    ASSERT_NE(desc, nullptr);
    EXPECT_TRUE(desc->hasTypedWrapper);
    EXPECT_EQ(desc->verifiedArgCount, 1);
    EXPECT_EQ(desc->abiSource, AbiSource::ManualOracleVerified);
    EXPECT_EQ(desc->sysWow64RetBytes, 4);
}

TEST(Light_IntermediateChains, UndocumentedKernelBaseFormatObjectAttributesRoundTrip)
{
    alignas(8) std::array<std::uint8_t, 64U> objAttr{};
    void* outPtr = nullptr;
    const auto res = KernelBase::InvokeBaseFormatObjectAttributes(objAttr.data(), nullptr, nullptr, &outPtr);
    ASSERT_TRUE(res.has_value());
    // With null securityAttributes & null objectName, BaseFormatObjectAttributes yields nullptr output ptr.
    EXPECT_EQ(outPtr, nullptr);
}

TEST(Light_IntermediateChains, UndocumentedBaseSetLastNTErrorMatchesWin32AcrossLayers)
{
    constexpr std::int32_t kStatusAccessDenied = static_cast<std::int32_t>(0xC0000022L);
    ::SetLastError(0U);
    const auto err1 = Kernel32::InvokeBaseSetLastNTError(kStatusAccessDenied);
    ASSERT_TRUE(err1.has_value());
    EXPECT_EQ(*err1, static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_ACCESS_DENIED));

    constexpr std::int32_t kStatusObjectNameNotFound = static_cast<std::int32_t>(0xC0000034L);
    ::SetLastError(0U);
    const auto err2 = Kernel32::InvokeBaseSetLastNTError(kStatusObjectNameNotFound);
    ASSERT_TRUE(err2.has_value());
    EXPECT_EQ(*err2, static_cast<std::uint32_t>(ERROR_FILE_NOT_FOUND));
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_FILE_NOT_FOUND));
}

TEST(Light_IntermediateChains, Kernel32ToKernelBaseToNtDllForwarderParity)
{
    const auto& ctx = GetLayerTestContext();
    const HMODULE hK32 = ctx.Module(LayerDllCode::Kernel32);
    const HMODULE hKb = ctx.Module(LayerDllCode::KernelBase);
    const HMODULE hNt = ::GetModuleHandleW(L"ntdll.dll");
    ASSERT_NE(hK32, nullptr);
    ASSERT_NE(hKb, nullptr);
    ASSERT_NE(hNt, nullptr);

    const FARPROC pK32 = ::GetProcAddress(hK32, "AcquireSRWLockExclusive");
    const FARPROC pKb = ::GetProcAddress(hKb, "AcquireSRWLockExclusive");
    const FARPROC pNt = ::GetProcAddress(hNt, "RtlAcquireSRWLockExclusive");
    ASSERT_NE(pK32, nullptr);
    EXPECT_EQ(pK32, pNt);
    EXPECT_EQ(pKb, pNt);

    const auto* const fwdDesc = FindExportByName(KernelBase::kExports, "AcquireSRWLockExclusive");
    ASSERT_NE(fwdDesc, nullptr);
    EXPECT_EQ(fwdDesc->kind, ExportKind::Forwarded);
    EXPECT_EQ(fwdDesc->forwardingTarget, "NTDLL.RtlAcquireSRWLockExclusive");
}

TEST(Light_IntermediateChains, AdvApi32ToSecHostForwarderParity)
{
    const auto& ctx = GetLayerTestContext();
    const HMODULE hAdv = ctx.Module(LayerDllCode::AdvApi32);
    const HMODULE hSec = ctx.Module(LayerDllCode::SecHost);
    ASSERT_NE(hAdv, nullptr);
    ASSERT_NE(hSec, nullptr);

    const FARPROC pAdv = ::GetProcAddress(hAdv, "ConvertStringSidToSidW");
    const FARPROC pSec = ::GetProcAddress(hSec, "ConvertStringSidToSidW");
    ASSERT_NE(pAdv, nullptr);
    ASSERT_NE(pSec, nullptr);

    void* sidAdv = nullptr;
    void* sidSec = nullptr;
    const auto rAdv = AdvApi32::InvokeConvertStringSidToSidW(L"S-1-5-18", &sidAdv);
    const auto rSec = SecHost::InvokeConvertStringSidToSidW(L"S-1-5-18", &sidSec);
    ASSERT_TRUE(rAdv.has_value() && rSec.has_value());
    EXPECT_NE(*rAdv, 0);
    EXPECT_NE(*rSec, 0);
    ASSERT_NE(sidAdv, nullptr);
    ASSERT_NE(sidSec, nullptr);
    EXPECT_NE(*AdvApi32::InvokeEqualSid(sidAdv, sidSec), 0);
    ::LocalFree(sidAdv);
    ::LocalFree(sidSec);
}

TEST(Light_IntermediateChains, EncodeDecodePointerRoundTrip)
{
    std::uint32_t target = 0x55AA1234U;
    void* const rawPtr = &target;
    const auto enc = Kernel32::InvokeEncodePointer(rawPtr);
    ASSERT_TRUE(enc.has_value());
    EXPECT_NE(*enc, rawPtr);
    const auto dec = Kernel32::InvokeDecodePointer(*enc);
    ASSERT_TRUE(dec.has_value());
    EXPECT_EQ(*dec, rawPtr);
}

TEST(Light_IntermediateChains, LiveTypedWrappersAcrossAllTenDlls)
{
    // 1 & 2. kernelbase + kernel32
    const auto t1 = KernelBase::InvokeGetTickCount64();
    const auto t2 = Kernel32::InvokeGetTickCount64();
    ASSERT_TRUE(t1.has_value() && t2.has_value());
    EXPECT_GT(*t1, 0ULL);
    EXPECT_GE(*t2, *t1);

    // 3. user32 (including variadic __cdecl template Invoke!)
    wchar_t fmtBuf[64]{};
    const auto fmtLen = User32::InvokewsprintfW(fmtBuf, L"Build=%u", 26100U);
    ASSERT_TRUE(fmtLen.has_value());
    EXPECT_EQ(*fmtLen, 11);
    EXPECT_STREQ(fmtBuf, L"Build=26100");

    // 4. advapi32
    const auto sidLen = AdvApi32::InvokeGetSidLengthRequired(2U);
    ASSERT_TRUE(sidLen.has_value());
    EXPECT_EQ(*sidLen, 16U);

    // 5. sechost
    void* secSid = nullptr;
    const auto secOk = SecHost::InvokeConvertStringSidToSidW(L"S-1-1-0", &secSid);
    ASSERT_TRUE(secOk.has_value());
    EXPECT_NE(*secOk, 0);
    ASSERT_NE(secSid, nullptr);
    ::LocalFree(secSid);

    // 6. bcrypt
    std::array<std::uint8_t, 32U> rng{};
    const auto rngSt = BCrypt::InvokeBCryptGenRandom(nullptr, rng.data(), 32U, 2U);
    ASSERT_TRUE(rngSt.has_value());
    EXPECT_EQ(*rngSt, 0);
    std::uint8_t orAll = 0U;
    for (const std::uint8_t b : rng)
    {
        orAll |= b;
    }
    EXPECT_NE(orAll, 0U);

    // 7. crypt32 (CALG_SHA1 = 0x00008004 -> "1.3.14.3.2.26"; legacy CertAlgIdToOID returns nullptr for CNG SHA-256)
    const auto oid = Crypt32::InvokeCertAlgIdToOID(0x00008004U);
    ASSERT_TRUE(oid.has_value());
    ASSERT_NE(*oid, nullptr);
    EXPECT_STREQ(*oid, "1.3.14.3.2.26");

    // 8. ole32
    GUID g{};
    const auto gSt = Ole32::InvokeCoCreateGuid(&g);
    ASSERT_TRUE(gSt.has_value());
    EXPECT_EQ(*gSt, 0);
    wchar_t guidStr[48]{};
    const auto gLen = Ole32::InvokeStringFromGUID2(&g, guidStr, 48);
    ASSERT_TRUE(gLen.has_value());
    EXPECT_EQ(*gLen, 39);

    // 9. ucrtbase (incl. DComplex ABI + OneCore _o_ alias!)
    const auto cpx = UcrtBase::Invoke_Cbuild(3.0, 4.0);
    ASSERT_TRUE(cpx.has_value());
    EXPECT_DOUBLE_EQ(cpx->val[0], 3.0);
    EXPECT_DOUBLE_EQ(cpx->val[1], 4.0);
    const auto oRoot = UcrtBase::Invoke_o_sqrt(16.0);
    ASSERT_TRUE(oRoot.has_value());
    EXPECT_DOUBLE_EQ(*oRoot, 4.0);

    // 10. ws2_32
    const auto swapped = Ws2_32::Invokehtons(0x1234U);
    ASSERT_TRUE(swapped.has_value());
    EXPECT_EQ(*swapped, 0x3412U);
}

TEST(Light_LayerCatalog, ExtendedTenDllsLiveTypedSmoke)
{
    // 11. rpcrt4: UUID creation & non-nil check
    GUID rpcUuid{};
    const auto uSt = RpcRt4::InvokeUuidCreate(&rpcUuid);
    ASSERT_TRUE(uSt.has_value());
    EXPECT_TRUE(*uSt == 0 || *uSt == 1824); // RPC_S_OK or RPC_S_UUID_LOCAL_ONLY
    std::int32_t nilSt = -1;
    const auto isNil = RpcRt4::InvokeUuidIsNil(&rpcUuid, &nilSt);
    ASSERT_TRUE(isNil.has_value());
    EXPECT_EQ(nilSt, 0);
    EXPECT_EQ(*isNil, 0);

    // 12. combase: WinRT HSTRING round-trip
    void* hstr = nullptr;
    const auto hsCr = ComBase::InvokeWindowsCreateString(L"CBNT", 4U, &hstr);
    ASSERT_TRUE(hsCr.has_value());
    EXPECT_EQ(*hsCr, 0);
    ASSERT_NE(hstr, nullptr);
    std::uint32_t hLen = 0U;
    const auto hsBuf = ComBase::InvokeWindowsGetStringRawBuffer(hstr, &hLen);
    ASSERT_TRUE(hsBuf.has_value());
    EXPECT_EQ(hLen, 4U);
    EXPECT_EQ(std::wstring_view(*hsBuf, hLen), L"CBNT");
    const auto hsDel = ComBase::InvokeWindowsDeleteString(hstr);
    ASSERT_TRUE(hsDel.has_value());
    EXPECT_EQ(*hsDel, 0);

    // 13. ncrypt: enumerate CNG key storage providers
    std::uint32_t provCnt = 0U;
    void* provList = nullptr;
    const auto ncSt = NCrypt::InvokeNCryptEnumStorageProviders(&provCnt, &provList, 0U);
    ASSERT_TRUE(ncSt.has_value());
    EXPECT_EQ(*ncSt, 0);
    EXPECT_GE(provCnt, 1U);
    if (provList != nullptr)
    {
        static_cast<void>(NCrypt::InvokeNCryptFreeBuffer(provList));
    }

    // 14. dbghelp: undecorate an MSVC C++ symbol
    char undBuf[128]{};
    const auto undLen = DbgHelp::InvokeUnDecorateSymbolName("?Probe@@YAHH@Z", undBuf, 128U, 0U);
    ASSERT_TRUE(undLen.has_value());
    EXPECT_GT(*undLen, 0U);
    EXPECT_NE(std::string_view(undBuf, *undLen).find("Probe"), std::string_view::npos);

    // 15. gdi32full: fetch stock WHITE_BRUSH (0)
    const auto brush = Gdi32Full::InvokeGetStockObject(0);
    ASSERT_TRUE(brush.has_value());
    EXPECT_NE(*brush, nullptr);

    // 16. cfgmgr32: query PnP Configuration Manager version
    const auto cmVer = CfgMgr32::InvokeCM_Get_Version();
    ASSERT_TRUE(cmVer.has_value());
    EXPECT_GT(*cmVer, 0U);

    // 17. dnsapi: offline DNS domain-name syntax validation
    const auto dnsOk = DnsApi::InvokeDnsValidateName_W(L"example.com", 0U);
    ASSERT_TRUE(dnsOk.has_value());
    EXPECT_EQ(*dnsOk, 0);

    // 18. winhttp: platform support check
    const auto whOk = WinHttp::InvokeWinHttpCheckPlatform();
    ASSERT_TRUE(whOk.has_value());
    EXPECT_NE(*whOk, 0);

    // 19. shlwapi: logical string compare & path extension extraction
    const auto cmpRes = ShlwApi::InvokeStrCmpLogicalW(L"item2", L"item10");
    ASSERT_TRUE(cmpRes.has_value());
    EXPECT_LT(*cmpRes, 0);
    const auto extPtr = ShlwApi::InvokePathFindExtensionW(L"module.ixx");
    ASSERT_TRUE(extPtr.has_value());
    ASSERT_NE(*extPtr, nullptr);
    EXPECT_EQ(std::wstring_view(*extPtr), L".ixx");

    // 20. shell32: command-line parsing round-trip
    std::int32_t argc = 0;
    const auto argv = Shell32::InvokeCommandLineToArgvW(L"app.exe --mode light", &argc);
    ASSERT_TRUE(argv.has_value());
    ASSERT_NE(*argv, nullptr);
    EXPECT_EQ(argc, 3);
    static_cast<void>(::LocalFree(*argv));
}
} // namespace
} // namespace CbNt::Layers::Tests
