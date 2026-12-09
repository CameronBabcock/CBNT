/// @file FuncCap_RpcRt4.cpp
/// @brief Comprehensive multi-flow capability tests for rpcrt4.dll exports: UUID lifecycle,
///        I_Rpc*/RpcSm*/RpcSs* memory & thread-handle allocators, MIDL serialization (Mes*),
///        RPC Extended Error Info (add/enum/save/load/clear), StringBinding & Binding handle
///        options/auth/copy/reset, Network protseq & Mgmt queries, and NDR data tables.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/RpcRt4Exports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace RPC = CbNt::Layers::RpcRt4;

constexpr std::int32_t kRpcSOk = 0;

struct LocalRpcEeParam
{
    std::int32_t parameterType; // 1=AnsiString, 2=UnicodeString, 3=LongVal
    union
    {
        char* ansiString;
        wchar_t* unicodeString;
        std::int32_t lVal;
        std::int16_t sVal;
        std::uint64_t pVal;
        struct
        {
            void* buffer;
            std::int16_t size;
        } bVal;
    };
};

struct LocalRpcExtendedErrorInfo
{
    std::uint32_t version; // 1
    wchar_t* computerName;
    std::uint32_t processId;
    union
    {
        SYSTEMTIME systemTime;
        FILETIME fileTime;
    };
    std::uint32_t generatingComponent;
    std::uint32_t status;
    std::uint16_t detectionLocation;
    std::uint16_t flags;
    std::int32_t numberOfParameters;
    LocalRpcEeParam parameters[4];
};

struct LocalRpcErrorEnumHandle
{
    std::uint32_t signature;
    void* currentPos;
    void* head;
};

} // namespace

TEST(Func_CapRpcRt4, UuidAllocatorsMesErrorInfoBindingsNetworkMgmtAndData)
{
    // A. NDR data exports live presence checks
    const auto d1 = RPC::ResolveSimpleTypeAlignmentData();
    ASSERT_TRUE(d1.has_value());
    EXPECT_NE(*d1, nullptr);
    EXPECT_TRUE(RPC::ResolveNdrGetSimpleTypeBufferSize().has_value());
    EXPECT_TRUE(RPC::ResolveNdrGetSimpleTypeMemorySize().has_value());
    const auto d4 = RPC::ResolvepfnFreeRoutinesData();
    ASSERT_TRUE(d4.has_value());
    EXPECT_NE(*d4, nullptr);
    const auto d5 = RPC::ResolvepfnMarshallRoutinesData();
    ASSERT_TRUE(d5.has_value());
    EXPECT_NE(*d5, nullptr);
    const auto d6 = RPC::ResolvepfnSizeRoutinesData();
    ASSERT_TRUE(d6.has_value());
    EXPECT_NE(*d6, nullptr);
    const auto d7 = RPC::ResolvepfnUnmarshallRoutinesData();
    ASSERT_TRUE(d7.has_value());
    EXPECT_NE(*d7, nullptr);

    // B. UUID creation, nil, compare, equal, hash, A/W string round-trip
    GUID u1{};
    GUID u2{};
    GUID u3{};
    GUID uNil{};
    const auto c1 = RPC::InvokeUuidCreate(&u1).value_or(-1);
    EXPECT_TRUE(c1 == kRpcSOk || c1 == 1824 /*RPC_S_UUID_LOCAL_ONLY*/);
    const auto c2 = RPC::InvokeUuidCreateSequential(&u2).value_or(-1);
    EXPECT_TRUE(c2 == kRpcSOk || c2 == 1824);
    const auto c3 = RPC::InvokeI_UuidCreate(&u3).value_or(-1);
    EXPECT_TRUE(c3 == kRpcSOk || c3 == 1824);
    EXPECT_EQ(RPC::InvokeUuidCreateNil(&uNil).value_or(-1), kRpcSOk);

    std::int32_t st = -1;
    EXPECT_NE(RPC::InvokeUuidIsNil(&uNil, &st).value_or(0), 0);
    EXPECT_EQ(st, kRpcSOk);
    EXPECT_EQ(RPC::InvokeUuidIsNil(&u1, &st).value_or(1), 0);
    EXPECT_NE(RPC::InvokeUuidEqual(&u1, &u1, &st).value_or(0), 0);
    EXPECT_EQ(RPC::InvokeUuidEqual(&u1, &uNil, &st).value_or(1), 0);
    EXPECT_EQ(RPC::InvokeUuidCompare(&u1, &u1, &st).value_or(1), 0);
    EXPECT_NE(RPC::InvokeUuidCompare(&u1, &uNil, &st).value_or(0), 0);
    CbNt::Testing::ExpectValNe(RPC::InvokeUuidHash(&u1, &st), 0ULL, "InvokeUuidHash");
    EXPECT_EQ(st, kRpcSOk);

    std::uint8_t* strU1A = nullptr;
    ASSERT_EQ(RPC::InvokeUuidToStringA(&u1, &strU1A).value_or(-1), kRpcSOk);
    ASSERT_NE(strU1A, nullptr);
    GUID parsedA{};
    EXPECT_EQ(RPC::InvokeUuidFromStringA(strU1A, &parsedA).value_or(-1), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &parsedA, sizeof(GUID)), 0);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&strU1A).value_or(-1), kRpcSOk);

    std::uint16_t* strU1W = nullptr;
    ASSERT_EQ(RPC::InvokeUuidToStringW(&u1, &strU1W).value_or(-1), kRpcSOk);
    ASSERT_NE(strU1W, nullptr);
    GUID parsedW{};
    EXPECT_EQ(RPC::InvokeUuidFromStringW(strU1W, &parsedW).value_or(-1), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &parsedW, sizeof(GUID)), 0);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&strU1W).value_or(-1), kRpcSOk);

    // C. I_RpcAllocate/Free, BCacheAllocate/Free, RpcSm* and RpcSs* allocators
    void* pIr = RPC::InvokeI_RpcAllocate(64U).value_or(nullptr);
    ASSERT_NE(pIr, nullptr);
    std::memset(pIr, 0xAB, 64U);
    EXPECT_TRUE(RPC::InvokeI_RpcFree(pIr).has_value());

    void* pBc = RPC::InvokeI_RpcBCacheAllocate(128U).value_or(nullptr);
    if (pBc != nullptr)
    {
        EXPECT_TRUE(RPC::InvokeI_RpcBCacheFree(pBc).has_value());
    }

    ASSERT_EQ(RPC::InvokeRpcSmEnableAllocate().value_or(-1), kRpcSOk);
    std::int32_t smSt = -1;
    void* pSm = RPC::InvokeRpcSmAllocate(64U, &smSt).value_or(nullptr);
    EXPECT_EQ(smSt, kRpcSOk);
    ASSERT_NE(pSm, nullptr);
    void* hSmTh = RPC::InvokeRpcSmGetThreadHandle(&smSt).value_or(nullptr);
    EXPECT_EQ(smSt, kRpcSOk);
    if (hSmTh != nullptr)
    {
        EXPECT_EQ(RPC::InvokeRpcSmSetThreadHandle(hSmTh).value_or(-1), kRpcSOk);
    }
    EXPECT_EQ(RPC::InvokeRpcSmFree(pSm).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcSmDisableAllocate().value_or(-1), kRpcSOk);

    EXPECT_TRUE(RPC::InvokeRpcSsEnableAllocate().has_value());
    void* pSs = RPC::InvokeRpcSsAllocate(64U).value_or(nullptr);
    ASSERT_NE(pSs, nullptr);
    void* hSsTh = RPC::InvokeRpcSsGetThreadHandle().value_or(nullptr);
    if (hSsTh != nullptr)
    {
        EXPECT_TRUE(RPC::InvokeRpcSsSetThreadHandle(hSsTh).has_value());
    }
    EXPECT_TRUE(RPC::InvokeRpcSsFree(pSs).has_value());
    EXPECT_TRUE(RPC::InvokeRpcSsDisableAllocate().has_value());

    // D. MIDL Serialization Handles (MesEncodeDyn/Fixed, MesDecode, MesBufferHandleReset, MesHandleFree)
    char* dynBuf = nullptr;
    std::uint32_t dynEncSz = 0U;
    void* hMesDyn = nullptr;
    ASSERT_EQ(RPC::InvokeMesEncodeDynBufferHandleCreate(&dynBuf, &dynEncSz, &hMesDyn).value_or(-1), kRpcSOk);
    ASSERT_NE(hMesDyn, nullptr);
    EXPECT_EQ(RPC::InvokeMesBufferHandleReset(hMesDyn, 2U /*MES_DYNAMIC_BUFFER_HANDLE*/, 0U /*MES_ENCODE*/, &dynBuf, 0U, &dynEncSz).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeMesHandleFree(hMesDyn).value_or(-1), kRpcSOk);

    alignas(8) std::array<char, 256> fixedBuf{};
    std::uint32_t fixEncSz = 0U;
    void* hMesFix = nullptr;
    ASSERT_EQ(RPC::InvokeMesEncodeFixedBufferHandleCreate(fixedBuf.data(), 256U, &fixEncSz, &hMesFix).value_or(-1), kRpcSOk);
    ASSERT_NE(hMesFix, nullptr);
    EXPECT_EQ(RPC::InvokeMesHandleFree(hMesFix).value_or(-1), kRpcSOk);

    void* hMesDec = nullptr;
    ASSERT_EQ(RPC::InvokeMesDecodeBufferHandleCreate(fixedBuf.data(), 256U, &hMesDec).value_or(-1), kRpcSOk);
    ASSERT_NE(hMesDec, nullptr);
    EXPECT_EQ(RPC::InvokeMesHandleFree(hMesDec).value_or(-1), kRpcSOk);

    // E. RPC Extended Error Info (trigger real local RPC 1722 -> StartEnum -> Count -> Next -> Reset -> Save -> Load -> End -> Clear)
    EXPECT_TRUE(RPC::InvokeRpcErrorClearInformation().has_value());
    {
        std::u16string badEp = u"ncalrpc:[cbnt_no_such_ep_999]";
        void* hBadBind = nullptr;
        ASSERT_EQ(RPC::InvokeRpcBindingFromStringBindingW(std::bit_cast<std::uint16_t*>(badEp.data()), &hBadBind).value_or(-1), kRpcSOk);
        void* dummyStats = nullptr;
        EXPECT_NE(RPC::InvokeRpcMgmtInqStats(hBadBind, &dummyStats).value_or(0), kRpcSOk);
        EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBadBind).value_or(-1), kRpcSOk);
    }
    LocalRpcExtendedErrorInfo eei{};
    eei.version = 1U;
    eei.generatingComponent = 1U;
    eei.status = 5U;
    eei.detectionLocation = 10U;
    CbNt::Testing::ExpectWin32Err(RPC::InvokeRpcErrorAddRecord(&eei), "InvokeRpcErrorAddRecord");

    LocalRpcErrorEnumHandle eeEnum{};
    ASSERT_EQ(RPC::InvokeRpcErrorStartEnumeration(&eeEnum).value_or(-1), kRpcSOk);
    std::int32_t eeCount = 0;
    EXPECT_EQ(RPC::InvokeRpcErrorGetNumberOfRecords(&eeEnum, &eeCount).value_or(-1), kRpcSOk);
    EXPECT_GE(eeCount, 1);

    LocalRpcExtendedErrorInfo gotEei{};
    gotEei.version = 1U;
    gotEei.numberOfParameters = 4;
    EXPECT_EQ(RPC::InvokeRpcErrorGetNextRecord(&eeEnum, 0, &gotEei).value_or(-1), kRpcSOk);
    EXPECT_NE(gotEei.status, 0U);
    EXPECT_EQ(RPC::InvokeRpcErrorResetEnumeration(&eeEnum).value_or(-1), kRpcSOk);

    void* savedBlob = nullptr;
    std::size_t savedBlobSz = 0U;
    if (RPC::InvokeRpcErrorSaveErrorInfo(&eeEnum, &savedBlob, &savedBlobSz).value_or(-1) == kRpcSOk && savedBlob != nullptr)
    {
        EXPECT_GT(savedBlobSz, 0U);
        LocalRpcErrorEnumHandle loadedEnum{};
        if (RPC::InvokeRpcErrorLoadErrorInfo(savedBlob, savedBlobSz, &loadedEnum).value_or(-1) == kRpcSOk)
        {
            std::int32_t loadedCnt = 0;
            EXPECT_EQ(RPC::InvokeRpcErrorGetNumberOfRecords(&loadedEnum, &loadedCnt).value_or(-1), kRpcSOk);
            EXPECT_GE(loadedCnt, 1);
            EXPECT_EQ(RPC::InvokeRpcErrorEndEnumeration(&loadedEnum).value_or(-1), kRpcSOk);
        }
        ::HeapFree(::GetProcessHeap(), 0U, savedBlob);
    }
    EXPECT_EQ(RPC::InvokeRpcErrorEndEnumeration(&eeEnum).value_or(-1), kRpcSOk);
    EXPECT_TRUE(RPC::InvokeRpcErrorClearInformation().has_value());
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcGetExtendedError(), 0ULL, "InvokeI_RpcGetExtendedError");

    // F. StringBinding Compose/Parse & Binding Handle lifecycle (A/W, Copy, Object, Option, AuthInfo, Reset, Free)
    std::uint8_t protA[] = "ncalrpc";
    std::uint8_t epA[] = "cbnt_test_ep";
    std::uint8_t* strBindA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingComposeA(nullptr, protA, nullptr, epA, nullptr, &strBindA).value_or(-1), kRpcSOk);
    ASSERT_NE(strBindA, nullptr);

    std::uint8_t* pProtA = nullptr;
    std::uint8_t* pEpA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingParseA(strBindA, nullptr, &pProtA, nullptr, &pEpA, nullptr).value_or(-1), kRpcSOk);
    EXPECT_STREQ(std::bit_cast<const char*>(pProtA), "ncalrpc");
    EXPECT_STREQ(std::bit_cast<const char*>(pEpA), "cbnt_test_ep");
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&pProtA).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&pEpA).value_or(-1), kRpcSOk);

    void* hBindA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingFromStringBindingA(strBindA, &hBindA).value_or(-1), kRpcSOk);
    ASSERT_NE(hBindA, nullptr);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&strBindA).value_or(-1), kRpcSOk);

    std::uint8_t* backStrA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingToStringBindingA(hBindA, &backStrA).value_or(-1), kRpcSOk);
    ASSERT_NE(backStrA, nullptr);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&backStrA).value_or(-1), kRpcSOk);

    EXPECT_EQ(RPC::InvokeRpcBindingSetObject(hBindA, &u1).value_or(-1), kRpcSOk);
    GUID gotObj{};
    EXPECT_EQ(RPC::InvokeRpcBindingInqObject(hBindA, &gotObj).value_or(-1), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &gotObj, sizeof(GUID)), 0);

    EXPECT_EQ(RPC::InvokeRpcBindingSetOption(hBindA, 12U /*RPC_C_OPT_CALL_TIMEOUT*/, 5000U).value_or(-1), kRpcSOk);
    std::uintptr_t gotOpt = 0U;
    EXPECT_EQ(RPC::InvokeRpcBindingInqOption(hBindA, 12U, &gotOpt).value_or(-1), kRpcSOk);
    EXPECT_EQ(gotOpt, 5000U);

    EXPECT_EQ(RPC::InvokeRpcMgmtSetComTimeout(hBindA, 5U).value_or(-1), kRpcSOk);
    std::uint32_t gotTmo = 0U;
    EXPECT_EQ(RPC::InvokeRpcMgmtInqComTimeout(hBindA, &gotTmo).value_or(-1), kRpcSOk);
    EXPECT_EQ(gotTmo, 5U);

    EXPECT_EQ(RPC::InvokeRpcBindingSetAuthInfoA(hBindA, nullptr, 6U /*RPC_C_AUTHN_LEVEL_PKT_PRIVACY*/, 10U /*RPC_C_AUTHN_WINNT*/, nullptr, 0U).value_or(-1), kRpcSOk);
    std::uint32_t authLvl = 0U;
    std::uint32_t authSvc = 0U;
    std::uint32_t authzSvc = 0U;
    void* authId = nullptr;
    std::uint8_t* spnA = nullptr;
    if (RPC::InvokeRpcBindingInqAuthInfoA(hBindA, &spnA, &authLvl, &authSvc, &authId, &authzSvc).value_or(-1) == kRpcSOk)
    {
        EXPECT_EQ(authLvl, 6U);
        if (spnA != nullptr) CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeA(&spnA), "InvokeRpcStringFreeA");
    }
    struct LocalRpcSecQos { std::uint32_t ver; std::uint32_t caps; std::uint32_t idTrack; std::uint32_t impLvl; };
    LocalRpcSecQos qos{};
    spnA = nullptr;
    if (RPC::InvokeRpcBindingInqAuthInfoExA(hBindA, &spnA, &authLvl, &authSvc, &authId, &authzSvc, 1U, &qos).value_or(-1) == kRpcSOk)
    {
        if (spnA != nullptr) CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeA(&spnA), "InvokeRpcStringFreeA");
    }

    void* hBindCopy = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingCopy(hBindA, &hBindCopy).value_or(-1), kRpcSOk);
    ASSERT_NE(hBindCopy, nullptr);
    EXPECT_EQ(RPC::InvokeRpcBindingReset(hBindCopy).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBindCopy).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBindA).value_or(-1), kRpcSOk);

    // Wide binding round-trip
    std::u16string protW = u"ncalrpc";
    std::u16string epW = u"cbnt_test_ep_w";
    std::uint16_t* strBindW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingComposeW(nullptr, std::bit_cast<std::uint16_t*>(protW.data()), nullptr, std::bit_cast<std::uint16_t*>(epW.data()), nullptr, &strBindW).value_or(-1), kRpcSOk);
    ASSERT_NE(strBindW, nullptr);
    std::uint16_t* pProtW = nullptr;
    std::uint16_t* pEpW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingParseW(strBindW, nullptr, &pProtW, nullptr, &pEpW, nullptr).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&pProtW).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&pEpW).value_or(-1), kRpcSOk);
    void* hBindW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingFromStringBindingW(strBindW, &hBindW).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&strBindW).value_or(-1), kRpcSOk);
    std::uint16_t* backStrW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingToStringBindingW(hBindW, &backStrW).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&backStrW).value_or(-1), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingSetAuthInfoW(hBindW, nullptr, 6U, 10U, nullptr, 0U).value_or(-1), kRpcSOk);
    std::uint16_t* spnW = nullptr;
    if (RPC::InvokeRpcBindingInqAuthInfoW(hBindW, &spnW, &authLvl, &authSvc, &authId, &authzSvc).value_or(-1) == kRpcSOk)
    {
        if (spnW != nullptr) CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeW(&spnW), "InvokeRpcStringFreeW");
    }
    spnW = nullptr;
    if (RPC::InvokeRpcBindingInqAuthInfoExW(hBindW, &spnW, &authLvl, &authSvc, &authId, &authzSvc, 1U, &qos).value_or(-1) == kRpcSOk)
    {
        if (spnW != nullptr) CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeW(&spnW), "InvokeRpcStringFreeW");
    }
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBindW).value_or(-1), kRpcSOk);

    // G. Network protocol sequences, Mgmt queries, ExceptionFilter, DefaultSD, Yield, Cancel
    EXPECT_EQ(RPC::InvokeRpcNetworkIsProtseqValidA(protA).value_or(-1), kRpcSOk);
    std::uint8_t badProtA[] = "cbnt_not_a_protseq";
    EXPECT_NE(RPC::InvokeRpcNetworkIsProtseqValidA(badProtA).value_or(0), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcNetworkIsProtseqValidW(std::bit_cast<std::uint16_t*>(protW.data())).value_or(-1), kRpcSOk);

    void* pVecA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcNetworkInqProtseqsA(&pVecA).value_or(-1), kRpcSOk);
    ASSERT_NE(pVecA, nullptr);
    EXPECT_EQ(RPC::InvokeRpcProtseqVectorFreeA(&pVecA).value_or(-1), kRpcSOk);

    void* pVecW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcNetworkInqProtseqsW(&pVecW).value_or(-1), kRpcSOk);
    ASSERT_NE(pVecW, nullptr);
    EXPECT_EQ(RPC::InvokeRpcProtseqVectorFreeW(&pVecW).value_or(-1), kRpcSOk);

    void* pStats = nullptr;
    if (RPC::InvokeRpcMgmtInqStats(nullptr, &pStats).value_or(-1) == kRpcSOk && pStats != nullptr)
    {
        EXPECT_EQ(RPC::InvokeRpcMgmtStatsVectorFree(&pStats).value_or(-1), kRpcSOk);
    }
    CbNt::Testing::ExpectWin32Err(RPC::InvokeRpcMgmtIsServerListening(nullptr), "InvokeRpcMgmtIsServerListening");
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcMgmtSetCancelTimeout(5), 0ULL, "InvokeRpcMgmtSetCancelTimeout");
    CbNt::Testing::ExpectWin32Err(RPC::InvokeRpcTestCancel(), "InvokeRpcTestCancel");
    EXPECT_TRUE(RPC::InvokeRpcServerYield().has_value());
    EXPECT_EQ(RPC::InvokeI_RpcExceptionFilter(STATUS_ACCESS_VIOLATION).value_or(1), 0 /*EXCEPTION_CONTINUE_SEARCH*/);
    EXPECT_NE(RPC::InvokeI_RpcExceptionFilter(1722U /*RPC_S_SERVER_UNAVAILABLE*/).value_or(0), 0);
    void* defSd = nullptr;
    if (RPC::InvokeI_RpcGetDefaultSD(&defSd).value_or(-1) == kRpcSOk && defSd != nullptr)
    {
        EXPECT_TRUE(RPC::InvokeI_RpcFree(defSd).has_value());
    }
    EXPECT_TRUE(RPC::InvokeI_RpcPauseExecution(0U).has_value());
}
