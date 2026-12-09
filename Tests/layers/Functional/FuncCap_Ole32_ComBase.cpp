/// @file FuncCap_Ole32_ComBase.cpp
/// @brief Comprehensive multi-flow capability tests for remaining ole32.dll and combase.dll
///        exports: GUID/CLSID/ProgID/IID, CoFileTime/DosDateTime, MTA usage, FTM/Marshaling/
///        CoMarshalHresult/Interface/InterThreadStream, ErrorInfo, Monikers & BindCtx, Structured
///        Storage (ILockBytes, StgCreateDocfileOnILockBytes, StgCreateStorageEx, StgCreatePropSetStg,
///        FmtId/PropStgName), PropVariant, OleMenuDescriptor, CoWaitForMultipleHandles/Objects,
///        full WinRT HSTRING APIs, and Ro* WinRT runtime & RestrictedErrorInfo APIs.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/ComBaseExports.h>
#include <Layers/Ole32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace OLE = CbNt::Layers::Ole32;
namespace CB = CbNt::Layers::ComBase;
namespace Fix = CbNt::Testing;

void ReleaseCom(void* p) noexcept
{
    if (p != nullptr)
    {
        static_cast<IUnknown*>(p)->Release();
    }
}

struct LocalPropVariant
{
    std::uint16_t vt;
    std::uint16_t r1;
    std::uint16_t r2;
    std::uint16_t r3;
    union
    {
        std::int32_t lVal;
        std::uint32_t ulVal;
        std::uint64_t uhVal;
        wchar_t* pwszVal;
    };
};

struct LocalHStringHeader
{
    std::array<std::uint8_t, 24> reserved;
};

} // namespace

// ============================================================================
// 1. Ole32 Capabilities: GUID/ProgID, Marshaling, ErrorInfo, Monikers, Storage, PropStg
// ============================================================================
TEST(Func_CapOle32, GuidProgIdMarshalingErrorInfoMonikersStorageAndOleUtils)
{
    struct ScopedComInit
    {
        bool needUninit{ false };
        bool ok{ false };
        ScopedComInit() noexcept
        {
            const auto hr = OLE::InvokeCoInitializeEx(nullptr, COINIT_MULTITHREADED).value_or(-1);
            if (hr == S_OK || hr == S_FALSE)
            {
                needUninit = true;
                ok = true;
            }
            else if (hr == static_cast<std::int32_t>(RPC_E_CHANGED_MODE))
            {
                ok = true;
            }
        }
        ~ScopedComInit() noexcept
        {
            if (needUninit)
            {
                static_cast<void>(OLE::InvokeCoUninitialize());
            }
        }
    };
    ScopedComInit com;
    ASSERT_TRUE(com.ok);

    // A. Version, FileTime/DosDateTime, ServerProcess refcount, MTA usage, Apartment/Context queries
    EXPECT_GT(OLE::InvokeCoBuildVersion().value_or(0U), 0U);
    EXPECT_GT(OLE::InvokeOleBuildVersion().value_or(0U), 0U);

    FILETIME ftNow{};
    EXPECT_EQ(OLE::InvokeCoFileTimeNow(&ftNow).value_or(-1), 0);
    std::uint16_t dosD = 0U;
    std::uint16_t dosT = 0U;
    EXPECT_NE(OLE::InvokeCoFileTimeToDosDateTime(&ftNow, &dosD, &dosT).value_or(0), 0);
    FILETIME ftBack{};
    EXPECT_NE(OLE::InvokeCoDosDateTimeToFileTime(dosD, dosT, &ftBack).value_or(0), 0);
    EXPECT_TRUE(ftBack.dwHighDateTime != 0U || ftBack.dwLowDateTime != 0U);

    EXPECT_GE(OLE::InvokeCoAddRefServerProcess().value_or(0U), 1U);
    CbNt::Testing::ExpectValEq(OLE::InvokeCoReleaseServerProcess(), 0ULL, "InvokeCoReleaseServerProcess");

    void* mtaCookie = nullptr;
    ASSERT_EQ(OLE::InvokeCoIncrementMTAUsage(&mtaCookie).value_or(-1), 0);
    ASSERT_NE(mtaCookie, nullptr);
    EXPECT_EQ(OLE::InvokeCoDecrementMTAUsage(mtaCookie).value_or(-1), 0);

    std::uint32_t aptType = 99U;
    std::uint32_t aptQual = 99U;
    EXPECT_EQ(OLE::InvokeCoGetApartmentType(&aptType, &aptQual).value_or(-1), 0);
    EXPECT_NE(OLE::InvokeCoGetCurrentProcess().value_or(0U), 0U);
    GUID logTid{};
    EXPECT_EQ(OLE::InvokeCoGetCurrentLogicalThreadId(&logTid).value_or(-1), 0);
    std::uintptr_t ctxTok = 0U;
    EXPECT_EQ(OLE::InvokeCoGetContextToken(&ctxTok).value_or(-1), 0);
    void* objCtx = nullptr;
    if (OLE::InvokeCoGetObjectContext(&IID_IUnknown, &objCtx).value_or(-1) == 0 && objCtx != nullptr)
    {
        ReleaseCom(objCtx);
    }
    void* defCtx = nullptr;
    if (OLE::InvokeCoGetDefaultContext(1 /*APTTYPE_MTA*/, &IID_IUnknown, &defCtx).value_or(-1) == 0 && defCtx != nullptr)
    {
        ReleaseCom(defCtx);
    }
    std::uint32_t aptId = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeCoGetApartmentID(0, &aptId), "InvokeCoGetApartmentID");
    GUID procId{};
    CbNt::Testing::ExpectValEq(OLE::InvokeCoGetProcessIdentifier(&procId), 0ULL, "InvokeCoGetProcessIdentifier");
    std::uint32_t callerTid = 0U;
    CbNt::Testing::ExpectValEq(OLE::InvokeCoGetCallerTID(&callerTid), 0ULL, "InvokeCoGetCallerTID");
    std::int32_t elev = -1;
    CbNt::Testing::ExpectValEq(OLE::InvokeCoCheckElevationEnabled(&elev), 0ULL, "InvokeCoCheckElevationEnabled");

    // B. CLSID/ProgID/IID/String conversions
    GUID clsidXml{};
    if (OLE::InvokeCLSIDFromProgID(L"Scripting.FileSystemObject", &clsidXml).value_or(-1) == 0)
    {
        GUID clsidEx{};
        EXPECT_EQ(OLE::InvokeCLSIDFromProgIDEx(L"Scripting.FileSystemObject", &clsidEx).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(&clsidXml, &clsidEx, sizeof(GUID)), 0);
        wchar_t* progBack = nullptr;
        if (OLE::InvokeProgIDFromCLSID(&clsidXml, &progBack).value_or(-1) == 0 && progBack != nullptr)
        {
            static_cast<void>(OLE::InvokeCoTaskMemFree(progBack));
        }
        GUID treatAs{};
        CbNt::Testing::ExpectHrOk(OLE::InvokeCoGetTreatAsClass(&clsidXml, &treatAs), "InvokeCoGetTreatAsClass");
        CbNt::Testing::ExpectValEq(OLE::InvokeCoIsOle1Class(&clsidXml), 0ULL, "InvokeCoIsOle1Class");
    }
    wchar_t* iidStr = nullptr;
    ASSERT_EQ(OLE::InvokeStringFromIID(&IID_IUnknown, &iidStr).value_or(-1), 0);
    ASSERT_NE(iidStr, nullptr);
    GUID iidBack{};
    EXPECT_EQ(OLE::InvokeIIDFromString(iidStr, &iidBack).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(&iidBack, &IID_IUnknown, sizeof(GUID)), 0);
    static_cast<void>(OLE::InvokeCoTaskMemFree(iidStr));

    wchar_t* clsidStr = nullptr;
    ASSERT_EQ(OLE::InvokeStringFromCLSID(&IID_IStream, &clsidStr).value_or(-1), 0);
    ASSERT_NE(clsidStr, nullptr);
    GUID clsidBack{};
    EXPECT_EQ(OLE::InvokeCLSIDFromString(clsidStr, &clsidBack).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(&clsidBack, &IID_IStream, sizeof(GUID)), 0);
    static_cast<void>(OLE::InvokeCoTaskMemFree(clsidStr));

    std::array<wchar_t, 64> g2Buf{};
    EXPECT_GT(OLE::InvokeStringFromGUID2(&IID_IUnknown, g2Buf.data(), 64).value_or(0), 30);
    GUID psClsid{};
    CbNt::Testing::ExpectValEq(OLE::InvokeCoGetPSClsid(&IID_IStream, &psClsid), 0ULL, "InvokeCoGetPSClsid");

    // C. ErrorInfo, CallCancellation, CoWaitForMultipleHandles / Objects, CoFreeUnusedLibraries*
    void* pCreateErr = nullptr;
    ASSERT_EQ(OLE::InvokeCreateErrorInfo(&pCreateErr).value_or(-1), 0);
    ASSERT_NE(pCreateErr, nullptr);
    IErrorInfo* pErrInfo = nullptr;
    if (static_cast<IUnknown*>(pCreateErr)->QueryInterface(IID_IErrorInfo, std::bit_cast<void**>(&pErrInfo)) == S_OK && pErrInfo != nullptr)
    {
        EXPECT_EQ(OLE::InvokeSetErrorInfo(0U, pErrInfo).value_or(-1), 0);
        void* pGotErr = nullptr;
        EXPECT_EQ(OLE::InvokeGetErrorInfo(0U, &pGotErr).value_or(-1), 0);
        EXPECT_EQ(pGotErr, pErrInfo);
        ReleaseCom(pGotErr);
        pErrInfo->Release();
    }
    ReleaseCom(pCreateErr);

    EXPECT_EQ(OLE::InvokeCoEnableCallCancellation(nullptr).value_or(-1), 0);
    CbNt::Testing::ExpectHrErr(OLE::InvokeCoTestCancel(), "InvokeCoTestCancel");
    EXPECT_EQ(OLE::InvokeCoDisableCallCancellation(nullptr).value_or(-1), 0);
    EXPECT_TRUE(OLE::InvokeCoFreeUnusedLibraries().has_value());
    EXPECT_TRUE(OLE::InvokeCoFreeUnusedLibrariesEx(0U, 0U).has_value());

    HANDLE hEvt = ::CreateEventW(nullptr, TRUE, TRUE, nullptr);
    ASSERT_NE(hEvt, nullptr);
    std::uint32_t waitIdx = 99U;
    EXPECT_EQ(OLE::InvokeCoWaitForMultipleHandles(0U, 1000U, 1U, &hEvt, &waitIdx).value_or(-1), 0);
    EXPECT_EQ(waitIdx, 0U);
    waitIdx = 99U;
    EXPECT_EQ(OLE::InvokeCoWaitForMultipleObjects(0U, 1000U, 1U, &hEvt, &waitIdx).value_or(-1), 0);
    EXPECT_EQ(waitIdx, 0U);
    ::CloseHandle(hEvt);

    // D. Stream + CoMarshalHresult + CoCreateFreeThreadedMarshaler + CoMarshalInterface / Unmarshal / ReleaseMarshalData / InterThread
    void* pStmRaw = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pStmRaw).value_or(-1), 0);
    ASSERT_NE(pStmRaw, nullptr);
    HGLOBAL hGStm = nullptr;
    EXPECT_EQ(OLE::InvokeGetHGlobalFromStream(pStmRaw, &hGStm).value_or(-1), 0);
    EXPECT_NE(hGStm, nullptr);

    constexpr std::int32_t kTestHr = static_cast<std::int32_t>(0x80070005U);
    ASSERT_EQ(OLE::InvokeCoMarshalHresult(pStmRaw, kTestHr).value_or(-1), 0);
    LARGE_INTEGER zeroPos{};
    static_cast<IStream*>(pStmRaw)->Seek(zeroPos, STREAM_SEEK_SET, nullptr);
    std::int32_t unmHr = 0;
    ASSERT_EQ(OLE::InvokeCoUnmarshalHresult(pStmRaw, &unmHr).value_or(-1), 0);
    EXPECT_EQ(unmHr, kTestHr);

    void* pFtm = nullptr;
    ASSERT_EQ(OLE::InvokeCoCreateFreeThreadedMarshaler(static_cast<IUnknown*>(pStmRaw), &pFtm).value_or(-1), 0);
    ASSERT_NE(pFtm, nullptr);
    ReleaseCom(pFtm);

    static_cast<IStream*>(pStmRaw)->Seek(zeroPos, STREAM_SEEK_SET, nullptr);
    std::uint32_t mshlSz = 0U;
    EXPECT_EQ(OLE::InvokeCoGetMarshalSizeMax(&mshlSz, &IID_IUnknown, pStmRaw, MSHCTX_INPROC, nullptr, MSHLFLAGS_NORMAL).value_or(-1), 0);
    EXPECT_GT(mshlSz, 0U);
    EXPECT_EQ(OLE::InvokeCoMarshalInterface(pStmRaw, &IID_IUnknown, pStmRaw, MSHCTX_INPROC, nullptr, MSHLFLAGS_NORMAL).value_or(-1), 0);
    static_cast<IStream*>(pStmRaw)->Seek(zeroPos, STREAM_SEEK_SET, nullptr);
    void* pUnm = nullptr;
    EXPECT_EQ(OLE::InvokeCoUnmarshalInterface(pStmRaw, &IID_IUnknown, &pUnm).value_or(-1), 0);
    ReleaseCom(pUnm);

    void* pGitStm = nullptr;
    if (OLE::InvokeCoMarshalInterThreadInterfaceInStream(&IID_IUnknown, pStmRaw, &pGitStm).value_or(-1) == 0 && pGitStm != nullptr)
    {
        void* pUnmGit = nullptr;
        EXPECT_EQ(OLE::InvokeCoGetInterfaceAndReleaseStream(pGitStm, &IID_IUnknown, &pUnmGit).value_or(-1), 0);
        ReleaseCom(pUnmGit);
    }
    EXPECT_EQ(OLE::InvokeCoLockObjectExternal(pStmRaw, 1, 0).value_or(-1), 0);
    EXPECT_EQ(OLE::InvokeCoLockObjectExternal(pStmRaw, 0, 0).value_or(-1), 0);
    CbNt::Testing::ExpectHrOk(OLE::InvokeCoIsHandlerConnected(pStmRaw), "InvokeCoIsHandlerConnected");
    EXPECT_EQ(OLE::InvokeCoDisconnectObject(pStmRaw, 0U).value_or(-1), 0);

    // E. Monikers & BindCtx & ROT
    void* pBc = nullptr;
    ASSERT_EQ(OLE::InvokeCreateBindCtx(0U, &pBc).value_or(-1), 0);
    void* pRot = nullptr;
    ASSERT_EQ(OLE::InvokeGetRunningObjectTable(0U, &pRot).value_or(-1), 0);
    void* pMkFile = nullptr;
    ASSERT_EQ(OLE::InvokeCreateFileMoniker(L"C:\\cbnt_test.txt", &pMkFile).value_or(-1), 0);
    void* pMkItem = nullptr;
    ASSERT_EQ(OLE::InvokeCreateItemMoniker(L"!", L"Item1", &pMkItem).value_or(-1), 0);
    void* pMkComp = nullptr;
    ASSERT_EQ(OLE::InvokeCreateGenericComposite(pMkFile, pMkItem, &pMkComp).value_or(-1), 0);
    void* pMkAnti = nullptr;
    ASSERT_EQ(OLE::InvokeCreateAntiMoniker(&pMkAnti).value_or(-1), 0);
    void* pMkPtr = nullptr;
    ASSERT_EQ(OLE::InvokeCreatePointerMoniker(pStmRaw, &pMkPtr).value_or(-1), 0);
    void* pMkCls = nullptr;
    ASSERT_EQ(OLE::InvokeCreateClassMoniker(&IID_IUnknown, &pMkCls).value_or(-1), 0);
    void* pMkObj = nullptr;
    ASSERT_EQ(OLE::InvokeCreateObjrefMoniker(pStmRaw, &pMkObj).value_or(-1), 0);
    ReleaseCom(pMkObj);
    ReleaseCom(pMkCls);
    ReleaseCom(pMkPtr);
    ReleaseCom(pMkAnti);
    ReleaseCom(pMkComp);
    ReleaseCom(pMkItem);
    ReleaseCom(pMkFile);
    ReleaseCom(pRot);
    ReleaseCom(pBc);
    ReleaseCom(pStmRaw);

    // F. Structured Storage (ILockBytes + Docfile + File Storage + PropSetStg + FmtId/PropStgName + PropVariant)
    void* pLkb = nullptr;
    ASSERT_EQ(OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pLkb).value_or(-1), 0);
    HGLOBAL hGLkb = nullptr;
    EXPECT_EQ(OLE::InvokeGetHGlobalFromILockBytes(pLkb, &hGLkb).value_or(-1), 0);
    void* pStgMem = nullptr;
    ASSERT_EQ(OLE::InvokeStgCreateDocfileOnILockBytes(pLkb, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0U, &pStgMem).value_or(-1), 0);
    void* pPropSet = nullptr;
    ASSERT_EQ(OLE::InvokeStgCreatePropSetStg(pStgMem, 0U, &pPropSet).value_or(-1), 0);
    ReleaseCom(pPropSet);
    ReleaseCom(pStgMem);
    EXPECT_EQ(OLE::InvokeStgIsStorageILockBytes(pLkb).value_or(-1), 0);
    void* pStgReopen = nullptr;
    ASSERT_EQ(OLE::InvokeStgOpenStorageOnILockBytes(pLkb, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0U, &pStgReopen).value_or(-1), 0);
    ReleaseCom(pStgReopen);
    ReleaseCom(pLkb);

    Fix::ScopedTempDir td(L"cbnt_ole_stg");
    ASSERT_TRUE(td.Valid());
    const std::wstring stgPath = td.ChildPath(L"compound.stg");
    void* pFileStg = nullptr;
    ASSERT_EQ(OLE::InvokeStgCreateStorageEx(stgPath.c_str(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0U /*STGFMT_STORAGE*/, 0U, nullptr, nullptr, &IID_IStorage, &pFileStg).value_or(-1), 0);
    ReleaseCom(pFileStg);
    EXPECT_EQ(OLE::InvokeStgIsStorageFile(stgPath.c_str()).value_or(-1), 0);
    void* pFileStg2 = nullptr;
    ASSERT_EQ(OLE::InvokeStgOpenStorageEx(stgPath.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE, 0U, 0U, nullptr, nullptr, &IID_IStorage, &pFileStg2).value_or(-1), 0);
    ReleaseCom(pFileStg2);

    GUID fmtId = { 0xF29F85E0U, 0x4FF9U, 0x1068U, { 0xABU, 0x91U, 0x08U, 0x00U, 0x2BU, 0x27U, 0xB3U, 0xD9U } };
    std::array<wchar_t, 64> propName{};
    ASSERT_EQ(OLE::InvokeFmtIdToPropStgName(&fmtId, propName.data()).value_or(-1), 0);
    GUID fmtBack{};
    ASSERT_EQ(OLE::InvokePropStgNameToFmtId(propName.data(), &fmtBack).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(&fmtId, &fmtBack, sizeof(GUID)), 0);

    LocalPropVariant pv1{};
    pv1.vt = 3U /*VT_I4*/;
    pv1.lVal = 12345;
    LocalPropVariant pv2{};
    EXPECT_EQ(OLE::InvokePropVariantCopy(&pv2, &pv1).value_or(-1), 0);
    EXPECT_EQ(pv2.lVal, 12345);
    EXPECT_EQ(OLE::InvokePropVariantClear(&pv2).value_or(-1), 0);
    std::array<LocalPropVariant, 2> pvArr{};
    pvArr[0].vt = 3U;
    pvArr[0].lVal = 1;
    pvArr[1].vt = 3U;
    pvArr[1].lVal = 2;
    EXPECT_EQ(OLE::InvokeFreePropVariantArray(2U, pvArr.data()).value_or(-1), 0);

    // G. DataCache, OleMenuDescriptor, ReleaseStgMedium
    void* pCache = nullptr;
    if (OLE::InvokeCreateDataCache(nullptr, &CLSID_NULL, &IID_IUnknown, &pCache).value_or(-1) == 0 && pCache != nullptr)
    {
        CbNt::Testing::ExpectHrOk(OLE::InvokeOleIsRunning(pCache), "InvokeOleIsRunning");
        CbNt::Testing::ExpectValEq(OLE::InvokeOleRun(pCache), 0ULL, "InvokeOleRun");
        CbNt::Testing::ExpectValEq(OLE::InvokeOleNoteObjectVisible(pCache, 0), 0ULL, "InvokeOleNoteObjectVisible");
        ReleaseCom(pCache);
    }
    HMENU hMenu = ::CreateMenu();
    if (hMenu != nullptr)
    {
        std::array<std::int32_t, 6> widths{};
        void* hOleMenu = OLE::InvokeOleCreateMenuDescriptor(hMenu, widths.data()).value_or(nullptr);
        if (hOleMenu != nullptr)
        {
            EXPECT_EQ(OLE::InvokeOleDestroyMenuDescriptor(hOleMenu).value_or(-1), 0);
        }
        ::DestroyMenu(hMenu);
    }
    STGMEDIUM med{};
    med.tymed = TYMED_NULL;
    EXPECT_TRUE(OLE::InvokeReleaseStgMedium(&med).has_value());
}

// ============================================================================
// 2. ComBase Capabilities: Full WinRT HSTRING APIs, Ro* Runtime, & Forwarder Parity
// ============================================================================
TEST(Func_CapComBase, HStringWinRtRuntimeRestrictedErrorAndComBaseParity)
{
    ASSERT_GE(CB::InvokeRoInitialize(1 /*RO_INIT_MULTITHREADED*/).value_or(-1), 0);

    std::uint64_t aptId = 0ULL;
    EXPECT_EQ(CB::InvokeRoGetApartmentIdentifier(&aptId).value_or(-1), 0);
    EXPECT_NE(aptId, 0ULL);

    // A. Full WinRT HSTRING lifecycle (18 exports!)
    void* hs1 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"  Hello ", 8U, &hs1).value_or(-1), 0);
    ASSERT_NE(hs1, nullptr);
    EXPECT_EQ(CB::InvokeWindowsGetStringLen(hs1).value_or(0U), 8U);
    EXPECT_EQ(CB::InvokeWindowsIsStringEmpty(hs1).value_or(1), 0);
    std::int32_t hasNull = 1;
    EXPECT_EQ(CB::InvokeWindowsStringHasEmbeddedNull(hs1, &hasNull).value_or(-1), 0);
    EXPECT_EQ(hasNull, 0);

    LocalHStringHeader refHdr{};
    void* hsRef = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateStringReference(L"World  ", 7U, &refHdr, &hsRef).value_or(-1), 0);
    ASSERT_NE(hsRef, nullptr);

    void* hsDup = nullptr;
    ASSERT_EQ(CB::InvokeWindowsDuplicateString(hs1, &hsDup).value_or(-1), 0);
    std::int32_t cmp = -1;
    EXPECT_EQ(CB::InvokeWindowsCompareStringOrdinal(hs1, hsDup, &cmp).value_or(-1), 0);
    EXPECT_EQ(cmp, 0);

    void* hsCat = nullptr;
    ASSERT_EQ(CB::InvokeWindowsConcatString(hs1, hsRef, &hsCat).value_or(-1), 0);
    std::uint32_t catLen = 0U;
    const wchar_t* catRaw = CB::InvokeWindowsGetStringRawBuffer(hsCat, &catLen).value_or(nullptr);
    ASSERT_NE(catRaw, nullptr);
    EXPECT_EQ(catLen, 15U);
    EXPECT_STREQ(catRaw, L"  Hello World  ");

    LocalHStringHeader spHdr{};
    void* hsSpace = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateStringReference(L" ", 1U, &spHdr, &hsSpace).value_or(-1), 0);
    void* hsTrimL = nullptr;
    ASSERT_EQ(CB::InvokeWindowsTrimStringStart(hsCat, hsSpace, &hsTrimL).value_or(-1), 0);
    void* hsTrim = nullptr;
    ASSERT_EQ(CB::InvokeWindowsTrimStringEnd(hsTrimL, hsSpace, &hsTrim).value_or(-1), 0);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsTrim, nullptr).value_or(L""), L"Hello World");

    void* hsSub1 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsSubstring(hsTrim, 6U, &hsSub1).value_or(-1), 0);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsSub1, nullptr).value_or(L""), L"World");

    void* hsSub2 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsSubstringWithSpecifiedLength(hsTrim, 0U, 5U, &hsSub2).value_or(-1), 0);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsSub2, nullptr).value_or(L""), L"Hello");

    LocalHStringHeader cbntHdr{};
    void* hsCbnt = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateStringReference(L"CBNT", 4U, &cbntHdr, &hsCbnt).value_or(-1), 0);
    void* hsRep = nullptr;
    ASSERT_EQ(CB::InvokeWindowsReplaceString(hsTrim, hsSub1, hsCbnt, &hsRep).value_or(-1), 0);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsRep, nullptr).value_or(L""), L"Hello CBNT");

    // Preallocate -> Promote & Preallocate -> DeleteBuffer
    wchar_t* preBuf = nullptr;
    void* preHnd = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPreallocateStringBuffer(4U, &preBuf, &preHnd).value_or(-1), 0);
    ASSERT_NE(preBuf, nullptr);
    std::memcpy(preBuf, L"Test", 4U * sizeof(wchar_t));
    void* hsProm = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPromoteStringBuffer(preHnd, &hsProm).value_or(-1), 0);
    EXPECT_STREQ(CB::InvokeWindowsGetStringRawBuffer(hsProm, nullptr).value_or(L""), L"Test");
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsProm).value_or(-1), 0);

    wchar_t* preBuf2 = nullptr;
    void* preHnd2 = nullptr;
    ASSERT_EQ(CB::InvokeWindowsPreallocateStringBuffer(4U, &preBuf2, &preHnd2).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteStringBuffer(preHnd2).value_or(-1), 0);

    // B. Ro* Error Origination, Transform, RestrictedErrorInfo, Flags, Clear
    std::uint32_t errFlags = 0U;
    EXPECT_EQ(CB::InvokeRoGetErrorReportingFlags(&errFlags).value_or(-1), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeRoSetErrorReportingFlags(errFlags), 0ULL, "InvokeRoSetErrorReportingFlags");

    EXPECT_NE(CB::InvokeRoOriginateError(E_INVALIDARG, hsCbnt).value_or(0U), 0U);
    EXPECT_NE(CB::InvokeRoOriginateErrorW(E_FAIL, 4U, L"CBNT").value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(CB::InvokeRoTransformError(E_FAIL, static_cast<std::uint32_t>(E_ABORT), hsCbnt), "InvokeRoTransformError");
    CbNt::Testing::ExpectValEq(CB::InvokeRoCaptureErrorContext(static_cast<std::uint32_t>(E_ABORT)), 0ULL, "InvokeRoCaptureErrorContext");
    void* pRei = nullptr;
    if (CB::InvokeGetRestrictedErrorInfo(&pRei).value_or(-1) == 0 && pRei != nullptr)
    {
        EXPECT_EQ(CB::InvokeSetRestrictedErrorInfo(pRei).value_or(-1), 0);
        void* pMatch = nullptr;
        if (CB::InvokeRoGetMatchingRestrictedErrorInfo(E_ABORT, &pMatch).value_or(-1) == 0 && pMatch != nullptr)
        {
            ReleaseCom(pMatch);
        }
        ReleaseCom(pRei);
    }
    EXPECT_TRUE(CB::InvokeRoClearError().has_value());

    // C. ComBase direct COM parity (CoCreateErrorInfo/Get/Set, CoFileTimeNow, CLSIDFromProgID, PropVariant)
    void* cbErr = nullptr;
    ASSERT_EQ(CB::InvokeCoCreateErrorInfo(&cbErr).value_or(-1), 0);
    IErrorInfo* pCbEi = nullptr;
    if (static_cast<IUnknown*>(cbErr)->QueryInterface(IID_IErrorInfo, std::bit_cast<void**>(&pCbEi)) == S_OK && pCbEi != nullptr)
    {
        EXPECT_EQ(CB::InvokeCoSetErrorInfo(0, pCbEi).value_or(-1), 0);
        void* gotCbEi = nullptr;
        EXPECT_EQ(CB::InvokeCoGetErrorInfo(0, &gotCbEi).value_or(-1), 0);
        ReleaseCom(gotCbEi);
        pCbEi->Release();
    }
    ReleaseCom(cbErr);

    FILETIME cbFt{};
    EXPECT_EQ(CB::InvokeCoFileTimeNow(&cbFt).value_or(-1), 0);
    GUID cbIid{};
    EXPECT_EQ(CB::InvokeIIDFromString(L"{00000000-0000-0000-C000-000000000046}", &cbIid).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(&cbIid, &IID_IUnknown, sizeof(GUID)), 0);
    LocalPropVariant pv{};
    pv.vt = 3U;
    pv.lVal = 77;
    EXPECT_EQ(CB::InvokePropVariantClear(&pv).value_or(-1), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeIsErrorPropagationEnabled(), 0ULL, "InvokeIsErrorPropagationEnabled");

    // Cleanup HSTRINGs & RoUninitialize
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsRep).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsSub2).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsSub1).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsTrim).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsTrimL).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsCat).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hsDup).value_or(-1), 0);
    EXPECT_EQ(CB::InvokeWindowsDeleteString(hs1).value_or(-1), 0);
    EXPECT_TRUE(CB::InvokeRoUninitialize().has_value());
}
