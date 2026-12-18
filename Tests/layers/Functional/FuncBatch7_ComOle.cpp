/// @file FuncBatch7_ComOle.cpp
/// @brief End-to-end functional Google Tests for ole32.dll and combase.dll:
///        Ole32 (GUID/CLSID/IID, CoTaskMem/IMalloc, IStream/ILockBytes/IStorage compound files,
///        PropertyStorage/PROPVARIANT, Monikers & AdviseHolders),
///        ComBase (all 18 WinRT HSTRING APIs, ComBase COM twins, RoOriginateError/RestrictedErrorInfo),
///        and isolated `--child-exec` subprocess workers for CoInitializeEx/MTA/STA, RoInitialize,
///        CoCreateInstance(CLSID_StdGlobalInterfaceTable), and inter-thread interface marshaling.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/ComBaseExports.h>
#include <Layers/Ole32Exports.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace
{

namespace OLE = CbNt::Layers::Ole32;
namespace CB = CbNt::Layers::ComBase;
namespace T = CbNt::Testing;

// Clean-room COM / OLE / WinRT ABI structs (avoiding SDK objbase.h / Include/ole32.h collisions)
using LocalGuid = GUID;

constexpr LocalGuid kIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr LocalGuid kIidIStorage{ 0x0000000BU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr LocalGuid kClsidStdGit{ 0x00000323U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr LocalGuid kIidIGit{ 0x00000146U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr LocalGuid kIidIObjectContext{ 0x51372AE0U, 0xCAE7U, 0x11CFU, { 0xBEU, 0x81U, 0x00U, 0xAAU, 0x00U, 0xA2U, 0xFAU, 0x25U } };
constexpr LocalGuid kFmtIdTest{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };

constexpr std::uint32_t kStgmReadWrite = 0x00000002U;
constexpr std::uint32_t kStgmShareExclusive = 0x00000010U;
constexpr std::uint32_t kStgmCreate = 0x00001000U;
constexpr std::uint32_t kStgFmtStorage = 0U;
constexpr std::uint32_t kStreamSeekSet = 0U;
constexpr std::uint32_t kClsCtxInprocServer = 1U;
constexpr std::uint16_t kVtEmpty = 0U;
constexpr std::uint16_t kVtUi4 = 19U;
constexpr std::uint16_t kVtLpWstr = 31U;

struct LocalIUnknown
{
    virtual std::int32_t STDMETHODCALLTYPE QueryInterface(const LocalGuid* riid, void** ppv) = 0;
    virtual std::uint32_t STDMETHODCALLTYPE AddRef() = 0;
    virtual std::uint32_t STDMETHODCALLTYPE Release() = 0;
};

struct LocalIMalloc : LocalIUnknown
{
    virtual void* STDMETHODCALLTYPE Alloc(std::size_t cb) = 0;
    virtual void* STDMETHODCALLTYPE Realloc(void* pv, std::size_t cb) = 0;
    virtual void STDMETHODCALLTYPE Free(void* pv) = 0;
    virtual std::size_t STDMETHODCALLTYPE GetSize(void* pv) = 0;
    virtual std::int32_t STDMETHODCALLTYPE DidAlloc(void* pv) = 0;
    virtual void STDMETHODCALLTYPE HeapMinimize() = 0;
};

struct LocalISequentialStream : LocalIUnknown
{
    virtual std::int32_t STDMETHODCALLTYPE Read(void* pv, std::uint32_t cb, std::uint32_t* pcbRead) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Write(const void* pv, std::uint32_t cb, std::uint32_t* pcbWritten) = 0;
};

struct LocalIStream : LocalISequentialStream
{
    virtual std::int32_t STDMETHODCALLTYPE Seek(std::int64_t move, std::uint32_t origin, std::uint64_t* newPos) = 0;
    virtual std::int32_t STDMETHODCALLTYPE SetSize(std::uint64_t newSize) = 0;
    virtual std::int32_t STDMETHODCALLTYPE CopyTo(LocalIStream* stm, std::uint64_t cb, std::uint64_t* cbRead, std::uint64_t* cbWritten) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Commit(std::uint32_t flags) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Revert() = 0;
    virtual std::int32_t STDMETHODCALLTYPE LockRegion(std::uint64_t offset, std::uint64_t cb, std::uint32_t lockType) = 0;
    virtual std::int32_t STDMETHODCALLTYPE UnlockRegion(std::uint64_t offset, std::uint64_t cb, std::uint32_t lockType) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Stat(void* statStg, std::uint32_t statFlag) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Clone(LocalIStream** ppstm) = 0;
};

struct LocalIStorage : LocalIUnknown
{
    virtual std::int32_t STDMETHODCALLTYPE CreateStream(const wchar_t* name, std::uint32_t grfMode, std::uint32_t r1, std::uint32_t r2, LocalIStream** ppstm) = 0;
    virtual std::int32_t STDMETHODCALLTYPE OpenStream(const wchar_t* name, void* r1, std::uint32_t grfMode, std::uint32_t r2, LocalIStream** ppstm) = 0;
    virtual std::int32_t STDMETHODCALLTYPE CreateStorage(const wchar_t* name, std::uint32_t grfMode, std::uint32_t r1, std::uint32_t r2, LocalIStorage** ppstg) = 0;
    virtual std::int32_t STDMETHODCALLTYPE OpenStorage(const wchar_t* name, LocalIStorage* priority, std::uint32_t grfMode, void* snbExclude, std::uint32_t r1, LocalIStorage** ppstg) = 0;
    virtual std::int32_t STDMETHODCALLTYPE CopyTo(std::uint32_t ciidExclude, const LocalGuid* rgiidExclude, void* snbExclude, LocalIStorage* stgDest) = 0;
    virtual std::int32_t STDMETHODCALLTYPE MoveElementTo(const wchar_t* name, LocalIStorage* stgDest, const wchar_t* newName, std::uint32_t grfFlags) = 0;
    virtual std::int32_t STDMETHODCALLTYPE Commit(std::uint32_t grfCommitFlags) = 0;
};

// Matches PROPVARIANT ABI on both Win32 (16 bytes) and x64 (24 bytes)
struct LocalPropVariant
{
    std::uint16_t vt;
    std::uint16_t wReserved1;
    std::uint16_t wReserved2;
    std::uint16_t wReserved3;
    std::uintptr_t valueSlot;
    std::uintptr_t extraSlot;
};

struct alignas(std::uintptr_t) LocalHStringHeader
{
    std::uint8_t reserved[24];
};

// Isolated child worker: MTA COM + WinRT RoInitialize + GIT activation + inter-thread marshaling
int ChildComMtaAndWinRt()
{
    T::ChildOutcomeTracker v;
    const auto rCoInit = OLE::InvokeCoInitializeEx(nullptr, 0U /* COINIT_MULTITHREADED */);
    v.VerifyEq(rCoInit, S_OK, "Ole32::CoInitializeEx[mta]");
    if (rCoInit.value_or(E_FAIL) != S_OK)
    {
        return 10;
    }

    std::int32_t aptType = -1;
    std::int32_t aptQual = -1;
    const auto rApt = OLE::InvokeCoGetApartmentType(&aptType, &aptQual);
    v.VerifyHrOk(rApt, "Ole32::CoGetApartmentType");
    if (rApt.value_or(E_FAIL) != S_OK || aptType != 1)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err11]");
        return 11;
    }

    LocalGuid ltid{};
    const auto rLtid = OLE::InvokeCoGetCurrentLogicalThreadId(&ltid);
    v.VerifyHrOk(rLtid, "Ole32::CoGetCurrentLogicalThreadId");
    if (rLtid.value_or(E_FAIL) != S_OK)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err12]");
        return 12;
    }

    std::uintptr_t ctxTok = 0U;
    const auto rCtxTok = OLE::InvokeCoGetContextToken(&ctxTok);
    v.VerifyHrOk(rCtxTok, "Ole32::CoGetContextToken");
    if (rCtxTok.value_or(E_FAIL) != S_OK || ctxTok == 0U)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err13]");
        return 13;
    }

    void* objCtxRaw = nullptr;
    const auto rObjCtx = OLE::InvokeCoGetObjectContext(&kIidIObjectContext, &objCtxRaw);
    if (rObjCtx.has_value() && *rObjCtx == S_OK && objCtxRaw != nullptr)
    {
        static_cast<LocalIUnknown*>(objCtxRaw)->Release();
    }

    // Real in-process COM activation: CLSID_StdGlobalInterfaceTable
    void* gitRaw = nullptr;
    const auto rGit = OLE::InvokeCoCreateInstance(&kClsidStdGit, nullptr, kClsCtxInprocServer, &kIidIGit, &gitRaw);
    v.VerifyHrOk(rGit, "Ole32::CoCreateInstance[StdGit]");
    if (rGit.value_or(E_FAIL) != S_OK || gitRaw == nullptr)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err14]");
        return 14;
    }
    auto* git = static_cast<LocalIUnknown*>(gitRaw);

    // Real COM interface marshaling round-trip
    void* payloadStmRaw = nullptr;
    const auto rPayloadStm = OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, &payloadStmRaw);
    v.VerifyHrOk(rPayloadStm, "Ole32::CreateStreamOnHGlobal[child]");
    if (rPayloadStm.value_or(E_FAIL) != S_OK || payloadStmRaw == nullptr)
    {
        git->Release();
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err15]");
        return 15;
    }
    auto* payloadStm = static_cast<LocalIStream*>(payloadStmRaw);
    void* marshalStmRaw = nullptr;
    const auto rMarshalStm = OLE::InvokeCoMarshalInterThreadInterfaceInStream(&kIidIUnknown, payloadStm, &marshalStmRaw);
    v.VerifyHrOk(rMarshalStm, "Ole32::CoMarshalInterThreadInterfaceInStream");
    if (rMarshalStm.value_or(E_FAIL) != S_OK || marshalStmRaw == nullptr)
    {
        payloadStm->Release();
        git->Release();
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err16]");
        return 16;
    }
    auto* marshalStm = static_cast<LocalIStream*>(marshalStmRaw);
    void* unmarshaledRaw = nullptr;
    const auto rUnmarshal = OLE::InvokeCoGetInterfaceAndReleaseStream(marshalStm, &kIidIUnknown, &unmarshaledRaw);
    v.VerifyHrOk(rUnmarshal, "Ole32::CoGetInterfaceAndReleaseStream");
    if (rUnmarshal.value_or(E_FAIL) != S_OK || unmarshaledRaw == nullptr)
    {
        payloadStm->Release();
        git->Release();
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err17]");
        return 17;
    }
    static_cast<LocalIUnknown*>(unmarshaledRaw)->Release();
    payloadStm->Release();
    git->Release();

    v.VerifyVoid(OLE::InvokeCoFreeUnusedLibraries(), "Ole32::CoFreeUnusedLibraries");
    v.VerifyVoid(OLE::InvokeCoFreeUnusedLibrariesEx(0U, 0U), "Ole32::CoFreeUnusedLibrariesEx");

    // ComBase MTA usage cookie + WinRT RoInitialize/RoGetApartmentIdentifier/RoUninitialize
    void* mtaCookie = nullptr;
    const auto rIncMta = CB::InvokeCoIncrementMTAUsage(&mtaCookie);
    v.VerifyHrOk(rIncMta, "ComBase::CoIncrementMTAUsage");
    if (rIncMta.value_or(E_FAIL) != S_OK || mtaCookie == nullptr)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err18]");
        return 18;
    }
    const auto rDecMta = CB::InvokeCoDecrementMTAUsage(mtaCookie);
    v.VerifyHrOk(rDecMta, "ComBase::CoDecrementMTAUsage");
    if (rDecMta.value_or(E_FAIL) != S_OK)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err19]");
        return 19;
    }

    const auto rRoInit = CB::InvokeRoInitialize(1 /* RO_INIT_MULTITHREADED */);
    v.VerifyHrOk(rRoInit, "ComBase::RoInitialize[mta]");
    const std::int32_t roHr = rRoInit.value_or(E_FAIL);
    if (roHr != S_OK && roHr != S_FALSE)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err20]");
        return 20;
    }
    std::uint64_t aptId = 0U;
    const auto rAptId = CB::InvokeRoGetApartmentIdentifier(&aptId);
    v.VerifyHrOk(rAptId, "ComBase::RoGetApartmentIdentifier");
    if (rAptId.value_or(E_FAIL) != S_OK || aptId == 0U)
    {
        v.VerifyVoid(CB::InvokeRoUninitialize(), "ComBase::RoUninitialize[err21]");
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err21]");
        return 21;
    }
    v.VerifyVoid(CB::InvokeRoUninitialize(), "ComBase::RoUninitialize");

    // ComBase CoInitializeEx / CoGetApartmentType / CoCreateInstance twins
    const auto rCbCoInit = CB::InvokeCoInitializeEx(nullptr, 0U);
    v.VerifyEq(rCbCoInit, S_FALSE, "ComBase::CoInitializeEx[reenter_mta]");
    if (rCbCoInit.value_or(E_FAIL) != S_FALSE)
    {
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err22]");
        return 22;
    }
    std::int32_t cbAptType = -1;
    std::int32_t cbAptQual = -1;
    const auto rCbApt = CB::InvokeCoGetApartmentType(&cbAptType, &cbAptQual);
    v.VerifyHrOk(rCbApt, "ComBase::CoGetApartmentType");
    if (rCbApt.value_or(E_FAIL) != S_OK || cbAptType != 1)
    {
        v.VerifyVoid(CB::InvokeCoUninitialize(), "ComBase::CoUninitialize[err23]");
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err23]");
        return 23;
    }
    LocalGuid cbLtid{};
    const auto rCbLtid = CB::InvokeCoGetCurrentLogicalThreadId(&cbLtid);
    v.VerifyHrOk(rCbLtid, "ComBase::CoGetCurrentLogicalThreadId");
    if (rCbLtid.value_or(E_FAIL) != S_OK)
    {
        v.VerifyVoid(CB::InvokeCoUninitialize(), "ComBase::CoUninitialize[err24]");
        v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[err24]");
        return 24;
    }
    v.VerifyVoid(CB::InvokeCoUninitialize(), "ComBase::CoUninitialize");
    v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize");
    return v.FailCount() == 0U ? 77 : 99;
}

int ChildOleStaInit()
{
    T::ChildOutcomeTracker v;
    const auto rOleInit = OLE::InvokeOleInitialize(nullptr);
    v.VerifyHrOk(rOleInit, "Ole32::OleInitialize");
    const std::int32_t hr = rOleInit.value_or(E_FAIL);
    if (hr != S_OK && hr != S_FALSE)
    {
        return 30;
    }
    std::int32_t aptType = -1;
    std::int32_t aptQual = -1;
    const auto rApt = OLE::InvokeCoGetApartmentType(&aptType, &aptQual);
    v.VerifyHrOk(rApt, "Ole32::CoGetApartmentType[sta]");
    if (rApt.value_or(E_FAIL) != S_OK)
    {
        v.VerifyVoid(OLE::InvokeOleUninitialize(), "Ole32::OleUninitialize[err31]");
        return 31;
    }
    v.VerifyVoid(OLE::InvokeOleUninitialize(), "Ole32::OleUninitialize");

    const auto rCoInit = OLE::InvokeCoInitialize(nullptr);
    v.VerifyEq(rCoInit, S_OK, "Ole32::CoInitialize");
    if (rCoInit.value_or(E_FAIL) != S_OK)
    {
        return 32;
    }
    v.VerifyVoid(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[sta]");
    return v.FailCount() == 0U ? 78 : 98;
}

const T::ChildSpecRegistrar g_regComMta{ "com_init_mta_winrt", &ChildComMtaAndWinRt };
const T::ChildSpecRegistrar g_regOleSta{ "com_init_ole_sta", &ChildOleStaInit };

} // namespace

TEST(Func_ComOle, Ole32GuidMemoryStreamStorageMonikerAndPropVariant)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. Version, Process ID, GUID/CLSID/IID conversions + negative error path
    EXPECT_GT(OLE::InvokeOleBuildVersion().value(), 0U);
    EXPECT_GT(OLE::InvokeCoGetCurrentProcess().value(), 0U);

    LocalGuid g1{};
    ASSERT_EQ(OLE::InvokeCoCreateGuid(&g1).value(), S_OK);
    EXPECT_NE(OLE::InvokeIsEqualGUID(std::bit_cast<std::uint64_t*>(&g1), std::bit_cast<std::uint64_t*>(&g1)).value(), 0);

    wchar_t guidBuf[64]{};
    ASSERT_EQ(OLE::InvokeStringFromGUID2(&g1, guidBuf, 64).value(), 39);
    LocalGuid gParsed{};
    ASSERT_EQ(OLE::InvokeCLSIDFromString(guidBuf, &gParsed).value(), S_OK);
    EXPECT_EQ(std::memcmp(&g1, &gParsed, sizeof(g1)), 0);

    LocalGuid gBad{};
    EXPECT_NE(OLE::InvokeCLSIDFromString(L"not-a-valid-guid", &gBad).value(), S_OK);

    wchar_t* clsidStr = nullptr;
    ASSERT_EQ(OLE::InvokeStringFromCLSID(&g1, &clsidStr).value(), S_OK);
    ASSERT_NE(clsidStr, nullptr);
    EXPECT_STREQ(clsidStr, guidBuf);
    T::ExpectVoidOk(OLE::InvokeCoTaskMemFree(clsidStr), "Ole32::CoTaskMemFree[clsid]");

    wchar_t* iidStr = nullptr;
    ASSERT_EQ(OLE::InvokeStringFromIID(&g1, &iidStr).value(), S_OK);
    ASSERT_NE(iidStr, nullptr);
    LocalGuid iidParsed{};
    ASSERT_EQ(OLE::InvokeIIDFromString(iidStr, &iidParsed).value(), S_OK);
    EXPECT_EQ(std::memcmp(&g1, &iidParsed, sizeof(g1)), 0);
    T::ExpectVoidOk(OLE::InvokeCoTaskMemFree(iidStr), "Ole32::CoTaskMemFree[iid]");

    // 2. CoTaskMemAlloc / Realloc / Free & CoGetMalloc
    void* mem = OLE::InvokeCoTaskMemAlloc(64U).value();
    ASSERT_NE(mem, nullptr);
    std::memset(mem, 0x5A, 64U);
    mem = OLE::InvokeCoTaskMemRealloc(mem, 256U).value();
    ASSERT_NE(mem, nullptr);
    EXPECT_EQ(static_cast<const std::uint8_t*>(mem)[63], 0x5AU);
    T::ExpectVoidOk(OLE::InvokeCoTaskMemFree(mem), "Ole32::CoTaskMemFree[mem]");

    void* mallocRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCoGetMalloc(1U, &mallocRaw).value(), S_OK);
    auto* mallocObj = static_cast<LocalIMalloc*>(mallocRaw);
    ASSERT_NE(mallocObj, nullptr);
    void* mPtr = mallocObj->Alloc(128U);
    ASSERT_NE(mPtr, nullptr);
    EXPECT_GE(mallocObj->GetSize(mPtr), 128U);
    EXPECT_EQ(mallocObj->DidAlloc(mPtr), 1);
    mPtr = mallocObj->Realloc(mPtr, 256U);
    ASSERT_NE(mPtr, nullptr);
    mallocObj->Free(mPtr);
    mallocObj->HeapMinimize();
    mallocObj->Release();

    // 3. CreateStreamOnHGlobal + GetHGlobalFromStream byte-exact IStream round-trip
    void* stmRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, &stmRaw).value(), S_OK);
    auto* stm = static_cast<LocalIStream*>(stmRaw);
    ASSERT_NE(stm, nullptr);
    const char payload[] = "CBNT_COM_STREAM_42";
    std::uint32_t written = 0U;
    ASSERT_EQ(stm->Write(payload, 18U, &written), S_OK);
    EXPECT_EQ(written, 18U);

    std::uint64_t pos = 99U;
    ASSERT_EQ(stm->Seek(0, kStreamSeekSet, &pos), S_OK);
    EXPECT_EQ(pos, 0U);
    char readBack[32]{};
    std::uint32_t readBytes = 0U;
    ASSERT_EQ(stm->Read(readBack, 18U, &readBytes), S_OK);
    EXPECT_EQ(readBytes, 18U);
    EXPECT_EQ(std::memcmp(readBack, payload, 18U), 0);

    LocalIStream* cloned = nullptr;
    ASSERT_EQ(stm->Clone(&cloned), S_OK);
    ASSERT_NE(cloned, nullptr);
    ASSERT_EQ(cloned->Seek(0, kStreamSeekSet, &pos), S_OK);
    char cloneBuf[32]{};
    ASSERT_EQ(cloned->Read(cloneBuf, 18U, &readBytes), S_OK);
    EXPECT_EQ(std::memcmp(cloneBuf, payload, 18U), 0);
    cloned->Release();

    HGLOBAL hMem = nullptr;
    ASSERT_EQ(OLE::InvokeGetHGlobalFromStream(stm, &hMem).value(), S_OK);
    EXPECT_NE(hMem, nullptr);
    stm->Release();

    // 4. In-memory Compound Storage (ILockBytes + StgCreateDocfileOnILockBytes + ClassStg + FmtUserTypeStg)
    void* lockBytesRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateILockBytesOnHGlobal(nullptr, TRUE, &lockBytesRaw).value(), S_OK);
    auto* lockBytes = static_cast<LocalIUnknown*>(lockBytesRaw);
    ASSERT_NE(lockBytes, nullptr);
    HGLOBAL hLb = nullptr;
    ASSERT_EQ(OLE::InvokeGetHGlobalFromILockBytes(lockBytes, &hLb).value(), S_OK);
    EXPECT_NE(hLb, nullptr);

    void* rawStg = nullptr;
    ASSERT_EQ(OLE::InvokeStgCreateDocfileOnILockBytes(
        lockBytes, kStgmCreate | kStgmReadWrite | kStgmShareExclusive, 0U, &rawStg).value(), S_OK);
    auto* memStg = static_cast<LocalIStorage*>(rawStg);
    ASSERT_NE(memStg, nullptr);
    EXPECT_EQ(OLE::InvokeStgIsStorageILockBytes(lockBytes).value(), S_OK);

    EXPECT_EQ(OLE::InvokeWriteClassStg(memStg, &g1).value(), S_OK);
    LocalGuid readCls{};
    EXPECT_EQ(OLE::InvokeReadClassStg(memStg, &readCls).value(), S_OK);
    EXPECT_EQ(std::memcmp(&g1, &readCls, sizeof(g1)), 0);

    wchar_t userType[] = L"CbNtTestDoc";
    EXPECT_EQ(OLE::InvokeWriteFmtUserTypeStg(memStg, 1U, &userType[0]).value(), S_OK);
    std::uint16_t cfOut = 0U;
    wchar_t* utOut = nullptr;
    EXPECT_EQ(OLE::InvokeReadFmtUserTypeStg(memStg, &cfOut, &utOut).value(), S_OK);
    EXPECT_EQ(cfOut, 1U);
    ASSERT_NE(utOut, nullptr);
    EXPECT_STREQ(utOut, L"CbNtTestDoc");
    T::ExpectVoidOk(OLE::InvokeCoTaskMemFree(utOut), "Ole32::CoTaskMemFree[utOut]");

    // Property storage name conversion + StgCreatePropSetStg / StgCreatePropStg
    wchar_t propStgName[64]{};
    ASSERT_EQ(OLE::InvokeFmtIdToPropStgName(&kFmtIdTest, propStgName).value(), S_OK);
    LocalGuid fmtBack{};
    ASSERT_EQ(OLE::InvokePropStgNameToFmtId(propStgName, &fmtBack).value(), S_OK);
    EXPECT_EQ(std::memcmp(&kFmtIdTest, &fmtBack, sizeof(kFmtIdTest)), 0);

    void* propSetStg = nullptr;
    ASSERT_EQ(OLE::InvokeStgCreatePropSetStg(memStg, 0U, &propSetStg).value(), S_OK);
    ASSERT_NE(propSetStg, nullptr);
    static_cast<LocalIUnknown*>(propSetStg)->Release();

    LocalIStream* subStm = nullptr;
    ASSERT_EQ(memStg->CreateStream(L"PropData", kStgmCreate | kStgmReadWrite | kStgmShareExclusive, 0U, 0U, &subStm), S_OK);
    ASSERT_NE(subStm, nullptr);
    void* propStg = nullptr;
    const auto rCreatePropStg = OLE::InvokeStgCreatePropStg(subStm, &kFmtIdTest, &g1, 0U, 0U, &propStg);
    if (rCreatePropStg.has_value() && *rCreatePropStg == S_OK && propStg != nullptr)
    {
        static_cast<LocalIUnknown*>(propStg)->Release();
        void* propStgReopen = nullptr;
        const auto rOpenPropStg = OLE::InvokeStgOpenPropStg(subStm, &kFmtIdTest, 0U, 0U, &propStgReopen);
        if (rOpenPropStg.has_value() && *rOpenPropStg == S_OK && propStgReopen != nullptr)
        {
            static_cast<LocalIUnknown*>(propStgReopen)->Release();
        }
    }
    subStm->Release();
    EXPECT_EQ(memStg->Commit(0U), S_OK);
    memStg->Release();
    lockBytes->Release();

    // 5. File-backed Compound Storage (StgCreateStorageEx / StgIsStorageFile / StgOpenStorageEx)
    {
        T::ScopedTempDir tmpDir{ L"ole_stg" };
        ASSERT_TRUE(tmpDir.Valid());
        const std::wstring stgPath = tmpDir.ChildPath(L"cbnt_doc.stg");

        void* fileStgRaw = nullptr;
        ASSERT_EQ(OLE::InvokeStgCreateStorageEx(
            stgPath.c_str(), kStgmCreate | kStgmReadWrite | kStgmShareExclusive,
            kStgFmtStorage, 0U, nullptr, nullptr, &kIidIStorage, &fileStgRaw).value(), S_OK);
        auto* fileStg = static_cast<LocalIStorage*>(fileStgRaw);
        ASSERT_NE(fileStg, nullptr);
        LocalIStream* fStm = nullptr;
        ASSERT_EQ(fileStg->CreateStream(L"Payload", kStgmCreate | kStgmReadWrite | kStgmShareExclusive, 0U, 0U, &fStm), S_OK);
        ASSERT_EQ(fStm->Write("FILE_STG_OK", 11U, &written), S_OK);
        fStm->Release();
        ASSERT_EQ(fileStg->Commit(0U), S_OK);
        fileStg->Release();

        EXPECT_EQ(OLE::InvokeStgIsStorageFile(stgPath.c_str()).value(), S_OK);

        void* openStgRaw = nullptr;
        ASSERT_EQ(OLE::InvokeStgOpenStorageEx(
            stgPath.c_str(), kStgmReadWrite | kStgmShareExclusive,
            kStgFmtStorage, 0U, nullptr, nullptr, &kIidIStorage, &openStgRaw).value(), S_OK);
        auto* openStg = static_cast<LocalIStorage*>(openStgRaw);
        ASSERT_NE(openStg, nullptr);
        LocalIStream* openStm = nullptr;
        ASSERT_EQ(openStg->OpenStream(L"Payload", nullptr, kStgmReadWrite | kStgmShareExclusive, 0U, &openStm), S_OK);
        char fBuf[16]{};
        ASSERT_EQ(openStm->Read(fBuf, 11U, &readBytes), S_OK);
        EXPECT_EQ(readBytes, 11U);
        EXPECT_EQ(std::memcmp(fBuf, "FILE_STG_OK", 11U), 0);
        openStm->Release();
        openStg->Release();
    }

    // 6. PROPVARIANT copy, clear, FreePropVariantArray
    LocalPropVariant pvSrc{};
    pvSrc.vt = kVtUi4;
    pvSrc.valueSlot = 0x12345678U;
    LocalPropVariant pvDst{};
    ASSERT_EQ(OLE::InvokePropVariantCopy(&pvDst, &pvSrc).value(), S_OK);
    EXPECT_EQ(pvDst.vt, kVtUi4);
    EXPECT_EQ(static_cast<std::uint32_t>(pvDst.valueSlot), 0x12345678U);
    EXPECT_EQ(OLE::InvokePropVariantClear(&pvDst).value(), S_OK);
    EXPECT_EQ(pvDst.vt, kVtEmpty);

    wchar_t srcText[] = L"CbNtPropVariant";
    LocalPropVariant pvStrSrc{};
    pvStrSrc.vt = kVtLpWstr;
    pvStrSrc.valueSlot = std::bit_cast<std::uintptr_t>(&srcText[0]);
    LocalPropVariant pvArr[2]{};
    ASSERT_EQ(OLE::InvokePropVariantCopy(&pvArr[0], &pvStrSrc).value(), S_OK);
    ASSERT_EQ(OLE::InvokePropVariantCopy(&pvArr[1], &pvSrc).value(), S_OK);
    EXPECT_STREQ(std::bit_cast<const wchar_t*>(pvArr[0].valueSlot), L"CbNtPropVariant");
    EXPECT_EQ(OLE::InvokeFreePropVariantArray(2U, &pvArr[0]).value(), S_OK);
    EXPECT_EQ(pvArr[0].vt, kVtEmpty);

    // 7. Monikers & AdviseHolders
    void* bindCtxRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateBindCtx(0U, &bindCtxRaw).value(), S_OK);
    auto* bindCtx = static_cast<LocalIUnknown*>(bindCtxRaw);
    ASSERT_NE(bindCtx, nullptr);

    void* fileMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateFileMoniker(L"C:\\CbNt\\Virtual.bin", &fileMkRaw).value(), S_OK);
    auto* fileMk = static_cast<LocalIUnknown*>(fileMkRaw);
    void* itemMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateItemMoniker(L"!", L"Item1", &itemMkRaw).value(), S_OK);
    auto* itemMk = static_cast<LocalIUnknown*>(itemMkRaw);
    void* compMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateGenericComposite(fileMk, itemMk, &compMkRaw).value(), S_OK);
    auto* compMk = static_cast<LocalIUnknown*>(compMkRaw);
    void* antiMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateAntiMoniker(&antiMkRaw).value(), S_OK);
    auto* antiMk = static_cast<LocalIUnknown*>(antiMkRaw);
    void* clsMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateClassMoniker(&g1, &clsMkRaw).value(), S_OK);
    auto* clsMk = static_cast<LocalIUnknown*>(clsMkRaw);
    void* ptrMkRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreatePointerMoniker(bindCtx, &ptrMkRaw).value(), S_OK);
    auto* ptrMk = static_cast<LocalIUnknown*>(ptrMkRaw);
    void* dataAdvRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateDataAdviseHolder(&dataAdvRaw).value(), S_OK);
    auto* dataAdv = static_cast<LocalIUnknown*>(dataAdvRaw);
    void* oleAdvRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateOleAdviseHolder(&oleAdvRaw).value(), S_OK);
    auto* oleAdv = static_cast<LocalIUnknown*>(oleAdvRaw);

    oleAdv->Release();
    dataAdv->Release();
    ptrMk->Release();
    clsMk->Release();
    antiMk->Release();
    compMk->Release();
    itemMk->Release();
    fileMk->Release();
    bindCtx->Release();

    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}

TEST(Func_ComOle, ComBaseHStringCompleteFamilyTwinsAndErrorInfo)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. All 18 WinRT HSTRING APIs
    void* hsA = nullptr;
    void* hsB = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"CBNT_", 5U, &hsA).value(), S_OK);
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"WINRT", 5U, &hsB).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsGetStringLen(hsA).value(), 5U);
    EXPECT_EQ(CB::InvokeWindowsIsStringEmpty(hsA).value(), 0);
    EXPECT_NE(CB::InvokeWindowsIsStringEmpty(nullptr).value(), 0);

    std::uint32_t rawLen = 0U;
    const wchar_t* rawBuf = CB::InvokeWindowsGetStringRawBuffer(hsA, &rawLen).value();
    ASSERT_NE(rawBuf, nullptr);
    EXPECT_EQ(rawLen, 5U);
    EXPECT_STREQ(rawBuf, L"CBNT_");

    // String reference (fast zero-copy)
    LocalHStringHeader refHdr{};
    void* hsRef = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateStringReference(L"CBNT_", 5U, &refHdr, &hsRef).value(), S_OK);
    std::int32_t cmpRes = 99;
    ASSERT_EQ(CB::InvokeWindowsCompareStringOrdinal(hsA, hsRef, &cmpRes).value(), S_OK);
    EXPECT_EQ(cmpRes, 0);
    ASSERT_EQ(CB::InvokeWindowsCompareStringOrdinal(hsA, hsB, &cmpRes).value(), S_OK);
    EXPECT_LT(cmpRes, 0);

    // Duplicate & Concat
    void* hsDup = nullptr;
    ASSERT_EQ(CB::InvokeWindowsDuplicateString(hsA, &hsDup).value(), S_OK);
    void* hsCat = nullptr;
    ASSERT_EQ(CB::InvokeWindowsConcatString(hsDup, hsB, &hsCat).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsCat, &rawLen).value(), L"CBNT_WINRT");
    EXPECT_EQ(rawLen, 10U);

    // Substring & SubstringWithSpecifiedLength
    void* hsSub1 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsSubstring(hsCat, 5U, &hsSub1).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsSub1, nullptr).value(), L"WINRT");

    void* hsSub2 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsSubstringWithSpecifiedLength(hsCat, 0U, 4U, &hsSub2).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsSub2, nullptr).value(), L"CBNT");

    // TrimStart, TrimEnd, Replace
    void* hsPad = nullptr;
    void* hsUnder = nullptr;
    void* hsPlus = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"___A_B___", 9U, &hsPad).value(), S_OK);
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"_", 1U, &hsUnder).value(), S_OK);
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"+", 1U, &hsPlus).value(), S_OK);

    void* hsTrimL = nullptr;
    ASSERT_EQ(CB::InvokeWindowsTrimStringStart(hsPad, hsUnder, &hsTrimL).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsTrimL, nullptr).value(), L"A_B___");

    void* hsTrimBoth = nullptr;
    ASSERT_EQ(CB::InvokeWindowsTrimStringEnd(hsTrimL, hsUnder, &hsTrimBoth).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsTrimBoth, nullptr).value(), L"A_B");

    void* hsRep = nullptr;
    ASSERT_EQ(CB::InvokeWindowsReplaceString(hsTrimBoth, hsUnder, hsPlus, &hsRep).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsRep, nullptr).value(), L"A+B");

    // Embedded null detection
    const wchar_t embChars[3] = { L'X', L'\0', L'Y' };
    void* hsEmb = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(embChars, 3U, &hsEmb).value(), S_OK);
    std::int32_t hasNull = 0;
    ASSERT_EQ(CB::InvokeWindowsStringHasEmbeddedNull(hsEmb, &hasNull).value(), S_OK);
    EXPECT_NE(hasNull, 0);
    ASSERT_EQ(CB::InvokeWindowsStringHasEmbeddedNull(hsA, &hasNull).value(), S_OK);
    EXPECT_EQ(hasNull, 0);

    // PreallocateStringBuffer -> PromoteStringBuffer AND PreallocateStringBuffer -> DeleteStringBuffer
    wchar_t* preBuf = nullptr;
    void* preHandle = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPreallocateStringBuffer(4U, &preBuf, &preHandle).value(), S_OK);
    ASSERT_NE(preBuf, nullptr);
    std::memcpy(preBuf, L"PRE4", 4U * sizeof(wchar_t));
    void* hsPromoted = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPromoteStringBuffer(preHandle, &hsPromoted).value(), S_OK);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsPromoted, nullptr).value(), L"PRE4");

    wchar_t* discBuf = nullptr;
    void* discHandle = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPreallocateStringBuffer(8U, &discBuf, &discHandle).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteStringBuffer(discHandle).value(), S_OK);

    // Cleanly delete every HSTRING
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsPromoted).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsEmb).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsRep).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsTrimBoth).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsTrimL).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsPlus).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsUnder).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsPad).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsSub2).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsSub1).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsCat).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsDup).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsB).value(), S_OK);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsA).value(), S_OK);

    // 2. ComBase twins (GUID, CoTaskMem, IMalloc, Stream, PropVariant)
    LocalGuid cbG{};
    ASSERT_EQ(CB::InvokeCoCreateGuid(&cbG).value(), S_OK);
    wchar_t cbGBuf[64]{};
    ASSERT_EQ(CB::InvokeStringFromGUID2(&cbG, cbGBuf, 64).value(), 39);
    LocalGuid cbGBack{};
    ASSERT_EQ(CB::InvokeCLSIDFromString(cbGBuf, &cbGBack).value(), S_OK);
    EXPECT_EQ(std::memcmp(&cbG, &cbGBack, sizeof(cbG)), 0);
    wchar_t* cbClsidStr = nullptr;
    ASSERT_EQ(CB::InvokeStringFromCLSID(&cbG, &cbClsidStr).value(), S_OK);
    T::ExpectVoidOk(CB::InvokeCoTaskMemFree(cbClsidStr), "ComBase::CoTaskMemFree[clsid]");
    wchar_t* cbIidStr = nullptr;
    ASSERT_EQ(CB::InvokeStringFromIID(&cbG, &cbIidStr).value(), S_OK);
    LocalGuid cbIidBack{};
    ASSERT_EQ(CB::InvokeIIDFromString(cbIidStr, &cbIidBack).value(), S_OK);
    T::ExpectVoidOk(CB::InvokeCoTaskMemFree(cbIidStr), "ComBase::CoTaskMemFree[iid]");

    void* cbMem = CB::InvokeCoTaskMemAlloc(32U).value();
    ASSERT_NE(cbMem, nullptr);
    cbMem = CB::InvokeCoTaskMemRealloc(cbMem, 96U).value();
    ASSERT_NE(cbMem, nullptr);
    T::ExpectVoidOk(CB::InvokeCoTaskMemFree(cbMem), "ComBase::CoTaskMemFree[mem]");

    void* cbMallocRaw = nullptr;
    ASSERT_EQ(CB::InvokeCoGetMalloc(1U, &cbMallocRaw).value(), S_OK);
    ASSERT_NE(cbMallocRaw, nullptr);
    static_cast<LocalIMalloc*>(cbMallocRaw)->Release();

    void* cbStmRaw = nullptr;
    ASSERT_EQ(CB::InvokeCreateStreamOnHGlobal(nullptr, TRUE, &cbStmRaw).value(), S_OK);
    auto* cbStm = static_cast<LocalIStream*>(cbStmRaw);
    ASSERT_NE(cbStm, nullptr);
    HGLOBAL cbHMem = nullptr;
    ASSERT_EQ(CB::InvokeGetHGlobalFromStream(cbStm, &cbHMem).value(), S_OK);
    EXPECT_NE(cbHMem, nullptr);
    cbStm->Release();

    LocalPropVariant pv1{}, pv2{};
    pv1.vt = kVtUi4;
    pv1.valueSlot = 999U;
    ASSERT_EQ(CB::InvokePropVariantCopy(&pv2, &pv1).value(), S_OK);
    EXPECT_EQ(static_cast<std::uint32_t>(pv2.valueSlot), 999U);
    EXPECT_EQ(CB::InvokePropVariantClear(&pv2).value(), S_OK);
    EXPECT_EQ(CB::InvokeFreePropVariantArray(1U, &pv1).value(), S_OK);

    // 3. WinRT error origination & restricted error info (cleanly cleared afterwards)
    std::uint32_t errFlags = 0U;
    EXPECT_EQ(CB::InvokeRoGetErrorReportingFlags(&errFlags).value(), S_OK);
    void* errMsg = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"CbNtTestOriginate", 17U, &errMsg).value(), S_OK);
    EXPECT_NE(CB::InvokeRoOriginateError(E_INVALIDARG, errMsg).value(), 0);
    EXPECT_NE(CB::InvokeRoTransformError(E_INVALIDARG, E_FAIL, errMsg).value(), 0);
    EXPECT_NE(CB::InvokeRoOriginateErrorW(E_FAIL, 12U, L"CbNtTestErrW").value(), 0);

    void* restrictedErr = nullptr;
    const std::int32_t getErrHr = CB::InvokeGetRestrictedErrorInfo(&restrictedErr).value();
    if (getErrHr == S_OK && restrictedErr != nullptr)
    {
        EXPECT_EQ(CB::InvokeSetRestrictedErrorInfo(restrictedErr).value(), S_OK);
        static_cast<LocalIUnknown*>(restrictedErr)->Release();
    }
    T::ExpectVoidOk(CB::InvokeRoClearError(), "ComBase::RoClearError");
    EXPECT_EQ(CB::InvokeWindowsDeleteString(errMsg).value(), S_OK);

    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}

TEST(Func_ComOle, IsolatedChildApartmentInitMtaStaGitAndMarshaling)
{
    const T::ChildProbeResult mtaRes = T::RunSelfChildProbe("com_init_mta_winrt", 10000U);
    ASSERT_TRUE(mtaRes.launched);
    ASSERT_FALSE(mtaRes.timedOut);
    EXPECT_EQ(mtaRes.exitCode, 77U) << mtaRes.output;

    const T::ChildProbeResult staRes = T::RunSelfChildProbe("com_init_ole_sta", 10000U);
    ASSERT_TRUE(staRes.launched);
    ASSERT_FALSE(staRes.timedOut);
    EXPECT_EQ(staRes.exitCode, 78U) << staRes.output;
}
