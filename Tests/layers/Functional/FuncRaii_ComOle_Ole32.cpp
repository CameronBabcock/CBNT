/// @file FuncRaii_ComOle_Ole32_Part1.cpp
/// @brief Strongly-typed C++23 RAII functional tests for ole32.dll (Complete):
///        COM core, GUID/ProgID/time, library/allocator, apartment/call/security/proxy,
///        class activation & interceptors, marshaling & wait, monikers/ROT/ActiveObject,
///        advise holders/data cache, PropSys/PropVariant, and CStdStubBuffer boundaries.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>
#include <ole2.h>
#include <propidl.h>

#include "Layers/ComBaseExports.h"
#include "Layers/Ole32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <optional>
#include <string>
#include <thread>

namespace
{
namespace OLE = CbNt::Layers::Ole32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrIn;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

constexpr GUID kOleIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kOleIidIStream{ 0x0000000CU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kOleIidIClassFactory{ 0x00000001U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kOleIidIGit{ 0x00000146U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kOleClsidStdGit{ 0x00000323U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kOleBogusClsid{ 0x7A31D4E2U, 0x4C80U, 0x4B21U, { 0x91U, 0x66U, 0x33U, 0x22U, 0x11U, 0x44U, 0x55U, 0xAAU } };
constexpr GUID kOleBogusIid{ 0x6B22C5F3U, 0x3D71U, 0x4A12U, { 0x82U, 0x55U, 0x44U, 0x33U, 0x22U, 0x11U, 0x66U, 0xBBU } };

class ScopedOleComSta final
{
public:
    ScopedOleComSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_uninit = (hr == S_OK || hr == S_FALSE);
    }

    ScopedOleComSta(const ScopedOleComSta&) = delete;
    ScopedOleComSta& operator=(const ScopedOleComSta&) = delete;

    ~ScopedOleComSta() noexcept
    {
        if (m_uninit)
        {
            ::CoUninitialize();
        }
    }

    [[nodiscard]] bool Active() const noexcept { return m_uninit; }

private:
    bool m_uninit{ false };
};

class ScopedOlePtr final
{
public:
    ScopedOlePtr() noexcept = default;
    explicit ScopedOlePtr(void* p) noexcept : m_ptr{ p } {}
    ScopedOlePtr(const ScopedOlePtr&) = delete;
    ScopedOlePtr& operator=(const ScopedOlePtr&) = delete;

    ~ScopedOlePtr() noexcept { Reset(); }

    void Reset(void* p = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<IUnknown*>(m_ptr)->Release();
        }
        m_ptr = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

private:
    void* m_ptr{ nullptr };
};

class LocalOleClassFactory final : public IClassFactory
{
public:
    HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override
    {
        if (ppvObject == nullptr)
        {
            return E_POINTER;
        }
        if (std::memcmp(&riid, &kOleIidIUnknown, sizeof(GUID)) == 0
            || std::memcmp(&riid, &kOleIidIClassFactory, sizeof(GUID)) == 0)
        {
            *ppvObject = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG __stdcall AddRef() override { return ++m_refs; }

    ULONG __stdcall Release() override
    {
        if (m_refs > 0U)
        {
            --m_refs;
        }
        return m_refs;
    }

    HRESULT __stdcall CreateInstance(IUnknown*, REFIID, void** ppvObject) override
    {
        if (ppvObject != nullptr)
        {
            *ppvObject = nullptr;
        }
        return E_NOINTERFACE;
    }

    HRESULT __stdcall LockServer(BOOL) override { return S_OK; }

private:
    ULONG m_refs{ 1U };
};

} // namespace

TEST(Func_Raii_ComOle, Ole32CoreGuidTimeAllocAndStateRaii)
{
    ScopedOleComSta sta;
    ASSERT_TRUE(sta.Active());

    // CoBuildVersion / CoFileTimeNow / CoDosDateTimeToFileTime / CoFileTimeToDosDateTime
    ExpectValNe(OLE::InvokeCoBuildVersion(), 0ULL, "Ole32::CoBuildVersion[nonzero]");

    FILETIME ftNow{};
    ExpectHrOk(OLE::InvokeCoFileTimeNow(&ftNow), "Ole32::CoFileTimeNow[ok]");
    EXPECT_TRUE(ftNow.dwLowDateTime != 0U || ftNow.dwHighDateTime != 0U);
    ExpectHrErr(OLE::InvokeCoFileTimeNow(nullptr), "Ole32::CoFileTimeNow[null]");

    constexpr std::uint16_t kDosDate = static_cast<std::uint16_t>(((2026U - 1980U) << 9U) | (6U << 5U) | 15U);
    constexpr std::uint16_t kDosTime = static_cast<std::uint16_t>((12U << 11U) | (30U << 5U));
    FILETIME ftRound{};
    ExpectBoolTrue(OLE::InvokeCoDosDateTimeToFileTime(kDosDate, kDosTime, &ftRound), "Ole32::CoDosDateTimeToFileTime[valid]");
    std::uint16_t outDate = 0U;
    std::uint16_t outTime = 0U;
    ExpectBoolTrue(OLE::InvokeCoFileTimeToDosDateTime(&ftRound, &outDate, &outTime), "Ole32::CoFileTimeToDosDateTime[valid]");
    EXPECT_EQ(outDate, kDosDate);
    EXPECT_EQ(outTime, kDosTime);
    ExpectBoolFalse(OLE::InvokeCoDosDateTimeToFileTime(0U, 0U, nullptr), "Ole32::CoDosDateTimeToFileTime[null]");
    ExpectBoolFalse(OLE::InvokeCoFileTimeToDosDateTime(nullptr, nullptr, nullptr), "Ole32::CoFileTimeToDosDateTime[null]");

    // IsEqualGUID / IsValidIid / IsValidInterface / IsValidPtrIn / IsValidPtrOut
    std::array<std::uint64_t, 2U> g1{ 0x1122334455667788ULL, 0x99AABBCCDDEEFF00ULL };
    std::array<std::uint64_t, 2U> g2 = g1;
    std::array<std::uint64_t, 2U> g3{ 0x1122334455667789ULL, 0x99AABBCCDDEEFF00ULL };
    ExpectBoolTrue(OLE::InvokeIsEqualGUID(g1.data(), g2.data()), "Ole32::IsEqualGUID[equal]");
    ExpectBoolFalse(OLE::InvokeIsEqualGUID(g1.data(), g3.data()), "Ole32::IsEqualGUID[diff]");

    GUID mutIid = kOleIidIUnknown;
    ExpectValEq(OLE::InvokeIsValidIid(&mutIid), 1ULL, "Ole32::IsValidIid[valid]");
    ExpectValEq(OLE::InvokeIsValidIid(nullptr), 1ULL, "Ole32::IsValidIid[null_stub]");

    ScopedOlePtr stm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, stm.Put()).value_or(E_FAIL), S_OK);
    ExpectBoolTrue(OLE::InvokeIsValidInterface(std::bit_cast<std::uintptr_t>(stm.Get())), "Ole32::IsValidInterface[live]");
    ExpectBoolFalse(OLE::InvokeIsValidInterface(0U), "Ole32::IsValidInterface[null]");

    std::array<std::uint8_t, 32U> ptrBuf{};
    ExpectBoolTrue(OLE::InvokeIsValidPtrIn(ptrBuf.data(), ptrBuf.size()), "Ole32::IsValidPtrIn[buf]");
    ExpectBoolTrue(OLE::InvokeIsValidPtrIn(nullptr, 0U), "Ole32::IsValidPtrIn[null_stub]");
    ExpectBoolTrue(OLE::InvokeIsValidPtrOut(ptrBuf.data(), ptrBuf.size()), "Ole32::IsValidPtrOut[buf]");
    ExpectBoolTrue(OLE::InvokeIsValidPtrOut(nullptr, 0U), "Ole32::IsValidPtrOut[null_stub]");

    // CLSIDFromProgID / CLSIDFromProgIDEx / ProgIDFromCLSID
    GUID progGuid{};
    ExpectHrErr(OLE::InvokeCLSIDFromProgID(nullptr, &progGuid), "Ole32::CLSIDFromProgID[null]");
    ExpectHrErr(OLE::InvokeCLSIDFromProgID(L"Cbnt.Missing.Ole32ProgId", &progGuid), "Ole32::CLSIDFromProgID[missing]");
    ExpectHrErr(OLE::InvokeCLSIDFromProgIDEx(nullptr, &progGuid), "Ole32::CLSIDFromProgIDEx[null]");
    wchar_t* progIdOut = nullptr;
    ExpectHrErr(OLE::InvokeProgIDFromCLSID(&kOleBogusClsid, &progIdOut), "Ole32::ProgIDFromCLSID[missing]");
    ExpectHrErr(OLE::InvokeProgIDFromCLSID(&kOleBogusClsid, nullptr), "Ole32::ProgIDFromCLSID[null_out]");

    // CoLoadLibrary / CoFreeLibrary / CoTaskMemAlloc / CoGetMalloc
    wchar_t k32Name[] = L"kernel32.dll";
    const auto hLibRes = OLE::InvokeCoLoadLibrary(k32Name, FALSE);
    ExpectPtrNonNull(hLibRes, "Ole32::CoLoadLibrary[kernel32]");
    if (HINSTANCE hMod = hLibRes.value_or(nullptr); hMod != nullptr)
    {
        ExpectVoidOk(OLE::InvokeCoFreeLibrary(hMod), "Ole32::CoFreeLibrary[kernel32]");
    }
    ExpectPtrNull(OLE::InvokeCoLoadLibrary(nullptr, FALSE), "Ole32::CoLoadLibrary[null]");
    ExpectVoidOk(OLE::InvokeCoFreeLibrary(nullptr), "Ole32::CoFreeLibrary[null]");

    const auto allocRes = OLE::InvokeCoTaskMemAlloc(64U);
    ExpectPtrNonNull(allocRes, "Ole32::CoTaskMemAlloc[64]");
    if (void* pMem = allocRes.value_or(nullptr); pMem != nullptr)
    {
        ::CoTaskMemFree(pMem);
    }
    ExpectPtrNull(OLE::InvokeCoTaskMemAlloc(static_cast<std::size_t>(-42)), "Ole32::CoTaskMemAlloc[oom]");

    ScopedOlePtr pMalloc;
    ExpectHrOk(OLE::InvokeCoGetMalloc(1U, pMalloc.Put()), "Ole32::CoGetMalloc[ctx1]");
    EXPECT_NE(pMalloc.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCoGetMalloc(0xFFFFFFFFU, pMalloc.Put()), "Ole32::CoGetMalloc[invalid]");

    // CoGetApartmentID / CoGetCallerTID / CoGetCallState / CoGetProcessIdentifier / CoGetComCatalog / CoGetDefaultContext
    std::uint32_t aptIdOut = 0U;
    ExpectHrErr(OLE::InvokeCoGetApartmentID(0, &aptIdOut), "Ole32::CoGetApartmentID[ctx0]");

    std::uint32_t callerTid = 0U;
    ExpectHrOk(OLE::InvokeCoGetCallerTID(&callerTid), "Ole32::CoGetCallerTID[ok]");
    ExpectHrErr(OLE::InvokeCoGetCallerTID(nullptr), "Ole32::CoGetCallerTID[null]");

    std::uint32_t callState0 = 0U;
    std::uint32_t callState1 = 0U;
    ExpectHrOk(OLE::InvokeCoGetCallState(0U, &callState0), "Ole32::CoGetCallState[flag0]");
    ExpectHrOk(OLE::InvokeCoGetCallState(1U, &callState1), "Ole32::CoGetCallState[flag1]");

    GUID procId{};
    ExpectHrOk(OLE::InvokeCoGetProcessIdentifier(&procId), "Ole32::CoGetProcessIdentifier[ok]");
    ExpectHrErr(OLE::InvokeCoGetProcessIdentifier(nullptr), "Ole32::CoGetProcessIdentifier[null]");

    GUID mutBogusIid = kOleBogusIid;
    void* catalogOut = nullptr;
    ExpectHrErr(OLE::InvokeCoGetComCatalog(&mutBogusIid, &catalogOut), "Ole32::CoGetComCatalog[bogus_iid]");

    ScopedOlePtr defCtx;
    ExpectHrOk(OLE::InvokeCoGetDefaultContext(APTTYPE_CURRENT, &kOleIidIUnknown, defCtx.Put()), "Ole32::CoGetDefaultContext[current]");
    EXPECT_NE(defCtx.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCoGetDefaultContext(0, &kOleBogusIid, defCtx.Put()), "Ole32::CoGetDefaultContext[bogus]");

    // CoGetPSClsid / CoRegisterPSClsid / CoGetTreatAsClass / CoTreatAsClass / CoIsHandlerConnected / CoIsOle1Class
    GUID psClsid{};
    ExpectHrOk(OLE::InvokeCoGetPSClsid(&kOleIidIStream, &psClsid), "Ole32::CoGetPSClsid[istream]");
    ExpectHrErr(OLE::InvokeCoGetPSClsid(nullptr, nullptr), "Ole32::CoGetPSClsid[null]");
    ExpectHrErr(OLE::InvokeCoRegisterPSClsid(nullptr, nullptr), "Ole32::CoRegisterPSClsid[null]");

    GUID treatOut{};
    ExpectHrIn(OLE::InvokeCoGetTreatAsClass(&kOleBogusClsid, &treatOut), { S_FALSE }, "Ole32::CoGetTreatAsClass[none]");
    ExpectHrErr(OLE::InvokeCoGetTreatAsClass(&kOleBogusClsid, nullptr), "Ole32::CoGetTreatAsClass[null_out]");
    ExpectHrErr(OLE::InvokeCoTreatAsClass(&kOleBogusClsid, nullptr), "Ole32::CoTreatAsClass[null_new]");
    ExpectHrErr(OLE::InvokeCoTreatAsClass(nullptr, nullptr), "Ole32::CoTreatAsClass[null_both]");

    ExpectBoolTrue(OLE::InvokeCoIsHandlerConnected(stm.Get()), "Ole32::CoIsHandlerConnected[live]");
    ExpectBoolFalse(OLE::InvokeCoIsHandlerConnected(nullptr), "Ole32::CoIsHandlerConnected[null]");
    ExpectBoolFalse(OLE::InvokeCoIsOle1Class(&kOleClsidStdGit), "Ole32::CoIsOle1Class[stdgit]");
    ExpectBoolFalse(OLE::InvokeCoIsOle1Class(nullptr), "Ole32::CoIsOle1Class[null]");

    // CoHandlePriorityEventsFromMessagePump / CoQueryReleaseObject / CoUnloadingWOW / CoVrfGetThreadState / DcomChannelSetHResult / ComPs_NdrDllCanUnloadNow
    ExpectVoidOk(OLE::InvokeCoHandlePriorityEventsFromMessagePump(), "Ole32::CoHandlePriorityEventsFromMessagePump[call1]");
    ExpectVoidOk(OLE::InvokeCoHandlePriorityEventsFromMessagePump(), "Ole32::CoHandlePriorityEventsFromMessagePump[call2]");

    ExpectValEq(OLE::InvokeCoQueryReleaseObject(nullptr), 1ULL, "Ole32::CoQueryReleaseObject[stub]");
    ExpectHrOk(OLE::InvokeCoUnloadingWOW(0x37), "Ole32::CoUnloadingWOW[val1]");
    ExpectHrOk(OLE::InvokeCoUnloadingWOW(0x61), "Ole32::CoUnloadingWOW[val2]");

    std::uint64_t vrfState = 0ULL;
    ExpectHrOk(OLE::InvokeCoVrfGetThreadState(&vrfState), "Ole32::CoVrfGetThreadState[ok]");
    ExpectHrErr(OLE::InvokeCoVrfGetThreadState(nullptr), "Ole32::CoVrfGetThreadState[null]");

    ExpectHrOk(OLE::InvokeDcomChannelSetHResult(nullptr, nullptr, 0), "Ole32::DcomChannelSetHResult[null_zero]");
    ExpectValEq(OLE::InvokeComPs_NdrDllCanUnloadNow(nullptr), 1ULL, "Ole32::ComPs_NdrDllCanUnloadNow[s_false]");

    ExpectHrErr(OLE::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 0), "Ole32::HkOleRegisterObject[null0]");
    ExpectHrErr(OLE::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 1), "Ole32::HkOleRegisterObject[null1]");
}

TEST(Func_Raii_ComOle, Ole32ActivationMarshalingAndSecurityRaii)
{
    ScopedOleComSta sta;
    ASSERT_TRUE(sta.Active());

    // CoCreateInstance / CoCreateInstanceEx / CoCreateInstanceFromApp
    ScopedOlePtr gitObj;
    ExpectHrOk(OLE::InvokeCoCreateInstance(&kOleClsidStdGit, nullptr, CLSCTX_INPROC_SERVER, &kOleIidIGit, gitObj.Put()), "Ole32::CoCreateInstance[stdgit]");
    EXPECT_NE(gitObj.Get(), nullptr);
    ScopedOlePtr bogusObj;
    ExpectHrErr(OLE::InvokeCoCreateInstance(&kOleBogusClsid, nullptr, CLSCTX_INPROC_SERVER, &kOleIidIUnknown, bogusObj.Put()), "Ole32::CoCreateInstance[bogus]");

    MULTI_QI mqiGit{ &kOleIidIGit, nullptr, E_FAIL };
    ExpectHrOk(OLE::InvokeCoCreateInstanceEx(&kOleClsidStdGit, nullptr, CLSCTX_INPROC_SERVER, nullptr, 1U, &mqiGit), "Ole32::CoCreateInstanceEx[stdgit]");
    if (mqiGit.pItf != nullptr)
    {
        mqiGit.pItf->Release();
        mqiGit.pItf = nullptr;
    }
    MULTI_QI mqiBogus{ &kOleIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(OLE::InvokeCoCreateInstanceEx(&kOleBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, nullptr, 1U, &mqiBogus), "Ole32::CoCreateInstanceEx[bogus_local]");
    ExpectHrErr(OLE::InvokeCoCreateInstanceEx(&kOleBogusClsid, nullptr, 0U, nullptr, 0U, nullptr), "Ole32::CoCreateInstanceEx[zero]");

    MULTI_QI mqiApp{ &kOleIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(OLE::InvokeCoCreateInstanceFromApp(&kOleBogusClsid, nullptr, CLSCTX_INPROC_SERVER, nullptr, 1U, &mqiApp), "Ole32::CoCreateInstanceFromApp[inproc]");
    ExpectHrErr(OLE::InvokeCoCreateInstanceFromApp(&kOleBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, nullptr, 0U, nullptr), "Ole32::CoCreateInstanceFromApp[local_zero]");

    // CoRegisterClassObject + CoGetClassObject live round-trip + distinct REGCLS modes + negative
    LocalOleClassFactory factory;
    std::uint32_t regCookie1 = 0U;
    ExpectHrOk(OLE::InvokeCoRegisterClassObject(&kOleBogusClsid, &factory, CLSCTX_INPROC_SERVER, REGCLS_SINGLEUSE, &regCookie1), "Ole32::CoRegisterClassObject[single]");
    if (regCookie1 != 0U)
    {
        ExpectHrOk(OLE::InvokeCoRevokeClassObject(regCookie1), "Ole32::CoRevokeClassObject[single]");
    }
    std::uint32_t regCookie2 = 0U;
    ExpectHrOk(OLE::InvokeCoRegisterClassObject(&kOleBogusClsid, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &regCookie2), "Ole32::CoRegisterClassObject[multi]");
    if (regCookie2 != 0U)
    {
        ScopedOlePtr cfOut;
        ExpectHrOk(OLE::InvokeCoGetClassObject(&kOleBogusClsid, CLSCTX_INPROC_SERVER, nullptr, &kOleIidIClassFactory, cfOut.Put()), "Ole32::CoGetClassObject[registered]");
        EXPECT_NE(cfOut.Get(), nullptr);
        ExpectHrOk(OLE::InvokeCoRevokeClassObject(regCookie2), "Ole32::CoRevokeClassObject[multi]");
    }
    ExpectHrErr(OLE::InvokeCoRegisterClassObject(nullptr, nullptr, 0U, 0U, nullptr), "Ole32::CoRegisterClassObject[null]");
    ExpectHrErr(OLE::InvokeCoGetClassObject(&kOleBogusClsid, CLSCTX_INPROC_SERVER, nullptr, &kOleIidIClassFactory, bogusObj.Put()), "Ole32::CoGetClassObject[missing]");

    // CoGetClassVersion / CoGetInstanceFromFile / CoGetObject / CoInstall / StdTypesGetClassObject
    GUID mutBogusClsid = kOleBogusClsid;
    std::uint32_t verMajor = 0U;
    std::uint32_t verMinor = 0U;
    ExpectHrErr(OLE::InvokeCoGetClassVersion(nullptr, nullptr, nullptr), "Ole32::CoGetClassVersion[null]");
    ExpectHrErr(OLE::InvokeCoGetClassVersion(&mutBogusClsid, &verMajor, &verMinor), "Ole32::CoGetClassVersion[bogus]");

    wchar_t missingFile[] = L"C:\\CbntMissing\\nonexistent.dat";
    MULTI_QI fileMqi{ &kOleIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(OLE::InvokeCoGetInstanceFromFile(nullptr, &mutBogusClsid, nullptr, CLSCTX_INPROC_SERVER, STGM_READ, missingFile, 1U, &fileMqi), "Ole32::CoGetInstanceFromFile[read]");
    ExpectHrErr(OLE::InvokeCoGetInstanceFromFile(nullptr, &mutBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, STGM_READWRITE, nullptr, 0U, nullptr), "Ole32::CoGetInstanceFromFile[null]");

    ExpectHrErr(OLE::InvokeCoGetObject(nullptr, nullptr, nullptr, nullptr), "Ole32::CoGetObject[null]");
    ExpectHrErr(OLE::InvokeCoGetObject(L"cbnt-invalid-moniker:", nullptr, &kOleIidIUnknown, bogusObj.Put()), "Ole32::CoGetObject[invalid]");

    ExpectHrErr(OLE::InvokeCoInstall(nullptr, 0U, nullptr, nullptr, nullptr), "Ole32::CoInstall[flags0]");
    ExpectHrErr(OLE::InvokeCoInstall(nullptr, 1U, nullptr, nullptr, nullptr), "Ole32::CoInstall[flags1]");

    void* stdTypeOut = nullptr;
    ExpectHrErr(OLE::InvokeStdTypesGetClassObject(&kOleBogusClsid, &kOleIidIClassFactory, &stdTypeOut), "Ole32::StdTypesGetClassObject[bogus]");

    // Interceptors (CoGetInterceptor / ForOle32 / FromTypeInfo / AppModelVirtualization)
    void* icpOut = nullptr;
    char* icpCharOut = nullptr;
    GUID mutBogusIid = kOleBogusIid;
    ExpectHrErr(OLE::InvokeCoGetInterceptor(&kOleBogusIid, nullptr, &kOleBogusIid, &icpOut), "Ole32::CoGetInterceptor[bogus1]");
    ExpectHrErr(OLE::InvokeCoGetInterceptor(&kOleBogusIid, &factory, &kOleIidIUnknown, &icpOut), "Ole32::CoGetInterceptor[bogus2]");

    ExpectHrErr(OLE::InvokeCoGetInterceptorForOle32(&mutBogusIid, nullptr, &mutBogusIid, &icpCharOut), "Ole32::CoGetInterceptorForOle32[bogus1]");
    ExpectHrErr(OLE::InvokeCoGetInterceptorForOle32(&mutBogusIid, &factory, &mutBogusIid, &icpCharOut), "Ole32::CoGetInterceptorForOle32[bogus2]");

    struct LocalOleMockTypeInfo
    {
        const void* const* pVtbl;
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr)
            {
                *ppv = nullptr;
            }
            return E_NOINTERFACE;
        }
        static std::uint32_t __stdcall AddRef(void*) noexcept { return 1U; }
        static std::uint32_t __stdcall Release(void*) noexcept { return 1U; }
        static std::int32_t __stdcall GetTypeAttr(void*, void** ppAttr) noexcept
        {
            if (ppAttr != nullptr)
            {
                *ppAttr = nullptr;
            }
            return E_FAIL;
        }
        static const void* const* Vtbl() noexcept
        {
            static const void* const kVtbl[4]{
                std::bit_cast<const void*>(&QI),
                std::bit_cast<const void*>(&AddRef),
                std::bit_cast<const void*>(&Release),
                std::bit_cast<const void*>(&GetTypeAttr),
            };
            return kVtbl;
        }
        LocalOleMockTypeInfo() noexcept : pVtbl(Vtbl()) {}
    };
    LocalOleMockTypeInfo mockTi;
    ExpectHrErr(OLE::InvokeCoGetInterceptorFromTypeInfo(&kOleBogusIid, nullptr, &mockTi, &kOleBogusIid, &icpOut), "Ole32::CoGetInterceptorFromTypeInfo[bogus1]");
    ExpectHrErr(OLE::InvokeCoGetInterceptorFromTypeInfo(&kOleBogusIid, &factory, nullptr, &kOleBogusIid, &icpOut), "Ole32::CoGetInterceptorFromTypeInfo[bogus2]");

    // CoTryGetInterceptorForAppModelVirtualization returns S_OK with *ppv=nullptr for non-AppModel IID when punkOuter==nullptr,
    // and E_INVALIDARG when punkOuter!=nullptr with riid!=IID_IUnknown.
    ExpectHrOk(OLE::InvokeCoTryGetInterceptorForAppModelVirtualization(&mutBogusIid, nullptr, &kOleBogusIid, &icpCharOut), "Ole32::CoTryGetInterceptorForAppModelVirtualization[no_outer]");
    EXPECT_EQ(icpCharOut, nullptr);
    ExpectHrErr(OLE::InvokeCoTryGetInterceptorForAppModelVirtualization(&mutBogusIid, &factory, &kOleBogusIid, &icpCharOut), "Ole32::CoTryGetInterceptorForAppModelVirtualization[outer_bad_iid]");

    // Marshaling round-trip: CoGetMarshalSizeMax -> CoMarshalInterface -> CoUnmarshalInterface + CoReleaseMarshalData + CoDisconnectObject
    ScopedOlePtr payloadStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, payloadStm.Put()).value_or(E_FAIL), S_OK);
    ScopedOlePtr wireStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, wireStm.Put()).value_or(E_FAIL), S_OK);

    std::uint32_t maxSz1 = 0U;
    std::uint32_t maxSz2 = 0U;
    ExpectHrOk(OLE::InvokeCoGetMarshalSizeMax(&maxSz1, &kOleIidIStream, payloadStm.Get(), MSHCTX_INPROC, nullptr, MSHLFLAGS_NORMAL), "Ole32::CoGetMarshalSizeMax[inproc]");
    EXPECT_GT(maxSz1, 0U);
    ExpectHrOk(OLE::InvokeCoGetMarshalSizeMax(&maxSz2, &kOleIidIStream, payloadStm.Get(), MSHCTX_LOCAL, nullptr, MSHLFLAGS_TABLESTRONG), "Ole32::CoGetMarshalSizeMax[local]");
    EXPECT_GT(maxSz2, 0U);
    ExpectHrErr(OLE::InvokeCoGetMarshalSizeMax(nullptr, nullptr, nullptr, 0U, nullptr, 0U), "Ole32::CoGetMarshalSizeMax[null]");

    ExpectHrOk(OLE::InvokeCoMarshalInterface(wireStm.Get(), &kOleIidIStream, payloadStm.Get(), MSHCTX_INPROC, nullptr, MSHLFLAGS_NORMAL), "Ole32::CoMarshalInterface[inproc]");
    LARGE_INTEGER seekZero{};
    ASSERT_EQ(static_cast<IStream*>(wireStm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);
    ScopedOlePtr unmStm;
    ExpectHrOk(OLE::InvokeCoUnmarshalInterface(wireStm.Get(), &kOleIidIStream, unmStm.Put()), "Ole32::CoUnmarshalInterface[inproc]");
    EXPECT_NE(unmStm.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCoUnmarshalInterface(nullptr, nullptr, nullptr), "Ole32::CoUnmarshalInterface[null]");

    // CoReleaseMarshalData on fresh marshaled packet
    ScopedOlePtr relStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, relStm.Put()).value_or(E_FAIL), S_OK);
    ASSERT_EQ(OLE::InvokeCoMarshalInterface(relStm.Get(), &kOleIidIStream, payloadStm.Get(), MSHCTX_INPROC, nullptr, MSHLFLAGS_NORMAL).value_or(E_FAIL), S_OK);
    ASSERT_EQ(static_cast<IStream*>(relStm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);
    ExpectHrOk(OLE::InvokeCoReleaseMarshalData(relStm.Get()), "Ole32::CoReleaseMarshalData[live]");
    ExpectHrErr(OLE::InvokeCoReleaseMarshalData(nullptr), "Ole32::CoReleaseMarshalData[null]");

    // CoDisconnectObject + CoGetStdMarshalEx
    ExpectHrOk(OLE::InvokeCoDisconnectObject(payloadStm.Get(), 0U), "Ole32::CoDisconnectObject[live]");
    ExpectHrErr(OLE::InvokeCoDisconnectObject(nullptr, 0U), "Ole32::CoDisconnectObject[null]");

    ScopedOlePtr stdMarshInner;
    ExpectHrErr(OLE::InvokeCoGetStdMarshalEx(nullptr, 0U, nullptr), "Ole32::CoGetStdMarshalEx[null]");
    ExpectHrErr(OLE::InvokeCoGetStdMarshalEx(payloadStm.Get(), 0U, stdMarshInner.Put()), "Ole32::CoGetStdMarshalEx[invalid_flags]");

    // CoMarshalHresult / CoUnmarshalHresult
    ScopedOlePtr hrStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, hrStm.Put()).value_or(E_FAIL), S_OK);
    constexpr std::int32_t kWireHr = static_cast<std::int32_t>(0x8007000EU);
    ExpectHrOk(OLE::InvokeCoMarshalHresult(hrStm.Get(), kWireHr), "Ole32::CoMarshalHresult[live]");
    ASSERT_EQ(static_cast<IStream*>(hrStm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);
    std::int32_t readHr = 0;
    ExpectHrOk(OLE::InvokeCoUnmarshalHresult(hrStm.Get(), &readHr), "Ole32::CoUnmarshalHresult[live]");
    EXPECT_EQ(readHr, kWireHr);
    ExpectHrErr(OLE::InvokeCoMarshalHresult(nullptr, kWireHr), "Ole32::CoMarshalHresult[null]");
    ExpectHrErr(OLE::InvokeCoUnmarshalHresult(nullptr, &readHr), "Ole32::CoUnmarshalHresult[null]");

    // CoWaitForMultipleHandles / CoWaitForMultipleObjects flags matrix + CreateErrorInfo + RoGetAgileReference
    Fix::ScopedSyncEvent ev(true, true);
    ASSERT_TRUE(ev.Valid());
    HANDLE hArr[1]{ ev.Get() };
    std::uint32_t waitIdx = 99U;
    ExpectHrOk(OLE::InvokeCoWaitForMultipleHandles(0U, 100U, 1U, hArr, &waitIdx), "Ole32::CoWaitForMultipleHandles[f0]");
    EXPECT_EQ(waitIdx, 0U);
    ExpectHrOk(OLE::InvokeCoWaitForMultipleHandles(COWAIT_ALERTABLE, 100U, 1U, hArr, &waitIdx), "Ole32::CoWaitForMultipleHandles[alertable]");
    ExpectHrErr(OLE::InvokeCoWaitForMultipleHandles(0U, 0U, 0U, nullptr, nullptr), "Ole32::CoWaitForMultipleHandles[null]");

    waitIdx = 99U;
    ExpectHrOk(OLE::InvokeCoWaitForMultipleObjects(0U, 100U, 1U, hArr, &waitIdx), "Ole32::CoWaitForMultipleObjects[f0]");
    EXPECT_EQ(waitIdx, 0U);
    ExpectHrOk(OLE::InvokeCoWaitForMultipleObjects(CWMO_DISPATCH_CALLS, 100U, 1U, hArr, &waitIdx), "Ole32::CoWaitForMultipleObjects[dispatch]");
    ExpectHrErr(OLE::InvokeCoWaitForMultipleObjects(0xFFFFFFFFU, 0U, 0U, nullptr, &waitIdx), "Ole32::CoWaitForMultipleObjects[bad_flags]");

    ScopedOlePtr errInfo;
    ExpectHrOk(OLE::InvokeCreateErrorInfo(errInfo.Put()), "Ole32::CreateErrorInfo[ok]");
    EXPECT_NE(errInfo.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCreateErrorInfo(nullptr), "Ole32::CreateErrorInfo[null]");

    ScopedOlePtr agile0;
    ExpectHrOk(OLE::InvokeRoGetAgileReference(0, &kOleIidIStream, payloadStm.Get(), agile0.Put()), "Ole32::RoGetAgileReference[default]");
    ScopedOlePtr agile1;
    ExpectHrOk(OLE::InvokeRoGetAgileReference(1, &kOleIidIStream, payloadStm.Get(), agile1.Put()), "Ole32::RoGetAgileReference[delayed]");
    ExpectHrErr(OLE::InvokeRoGetAgileReference(-1, &kOleIidIStream, payloadStm.Get(), agile1.Put()), "Ole32::RoGetAgileReference[invalid]");

    // Security / CallContext / Cancel / Proxy / ServiceDomain / Aic / CStdStubBuffer boundaries
    ExpectHrErr(OLE::InvokeCoAllowSetForegroundWindow(nullptr, nullptr), "Ole32::CoAllowSetForegroundWindow[null]");
    ExpectHrErr(OLE::InvokeCoAllowSetForegroundWindow(payloadStm.Get(), payloadStm.Get()), "Ole32::CoAllowSetForegroundWindow[bad_reserved]");

    void* callCtx = nullptr;
    ExpectHrErr(OLE::InvokeCoGetCallContext(&kOleIidIUnknown, nullptr), "Ole32::CoGetCallContext[null_out]");
    ExpectHrErr(OLE::InvokeCoGetCallContext(&kOleIidIUnknown, &callCtx), "Ole32::CoGetCallContext[no_call]");

    void* cancelObj = nullptr;
    ExpectHrErr(OLE::InvokeCoGetCancelObject(0U, &kOleIidIUnknown, &cancelObj), "Ole32::CoGetCancelObject[tid0]");
    ExpectHrErr(OLE::InvokeCoGetCancelObject(::GetCurrentThreadId(), &kOleIidIUnknown, &cancelObj), "Ole32::CoGetCancelObject[self]");

    ExpectHrErr(OLE::InvokeCoCancelCall(0x37U, 2U), "Ole32::CoCancelCall[37]");
    ExpectHrErr(OLE::InvokeCoCancelCall(0x61U, 1U), "Ole32::CoCancelCall[61]");
    ExpectHrOk(OLE::InvokeCoSetCancelObject(nullptr), "Ole32::CoSetCancelObject[clear]");
    ExpectHrErr(OLE::InvokeCoTestCancel(), "Ole32::CoTestCancel[no_call]");
    ExpectHrErr(OLE::InvokeCoImpersonateClient(), "Ole32::CoImpersonateClient[no_call]");
    ExpectHrErr(OLE::InvokeCoRevertToSelf(), "Ole32::CoRevertToSelf[no_call]");

    void* proxyCopy = nullptr;
    ExpectHrErr(OLE::InvokeCoCopyProxy(nullptr, nullptr), "Ole32::CoCopyProxy[null_both]");
    ExpectHrErr(OLE::InvokeCoCopyProxy(nullptr, &proxyCopy), "Ole32::CoCopyProxy[null_proxy]");

    std::array<std::uint8_t, 64U> srvInfo{};
    ExpectHrErr(OLE::InvokeCoDecodeProxy(0U, 0ULL, srvInfo.data()), "Ole32::CoDecodeProxy[pid0]");
    ExpectHrErr(OLE::InvokeCoDecodeProxy(::GetCurrentProcessId(), 0ULL, srvInfo.data()), "Ole32::CoDecodeProxy[addr0]");

    std::uint32_t authn = 0U, authz = 0U, level = 0U, imp = 0U, caps = 0U;
    wchar_t* princ = nullptr;
    void* privs = nullptr;
    ExpectHrErr(OLE::InvokeCoQueryClientBlanket(&authn, &authz, &princ, &level, &imp, &privs, &caps), "Ole32::CoQueryClientBlanket[no_call]");
    ExpectHrErr(OLE::InvokeCoQueryProxyBlanket(nullptr, &authn, &authz, &princ, &level, &imp, &privs, &caps), "Ole32::CoQueryProxyBlanket[null_1]");
    ExpectHrErr(OLE::InvokeCoQueryProxyBlanket(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "Ole32::CoQueryProxyBlanket[null_2]");
    ExpectHrErr(OLE::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, 0U), "Ole32::CoSetProxyBlanket[null]");

    void* svcDomain = nullptr;
    ExpectHrErr(OLE::InvokeCoPopServiceDomain(nullptr), "Ole32::CoPopServiceDomain[null]");
    ExpectHrErr(OLE::InvokeCoPopServiceDomain(&svcDomain), "Ole32::CoPopServiceDomain[empty]");
    ExpectHrErr(OLE::InvokeCoPushServiceDomain(0U), "Ole32::CoPushServiceDomain[null]");

    std::array<std::uint8_t, 32U> dummyObj{};
    ExpectHrErr(OLE::InvokeCoReactivateObject(dummyObj.data(), nullptr), "Ole32::CoReactivateObject[null2]");
    ExpectHrErr(OLE::InvokeCoReactivateObject(nullptr, nullptr), "Ole32::CoReactivateObject[null_both]");

    wchar_t emptyMachine[] = L"";
    ExpectHrErr(OLE::InvokeCoInvalidateRemoteMachineBindings(nullptr), "Ole32::CoInvalidateRemoteMachineBindings[null]");
    ExpectValEq(OLE::InvokeCoInvalidateRemoteMachineBindings(emptyMachine), 0x80013ULL, "Ole32::CoInvalidateRemoteMachineBindings[empty]");

    void* aicTok = nullptr;
    ExpectHrErr(OLE::InvokeCoAicGetTokenForCOM(INVALID_HANDLE_VALUE, L"", &mutBogusClsid, L"", L"", L"", L"", 0U, 0U, 0, nullptr, &aicTok), "Ole32::CoAicGetTokenForCOM[empty]");
    ExpectHrErr(OLE::InvokeCoAicGetTokenForCOM(nullptr, L"Default", &mutBogusClsid, L"Cbnt", L"Cbnt", L"", L"", 0U, 0U, 0, nullptr, &aicTok), "Ole32::CoAicGetTokenForCOM[null_hwnd]");

    std::array<std::uintptr_t, 32U> stubBuf{};
    void* qiOut = nullptr;
    ExpectValEq(OLE::InvokeCStdAsyncStubBuffer_AddRef(stubBuf.data()), 1ULL, "Ole32::CStdAsyncStubBuffer_AddRef[1]");
    ExpectHrErr(OLE::InvokeCStdAsyncStubBuffer_QueryInterface(stubBuf.data(), &kOleBogusIid, &qiOut), "Ole32::CStdAsyncStubBuffer_QueryInterface[nointerface]");
    ExpectHrErr(OLE::InvokeCStdStubBuffer2_QueryInterface(stubBuf.data(), &kOleBogusIid, &qiOut), "Ole32::CStdStubBuffer2_QueryInterface[nointerface]");
}

TEST(Func_Raii_ComOle, Ole32MonikersRotAdvisePropSysAndFindExtRaii)
{
    ScopedOleComSta sta;
    ASSERT_TRUE(sta.Active());

    // Advise holders & data cache positive RAII creation + negative null out-ptr
    ScopedOlePtr dataAdvise;
    ExpectHrOk(OLE::InvokeCreateDataAdviseHolder(dataAdvise.Put()), "Ole32::CreateDataAdviseHolder[ok]");
    EXPECT_NE(dataAdvise.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCreateDataAdviseHolder(nullptr), "Ole32::CreateDataAdviseHolder[null]");

    ScopedOlePtr oleAdvise;
    ExpectHrOk(OLE::InvokeCreateOleAdviseHolder(oleAdvise.Put()), "Ole32::CreateOleAdviseHolder[ok]");
    EXPECT_NE(oleAdvise.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCreateOleAdviseHolder(nullptr), "Ole32::CreateOleAdviseHolder[null]");

    ScopedOlePtr dataCache;
    ExpectHrOk(OLE::InvokeCreateDataCache(nullptr, &kOleBogusClsid, &kOleIidIUnknown, dataCache.Put()), "Ole32::CreateDataCache[ok]");
    EXPECT_NE(dataCache.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCreateDataCache(nullptr, &kOleBogusClsid, &kOleIidIUnknown, nullptr), "Ole32::CreateDataCache[null]");

    // Monikers: CreateObjrefMoniker, MonikerRelativePathTo, MkParseDisplayName, BindMoniker, MonikerLoadTypeLib
    ScopedOlePtr stm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, stm.Put()).value_or(E_FAIL), S_OK);
    ScopedOlePtr objrefMk;
    ExpectHrOk(OLE::InvokeCreateObjrefMoniker(stm.Get(), objrefMk.Put()), "Ole32::CreateObjrefMoniker[live]");
    EXPECT_NE(objrefMk.Get(), nullptr);
    ExpectHrErr(OLE::InvokeCreateObjrefMoniker(nullptr, nullptr), "Ole32::CreateObjrefMoniker[null]");

    Fix::ScopedTempDir tmpDir(L"cbnt_ole_mk");
    ASSERT_TRUE(tmpDir.Valid());
    Fix::ScopedTempFile tmpFile(tmpDir, L"sample.txt", "cbnt-moniker");
    ASSERT_TRUE(tmpFile.Valid());

    ScopedOlePtr bindCtx;
    ASSERT_EQ(::CreateBindCtx(0U, std::bit_cast<IBindCtx**>(bindCtx.Put())), S_OK);
    std::uint32_t eaten = 0U;
    ScopedOlePtr parsedMk;
    ExpectHrOk(OLE::InvokeMkParseDisplayName(bindCtx.Get(), tmpFile.Path().c_str(), &eaten, parsedMk.Put()), "Ole32::MkParseDisplayName[file]");
    EXPECT_GT(eaten, 0U);
    EXPECT_NE(parsedMk.Get(), nullptr);
    ExpectHrErr(OLE::InvokeMkParseDisplayName(nullptr, L"bad", nullptr, nullptr), "Ole32::MkParseDisplayName[null]");

    ScopedOlePtr mkA;
    ScopedOlePtr mkB;
    ASSERT_EQ(::CreateFileMoniker(tmpDir.Path().c_str(), std::bit_cast<IMoniker**>(mkA.Put())), S_OK);
    ASSERT_EQ(::CreateFileMoniker(tmpFile.Path().c_str(), std::bit_cast<IMoniker**>(mkB.Put())), S_OK);
    ScopedOlePtr relMk;
    ExpectHrOk(OLE::InvokeMonikerRelativePathTo(mkA.Get(), mkB.Get(), relMk.Put(), TRUE), "Ole32::MonikerRelativePathTo[dir_to_file]");
    EXPECT_NE(relMk.Get(), nullptr);
    ScopedOlePtr relMkBad;
    ExpectHrErr(OLE::InvokeMonikerRelativePathTo(nullptr, nullptr, relMkBad.Put(), 0), "Ole32::MonikerRelativePathTo[null]");

    ExpectHrErr(OLE::InvokeBindMoniker(nullptr, 0U, &kOleIidIUnknown, nullptr), "Ole32::BindMoniker[null]");

    void* typeLibOut = nullptr;
    ExpectHrErr(OLE::InvokeMonikerLoadTypeLib(L"", &typeLibOut), "Ole32::MonikerLoadTypeLib[empty]");
    ExpectHrErr(OLE::InvokeMonikerLoadTypeLib(nullptr, nullptr), "Ole32::MonikerLoadTypeLib[null]");

    // ROT & ActiveObjectExt
    ScopedOlePtr rot;
    ExpectHrOk(OLE::InvokeGetRunningObjectTable(0U, rot.Put()), "Ole32::GetRunningObjectTable[ok]");
    EXPECT_NE(rot.Get(), nullptr);
    ScopedOlePtr rot2;
    ExpectHrOk(OLE::InvokeGetRunningObjectTable(0U, rot2.Put()), "Ole32::GetRunningObjectTable[repeat]");
    EXPECT_NE(rot2.Get(), nullptr);

    wchar_t missingRotPath[] = L"C:\\CbntMissing\\rot_none.bin";
    void* rotObjOut = nullptr;
    ExpectHrErr(OLE::InvokeGetObjectFromRotByPath(missingRotPath, &rotObjOut), "Ole32::GetObjectFromRotByPath[missing]");

    ExpectHrErr(OLE::InvokeGetActiveObjectExt(&kOleBogusClsid, 0U, std::bit_cast<std::uintptr_t>(&rotObjOut)), "Ole32::GetActiveObjectExt[missing]");
    std::uint32_t regActiveCookie = 0U;
    ExpectHrErr(OLE::InvokeRegisterActiveObjectExt(0U, &kOleBogusClsid, 0U, std::bit_cast<std::uintptr_t>(&regActiveCookie)), "Ole32::RegisterActiveObjectExt[null_unk0]");
    ExpectHrErr(OLE::InvokeRegisterActiveObjectExt(0U, &kOleBogusClsid, 1U, std::bit_cast<std::uintptr_t>(&regActiveCookie)), "Ole32::RegisterActiveObjectExt[null_unk1]");
    ExpectHrErr(OLE::InvokeRevokeActiveObjectExt(0U, nullptr), "Ole32::RevokeActiveObjectExt[zero]");

    // DdeBindToObject / FindExt / GetClassFile
    wchar_t ddeSrc[] = L"";
    GUID mutClsid = kOleBogusClsid;
    std::array<wchar_t, 32U> ddeTmp{};
    void* ddeOut = nullptr;
    ExpectHrErr(OLE::InvokeDdeBindToObject(ddeSrc, &mutClsid, 1, ddeTmp.data(), &ddeOut), "Ole32::DdeBindToObject[empty]");

    const auto extRes = OLE::InvokeFindExt(L"C:\\cbnt\\document.txt");
    ASSERT_TRUE(extRes.has_value());
    ASSERT_NE(*extRes, nullptr);
    EXPECT_EQ(std::wcscmp(*extRes, L".txt"), 0);
    ExpectPtrNull(OLE::InvokeFindExt(L"no_extension"), "Ole32::FindExt[noext]");
    ExpectPtrNull(OLE::InvokeFindExt(nullptr), "Ole32::FindExt[null]");

    GUID fileClsid{};
    ExpectHrErr(OLE::InvokeGetClassFile(nullptr, nullptr), "Ole32::GetClassFile[null]");
    ExpectHrErr(OLE::InvokeGetClassFile(tmpFile.Path().c_str(), &fileClsid), "Ole32::GetClassFile[plain_txt]");

    // PropSysAllocString / PropSysFreeString / PropVariantChangeType
    const auto bstrRes = OLE::InvokePropSysAllocString(L"CbntOle32Bstr");
    ExpectPtrNonNull(bstrRes, "Ole32::PropSysAllocString[live]");
    if (wchar_t* bstr = bstrRes.value_or(nullptr); bstr != nullptr)
    {
        EXPECT_EQ(std::wcscmp(bstr, L"CbntOle32Bstr"), 0);
        ExpectVoidOk(OLE::InvokePropSysFreeString(bstr), "Ole32::PropSysFreeString[live]");
    }
    ExpectPtrNull(OLE::InvokePropSysAllocString(nullptr), "Ole32::PropSysAllocString[null]");
    ExpectVoidOk(OLE::InvokePropSysFreeString(nullptr), "Ole32::PropSysFreeString[null]");

    PROPVARIANT pvDst{};
    ExpectHrErr(OLE::InvokePropVariantChangeType(std::bit_cast<std::uintptr_t>(&pvDst), 0U, 0U, 0U, VT_UI4), "Ole32::PropVariantChangeType[null_src_ui4]");
    ExpectHrErr(OLE::InvokePropVariantChangeType(0U, 0U, 0U, 0U, VT_I4), "Ole32::PropVariantChangeType[null_all_i4]");
}

namespace
{
constexpr GUID kP2IidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kP2IidIStorage{ 0x0000000BU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kP2IidIDropTarget{ 0x00000122U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kP2TestClsid{ 0x5E41A2B3U, 0x2C70U, 0x4931U, { 0x81U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0x99U, 0xCCU } };
constexpr GUID kP2FmtId{ 0xF29F85E0U, 0x4FF9U, 0x1068U, { 0xABU, 0x91U, 0x08U, 0x00U, 0x2BU, 0x27U, 0xB3U, 0xD9U } };

class ScopedOleInit final
{
public:
    ScopedOleInit() noexcept
    {
        const HRESULT hr = ::OleInitialize(nullptr);
        m_uninit = (hr == S_OK || hr == S_FALSE);
    }

    ScopedOleInit(const ScopedOleInit&) = delete;
    ScopedOleInit& operator=(const ScopedOleInit&) = delete;

    ~ScopedOleInit() noexcept
    {
        if (m_uninit)
        {
            ::OleUninitialize();
        }
    }

    [[nodiscard]] bool Active() const noexcept { return m_uninit; }

private:
    bool m_uninit{ false };
};

class ScopedP2ComPtr final
{
public:
    ScopedP2ComPtr() noexcept = default;
    explicit ScopedP2ComPtr(void* p) noexcept : m_ptr{ p } {}
    ScopedP2ComPtr(const ScopedP2ComPtr&) = delete;
    ScopedP2ComPtr& operator=(const ScopedP2ComPtr&) = delete;

    ~ScopedP2ComPtr() noexcept { Reset(); }

    void Reset(void* p = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<IUnknown*>(m_ptr)->Release();
        }
        m_ptr = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

private:
    void* m_ptr{ nullptr };
};

class LocalTestDropTarget final : public IDropTarget
{
public:
    HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override
    {
        if (ppvObject == nullptr)
        {
            return E_POINTER;
        }
        if (std::memcmp(&riid, &kP2IidIUnknown, sizeof(GUID)) == 0
            || std::memcmp(&riid, &kP2IidIDropTarget, sizeof(GUID)) == 0)
        {
            *ppvObject = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG __stdcall AddRef() override { return ++m_refs; }

    ULONG __stdcall Release() override
    {
        if (m_refs > 0U)
        {
            --m_refs;
        }
        return m_refs;
    }

    HRESULT __stdcall DragEnter(IDataObject*, DWORD, POINTL, DWORD* pdwEffect) override
    {
        if (pdwEffect != nullptr)
        {
            *pdwEffect = DROPEFFECT_NONE;
        }
        return S_OK;
    }

    HRESULT __stdcall DragOver(DWORD, POINTL, DWORD* pdwEffect) override
    {
        if (pdwEffect != nullptr)
        {
            *pdwEffect = DROPEFFECT_NONE;
        }
        return S_OK;
    }

    HRESULT __stdcall DragLeave() override { return S_OK; }

    HRESULT __stdcall Drop(IDataObject*, DWORD, POINTL, DWORD* pdwEffect) override
    {
        if (pdwEffect != nullptr)
        {
            *pdwEffect = DROPEFFECT_NONE;
        }
        return S_OK;
    }

private:
    ULONG m_refs{ 1U };
};

} // namespace

TEST(Func_Raii_ComOle, Ole32StructuredStorageAndPropertySetsRaii)
{
    ScopedOleInit ole;
    ASSERT_TRUE(ole.Active());

    // WriteClassStm / ReadClassStm positive round-trip on live IStream + negative null
    ScopedP2ComPtr stm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, stm.Put()).value_or(E_FAIL), S_OK);
    ExpectHrOk(OLE::InvokeWriteClassStm(stm.Get(), &kP2TestClsid), "Ole32::WriteClassStm[live]");
    LARGE_INTEGER seekZero{};
    ASSERT_EQ(static_cast<IStream*>(stm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);
    GUID stmClsid{};
    ExpectHrOk(OLE::InvokeReadClassStm(stm.Get(), &stmClsid), "Ole32::ReadClassStm[live]");
    EXPECT_EQ(std::memcmp(&stmClsid, &kP2TestClsid, sizeof(GUID)), 0);
    ExpectHrErr(OLE::InvokeWriteClassStm(nullptr, &kP2TestClsid), "Ole32::WriteClassStm[null]");
    ExpectHrErr(OLE::InvokeReadClassStm(nullptr, &stmClsid), "Ole32::ReadClassStm[null]");

    // Live ILockBytes + Docfile IStorage round-trip for ClassStg, FmtUserTypeStg, Convert/DocBit, StorageProps, OleStg, PropStg
    ScopedP2ComPtr lockBytes;
    ASSERT_EQ(OLE::InvokeCreateILockBytesOnHGlobal(nullptr, TRUE, lockBytes.Put()).value_or(E_FAIL), S_OK);
    ScopedP2ComPtr stg;
    constexpr std::uint32_t kStgmCreateRw = STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE;
    ASSERT_EQ(OLE::InvokeStgCreateDocfileOnILockBytes(lockBytes.Get(), kStgmCreateRw, 0U, stg.Put()).value_or(E_FAIL), S_OK);

    ExpectHrOk(OLE::InvokeWriteClassStg(stg.Get(), &kP2TestClsid), "Ole32::WriteClassStg[live]");
    GUID stgClsid{};
    ExpectHrOk(OLE::InvokeReadClassStg(stg.Get(), &stgClsid), "Ole32::ReadClassStg[live]");
    EXPECT_EQ(std::memcmp(&stgClsid, &kP2TestClsid, sizeof(GUID)), 0);
    ExpectHrErr(OLE::InvokeWriteClassStg(nullptr, &kP2TestClsid), "Ole32::WriteClassStg[null]");
    ExpectHrErr(OLE::InvokeReadClassStg(nullptr, &stgClsid), "Ole32::ReadClassStg[null]");

    wchar_t userTypeBuf[] = L"CbntDocFormat";
    ExpectHrOk(OLE::InvokeWriteFmtUserTypeStg(stg.Get(), CF_TEXT, userTypeBuf), "Ole32::WriteFmtUserTypeStg[live]");
    std::uint16_t readCf = 0U;
    wchar_t* readUserType = nullptr;
    ExpectHrOk(OLE::InvokeReadFmtUserTypeStg(stg.Get(), &readCf, &readUserType), "Ole32::ReadFmtUserTypeStg[live]");
    EXPECT_EQ(readCf, CF_TEXT);
    if (readUserType != nullptr)
    {
        EXPECT_EQ(std::wcscmp(readUserType, L"CbntDocFormat"), 0);
        ::CoTaskMemFree(readUserType);
    }
    ExpectHrErr(OLE::InvokeWriteFmtUserTypeStg(nullptr, 0U, nullptr), "Ole32::WriteFmtUserTypeStg[null]");
    ExpectHrErr(OLE::InvokeReadFmtUserTypeStg(nullptr, nullptr, nullptr), "Ole32::ReadFmtUserTypeStg[null]");

    ExpectHrOk(OLE::InvokeSetConvertStg(stg.Get(), TRUE), "Ole32::SetConvertStg[true]");
    ExpectHrOk(OLE::InvokeGetConvertStg(stg.Get()), "Ole32::GetConvertStg[true]");
    ExpectHrErr(OLE::InvokeSetConvertStg(nullptr, FALSE), "Ole32::SetConvertStg[null]");
    ExpectHrErr(OLE::InvokeGetConvertStg(nullptr), "Ole32::GetConvertStg[null]");

    ExpectHrOk(OLE::InvokeSetDocumentBitStg(stg.Get(), TRUE), "Ole32::SetDocumentBitStg[true]");
    ExpectHrOk(OLE::InvokeGetDocumentBitStg(std::bit_cast<std::uintptr_t>(stg.Get())), "Ole32::GetDocumentBitStg[true]");
    ExpectHrErr(OLE::InvokeSetDocumentBitStg(nullptr, FALSE), "Ole32::SetDocumentBitStg[null]");
    ExpectHrErr(OLE::InvokeGetDocumentBitStg(0U), "Ole32::GetDocumentBitStg[null]");

    ExpectHrOk(OLE::InvokeWriteStorageProperties(stg.Get(), &kP2TestClsid, CF_TEXT, userTypeBuf), "Ole32::WriteStorageProperties[live_text]");
    ExpectHrOk(OLE::InvokeWriteStorageProperties(stg.Get(), &kP2TestClsid, CF_UNICODETEXT, userTypeBuf), "Ole32::WriteStorageProperties[live_utext]");
    GUID propsClsid{};
    ExpectHrOk(OLE::InvokeReadStorageProperties(stg.Get(), &propsClsid), "Ole32::ReadStorageProperties[live]");
    EXPECT_EQ(std::memcmp(&propsClsid, &kP2TestClsid, sizeof(GUID)), 0);
    ExpectHrErr(OLE::InvokeReadStorageProperties(nullptr, nullptr), "Ole32::ReadStorageProperties[null]");

    ScopedP2ComPtr oleStmOut;
    ExpectHrOk(OLE::InvokeWriteOleStg(stg.Get(), nullptr, 0U, oleStmOut.Put()), "Ole32::WriteOleStg[live]");
    oleStmOut.Reset();
    std::uint32_t oleFlags = 0U;
    std::uint32_t oleOpt = 0U;
    std::uint32_t oleLink = 0U;
    ScopedP2ComPtr readOleMon;
    ScopedP2ComPtr readOleStm;
    ExpectHrOk(OLE::InvokeReadOleStg(stg.Get(), &oleFlags, &oleOpt, &oleLink, readOleMon.Put(), readOleStm.Put()), "Ole32::ReadOleStg[live]");
    readOleMon.Reset();
    readOleStm.Reset();
    ExpectHrErr(OLE::InvokeWriteOleStg(nullptr, nullptr, 0U, nullptr), "Ole32::WriteOleStg[null]");
    ExpectHrErr(OLE::InvokeReadOleStg(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "Ole32::ReadOleStg[null]");

    // StgCreatePropStg -> StgOpenPropStg positive round-trip on live IStream (PROPSETFLAG_DEFAULT) + negative
    ScopedP2ComPtr propRawStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, propRawStm.Put()).value_or(E_FAIL), S_OK);
    ScopedP2ComPtr propStg;
    ExpectHrOk(OLE::InvokeStgCreatePropStg(propRawStm.Get(), &kP2FmtId, &kP2TestClsid, PROPSETFLAG_DEFAULT, 0U, propStg.Put()), "Ole32::StgCreatePropStg[live]");
    EXPECT_NE(propStg.Get(), nullptr);
    propStg.Reset();
    ASSERT_EQ(static_cast<IStream*>(propRawStm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);

    ScopedP2ComPtr propStgOpen;
    ExpectHrOk(OLE::InvokeStgOpenPropStg(propRawStm.Get(), &kP2FmtId, PROPSETFLAG_DEFAULT, 0U, propStgOpen.Put()), "Ole32::StgOpenPropStg[live]");
    EXPECT_NE(propStgOpen.Get(), nullptr);
    propStgOpen.Reset();
    ExpectHrErr(OLE::InvokeStgCreatePropStg(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "Ole32::StgCreatePropStg[null]");
    ExpectHrErr(OLE::InvokeStgOpenPropStg(nullptr, nullptr, 0U, 0U, nullptr), "Ole32::StgOpenPropStg[null]");

    // Close and reopen on ILockBytes via StgOpenStorageOnILockBytes
    ASSERT_EQ(static_cast<IStorage*>(stg.Get())->Commit(STGC_DEFAULT), S_OK);
    stg.Reset();
    ScopedP2ComPtr stgReopen;
    ExpectHrOk(OLE::InvokeStgOpenStorageOnILockBytes(lockBytes.Get(), nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0U, stgReopen.Put()), "Ole32::StgOpenStorageOnILockBytes[live]");
    EXPECT_NE(stgReopen.Get(), nullptr);
    stgReopen.Reset();
    ExpectHrErr(OLE::InvokeStgOpenStorageOnILockBytes(nullptr, nullptr, 0U, nullptr, 0U, nullptr), "Ole32::StgOpenStorageOnILockBytes[null]");

    // Disk docfile round-trip for StgOpenStorage & StgSetTimes + StgOpenStorageOnHandle negative
    Fix::ScopedTempDir tmpDir(L"cbnt_ole_stg");
    ASSERT_TRUE(tmpDir.Valid());
    const std::wstring docPath = tmpDir.ChildPath(L"compound.stg");
    ScopedP2ComPtr diskStg;
    ASSERT_EQ(OLE::InvokeStgCreateDocfile(docPath.c_str(), kStgmCreateRw, 0U, diskStg.Put()).value_or(E_FAIL), S_OK);
    diskStg.Reset();

    ScopedP2ComPtr diskReopen;
    ExpectHrOk(OLE::InvokeStgOpenStorage(docPath.c_str(), nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0U, diskReopen.Put()), "Ole32::StgOpenStorage[live]");
    EXPECT_NE(diskReopen.Get(), nullptr);
    diskReopen.Reset();
    ExpectHrErr(OLE::InvokeStgOpenStorage(nullptr, nullptr, 0U, nullptr, 0U, nullptr), "Ole32::StgOpenStorage[null]");

    FILETIME ftSet{};
    ::GetSystemTimeAsFileTime(&ftSet);
    ExpectHrOk(OLE::InvokeStgSetTimes(docPath.c_str(), &ftSet, &ftSet, &ftSet), "Ole32::StgSetTimes[live]");
    ExpectHrErr(OLE::InvokeStgSetTimes(nullptr, nullptr, nullptr, nullptr), "Ole32::StgSetTimes[null]");

    void* stgHandleOut = nullptr;
    ExpectHrErr(OLE::InvokeStgOpenStorageOnHandle(0U, 0U, 0U, 0U, &kP2IidIStorage, &stgHandleOut), "Ole32::StgOpenStorageOnHandle[null]");

    // StgConvertPropertyToVariant flags/codepage boundary
    std::array<std::uint8_t, 64U> propBytes{};
    PROPVARIANT outVar{};
    std::array<std::uint8_t, 32U> dummyAlloc{};
    ExpectBoolFalse(OLE::InvokeStgConvertPropertyToVariant(propBytes.data(), 1252U, &outVar, dummyAlloc.data()), "Ole32::StgConvertPropertyToVariant[cp1252]");
    ExpectBoolFalse(OLE::InvokeStgConvertPropertyToVariant(propBytes.data(), 65001U, &outVar, dummyAlloc.data()), "Ole32::StgConvertPropertyToVariant[cp65001]");

    // Obsolete IFillLockBytes APIs (always return STG_E_UNIMPLEMENTEDFUNCTION = 0x800300FE)
    void* flbOut = nullptr;
    ExpectHrErr(OLE::InvokeStgGetIFillLockBytesOnFile(nullptr, nullptr), "Ole32::StgGetIFillLockBytesOnFile[null]");
    ExpectHrErr(OLE::InvokeStgGetIFillLockBytesOnFile(docPath.c_str(), &flbOut), "Ole32::StgGetIFillLockBytesOnFile[obsolete]");
    ExpectHrErr(OLE::InvokeStgGetIFillLockBytesOnILockBytes(nullptr, nullptr), "Ole32::StgGetIFillLockBytesOnILockBytes[null]");
    ExpectHrErr(OLE::InvokeStgGetIFillLockBytesOnILockBytes(lockBytes.Get(), &flbOut), "Ole32::StgGetIFillLockBytesOnILockBytes[obsolete]");
    ExpectHrErr(OLE::InvokeStgOpenAsyncDocfileOnIFillLockBytes(nullptr, 0U, 0U, &flbOut), "Ole32::StgOpenAsyncDocfileOnIFillLockBytes[null]");
}

TEST(Func_Raii_ComOle, Ole32CompoundDocumentsMenusDragDropAndPicturesRaii)
{
    ScopedOleInit ole;
    ASSERT_TRUE(ole.Active());

    // Live data cache for OleRun / OleIsRunning / OleLockRunning / OleNoteObjectVisible / OleSetContainedObject / OleDraw / OleSave
    ScopedP2ComPtr cache;
    ASSERT_EQ(OLE::InvokeCreateDataCache(nullptr, &kP2TestClsid, &kP2IidIUnknown, cache.Put()).value_or(E_FAIL), S_OK);
    ExpectHrOk(OLE::InvokeOleRun(cache.Get()), "Ole32::OleRun[cache]");
    ExpectHrErr(OLE::InvokeOleRun(nullptr), "Ole32::OleRun[null]");
    ExpectBoolTrue(OLE::InvokeOleIsRunning(cache.Get()), "Ole32::OleIsRunning[cache]");
    ExpectBoolFalse(OLE::InvokeOleIsRunning(nullptr), "Ole32::OleIsRunning[null]");
    ExpectHrOk(OLE::InvokeOleLockRunning(cache.Get(), TRUE, FALSE), "Ole32::OleLockRunning[lock]");
    ExpectHrOk(OLE::InvokeOleLockRunning(cache.Get(), FALSE, FALSE), "Ole32::OleLockRunning[unlock]");
    ExpectHrErr(OLE::InvokeOleLockRunning(nullptr, FALSE, FALSE), "Ole32::OleLockRunning[null]");
    ExpectHrOk(OLE::InvokeOleNoteObjectVisible(cache.Get(), FALSE), "Ole32::OleNoteObjectVisible[false]");
    ExpectHrErr(OLE::InvokeOleNoteObjectVisible(nullptr, FALSE), "Ole32::OleNoteObjectVisible[null]");
    ExpectHrOk(OLE::InvokeOleSetContainedObject(cache.Get(), TRUE), "Ole32::OleSetContainedObject[true]");
    ExpectHrErr(OLE::InvokeOleSetContainedObject(nullptr, FALSE), "Ole32::OleSetContainedObject[null]");

    // OleCreateDefaultHandler / OleCreateEmbeddingHelper positive creation + negative null
    ScopedP2ComPtr defHandler;
    ExpectHrOk(OLE::InvokeOleCreateDefaultHandler(&kP2TestClsid, nullptr, &kP2IidIUnknown, defHandler.Put()), "Ole32::OleCreateDefaultHandler[live]");
    EXPECT_NE(defHandler.Get(), nullptr);
    ExpectHrErr(OLE::InvokeOleCreateDefaultHandler(&kP2TestClsid, nullptr, &kP2IidIUnknown, nullptr), "Ole32::OleCreateDefaultHandler[null]");

    ScopedP2ComPtr embHelper0;
    ExpectHrOk(OLE::InvokeOleCreateEmbeddingHelper(&kP2TestClsid, nullptr, EMBDHLP_INPROC_HANDLER, nullptr, &kP2IidIUnknown, embHelper0.Put()), "Ole32::OleCreateEmbeddingHelper[handler]");
    EXPECT_NE(embHelper0.Get(), nullptr);
    LocalOleClassFactory embFactory;
    ScopedP2ComPtr embHelper1;
    ExpectHrOk(OLE::InvokeOleCreateEmbeddingHelper(&kP2TestClsid, nullptr, EMBDHLP_INPROC_SERVER | EMBDHLP_DELAYCREATE, &embFactory, &kP2IidIUnknown, embHelper1.Put()), "Ole32::OleCreateEmbeddingHelper[server_delay]");
    EXPECT_NE(embHelper1.Get(), nullptr);
    ExpectHrErr(OLE::InvokeOleCreateEmbeddingHelper(&kP2TestClsid, nullptr, 0U, nullptr, &kP2IidIUnknown, nullptr), "Ole32::OleCreateEmbeddingHelper[null]");

    // OleCreate* / OleLoad* / OleSave* / OleDraw / OleQuery* / OleConvert* boundaries
    void* outObj = nullptr;
    ExpectHrErr(OLE::InvokeOleCreate(&kP2TestClsid, &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreate[null_stg]");
    ExpectHrErr(OLE::InvokeOleCreateEx(&kP2TestClsid, &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateEx(&kP2TestClsid, &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateFromData(nullptr, &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromData[null]");
    ExpectHrErr(OLE::InvokeOleCreateFromDataEx(nullptr, &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromDataEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateFromDataEx(nullptr, &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromDataEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateFromFile(&kP2TestClsid, L"", &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromFile[empty]");
    ExpectHrErr(OLE::InvokeOleCreateFromFileEx(&kP2TestClsid, L"", &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromFileEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateFromFileEx(&kP2TestClsid, L"", &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateFromFileEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateLink(nullptr, &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLink[null]");
    ExpectHrErr(OLE::InvokeOleCreateLinkEx(nullptr, &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateLinkEx(nullptr, &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateLinkFromData(nullptr, &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkFromData[null]");
    ExpectHrErr(OLE::InvokeOleCreateLinkFromDataEx(nullptr, &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkFromDataEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateLinkFromDataEx(nullptr, &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkFromDataEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateLinkToFile(L"", &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkToFile[r0]");
    ExpectHrErr(OLE::InvokeOleCreateLinkToFile(L"", &kP2IidIUnknown, 1U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkToFile[r1]");
    ExpectHrErr(OLE::InvokeOleCreateLinkToFileEx(L"", &kP2IidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkToFileEx[f0]");
    ExpectHrErr(OLE::InvokeOleCreateLinkToFileEx(L"", &kP2IidIUnknown, 1U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateLinkToFileEx[f1]");
    ExpectHrErr(OLE::InvokeOleCreateStaticFromData(nullptr, &kP2IidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj), "Ole32::OleCreateStaticFromData[null]");

    ExpectHrErr(OLE::InvokeOleConvertIStorageToOLESTREAM(nullptr, nullptr), "Ole32::OleConvertIStorageToOLESTREAM[null]");
    ExpectHrErr(OLE::InvokeOleConvertIStorageToOLESTREAMEx(nullptr, 0U, 0, 0, 0U, nullptr, nullptr), "Ole32::OleConvertIStorageToOLESTREAMEx[null1]");
    STGMEDIUM emptyConvMed{};
    ExpectHrErr(OLE::InvokeOleConvertIStorageToOLESTREAMEx(nullptr, CF_TEXT, 16, 16, 0U, &emptyConvMed, nullptr), "Ole32::OleConvertIStorageToOLESTREAMEx[null_stg_cf_text]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorage(nullptr, nullptr, nullptr), "Ole32::OleConvertOLESTREAMToIStorage[null]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorage2(nullptr, nullptr, nullptr, 0U, nullptr, nullptr), "Ole32::OleConvertOLESTREAMToIStorage2[null]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorageEx(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "Ole32::OleConvertOLESTREAMToIStorageEx[null1]");
    std::uint16_t cfTmp = 0U;
    std::int32_t wTmp = 0, hTmp = 0;
    std::uint32_t szTmp = 0U;
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorageEx(nullptr, nullptr, &cfTmp, &wTmp, &hTmp, &szTmp, nullptr), "Ole32::OleConvertOLESTREAMToIStorageEx[null2]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorageEx2(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr), "Ole32::OleConvertOLESTREAMToIStorageEx2[f0]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorageEx2(nullptr, nullptr, &cfTmp, &wTmp, &hTmp, &szTmp, nullptr, 1U, nullptr, nullptr), "Ole32::OleConvertOLESTREAMToIStorageEx2[f1]");

    ExpectHrErr(OLE::InvokeOleDraw(nullptr, 0U, nullptr, nullptr), "Ole32::OleDraw[null]");
    ExpectHrErr(OLE::InvokeOleLoad(nullptr, &kP2IidIUnknown, nullptr, &outObj), "Ole32::OleLoad[null]");
    ExpectHrErr(OLE::InvokeOleLoadFromStream(nullptr, &kP2IidIUnknown, &outObj), "Ole32::OleLoadFromStream[null]");
    ExpectHrErr(OLE::InvokeOleSave(nullptr, nullptr, FALSE), "Ole32::OleSave[null]");
    ExpectHrErr(OLE::InvokeOleSaveToStream(nullptr, nullptr), "Ole32::OleSaveToStream[null]");
    ExpectHrErr(OLE::InvokeOleQueryCreateFromData(nullptr), "Ole32::OleQueryCreateFromData[null]");
    ExpectHrErr(OLE::InvokeOleQueryLinkFromData(nullptr), "Ole32::OleQueryLinkFromData[null]");

    // OleLoadPictureExt / OleLoadPicturePathExt / OleSavePictureFileExt / OleIconToCursorExt / OleMetafilePictFromIconAndLabel / OleTranslateColorExt
    ExpectHrErr(OLE::InvokeOleLoadPictureExt(nullptr, 0U, FALSE, nullptr, 0U, 0U, 0, nullptr), "Ole32::OleLoadPictureExt[null0]");
    ExpectHrErr(OLE::InvokeOleLoadPictureExt(nullptr, 16U, TRUE, nullptr, 16U, 16U, 1, &outObj), "Ole32::OleLoadPictureExt[null1]");
    ExpectHrErr(OLE::InvokeOleLoadPicturePathExt(nullptr, nullptr, 0U, 0U, nullptr, nullptr), "Ole32::OleLoadPicturePathExt[null0]");
    wchar_t emptyPic[] = L"";
    ExpectHrErr(OLE::InvokeOleLoadPicturePathExt(emptyPic, nullptr, 1U, 1U, nullptr, &outObj), "Ole32::OleLoadPicturePathExt[empty1]");
    ExpectHrErr(OLE::InvokeOleSavePictureFileExt(nullptr, nullptr), "Ole32::OleSavePictureFileExt[null]");

    Fix::ScopedIcon icon;
    ASSERT_TRUE(icon.Valid());
    const auto curRes = OLE::InvokeOleIconToCursorExt(::GetModuleHandleW(nullptr), icon.Get());
    ExpectPtrNonNull(curRes, "Ole32::OleIconToCursorExt[live]");
    if (HICON hCur = curRes.value_or(nullptr); hCur != nullptr)
    {
        EXPECT_NE(::DestroyIcon(hCur), FALSE);
    }
    ExpectPtrNull(OLE::InvokeOleIconToCursorExt(nullptr, nullptr), "Ole32::OleIconToCursorExt[null]");

    wchar_t iconLabel[] = L"CbntIcon";
    wchar_t iconSrc[] = L"shell32.dll";
    const auto mfpRes = OLE::InvokeOleMetafilePictFromIconAndLabel(icon.Get(), iconLabel, iconSrc, 0U);
    ExpectPtrNonNull(mfpRes, "Ole32::OleMetafilePictFromIconAndLabel[live]");
    if (HGLOBAL hMfp = mfpRes.value_or(nullptr); hMfp != nullptr)
    {
        if (void* locked = ::GlobalLock(hMfp); locked != nullptr)
        {
            METAFILEPICT mfp{};
            std::memcpy(&mfp, locked, sizeof(mfp));
            if (mfp.hMF != nullptr)
            {
                EXPECT_NE(::DeleteMetaFile(mfp.hMF), FALSE);
            }
            ::GlobalUnlock(hMfp);
        }
        EXPECT_EQ(::GlobalFree(hMfp), nullptr);
    }
    ExpectPtrNull(OLE::InvokeOleMetafilePictFromIconAndLabel(nullptr, nullptr, nullptr, 0U), "Ole32::OleMetafilePictFromIconAndLabel[null]");

    std::uint32_t colorOut = 0U;
    ExpectHrOk(OLE::InvokeOleTranslateColorExt(0x00112233U, nullptr, &colorOut), "Ole32::OleTranslateColorExt[rgb]");
    EXPECT_EQ(colorOut, 0x00112233U);
    std::uint32_t sysColorOut = 0U;
    ExpectHrOk(OLE::InvokeOleTranslateColorExt(0x80000005U, nullptr, &sysColorOut), "Ole32::OleTranslateColorExt[syscolor]");
    EXPECT_EQ(sysColorOut, static_cast<std::uint32_t>(::GetSysColor(COLOR_WINDOW)));

    // OleReg* / OleReleaseEnumVerbCache / OleSetAutoConvert
    void* regEnumOut = nullptr;
    ExpectHrErr(OLE::InvokeOleRegEnumFormatEtc(&kP2TestClsid, DATADIR_GET, &regEnumOut), "Ole32::OleRegEnumFormatEtc[missing]");
    ExpectHrErr(OLE::InvokeOleRegEnumVerbs(&kP2TestClsid, &regEnumOut), "Ole32::OleRegEnumVerbs[missing]");
    std::uint32_t miscOut = 0U;
    ExpectHrErr(OLE::InvokeOleRegGetMiscStatus(&kP2TestClsid, DVASPECT_CONTENT, &miscOut), "Ole32::OleRegGetMiscStatus[missing]");
    wchar_t* regUserType = nullptr;
    ExpectHrErr(OLE::InvokeOleRegGetUserType(&kP2TestClsid, USERCLASSTYPE_FULL, &regUserType), "Ole32::OleRegGetUserType[missing]");
    ExpectHrErr(OLE::InvokeOleRegGetUserType(&kP2TestClsid, USERCLASSTYPE_SHORT, nullptr), "Ole32::OleRegGetUserType[null_out]");
    ExpectHrOk(OLE::InvokeOleReleaseEnumVerbCache(), "Ole32::OleReleaseEnumVerbCache[ok]");
    ExpectHrErr(OLE::InvokeOleSetAutoConvert(&kP2TestClsid, &kP2TestClsid), "Ole32::OleSetAutoConvert[unregistered]");

    // Menu descriptors & Accelerators (IsAccelerator positive + negative, OleTranslateAccelerator, OleSetMenuDescriptor, OleDestroyMenuDescriptor)
    Fix::ScopedMenu menu;
    ASSERT_TRUE(menu.Valid());
    ASSERT_NE(::AppendMenuW(menu.Get(), MF_STRING, 1001U, L"Item"), FALSE);
    OLEMENUGROUPWIDTHS mgw{};
    mgw.width[0] = 1;
    const auto hOleMenuRes = OLE::InvokeOleCreateMenuDescriptor(menu.Get(), &mgw);
    ExpectPtrNonNull(hOleMenuRes, "Ole32::OleCreateMenuDescriptor[live]");
    if (void* hOleMenu = hOleMenuRes.value_or(nullptr); hOleMenu != nullptr)
    {
        ExpectHrOk(OLE::InvokeOleDestroyMenuDescriptor(hOleMenu), "Ole32::OleDestroyMenuDescriptor[live]");
    }
    ExpectHrErr(OLE::InvokeOleDestroyMenuDescriptor(nullptr), "Ole32::OleDestroyMenuDescriptor[null]");

    ExpectHrErr(OLE::InvokeOleSetMenuDescriptor(nullptr, nullptr, nullptr, nullptr, nullptr), "Ole32::OleSetMenuDescriptor[null]");
    HWND bogusHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x1234U));
    ExpectHrErr(OLE::InvokeOleSetMenuDescriptor(nullptr, bogusHwnd, bogusHwnd, nullptr, nullptr), "Ole32::OleSetMenuDescriptor[invalid_hwnd]");

    ACCEL acc{ FVIRTKEY, VK_F9, 777U };
    HACCEL hAcc = ::CreateAcceleratorTableW(&acc, 1);
    ASSERT_NE(hAcc, nullptr);
    MSG hitMsg{};
    hitMsg.message = WM_KEYDOWN;
    hitMsg.wParam = VK_F9;
    std::uint16_t cmdOut = 0U;
    ExpectBoolTrue(OLE::InvokeIsAccelerator(hAcc, 1, &hitMsg, &cmdOut), "Ole32::IsAccelerator[hit]");
    EXPECT_EQ(cmdOut, 777U);
    MSG missMsg{};
    missMsg.message = WM_KEYDOWN;
    missMsg.wParam = VK_F10;
    ExpectBoolFalse(OLE::InvokeIsAccelerator(hAcc, 1, &missMsg, &cmdOut), "Ole32::IsAccelerator[miss]");
    EXPECT_NE(::DestroyAcceleratorTable(hAcc), FALSE);

    struct LocalOleInPlaceFrame
    {
        const void* const* pVtbl;
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr)
            {
                *ppv = nullptr;
            }
            return E_NOINTERFACE;
        }
        static std::uint32_t __stdcall AddRef(void*) noexcept { return 1U; }
        static std::uint32_t __stdcall Release(void*) noexcept { return 1U; }
        static std::int32_t __stdcall GetWindow(void*, HWND* phwnd) noexcept
        {
            if (phwnd != nullptr)
            {
                *phwnd = nullptr;
            }
            return E_FAIL;
        }
        static std::int32_t __stdcall ContextSensitiveHelp(void*, BOOL) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall GetBorder(void*, RECT*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall RequestBorderSpace(void*, const RECT*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall SetBorderSpace(void*, const RECT*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall SetActiveObject(void*, void*, const wchar_t*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall InsertMenus(void*, HMENU, OLEMENUGROUPWIDTHS*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall SetMenu(void*, HMENU, void*, HWND) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall RemoveMenus(void*, HMENU) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall SetStatusText(void*, const wchar_t*) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall EnableModeless(void*, BOOL) noexcept { return E_NOTIMPL; }
        static std::int32_t __stdcall TranslateAccel(void*, MSG*, std::uint16_t) noexcept { return S_FALSE; }
        static const void* const* Vtbl() noexcept
        {
            static const void* const kVtbl[15]{
                std::bit_cast<const void*>(&QI),
                std::bit_cast<const void*>(&AddRef),
                std::bit_cast<const void*>(&Release),
                std::bit_cast<const void*>(&GetWindow),
                std::bit_cast<const void*>(&ContextSensitiveHelp),
                std::bit_cast<const void*>(&GetBorder),
                std::bit_cast<const void*>(&RequestBorderSpace),
                std::bit_cast<const void*>(&SetBorderSpace),
                std::bit_cast<const void*>(&SetActiveObject),
                std::bit_cast<const void*>(&InsertMenus),
                std::bit_cast<const void*>(&SetMenu),
                std::bit_cast<const void*>(&RemoveMenus),
                std::bit_cast<const void*>(&SetStatusText),
                std::bit_cast<const void*>(&EnableModeless),
                std::bit_cast<const void*>(&TranslateAccel),
            };
            return kVtbl;
        }
        LocalOleInPlaceFrame() noexcept : pVtbl(Vtbl()) {}
    };
    LocalOleInPlaceFrame mockFrame;
    OLEINPLACEFRAMEINFO frameInfo{};
    frameInfo.cb = sizeof(frameInfo);
    ExpectHrErr(OLE::InvokeOleTranslateAccelerator(nullptr, nullptr, nullptr), "Ole32::OleTranslateAccelerator[null]");
    ExpectHrIn(OLE::InvokeOleTranslateAccelerator(&mockFrame, &frameInfo, &missMsg), { S_FALSE }, "Ole32::OleTranslateAccelerator[no_accel]");

    // DragDrop live RAII cycle (RegisterDragDrop -> RevokeDragDrop) + DoDragDrop + ReleaseStgMedium + Ordinals 820/821/823
    Fix::ScopedMessageWindow dropWnd(L"CbntOleDropWnd");
    ASSERT_TRUE(dropWnd.Valid());
    LocalTestDropTarget dropTarget;
    ExpectHrOk(OLE::InvokeRegisterDragDrop(dropWnd.Get(), &dropTarget), "Ole32::RegisterDragDrop[live]");
    ExpectHrErr(OLE::InvokeRegisterDragDrop(nullptr, nullptr), "Ole32::RegisterDragDrop[null]");
    ExpectHrOk(OLE::InvokeRevokeDragDrop(dropWnd.Get()), "Ole32::RevokeDragDrop[live]");
    ExpectHrErr(OLE::InvokeRevokeDragDrop(nullptr), "Ole32::RevokeDragDrop[null]");

    std::uint32_t dropEffect = 0U;
    ExpectHrErr(OLE::InvokeDoDragDrop(nullptr, nullptr, DROPEFFECT_COPY, &dropEffect), "Ole32::DoDragDrop[null]");

    STGMEDIUM liveMed{};
    liveMed.tymed = TYMED_HGLOBAL;
    liveMed.hGlobal = ::GlobalAlloc(GMEM_MOVEABLE, 16U);
    ASSERT_NE(liveMed.hGlobal, nullptr);
    ExpectVoidOk(OLE::InvokeReleaseStgMedium(&liveMed), "Ole32::ReleaseStgMedium[hglobal]");
    ExpectVoidOk(OLE::InvokeReleaseStgMedium(nullptr), "Ole32::ReleaseStgMedium[null]");

    ExpectHrErr(OLE::InvokeOrdinal_820(dropWnd.Get(), nullptr), "Ole32::Ordinal_820[null_target]");
    ExpectHrErr(OLE::InvokeOrdinal_821(nullptr), "Ole32::Ordinal_821[null]");
    void* dragOut = nullptr;
    ExpectHrErr(OLE::InvokeOrdinal_823(nullptr, 1, nullptr, &dragOut, 1U), "Ole32::Ordinal_823[invalid]");
}

TEST(Func_Raii_ComOle, Ole32UserMarshalSharedAndX64HelpersRaii)
{
    ScopedOleInit ole;
    ASSERT_TRUE(ole.Active());

    std::uint32_t flagsLocal = 0U;
    std::uint32_t flagsInproc = 3U;

    // CLIPFORMAT_User*Ext (closes CLIPFORMAT_UserSizeExt ambiguous_macro_only!)
    std::uint16_t cfVal = CF_TEXT;
    ExpectValIn(OLE::InvokeCLIPFORMAT_UserSizeExt(&flagsInproc, 0U, &cfVal), { 8ULL, 12ULL }, "Ole32::CLIPFORMAT_UserSizeExt[off0]");
    ExpectValIn(OLE::InvokeCLIPFORMAT_UserSizeExt(&flagsInproc, 256U, &cfVal), { 0x108ULL, 0x10CULL }, "Ole32::CLIPFORMAT_UserSizeExt[off256]");
    ExpectPtrNull(OLE::InvokeCLIPFORMAT_UserMarshalExt(nullptr, nullptr, nullptr), "Ole32::CLIPFORMAT_UserMarshalExt[null]");
    ExpectVoidOk(OLE::InvokeCLIPFORMAT_UserFreeExt(nullptr, nullptr), "Ole32::CLIPFORMAT_UserFreeExt[null]");
    ExpectVoidOk(OLE::InvokeCLIPFORMAT_UserFreeExt(&flagsInproc, &cfVal), "Ole32::CLIPFORMAT_UserFreeExt[cf_text]");

    // HBRUSH / HMETAFILEPICT / HMETAFILE / HPALETTE / HWND / SNB / STGMEDIUM / WdtpInterfacePointer shared helpers
    ExpectVoidOk(OLE::InvokeHBRUSH_UserFree(nullptr, nullptr), "Ole32::HBRUSH_UserFree[null]");

    void* nullH = nullptr;
    ExpectValEq(OLE::InvokeHMETAFILEPICT_UserSize(&flagsLocal, 0U, &nullH), 8ULL, "Ole32::HMETAFILEPICT_UserSize[off0]");
    ExpectValEq(OLE::InvokeHMETAFILEPICT_UserSize(&flagsLocal, 256U, &nullH), 264ULL, "Ole32::HMETAFILEPICT_UserSize[off256]");

    ExpectValEq(OLE::InvokeHMETAFILE_UserSize(&flagsLocal, 0U, &nullH), 8ULL, "Ole32::HMETAFILE_UserSize[off0]");
    ExpectValEq(OLE::InvokeHMETAFILE_UserSize(&flagsLocal, 256U, &nullH), 264ULL, "Ole32::HMETAFILE_UserSize[off256]");

    HPALETTE nullPal = nullptr;
    ExpectVoidOk(OLE::InvokeHPALETTE_UserFree(nullptr, nullptr), "Ole32::HPALETTE_UserFree[null]");
    ExpectVoidOk(OLE::InvokeHPALETTE_UserFreeExt(nullptr, nullptr), "Ole32::HPALETTE_UserFreeExt[null]");
    ExpectVoidOk(OLE::InvokeHPALETTE_UserFreeExt(&flagsLocal, &nullPal), "Ole32::HPALETTE_UserFreeExt[null_pal]");
    ExpectPtrNull(OLE::InvokeHPALETTE_UserMarshalExt(nullptr, nullptr, nullptr), "Ole32::HPALETTE_UserMarshalExt[null1]");
    ExpectPtrNull(OLE::InvokeHPALETTE_UserMarshalExt(&flagsLocal, nullptr, nullptr), "Ole32::HPALETTE_UserMarshalExt[null2]");
    ExpectValEq(OLE::InvokeHPALETTE_UserSizeExt(&flagsLocal, 0U, &nullPal), 8ULL, "Ole32::HPALETTE_UserSizeExt[off0]");
    ExpectValEq(OLE::InvokeHPALETTE_UserSizeExt(&flagsLocal, 256U, &nullPal), 264ULL, "Ole32::HPALETTE_UserSizeExt[off256]");

    HWND nullHwnd = nullptr;
    ExpectVoidOk(OLE::InvokeHWND_UserFreeExt(nullptr, nullptr), "Ole32::HWND_UserFreeExt[null]");
    ExpectVoidOk(OLE::InvokeHWND_UserFreeExt(&flagsLocal, &nullHwnd), "Ole32::HWND_UserFreeExt[null_hwnd]");
    ExpectValEq(OLE::InvokeHWND_UserSizeExt(&flagsLocal, 0U, &nullHwnd), 8ULL, "Ole32::HWND_UserSizeExt[off0]");
    ExpectValEq(OLE::InvokeHWND_UserSizeExt(&flagsLocal, 256U, &nullHwnd), 264ULL, "Ole32::HWND_UserSizeExt[off256]");

    wchar_t** nullSnb = nullptr;
    ExpectValEq(OLE::InvokeSNB_UserSize(&flagsLocal, 0U, &nullSnb), 12ULL, "Ole32::SNB_UserSize[off0]");
    ExpectValEq(OLE::InvokeSNB_UserSize(&flagsLocal, 256U, &nullSnb), 268ULL, "Ole32::SNB_UserSize[off256]");

    STGMEDIUM emptyStg{};
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSize(&flagsLocal, 0U, &emptyStg), 8ULL, "Ole32::STGMEDIUM_UserSize[off0]");
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSize(&flagsLocal, 256U, &emptyStg), 264ULL, "Ole32::STGMEDIUM_UserSize[off256]");
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSizeExt(&flagsLocal, 0U, &emptyStg), 8ULL, "Ole32::STGMEDIUM_UserSizeExt[off0]");
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSizeExt(&flagsLocal, 1U, &emptyStg), 12ULL, "Ole32::STGMEDIUM_UserSizeExt[off1]");
    ExpectPtrNull(OLE::InvokeSTGMEDIUM_UserMarshalExt(nullptr, nullptr, nullptr), "Ole32::STGMEDIUM_UserMarshalExt[null]");
    ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFreeExt(nullptr, nullptr), "Ole32::STGMEDIUM_UserFreeExt[null]");

    ExpectVoidOk(OLE::InvokeWdtpInterfacePointer_UserFree(nullptr), "Ole32::WdtpInterfacePointer_UserFree[null]");
    ExpectPtrNull(OLE::InvokeWdtpInterfacePointer_UserMarshal(nullptr, 0U, nullptr, nullptr, nullptr), "Ole32::WdtpInterfacePointer_UserMarshal[null]");
    ExpectValEq(OLE::InvokeWdtpInterfacePointer_UserSize(0U, 0U, 0U, nullptr, nullptr), 0ULL, "Ole32::WdtpInterfacePointer_UserSize[null]");

#if defined(_M_X64)
    // x64-only NDR64 user-marshal exports (14 exports)
    ExpectVoidOk(OLE::InvokeHMETAFILEPICT_UserFree64(nullptr, nullptr), "Ole32::HMETAFILEPICT_UserFree64[null]");
    ExpectVoidOk(OLE::InvokeHMETAFILEPICT_UserFree64(&flagsLocal, &nullH), "Ole32::HMETAFILEPICT_UserFree64[null_h]");
    ExpectValEq(OLE::InvokeHMETAFILEPICT_UserSize64(&flagsLocal, 0U, &nullH), 16ULL, "Ole32::HMETAFILEPICT_UserSize64[off0]");
    ExpectValEq(OLE::InvokeHMETAFILEPICT_UserSize64(&flagsLocal, 256U, &nullH), 272ULL, "Ole32::HMETAFILEPICT_UserSize64[off256]");

    ExpectVoidOk(OLE::InvokeHMETAFILE_UserFree64(nullptr, nullptr), "Ole32::HMETAFILE_UserFree64[null]");
    ExpectVoidOk(OLE::InvokeHMETAFILE_UserFree64(&flagsLocal, &nullH), "Ole32::HMETAFILE_UserFree64[null_h]");
    ExpectValEq(OLE::InvokeHMETAFILE_UserSize64(&flagsLocal, 0U, &nullH), 16ULL, "Ole32::HMETAFILE_UserSize64[off0]");
    ExpectValEq(OLE::InvokeHMETAFILE_UserSize64(&flagsLocal, 256U, &nullH), 272ULL, "Ole32::HMETAFILE_UserSize64[off256]");

    ExpectVoidOk(OLE::InvokeHWND_UserFree64Ext(nullptr, nullptr), "Ole32::HWND_UserFree64Ext[null]");
    ExpectVoidOk(OLE::InvokeHWND_UserFree64Ext(&flagsLocal, &nullH), "Ole32::HWND_UserFree64Ext[null_h]");
    ExpectPtrNull(OLE::InvokeHWND_UserMarshal64Ext(nullptr, nullptr, nullptr), "Ole32::HWND_UserMarshal64Ext[null]");
    {
        std::array<std::uint8_t, 64U> wire{};
        const auto rM = OLE::InvokeHWND_UserMarshal64Ext(&flagsInproc, wire.data(), &nullH);
        ASSERT_TRUE(rM.has_value());
        EXPECT_GT(*rM, wire.data());
    }
    ExpectValEq(OLE::InvokeHWND_UserSize64Ext(&flagsLocal, 0U, &nullH), 8ULL, "Ole32::HWND_UserSize64Ext[off0]");
    ExpectValEq(OLE::InvokeHWND_UserSize64Ext(&flagsLocal, 256U, &nullH), 264ULL, "Ole32::HWND_UserSize64Ext[off256]");

    ExpectVoidOk(OLE::InvokeSNB_UserFree64(nullptr, nullptr), "Ole32::SNB_UserFree64[null]");
    ExpectVoidOk(OLE::InvokeSNB_UserFree64(&flagsLocal, &nullSnb), "Ole32::SNB_UserFree64[null_snb]");
    ExpectValEq(OLE::InvokeSNB_UserSize64(&flagsLocal, 0U, &nullSnb), 16ULL, "Ole32::SNB_UserSize64[off0]");
    ExpectValEq(OLE::InvokeSNB_UserSize64(&flagsLocal, 256U, &nullSnb), 272ULL, "Ole32::SNB_UserSize64[off256]");

    ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFree64(nullptr, nullptr), "Ole32::STGMEDIUM_UserFree64[null]");
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSize64(&flagsLocal, 0U, &emptyStg), 16ULL, "Ole32::STGMEDIUM_UserSize64[off0]");
    ExpectValEq(OLE::InvokeSTGMEDIUM_UserSize64(&flagsLocal, 256U, &emptyStg), 272ULL, "Ole32::STGMEDIUM_UserSize64[off256]");

    ExpectVoidOk(OLE::InvokeWdtpInterfacePointer_UserFree64(nullptr), "Ole32::WdtpInterfacePointer_UserFree64[null]");
    {
        struct LocalOleMockUnk64 final
        {
            std::uint32_t releases{ 0U };
            virtual std::int32_t __stdcall QI(const GUID*, void** ppv)
            {
                if (ppv != nullptr)
                {
                    *ppv = nullptr;
                }
                return E_NOINTERFACE;
            }
            virtual std::uint32_t __stdcall AddRef() { return 1U; }
            virtual std::uint32_t __stdcall Release() { return ++releases; }
            virtual ~LocalOleMockUnk64() = default;
        } mockUnk;
        ExpectVoidOk(OLE::InvokeWdtpInterfacePointer_UserFree64(&mockUnk), "Ole32::WdtpInterfacePointer_UserFree64[live_release]");
        EXPECT_EQ(mockUnk.releases, 1U);
    }

    ExpectPtrNull(OLE::InvokeWdtpInterfacePointer_UserMarshal64(nullptr, 0U, nullptr, nullptr, nullptr), "Ole32::WdtpInterfacePointer_UserMarshal64[null]");
    {
        std::array<std::uint8_t, 64U> wire{};
        const auto rWm = OLE::InvokeWdtpInterfacePointer_UserMarshal64(&flagsInproc, 3U, wire.data(), nullptr, &kP2IidIUnknown);
        ASSERT_TRUE(rWm.has_value());
        EXPECT_EQ(*rWm, wire.data());
    }

    ExpectValEq(OLE::InvokeWdtpInterfacePointer_UserSize64(nullptr, 0U, 0U, nullptr, nullptr), 0ULL, "Ole32::WdtpInterfacePointer_UserSize64[null]");
    ExpectValEq(OLE::InvokeWdtpInterfacePointer_UserSize64(&flagsInproc, 3U, 16U, nullptr, &kP2IidIUnknown), 16ULL, "Ole32::WdtpInterfacePointer_UserSize64[off16]");
#else
    {
        EXPECT_FALSE(OLE::ResolveHMETAFILEPICT_UserFree64().has_value());
        EXPECT_FALSE(OLE::ResolveHMETAFILEPICT_UserSize64().has_value());
        EXPECT_FALSE(OLE::ResolveHMETAFILE_UserFree64().has_value());
        EXPECT_FALSE(OLE::ResolveHMETAFILE_UserSize64().has_value());
        EXPECT_FALSE(OLE::ResolveHWND_UserFree64Ext().has_value());
        EXPECT_FALSE(OLE::ResolveHWND_UserMarshal64Ext().has_value());
        EXPECT_FALSE(OLE::ResolveHWND_UserSize64Ext().has_value());
        EXPECT_FALSE(OLE::ResolveSNB_UserFree64().has_value());
        EXPECT_FALSE(OLE::ResolveSNB_UserSize64().has_value());
        EXPECT_FALSE(OLE::ResolveSTGMEDIUM_UserFree64().has_value());
        EXPECT_FALSE(OLE::ResolveSTGMEDIUM_UserSize64().has_value());
        EXPECT_FALSE(OLE::ResolveWdtpInterfacePointer_UserFree64().has_value());
        EXPECT_FALSE(OLE::ResolveWdtpInterfacePointer_UserMarshal64().has_value());
        EXPECT_FALSE(OLE::ResolveWdtpInterfacePointer_UserSize64().has_value());
    }
#endif
}
