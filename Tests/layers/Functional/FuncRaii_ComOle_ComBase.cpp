/// @file FuncRaii_ComOle_ComBase.cpp
/// @brief Strongly-typed C++23 RAII functional tests for combase.dll covering GUID/CLSID/ProgID
///        conversions, apartment/caller/process queries, HGlobal/IStream marshaling, CoWait*,
///        PropVariant lifecycle, WinRT Ro* & WindowsInspectString*, CStdStubBuffer/Internal*
///        boundaries, WdtpInterfacePointer user-marshal helpers, and x64-only combase ordinals.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>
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
#include <string>
#include <vector>

namespace
{
namespace CB = CbNt::Layers::ComBase;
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

constexpr GUID kIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIStream{ 0x0000000CU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIClassFactory{ 0x00000001U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIGit{ 0x00000146U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kClsidStdGit{ 0x00000323U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kBogusClsid{ 0x8F41C2B1U, 0x5D90U, 0x4E33U, { 0xA1U, 0x77U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x99U } };
constexpr GUID kBogusIid{ 0x9A12E3C4U, 0x6E81U, 0x4F22U, { 0xB2U, 0x88U, 0x11U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U } };

class ScopedComSta final
{
public:
    ScopedComSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_uninit = (hr == S_OK || hr == S_FALSE);
    }

    ScopedComSta(const ScopedComSta&) = delete;
    ScopedComSta& operator=(const ScopedComSta&) = delete;

    ~ScopedComSta() noexcept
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

class ScopedComPtr final
{
public:
    ScopedComPtr() noexcept = default;
    explicit ScopedComPtr(void* p) noexcept : m_ptr{ p } {}
    ScopedComPtr(const ScopedComPtr&) = delete;
    ScopedComPtr& operator=(const ScopedComPtr&) = delete;

    ~ScopedComPtr() noexcept { Reset(); }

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

class ScopedCoTaskMem final
{
public:
    ScopedCoTaskMem() noexcept = default;
    ScopedCoTaskMem(const ScopedCoTaskMem&) = delete;
    ScopedCoTaskMem& operator=(const ScopedCoTaskMem&) = delete;

    ~ScopedCoTaskMem() noexcept { Reset(); }

    void Reset(wchar_t* p = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CoTaskMemFree(m_ptr);
        }
        m_ptr = p;
    }

    [[nodiscard]] wchar_t* Get() const noexcept { return m_ptr; }
    [[nodiscard]] wchar_t** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

private:
    wchar_t* m_ptr{ nullptr };
};

class ScopedHString final
{
public:
    explicit ScopedHString(const wchar_t* text) noexcept
    {
        if (text != nullptr)
        {
            const std::uint32_t len = static_cast<std::uint32_t>(std::wcslen(text));
            const auto hr = CB::InvokeWindowsCreateString(text, len, &m_hs);
            if (!hr.has_value() || *hr != S_OK)
            {
                m_hs = nullptr;
            }
        }
    }

    ScopedHString(const ScopedHString&) = delete;
    ScopedHString& operator=(const ScopedHString&) = delete;

    ~ScopedHString() noexcept
    {
        if (m_hs != nullptr)
        {
            const auto delRes = CB::InvokeWindowsDeleteString(m_hs);
            EXPECT_TRUE(delRes.has_value() && *delRes == S_OK);
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_hs; }
    [[nodiscard]] bool Valid() const noexcept { return m_hs != nullptr; }

private:
    void* m_hs{ nullptr };
};

class LocalTestClassFactory final : public IClassFactory
{
public:
    HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override
    {
        if (ppvObject == nullptr)
        {
            return E_POINTER;
        }
        if (std::memcmp(&riid, &kIidIUnknown, sizeof(GUID)) == 0
            || std::memcmp(&riid, &kIidIClassFactory, sizeof(GUID)) == 0)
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

struct LocalInspectCallbacks final
{
    static HRESULT __stdcall ReadLocalPtr(void*, std::uintptr_t address, std::uint32_t length, std::uint8_t* buffer)
    {
        if (address == 0U || buffer == nullptr || length == 0U || length > 4096U)
        {
            return E_INVALIDARG;
        }
        std::memcpy(buffer, std::bit_cast<const void*>(address), length);
        return S_OK;
    }

    static HRESULT __stdcall ReadLocalU64(void*, std::uint64_t address, std::uint32_t length, std::uint8_t* buffer)
    {
        if (address == 0ULL || buffer == nullptr || length == 0U || length > 4096U)
        {
            return E_INVALIDARG;
        }
        const std::uintptr_t ptrBits = static_cast<std::uintptr_t>(address);
        std::memcpy(buffer, std::bit_cast<const void*>(ptrBits), length);
        return S_OK;
    }
};

constexpr std::uint16_t kCurrentMachine =
#if defined(_M_X64) || defined(_M_AMD64)
    0x8664U;
#else
    0x014CU;
#endif

} // namespace

TEST(Func_Raii_ComOle, ComBaseGuidProgIdAndTimeRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // StringFromGUID2: two-phase small buffer failure -> sufficient buffer formatting + CLSIDFromString round-trip
    std::array<wchar_t, 8U> tinyGuidBuf{};
    ExpectValEq(CB::InvokeStringFromGUID2(&kClsidStdGit, tinyGuidBuf.data(), static_cast<std::int32_t>(tinyGuidBuf.size())), 0ULL, "StringFromGUID2[too_small]");
    ExpectValEq(CB::InvokeStringFromGUID2(nullptr, nullptr, 0), 0ULL, "StringFromGUID2[null]");

    std::array<wchar_t, 64U> guidBuf{};
    ExpectValEq(CB::InvokeStringFromGUID2(&kClsidStdGit, guidBuf.data(), static_cast<std::int32_t>(guidBuf.size())), 39ULL, "StringFromGUID2[ok]");

    GUID parsedClsid{};
    ExpectHrOk(CB::InvokeCLSIDFromString(guidBuf.data(), &parsedClsid), "CLSIDFromString[roundtrip]");
    EXPECT_EQ(std::memcmp(&parsedClsid, &kClsidStdGit, sizeof(GUID)), 0);
    ExpectHrErr(CB::InvokeCLSIDFromString(L"", &parsedClsid), "CLSIDFromString[empty]");
    ExpectHrErr(CB::InvokeCLSIDFromString(nullptr, nullptr), "CLSIDFromString[null]");

    // StringFromCLSID / StringFromIID positive CoTaskMem round-trip + negative null out-ptr
    ScopedCoTaskMem clsidStr;
    ExpectHrOk(CB::InvokeStringFromCLSID(&kClsidStdGit, clsidStr.Put()), "StringFromCLSID[ok]");
    ASSERT_NE(clsidStr.Get(), nullptr);
    EXPECT_EQ(std::wcscmp(clsidStr.Get(), guidBuf.data()), 0);
    ExpectHrErr(CB::InvokeStringFromCLSID(&kClsidStdGit, nullptr), "StringFromCLSID[null_out]");

    ScopedCoTaskMem iidStr;
    ExpectHrOk(CB::InvokeStringFromIID(&kIidIStream, iidStr.Put()), "StringFromIID[ok]");
    ASSERT_NE(iidStr.Get(), nullptr);
    EXPECT_EQ(std::wcslen(iidStr.Get()), 38U);
    ExpectHrErr(CB::InvokeStringFromIID(&kIidIStream, nullptr), "StringFromIID[null_out]");

    // CLSIDFromProgID / CLSIDFromProgIDEx negative boundaries
    GUID progClsid{};
    ExpectHrErr(CB::InvokeCLSIDFromProgID(nullptr, &progClsid), "CLSIDFromProgID[null]");
    ExpectHrErr(CB::InvokeCLSIDFromProgID(L"Cbnt.NonExistent.ProgId.9999", &progClsid), "CLSIDFromProgID[missing]");
    ExpectHrErr(CB::InvokeCLSIDFromProgIDEx(nullptr, &progClsid), "CLSIDFromProgIDEx[null]");
    ExpectHrErr(CB::InvokeCLSIDFromProgIDEx(L"Cbnt.NonExistent.ProgId.9999", &progClsid), "CLSIDFromProgIDEx[missing]");

    // CoFileTimeNow positive + null boundary
    FILETIME ftNow{};
    ExpectHrOk(CB::InvokeCoFileTimeNow(&ftNow), "CoFileTimeNow[ok]");
    EXPECT_TRUE(ftNow.dwLowDateTime != 0U || ftNow.dwHighDateTime != 0U);
    ExpectHrErr(CB::InvokeCoFileTimeNow(nullptr), "CoFileTimeNow[null]");

    // CoGetApartmentType positive inside STA + null boundary
    std::int32_t aptType = -1;
    std::int32_t aptQual = -1;
    ExpectHrOk(CB::InvokeCoGetApartmentType(&aptType, &aptQual), "CoGetApartmentType[sta]");
    EXPECT_GE(aptType, 0);
    ExpectHrErr(CB::InvokeCoGetApartmentType(nullptr, nullptr), "CoGetApartmentType[null]");

    // CoGetCurrentLogicalThreadId positive + null boundary
    GUID logicalTid{};
    ExpectHrOk(CB::InvokeCoGetCurrentLogicalThreadId(&logicalTid), "CoGetCurrentLogicalThreadId[ok]");
    ExpectHrErr(CB::InvokeCoGetCurrentLogicalThreadId(nullptr), "CoGetCurrentLogicalThreadId[null]");

    // CoGetCallerTID positive + null boundary
    std::uint32_t callerTid = 0xFFFFFFFFU;
    ExpectHrOk(CB::InvokeCoGetCallerTID(&callerTid), "CoGetCallerTID[ok]");
    ExpectHrErr(CB::InvokeCoGetCallerTID(nullptr), "CoGetCallerTID[null]");

    // CoGetCallState flags matrix (0U and 1U)
    std::uint32_t callState0 = 0xDEADBEEFU;
    std::uint32_t callState1 = 0xDEADBEEFU;
    ExpectHrOk(CB::InvokeCoGetCallState(0U, &callState0), "CoGetCallState[flag0]");
    ExpectHrOk(CB::InvokeCoGetCallState(1U, &callState1), "CoGetCallState[flag1]");

    // CoGetProcessIdentifier positive + null boundary
    GUID procId{};
    ExpectHrOk(CB::InvokeCoGetProcessIdentifier(&procId), "CoGetProcessIdentifier[ok]");
    ExpectHrErr(CB::InvokeCoGetProcessIdentifier(nullptr), "CoGetProcessIdentifier[null]");

    // CoGetMalloc positive (dwMemContext=1) + invalid contexts
    ScopedComPtr pMalloc;
    ExpectHrOk(CB::InvokeCoGetMalloc(1U, pMalloc.Put()), "CoGetMalloc[ctx1]");
    EXPECT_NE(pMalloc.Get(), nullptr);
    ExpectHrErr(CB::InvokeCoGetMalloc(0U, pMalloc.Put()), "CoGetMalloc[ctx0]");
    ExpectHrErr(CB::InvokeCoGetMalloc(0xFFFFFFFFU, pMalloc.Put()), "CoGetMalloc[ctx_invalid]");

    // CoGetObjectContext positive (IID_IUnknown) + negative (bogus IID)
    ScopedComPtr pObjCtx;
    ExpectHrOk(CB::InvokeCoGetObjectContext(&kIidIUnknown, pObjCtx.Put()), "CoGetObjectContext[iunk]");
    EXPECT_NE(pObjCtx.Get(), nullptr);
    ScopedComPtr pObjCtxMiss;
    ExpectHrErr(CB::InvokeCoGetObjectContext(&kBogusIid, pObjCtxMiss.Put()), "CoGetObjectContext[bogus_iid]");

    // CoGetPSClsid positive (IID_IStream) + negative null
    GUID psClsid{};
    ExpectHrOk(CB::InvokeCoGetPSClsid(&kIidIStream, &psClsid), "CoGetPSClsid[istream]");
    ExpectHrErr(CB::InvokeCoGetPSClsid(nullptr, nullptr), "CoGetPSClsid[null]");

    // CoGetSystemSecurityPermissions positive (COMSD_LAUNCHPERMISSIONS) + negative null
    void* pSecDesc = nullptr;
    ExpectHrOk(CB::InvokeCoGetSystemSecurityPermissions(0, &pSecDesc), "CoGetSystemSecurityPermissions[launch]");
    if (pSecDesc != nullptr)
    {
        EXPECT_EQ(::LocalFree(pSecDesc), nullptr);
    }
    ExpectHrErr(CB::InvokeCoGetSystemSecurityPermissions(0, nullptr), "CoGetSystemSecurityPermissions[null]");

    // CoGetTreatAsClass / CoTreatAsClass
    GUID treatAsOut{};
    ExpectHrIn(CB::InvokeCoGetTreatAsClass(&kBogusClsid, &treatAsOut), { S_FALSE }, "CoGetTreatAsClass[none]");
    ExpectHrErr(CB::InvokeCoGetTreatAsClass(&kBogusClsid, nullptr), "CoGetTreatAsClass[null_out]");
    ExpectHrErr(CB::InvokeCoTreatAsClass(&kBogusClsid, nullptr), "CoTreatAsClass[null_new]");
    ExpectHrErr(CB::InvokeCoTreatAsClass(nullptr, nullptr), "CoTreatAsClass[null_both]");

    // CoIsOle1Class / CoIsHandlerConnected
    ExpectBoolFalse(CB::InvokeCoIsOle1Class(&kClsidStdGit), "CoIsOle1Class[stdgit]");
    ExpectBoolFalse(CB::InvokeCoIsOle1Class(nullptr), "CoIsOle1Class[null]");
    ScopedComPtr liveStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, liveStm.Put()).value_or(E_FAIL), S_OK);
    ExpectBoolTrue(CB::InvokeCoIsHandlerConnected(liveStm.Get()), "CoIsHandlerConnected[live_stream]");
    ExpectBoolFalse(CB::InvokeCoIsHandlerConnected(nullptr), "CoIsHandlerConnected[null]");

    // CoCreateErrorInfo / CreateErrorInfo positive + null boundary
    ScopedComPtr errInfo1;
    ExpectHrOk(CB::InvokeCoCreateErrorInfo(errInfo1.Put()), "CoCreateErrorInfo[ok]");
    EXPECT_NE(errInfo1.Get(), nullptr);
    ExpectHrErr(CB::InvokeCoCreateErrorInfo(nullptr), "CoCreateErrorInfo[null]");

    ScopedComPtr errInfo2;
    ExpectHrOk(CB::InvokeCreateErrorInfo(errInfo2.Put()), "CreateErrorInfo[ok]");
    EXPECT_NE(errInfo2.Get(), nullptr);
    ExpectHrErr(CB::InvokeCreateErrorInfo(nullptr), "CreateErrorInfo[null]");

    // CoVrfGetThreadState positive + null boundary
    std::uint64_t vrfState = 0xDEADBEEFULL;
    ExpectHrOk(CB::InvokeCoVrfGetThreadState(&vrfState), "CoVrfGetThreadState[ok]");
    ExpectHrErr(CB::InvokeCoVrfGetThreadState(nullptr), "CoVrfGetThreadState[null]");

    // Ordinal_122 (CoGetApartmentIdentifier) unconditional on x64+Win32
    std::uint64_t aptId = 0ULL;
    ExpectHrOk(CB::InvokeOrdinal_122(&aptId), "Ordinal_122[ok]");
    EXPECT_NE(aptId, 0ULL);

    // Ordinal_183 data export (CoTestDcomContainerProtocolVersionNumber)
    const auto ord183 = CB::ResolveOrdinal_183Data();
    ASSERT_TRUE(ord183.has_value());
    ASSERT_NE(*ord183, nullptr);
    std::uint32_t protoVer = 0U;
    std::memcpy(&protoVer, *ord183, sizeof(protoVer));
    EXPECT_GE(protoVer, 1U);
}

TEST(Func_Raii_ComOle, ComBaseMarshalingStreamsAndActivationRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // Live HGlobal stream + GetHGlobalFromStream + CoMarshalHresult / CoUnmarshalHresult round-trip
    ScopedComPtr stm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, stm.Put()).value_or(E_FAIL), S_OK);
    ASSERT_NE(stm.Get(), nullptr);

    HGLOBAL hMem = nullptr;
    ExpectHrOk(CB::InvokeGetHGlobalFromStream(stm.Get(), &hMem), "GetHGlobalFromStream[live]");
    EXPECT_NE(hMem, nullptr);
    ExpectHrErr(CB::InvokeGetHGlobalFromStream(nullptr, &hMem), "GetHGlobalFromStream[null]");

    constexpr std::int32_t kTestHr = static_cast<std::int32_t>(0x80070005U);
    ExpectHrOk(CB::InvokeCoMarshalHresult(stm.Get(), kTestHr), "CoMarshalHresult[live]");
    ExpectHrErr(CB::InvokeCoMarshalHresult(nullptr, kTestHr), "CoMarshalHresult[null]");

    LARGE_INTEGER seekZero{};
    ASSERT_EQ(static_cast<IStream*>(stm.Get())->Seek(seekZero, STREAM_SEEK_SET, nullptr), S_OK);
    std::int32_t unmarshaledHr = 0;
    ExpectHrOk(CB::InvokeCoUnmarshalHresult(stm.Get(), &unmarshaledHr), "CoUnmarshalHresult[live]");
    EXPECT_EQ(unmarshaledHr, kTestHr);
    ExpectHrErr(CB::InvokeCoUnmarshalHresult(nullptr, &unmarshaledHr), "CoUnmarshalHresult[null]");

    // CoMarshalInterThreadInterfaceInStream + CoReleaseMarshalData positive round-trip + negative boundaries
    ScopedComPtr marshalStm;
    ExpectHrOk(CB::InvokeCoMarshalInterThreadInterfaceInStream(&kIidIStream, stm.Get(), marshalStm.Put()), "CoMarshalInterThreadInterfaceInStream[live]");
    ASSERT_NE(marshalStm.Get(), nullptr);
    ExpectHrOk(CB::InvokeCoReleaseMarshalData(marshalStm.Get()), "CoReleaseMarshalData[live]");
    ExpectHrErr(CB::InvokeCoMarshalInterThreadInterfaceInStream(&kIidIStream, nullptr, nullptr), "CoMarshalInterThreadInterfaceInStream[null]");
    ExpectHrErr(CB::InvokeCoReleaseMarshalData(nullptr), "CoReleaseMarshalData[null]");

    // CoWaitForMultipleHandles & CoWaitForMultipleObjects: flags matrix on real signaled event + negative null
    Fix::ScopedSyncEvent ev(true, true);
    ASSERT_TRUE(ev.Valid());
    HANDLE handles[1]{ ev.Get() };
    std::uint32_t waitIdx = 99U;
    ExpectHrOk(CB::InvokeCoWaitForMultipleHandles(0U, 100U, 1U, handles, &waitIdx), "CoWaitForMultipleHandles[flags0]");
    EXPECT_EQ(waitIdx, 0U);
    waitIdx = 99U;
    ExpectHrOk(CB::InvokeCoWaitForMultipleHandles(COWAIT_ALERTABLE, 100U, 1U, handles, &waitIdx), "CoWaitForMultipleHandles[alertable]");
    EXPECT_EQ(waitIdx, 0U);
    ExpectHrErr(CB::InvokeCoWaitForMultipleHandles(0U, 0U, 0U, nullptr, nullptr), "CoWaitForMultipleHandles[null]");

    waitIdx = 99U;
    ExpectHrOk(CB::InvokeCoWaitForMultipleObjects(0U, 100U, 1U, handles, &waitIdx), "CoWaitForMultipleObjects[flags0]");
    EXPECT_EQ(waitIdx, 0U);
    waitIdx = 99U;
    ExpectHrOk(CB::InvokeCoWaitForMultipleObjects(CWMO_DISPATCH_CALLS, 100U, 1U, handles, &waitIdx), "CoWaitForMultipleObjects[dispatch]");
    EXPECT_EQ(waitIdx, 0U);
    std::uint32_t badWaitIdx = 0U;
    ExpectHrErr(CB::InvokeCoWaitForMultipleObjects(0xFFFFFFFFU, 0U, 0U, nullptr, &badWaitIdx), "CoWaitForMultipleObjects[bad_flags]");

    // CoGetStdMarshalEx boundary (null outer + invalid flags)
    ScopedComPtr stdMarshalInner;
    ExpectHrErr(CB::InvokeCoGetStdMarshalEx(nullptr, 0U, nullptr), "CoGetStdMarshalEx[null_all]");
    ExpectHrErr(CB::InvokeCoGetStdMarshalEx(stm.Get(), 0U, stdMarshalInner.Put()), "CoGetStdMarshalEx[invalid_flags]");

    // CoCreateInstance / CoCreateInstanceEx / CoCreateInstanceFromApp: positive CLSID_StdGlobalInterfaceTable + flags/negative
    ScopedComPtr gitObj;
    ExpectHrOk(CB::InvokeCoCreateInstance(&kClsidStdGit, nullptr, CLSCTX_INPROC_SERVER, &kIidIGit, gitObj.Put()), "CoCreateInstance[stdgit]");
    EXPECT_NE(gitObj.Get(), nullptr);
    ScopedComPtr bogusObj;
    ExpectHrErr(CB::InvokeCoCreateInstance(&kBogusClsid, nullptr, CLSCTX_INPROC_SERVER, &kIidIUnknown, bogusObj.Put()), "CoCreateInstance[bogus]");

    MULTI_QI mqiGit{ &kIidIGit, nullptr, E_FAIL };
    ExpectHrOk(CB::InvokeCoCreateInstanceEx(&kClsidStdGit, nullptr, CLSCTX_INPROC_SERVER, nullptr, 1U, &mqiGit), "CoCreateInstanceEx[stdgit_inproc]");
    if (mqiGit.pItf != nullptr)
    {
        mqiGit.pItf->Release();
        mqiGit.pItf = nullptr;
    }
    MULTI_QI mqiBogus{ &kIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(CB::InvokeCoCreateInstanceEx(&kBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, nullptr, 1U, &mqiBogus), "CoCreateInstanceEx[bogus_local]");
    ExpectHrErr(CB::InvokeCoCreateInstanceEx(&kBogusClsid, nullptr, 0U, nullptr, 0U, nullptr), "CoCreateInstanceEx[zero_count]");

    MULTI_QI mqiApp1{ &kIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(CB::InvokeCoCreateInstanceFromApp(&kBogusClsid, nullptr, CLSCTX_INPROC_SERVER, nullptr, 1U, &mqiApp1), "CoCreateInstanceFromApp[inproc_bogus]");
    ExpectHrErr(CB::InvokeCoCreateInstanceFromApp(&kBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, nullptr, 0U, nullptr), "CoCreateInstanceFromApp[local_zero]");

    // CoCreateInstanceFromPackage / CoCreateInstanceExFromPackage / CoGetClassObjectFromPackage
    GUID mutBogus = kBogusClsid;
    wchar_t pkgName[] = L"Cbnt.NonExistent.Pkg_1234567890abc";
    ScopedComPtr pkgOut;
    ExpectHrErr(CB::InvokeCoCreateInstanceFromPackage(&mutBogus, pkgName, nullptr, CLSCTX_INPROC_SERVER, &kIidIUnknown, pkgOut.Put()), "CoCreateInstanceFromPackage[missing]");
    MULTI_QI pkgMqi{ &kIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(CB::InvokeCoCreateInstanceExFromPackage(&mutBogus, pkgName, nullptr, CLSCTX_INPROC_SERVER, 1U, &pkgMqi), "CoCreateInstanceExFromPackage[inproc]");
    ExpectHrErr(CB::InvokeCoCreateInstanceExFromPackage(&mutBogus, pkgName, nullptr, CLSCTX_LOCAL_SERVER, 0U, nullptr), "CoCreateInstanceExFromPackage[zero]");
    ExpectHrErr(CB::InvokeCoGetClassObjectFromPackage(&mutBogus, pkgName, CLSCTX_INPROC_SERVER, &kIidIClassFactory, pkgOut.Put()), "CoGetClassObjectFromPackage[missing]");

    // CoRegisterClassObject + CoGetClassObject live round-trip + distinct REGCLS modes + negative
    LocalTestClassFactory factory;
    std::uint32_t regCookie1 = 0U;
    ExpectHrOk(CB::InvokeCoRegisterClassObject(&kBogusClsid, &factory, CLSCTX_INPROC_SERVER, REGCLS_SINGLEUSE, &regCookie1), "CoRegisterClassObject[singleuse]");
    if (regCookie1 != 0U)
    {
        ExpectHrOk(CB::InvokeCoRevokeClassObject(regCookie1), "CoRevokeClassObject[singleuse]");
    }
    std::uint32_t regCookie2 = 0U;
    ExpectHrOk(CB::InvokeCoRegisterClassObject(&kBogusClsid, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &regCookie2), "CoRegisterClassObject[multiuse]");
    if (regCookie2 != 0U)
    {
        ScopedComPtr registeredCf;
        ExpectHrOk(CB::InvokeCoGetClassObject(&kBogusClsid, CLSCTX_INPROC_SERVER, nullptr, &kIidIClassFactory, registeredCf.Put()), "CoGetClassObject[registered]");
        EXPECT_NE(registeredCf.Get(), nullptr);
        ExpectHrOk(CB::InvokeCoRevokeClassObject(regCookie2), "CoRevokeClassObject[multiuse]");
    }
    ExpectHrErr(CB::InvokeCoRegisterClassObject(nullptr, nullptr, 0U, 0U, nullptr), "CoRegisterClassObject[null]");
    ExpectHrErr(CB::InvokeCoGetClassObject(&kBogusClsid, CLSCTX_INPROC_SERVER, nullptr, &kIidIClassFactory, pkgOut.Put()), "CoGetClassObject[unregistered]");

    // CoGetClassVersion & CoGetInstanceFromFile
    std::uint32_t verMajor = 0U;
    std::uint32_t verMinor = 0U;
    ExpectHrErr(CB::InvokeCoGetClassVersion(nullptr, nullptr, nullptr), "CoGetClassVersion[null]");
    ExpectHrErr(CB::InvokeCoGetClassVersion(&mutBogus, &verMajor, &verMinor), "CoGetClassVersion[bogus]");

    wchar_t missingPath[] = L"C:\\CbntNonExistent\\missing.dat";
    MULTI_QI fileMqi{ &kIidIUnknown, nullptr, E_FAIL };
    ExpectHrErr(CB::InvokeCoGetInstanceFromFile(nullptr, &mutBogus, nullptr, CLSCTX_INPROC_SERVER, STGM_READ, missingPath, 1U, &fileMqi), "CoGetInstanceFromFile[read]");
    ExpectHrErr(CB::InvokeCoGetInstanceFromFile(nullptr, &mutBogus, nullptr, CLSCTX_LOCAL_SERVER, STGM_READWRITE, nullptr, 0U, nullptr), "CoGetInstanceFromFile[null]");

    // CoRegisterPSClsid / CoRegisterConsoleHandles / CoRegisterDeviceCatalog / CoRegisterRacActivationToken
    ExpectHrErr(CB::InvokeCoRegisterPSClsid(nullptr, nullptr), "CoRegisterPSClsid[null]");

    std::uint64_t consoleId = 0ULL;
    ExpectHrErr(CB::InvokeCoRegisterConsoleHandles(nullptr, nullptr, nullptr, nullptr), "CoRegisterConsoleHandles[null]");
    ExpectHrErr(CB::InvokeCoRegisterConsoleHandles(nullptr, nullptr, nullptr, &consoleId), "CoRegisterConsoleHandles[null_handles]");

    void* devCookie = nullptr;
    ExpectHrErr(CB::InvokeCoRegisterDeviceCatalog(L"Cbnt\\NonExistent\\Dev", &devCookie), "CoRegisterDeviceCatalog[missing]");

    std::uint64_t racCookie = 0ULL;
    ExpectHrErr(CB::InvokeCoRegisterRacActivationToken(nullptr, nullptr), "CoRegisterRacActivationToken[null]");
    ExpectHrErr(CB::InvokeCoRegisterRacActivationToken(nullptr, &racCookie), "CoRegisterRacActivationToken[null_tok]");

    // CoAddComDependencyOnPackage / CoUnloadingWOW / HkOleRegisterObject
    ExpectHrErr(CB::InvokeCoAddComDependencyOnPackage(nullptr), "CoAddComDependencyOnPackage[null]");
    ExpectHrErr(CB::InvokeCoAddComDependencyOnPackage(L"Cbnt.NonExistent.Pkg"), "CoAddComDependencyOnPackage[missing]");

    ExpectHrOk(CB::InvokeCoUnloadingWOW(0x37), "CoUnloadingWOW[val1]");
    ExpectHrOk(CB::InvokeCoUnloadingWOW(0x61), "CoUnloadingWOW[val2]");

    ExpectHrErr(CB::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 0), "HkOleRegisterObject[null0]");
    ExpectHrErr(CB::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 1), "HkOleRegisterObject[null1]");
}

TEST(Func_Raii_ComOle, ComBaseCallContextSecurityAndPropVariantRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // Call context, cancel, impersonation, proxy/blanket, service domain, reactivation boundaries (no active incoming RPC call)
    void* callCtx = nullptr;
    ExpectHrErr(CB::InvokeCoGetCallContext(&kIidIUnknown, nullptr), "CoGetCallContext[null_out]");
    ExpectHrErr(CB::InvokeCoGetCallContext(&kIidIUnknown, &callCtx), "CoGetCallContext[no_call]");

    void* cancelObj = nullptr;
    ExpectHrErr(CB::InvokeCoGetCancelObject(0U, &kIidIUnknown, &cancelObj), "CoGetCancelObject[tid0]");
    ExpectHrErr(CB::InvokeCoGetCancelObject(::GetCurrentThreadId(), &kIidIUnknown, &cancelObj), "CoGetCancelObject[self_tid]");

    ExpectHrErr(CB::InvokeCoCancelCall(0x37U, 2U), "CoCancelCall[tid_37]");
    ExpectHrErr(CB::InvokeCoCancelCall(0x61U, 1U), "CoCancelCall[tid_61]");

    ExpectHrOk(CB::InvokeCoSetCancelObject(nullptr), "CoSetCancelObject[clear_null]");
    ExpectHrErr(CB::InvokeCoTestCancel(), "CoTestCancel[no_call]");
    ExpectHrErr(CB::InvokeCoImpersonateClient(), "CoImpersonateClient[no_call]");
    ExpectHrErr(CB::InvokeCoRevertToSelf(), "CoRevertToSelf[no_call]");

    void* proxyCopy = nullptr;
    ExpectHrErr(CB::InvokeCoCopyProxy(nullptr, nullptr), "CoCopyProxy[null_both]");
    ExpectHrErr(CB::InvokeCoCopyProxy(nullptr, &proxyCopy), "CoCopyProxy[null_proxy]");

    std::array<std::uint8_t, 64U> srvInfo{};
    ExpectHrErr(CB::InvokeCoDecodeProxy(0U, 0ULL, srvInfo.data()), "CoDecodeProxy[zero_pid]");
    ExpectHrErr(CB::InvokeCoDecodeProxy(::GetCurrentProcessId(), 0ULL, srvInfo.data()), "CoDecodeProxy[zero_addr]");

    std::uint32_t authnSvc = 0U;
    std::uint32_t authzSvc = 0U;
    std::uint32_t authnLvl = 0U;
    std::uint32_t impLvl = 0U;
    std::uint32_t caps = 0U;
    wchar_t* princName = nullptr;
    void* privs = nullptr;
    ExpectHrErr(CB::InvokeCoQueryClientBlanket(&authnSvc, &authzSvc, &princName, &authnLvl, &impLvl, &privs, &caps), "CoQueryClientBlanket[no_call]");
    ExpectHrErr(CB::InvokeCoQueryProxyBlanket(nullptr, &authnSvc, &authzSvc, &princName, &authnLvl, &impLvl, &privs, &caps), "CoQueryProxyBlanket[null_proxy]");
    ExpectHrErr(CB::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, 0U), "CoSetProxyBlanket[null_proxy]");

    void* svcDomainOut = nullptr;
    ExpectHrErr(CB::InvokeCoPopServiceDomain(nullptr), "CoPopServiceDomain[null]");
    ExpectHrErr(CB::InvokeCoPopServiceDomain(&svcDomainOut), "CoPopServiceDomain[empty_stack]");
    ExpectHrErr(CB::InvokeCoPushServiceDomain(0U), "CoPushServiceDomain[null]");

    std::array<std::uint8_t, 32U> dummyObj{};
    ExpectHrErr(CB::InvokeCoReactivateObject(dummyObj.data(), nullptr), "CoReactivateObject[null_ctx2]");
    ExpectHrErr(CB::InvokeCoReactivateObject(nullptr, nullptr), "CoReactivateObject[null_both]");

    wchar_t emptyMachine[] = L"";
    ExpectHrErr(CB::InvokeCoInvalidateRemoteMachineBindings(nullptr), "CoInvalidateRemoteMachineBindings[null]");
    ExpectValEq(CB::InvokeCoInvalidateRemoteMachineBindings(emptyMachine), 0x80013ULL, "CoInvalidateRemoteMachineBindings[empty_name]");

    ExpectHrOk(CB::InvokeDcomChannelSetHResult(nullptr, nullptr, 0), "DcomChannelSetHResult[null_zero]");

    void* catalogOut = nullptr;
    GUID mutBogusIid = kBogusIid;
    ExpectHrErr(CB::InvokeGetCatalogHelper(&mutBogusIid, &catalogOut), "GetCatalogHelper[bogus_iid]");
    ExpectValEq(CB::InvokeReleaseFuncDescs(0U, 0U), 0ULL, "ReleaseFuncDescs[zero]");

    // PropVariantCopy + FreePropVariantArray + FreePropVariantArrayWorker live RAII round-trip + negative
    PROPVARIANT srcPv{};
    srcPv.vt = VT_UI4;
    srcPv.ulVal = 0x12345678U;
    PROPVARIANT dstPv{};
    ExpectHrOk(CB::InvokePropVariantCopy(&dstPv, &srcPv), "PropVariantCopy[vt_ui4]");
    EXPECT_EQ(dstPv.vt, VT_UI4);
    EXPECT_EQ(dstPv.ulVal, 0x12345678U);
    ExpectHrErr(CB::InvokePropVariantCopy(nullptr, nullptr), "PropVariantCopy[null]");

    std::array<PROPVARIANT, 2U> pvArr{};
    pvArr[0] = dstPv;
    pvArr[1].vt = VT_I4;
    pvArr[1].lVal = -42;
    ExpectHrOk(CB::InvokeFreePropVariantArray(static_cast<std::uint32_t>(pvArr.size()), pvArr.data()), "FreePropVariantArray[live_2]");
    EXPECT_EQ(pvArr[0].vt, VT_EMPTY);
    EXPECT_EQ(pvArr[1].vt, VT_EMPTY);
    ExpectHrErr(CB::InvokeFreePropVariantArray(1U, nullptr), "FreePropVariantArray[null_nonzero]");

    pvArr[0].vt = VT_UI4;
    pvArr[0].ulVal = 7U;
    ExpectHrOk(CB::InvokeFreePropVariantArrayWorker(1U, pvArr.data(), 0), "FreePropVariantArrayWorker[live_1]");
    EXPECT_EQ(pvArr[0].vt, VT_EMPTY);
    ExpectHrErr(CB::InvokeFreePropVariantArrayWorker(1U, nullptr, 1), "FreePropVariantArrayWorker[null_nonzero]");
}

TEST(Func_Raii_ComOle, ComBaseWinRtRoAndInspectStringRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // IsErrorPropagationEnabled / RoCaptureErrorContext / RoSetErrorReportingFlags
    ExpectBoolFalse(CB::InvokeIsErrorPropagationEnabled(), "IsErrorPropagationEnabled[default]");
    ExpectHrErr(CB::InvokeRoCaptureErrorContext(0U), "RoCaptureErrorContext[zero]");

    std::uint32_t origFlags = 0U;
    ASSERT_EQ(CB::InvokeRoGetErrorReportingFlags(&origFlags).value_or(E_FAIL), S_OK);
    ExpectHrOk(CB::InvokeRoSetErrorReportingFlags(origFlags), "RoSetErrorReportingFlags[restore_orig]");
    ExpectHrErr(CB::InvokeRoSetErrorReportingFlags(0xFFFFFFFFU), "RoSetErrorReportingFlags[invalid]");

    // RoGetMatchingRestrictedErrorInfo / RoResolveRestrictedErrorInfoReference
    ScopedComPtr restrictedErr;
    ExpectHrOk(CB::InvokeRoGetMatchingRestrictedErrorInfo(E_FAIL, restrictedErr.Put()), "RoGetMatchingRestrictedErrorInfo[efail]");
    EXPECT_NE(restrictedErr.Get(), nullptr);
    ScopedComPtr restrictedErrBad;
    ExpectHrErr(CB::InvokeRoGetMatchingRestrictedErrorInfo(S_OK, restrictedErrBad.Put()), "RoGetMatchingRestrictedErrorInfo[s_ok]");
    ExpectHrErr(CB::InvokeRoResolveRestrictedErrorInfoReference(L"CbntInvalidRef", restrictedErrBad.Put()), "RoResolveRestrictedErrorInfoReference[invalid]");

    // RoGetAgileReference: positive with live IStream + options matrix (DEFAULT vs DELAYEDMARSHAL) + invalid
    ScopedComPtr liveStm;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, TRUE, liveStm.Put()).value_or(E_FAIL), S_OK);
    ScopedComPtr agileRef0;
    ExpectHrOk(CB::InvokeRoGetAgileReference(0, &kIidIStream, liveStm.Get(), agileRef0.Put()), "RoGetAgileReference[default]");
    EXPECT_NE(agileRef0.Get(), nullptr);
    ScopedComPtr agileRef1;
    ExpectHrOk(CB::InvokeRoGetAgileReference(1, &kIidIStream, liveStm.Get(), agileRef1.Put()), "RoGetAgileReference[delayed]");
    EXPECT_NE(agileRef1.Get(), nullptr);
    ScopedComPtr agileBad;
    ExpectHrErr(CB::InvokeRoGetAgileReference(-1, &kIidIStream, liveStm.Get(), agileBad.Put()), "RoGetAgileReference[invalid_opt]");

    // RoGetActivatableClassRegistration / RoGetServerActivatableClasses / DllGetActivationFactory
    ScopedHString bogusClassId(L"Cbnt.NonExistent.WinRtClass");
    ASSERT_TRUE(bogusClassId.Valid());
    void* actReg = nullptr;
    ExpectHrErr(CB::InvokeRoGetActivatableClassRegistration(nullptr, &actReg), "RoGetActivatableClassRegistration[null]");
    ExpectHrErr(CB::InvokeRoGetActivatableClassRegistration(bogusClassId.Get(), &actReg), "RoGetActivatableClassRegistration[missing]");

    void* srvClasses = nullptr;
    std::uint32_t srvCount = 0U;
    ExpectHrErr(CB::InvokeRoGetServerActivatableClasses(nullptr, &srvClasses, &srvCount), "RoGetServerActivatableClasses[null]");
    srvCount = 16U;
    ExpectHrErr(CB::InvokeRoGetServerActivatableClasses(bogusClassId.Get(), &srvClasses, &srvCount), "RoGetServerActivatableClasses[missing]");

    void* dllFactory = nullptr;
    ExpectHrErr(CB::InvokeDllGetActivationFactory(std::bit_cast<std::uint32_t*>(bogusClassId.Get()), &dllFactory), "DllGetActivationFactory[missing]");
    ExpectHrErr(CB::InvokeDllGetActivationFactory(nullptr, &dllFactory), "DllGetActivationFactory[null]");

    // RoRegisterActivationFactories / RoRevokeActivationFactories
    void* regCookie = nullptr;
    ExpectHrErr(CB::InvokeRoRegisterActivationFactories(nullptr, nullptr, 0U, &regCookie), "RoRegisterActivationFactories[null]");
    ExpectVoidOk(CB::InvokeRoRevokeActivationFactories(nullptr), "RoRevokeActivationFactories[null]");

    // RoGetParameterizedTypeInstanceIID / RoParameterizedTypeExtraGetTypeSignature / RoFreeParameterizedTypeExtra
    // combase!RoGetParameterizedTypeInstanceIID dereferences metaDataLocator->Locate (vtable slot 0) whenever count > 0.
    struct LocalMetaDataLocatorVtbl
    {
        std::int32_t(__stdcall* Locate)(void*, const wchar_t*, void*);
    };
    struct LocalMetaDataLocator
    {
        const LocalMetaDataLocatorVtbl* pVtbl;
        static std::int32_t __stdcall Locate(void*, const wchar_t*, void*) noexcept
        {
            return static_cast<std::int32_t>(0x8000000FU); // RO_E_METADATA_NAME_NOT_FOUND
        }
    };
    static constexpr LocalMetaDataLocatorVtbl kMetaLocatorVtbl{ &LocalMetaDataLocator::Locate };
    LocalMetaDataLocator metaLocator{ &kMetaLocatorVtbl };
    GUID paramIid{};
    void* paramExtra = nullptr;
    const wchar_t* elemNames[1]{ L"Windows.Foundation.IReference`1" };
    ExpectHrErr(CB::InvokeRoGetParameterizedTypeInstanceIID(0U, elemNames, nullptr, &paramIid, &paramExtra), "RoGetParameterizedTypeInstanceIID[count0]");
    ExpectHrErr(CB::InvokeRoGetParameterizedTypeInstanceIID(1U, elemNames, &metaLocator, &paramIid, &paramExtra), "RoGetParameterizedTypeInstanceIID[not_found_locator]");

    std::array<std::uintptr_t, 8U> fakeExtra{};
    ExpectPtrNull(CB::InvokeRoParameterizedTypeExtraGetTypeSignature(fakeExtra.data()), "RoParameterizedTypeExtraGetTypeSignature[zero_extra]");
    ExpectVoidOk(CB::InvokeRoFreeParameterizedTypeExtra(nullptr), "RoFreeParameterizedTypeExtra[null]");

    // WindowsInspectString / WindowsInspectString2: live local HSTRING inspection + empty + invalid machine
    ScopedHString inspectHs(L"CbntInspectLive");
    ASSERT_TRUE(inspectHs.Valid());

    std::uint32_t inspLen1 = 0U;
    std::uintptr_t inspAddr1 = 0U;
    ExpectHrOk(
        CB::InvokeWindowsInspectString(
            std::bit_cast<std::uintptr_t>(inspectHs.Get()),
            kCurrentMachine,
            std::bit_cast<void*>(&LocalInspectCallbacks::ReadLocalPtr),
            nullptr,
            &inspLen1,
            &inspAddr1),
        "WindowsInspectString[live]");
    EXPECT_EQ(inspLen1, 15U);
    EXPECT_NE(inspAddr1, 0U);
    ExpectHrErr(CB::InvokeWindowsInspectString(1U, 1U, nullptr, nullptr, &inspLen1, &inspAddr1), "WindowsInspectString[invalid_machine]");

    std::uint32_t inspLen2 = 0U;
    std::uint64_t inspAddr2 = 0ULL;
    ExpectHrOk(
        CB::InvokeWindowsInspectString2(
            static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(inspectHs.Get())),
            kCurrentMachine,
            std::bit_cast<void*>(&LocalInspectCallbacks::ReadLocalU64),
            nullptr,
            &inspLen2,
            &inspAddr2),
        "WindowsInspectString2[live]");
    EXPECT_EQ(inspLen2, 15U);
    EXPECT_NE(inspAddr2, 0ULL);
    ExpectHrErr(CB::InvokeWindowsInspectString2(1ULL, 1U, nullptr, nullptr, &inspLen2, &inspAddr2), "WindowsInspectString2[invalid_machine]");
}

TEST(Func_Raii_ComOle, ComBaseStubBufferAndInternalBoundariesRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // CStdStubBuffer* / CStdAsyncStubBuffer* on zero-initialized aligned stub layouts
    std::array<std::uintptr_t, 32U> stubBuf{};
    void* qiOut = nullptr;
    ExpectValEq(CB::InvokeCStdStubBuffer_AddRef(stubBuf.data()), 1ULL, "CStdStubBuffer_AddRef[ref1]");
    ExpectHrErr(CB::InvokeCStdStubBuffer_QueryInterface(stubBuf.data(), &kBogusIid, &qiOut), "CStdStubBuffer_QueryInterface[nointerface]");
    ExpectHrErr(CB::InvokeCStdStubBuffer_DebugServerQueryInterface(stubBuf.data(), &qiOut), "CStdStubBuffer_DebugServerQueryInterface[not_connected]");
    ExpectVoidOk(CB::InvokeCStdStubBuffer_DebugServerRelease(nullptr, nullptr), "CStdStubBuffer_DebugServerRelease[null]");

    std::array<std::uintptr_t, 32U> stubBuf2{};
    ExpectHrErr(CB::InvokeCStdStubBuffer2_QueryInterface(stubBuf2.data(), &kBogusIid, &qiOut), "CStdStubBuffer2_QueryInterface[nointerface]");

    std::array<std::uintptr_t, 32U> asyncStubBuf{};
    ExpectValEq(CB::InvokeCStdAsyncStubBuffer_AddRef(asyncStubBuf.data()), 1ULL, "CStdAsyncStubBuffer_AddRef[ref1]");
    ExpectHrErr(CB::InvokeCStdAsyncStubBuffer_QueryInterface(asyncStubBuf.data(), &kBogusIid, &qiOut), "CStdAsyncStubBuffer_QueryInterface[nointerface]");

    // Internal* exports (calibrated non-crashing boundaries on x64 and Win32)
    std::array<std::uint8_t, 256U> ddeInfo{};
    ExpectBoolFalse(CB::InvokeInternalCCGetClassInformationForDde(&kBogusClsid, ddeInfo.data()), "InternalCCGetClassInformationForDde[missing]");

    std::array<std::uint8_t, 64U> cmlBuf{};
    std::uint32_t cmlStatus = 0U;
    ExpectHrErr(CB::InvokeInternalCMLSendReceive(0U, cmlBuf.data(), &cmlStatus, cmlBuf.data()), "InternalCMLSendReceive[flags0]");
    ExpectHrErr(CB::InvokeInternalCMLSendReceive(1U, cmlBuf.data(), &cmlStatus, cmlBuf.data()), "InternalCMLSendReceive[flags1]");

    // InternalCStdIdentityUpdateFlags writes m_dwFlags at +0x15c (x64) / +0xd4 (Win32); size buffer well past both offsets.
    std::array<std::uintptr_t, 128U> fakeStdId{};
    const auto pmLive = CB::InvokeInternalCStdIdentityGetIProxyManager(fakeStdId.data());
    ASSERT_TRUE(pmLive.has_value());
    EXPECT_EQ(*pmLive, fakeStdId.data());
    ExpectPtrNull(CB::InvokeInternalCStdIdentityGetIProxyManager(nullptr), "InternalCStdIdentityGetIProxyManager[null]");

    ExpectValEq(CB::InvokeInternalCStdIdentityUpdateFlags(fakeStdId.data(), 1U), 1ULL, "InternalCStdIdentityUpdateFlags[flag1]");
    ExpectValEq(CB::InvokeInternalCStdIdentityUpdateFlags(fakeStdId.data(), 2U), 3ULL, "InternalCStdIdentityUpdateFlags[flag2]");

    std::int32_t isAppContainer = -1;
    ExpectHrErr(CB::InvokeInternalCallerIsAppContainer(&isAppContainer), "InternalCallerIsAppContainer[no_call_1]");
    std::int32_t isAppContainer2 = -1;
    ExpectHrErr(CB::InvokeInternalCallerIsAppContainer(&isAppContainer2), "InternalCallerIsAppContainer[no_call_2]");

    ExpectHrErr(CB::InvokeInternalCanMakeOutCall(1), "InternalCanMakeOutCall[1]");
    ExpectHrOk(CB::InvokeInternalCanMakeOutCall2(1), "InternalCanMakeOutCall2[1]");
    ExpectBoolFalse(CB::InvokeInternalCoIsSurrogateProcess(), "InternalCoIsSurrogateProcess[false]");
    ExpectHrErr(CB::InvokeInternalCoUnregisterDisconnectCallback(nullptr), "InternalCoUnregisterDisconnectCallback[null]");

    std::array<std::uint8_t, 256U> objRefBuf{};
    std::int32_t completeOut = 0;
    ExpectHrErr(CB::InvokeInternalCompleteObjRef(objRefBuf.data(), objRefBuf.data(), &kIidIUnknown, &completeOut), "InternalCompleteObjRef[buf1]");
    ExpectHrErr(CB::InvokeInternalCompleteObjRef(nullptr, nullptr, nullptr, &completeOut), "InternalCompleteObjRef[null]");

    void* idHandlerOut = nullptr;
    GUID mutBogusIid = kBogusIid;
    ExpectHrErr(CB::InvokeInternalCreateIdentityHandler(fakeStdId.data(), &mutBogusIid, &idHandlerOut), "InternalCreateIdentityHandler[nointerface]");

    std::array<std::uint8_t, 256U> oxidIn{};
    std::array<std::uint8_t, 256U> oxidOut{};
    ExpectHrErr(CB::InvokeInternalFillLocalOXIDInfo(oxidIn.data(), oxidOut.data()), "InternalFillLocalOXIDInfo[buf]");
    ExpectHrErr(CB::InvokeInternalFillLocalOXIDInfo(nullptr, nullptr), "InternalFillLocalOXIDInfo[null]");

    ExpectVoidOk(CB::InvokeInternalFreeObjRef(nullptr), "InternalFreeObjRef[null]");

    Fix::ScopedMessageWindow msgWnd(L"CbntComBasePropWnd");
    ASSERT_TRUE(msgWnd.Valid());
    void* propOut1 = nullptr;
    std::int32_t propLocal = 0;
    ExpectHrErr(CB::InvokeInternalGetWindowPropInterface(nullptr, 0U, 0, nullptr, nullptr), "InternalGetWindowPropInterface[null]");
    ExpectHrErr(CB::InvokeInternalGetWindowPropInterface(msgWnd.Get(), 16U, 0, &mutBogusIid, &propOut1), "InternalGetWindowPropInterface[missing]");
    ExpectHrErr(CB::InvokeInternalGetWindowPropInterface2(msgWnd.Get(), 0U, 0, &kBogusIid, &propOut1, &propLocal), "InternalGetWindowPropInterface2[cookie0]");
    ExpectHrErr(CB::InvokeInternalGetWindowPropInterface2(msgWnd.Get(), 1U, 0, &kBogusIid, &propOut1, &propLocal), "InternalGetWindowPropInterface2[cookie1]");

    std::uint64_t regPropCookie = 0ULL;
    ExpectHrErr(CB::InvokeInternalRegisterWindowPropInterface(nullptr, nullptr, nullptr, 0, nullptr), "InternalRegisterWindowPropInterface[null]");
    ExpectHrErr(CB::InvokeInternalRegisterWindowPropInterface(msgWnd.Get(), objRefBuf.data(), &kIidIUnknown, 0, &regPropCookie), "InternalRegisterWindowPropInterface[not_supported]");

    std::uint32_t revOut1 = 0U;
    std::uint32_t revOut2 = 0U;
    ExpectHrErr(CB::InvokeInternalRevokeWindowPropInterface(msgWnd.Get(), 0x41U, &mutBogusIid, &revOut1, &revOut2), "InternalRevokeWindowPropInterface[cookieA]");
    ExpectHrErr(CB::InvokeInternalRevokeWindowPropInterface(msgWnd.Get(), 0x42U, &mutBogusIid, &revOut1, &revOut2), "InternalRevokeWindowPropInterface[cookieB]");

    // InternalIrot* exports
    void* irotList = nullptr;
    ExpectHrErr(CB::InvokeInternalIrotEnumRunning(&irotList), "InternalIrotEnumRunning[notimpl]");
    ExpectHrErr(CB::InvokeInternalIrotEnumRunning2(nullptr, 0), "InternalIrotEnumRunning2[null]");

    std::array<std::uint8_t, 64U> mnkBuf{};
    std::array<std::uint8_t, 64U> scmKey{};
    void* irotObjOut = nullptr;
    std::int32_t irotAppOut = 0;
    std::uint32_t irotPidOut = 0U;
    ExpectHrErr(CB::InvokeInternalIrotGetObject(0U, mnkBuf.data(), scmKey.data(), &irotObjOut, &irotAppOut), "InternalIrotGetObject[f0]");
    ExpectHrErr(CB::InvokeInternalIrotGetObject(1U, mnkBuf.data(), scmKey.data(), &irotObjOut, &irotAppOut), "InternalIrotGetObject[f1]");
    ExpectHrErr(CB::InvokeInternalIrotGetObject2(0U, mnkBuf.data(), scmKey.data(), &irotObjOut, &irotAppOut, 0), "InternalIrotGetObject2[f0]");
    ExpectHrErr(CB::InvokeInternalIrotGetObject2(1U, mnkBuf.data(), scmKey.data(), &irotObjOut, &irotAppOut, 1), "InternalIrotGetObject2[f1]");
    ExpectHrErr(CB::InvokeInternalIrotGetObject3(nullptr, mnkBuf.data(), scmKey.data(), &irotObjOut, &irotAppOut, &irotPidOut, 0), "InternalIrotGetObject3[missing]");

    FILETIME irotFt{};
    ExpectHrErr(CB::InvokeInternalIrotGetTimeOfLastChange(mnkBuf.data(), &irotFt), "InternalIrotGetTimeOfLastChange[buf]");
    ExpectHrErr(CB::InvokeInternalIrotGetTimeOfLastChange(nullptr, nullptr), "InternalIrotGetTimeOfLastChange[null]");
    ExpectHrErr(CB::InvokeInternalIrotGetTimeOfLastChange2(mnkBuf.data(), &irotFt, 0U), "InternalIrotGetTimeOfLastChange2[untrusted]");
    ExpectHrErr(CB::InvokeInternalIrotGetTimeOfLastChange2(mnkBuf.data(), &irotFt, 1U), "InternalIrotGetTimeOfLastChange2[trusted]");

    ExpectHrErr(CB::InvokeInternalIrotIsRunning(mnkBuf.data()), "InternalIrotIsRunning[buf]");
    ExpectHrErr(CB::InvokeInternalIrotIsRunning(nullptr), "InternalIrotIsRunning[null]");
    ExpectHrIn(CB::InvokeInternalIrotIsRunning2(mnkBuf.data(), 0), { S_FALSE }, "InternalIrotIsRunning2[untrusted]");
    ExpectHrIn(CB::InvokeInternalIrotIsRunning2(mnkBuf.data(), 1), { S_FALSE }, "InternalIrotIsRunning2[trusted]");

    ExpectHrErr(CB::InvokeInternalIrotNoteChangeTime(scmKey.data(), &irotFt), "InternalIrotNoteChangeTime[zero_key]");
    ExpectHrErr(CB::InvokeInternalIrotNoteChangeTime(nullptr, nullptr), "InternalIrotNoteChangeTime[null]");

    ExpectHrErr(CB::InvokeInternalIrotRegister(nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr), "InternalIrotRegister[null0]");
    ExpectHrErr(CB::InvokeInternalIrotRegister(nullptr, nullptr, nullptr, nullptr, 1U, 1U, nullptr), "InternalIrotRegister[null1]");

    void* revObj = nullptr;
    void* revName = nullptr;
    std::int32_t revApp = 0;
    ExpectHrErr(CB::InvokeInternalIrotRevoke(nullptr, nullptr, nullptr, nullptr), "InternalIrotRevoke[null_all]");
    ExpectHrErr(CB::InvokeInternalIrotRevoke(nullptr, &revObj, &revName, &revApp), "InternalIrotRevoke[null_key]");

    // InternalMarshalObjRef / InternalReleaseMarshalObjRef / InternalUnmarshalObjRef / InternalStubInvoke
    ExpectHrErr(CB::InvokeInternalMarshalObjRef(objRefBuf.data(), &kIidIUnknown, objRefBuf.data(), 0U, 0U, objRefBuf.data()), "InternalMarshalObjRef[flags0]");
    ExpectHrErr(CB::InvokeInternalMarshalObjRef(objRefBuf.data(), &kIidIUnknown, objRefBuf.data(), 1U, 1U, objRefBuf.data()), "InternalMarshalObjRef[flags1]");
    ExpectHrErr(CB::InvokeInternalReleaseMarshalObjRef(nullptr), "InternalReleaseMarshalObjRef[null]");

    void* unmOut = nullptr;
    ExpectHrErr(CB::InvokeInternalUnmarshalObjRef(objRefBuf.data(), &unmOut, 0), "InternalUnmarshalObjRef[v0]");
    ExpectHrErr(CB::InvokeInternalUnmarshalObjRef(objRefBuf.data(), &unmOut, 1), "InternalUnmarshalObjRef[v1]");

    std::uint32_t stubFault = 0U;
    ExpectHrErr(CB::InvokeInternalStubInvoke(objRefBuf.data(), fakeStdId.data(), stubBuf.data(), cmlBuf.data(), objRefBuf.data(), &stubFault), "InternalStubInvoke[out_fault]");
    ExpectHrErr(CB::InvokeInternalStubInvoke(objRefBuf.data(), fakeStdId.data(), stubBuf.data(), cmlBuf.data(), objRefBuf.data(), nullptr), "InternalStubInvoke[null_fault]");

    // InternalOle1ClassFromCLSID2 & InternalRegOpenClassKey
    GUID mutBogusClsid = kBogusClsid;
    std::array<wchar_t, 64U> ole1Buf{};
    ExpectValEq(CB::InvokeInternalOle1ClassFromCLSID2(&mutBogusClsid, ole1Buf.data(), 0), 0ULL, "InternalOle1ClassFromCLSID2[zero_cap]");
    ExpectValEq(CB::InvokeInternalOle1ClassFromCLSID2(&mutBogusClsid, ole1Buf.data(), static_cast<std::int32_t>(ole1Buf.size())), 0ULL, "InternalOle1ClassFromCLSID2[buf64]");

    void* clsKeyOut = nullptr;
    ExpectHrErr(CB::InvokeInternalRegOpenClassKey(&mutBogusClsid, KEY_READ, &clsKeyOut), "InternalRegOpenClassKey[read]");
    ExpectHrErr(CB::InvokeInternalRegOpenClassKey(&mutBogusClsid, KEY_QUERY_VALUE, &clsKeyOut), "InternalRegOpenClassKey[query]");
}

TEST(Func_Raii_ComOle, ComBaseWdtpMarshalAndX64OrdinalsRaii)
{
    ScopedComSta sta;
    ASSERT_TRUE(sta.Active());

    // WdtpInterfacePointer_User* (32/64 shared exports)
    ExpectVoidOk(CB::InvokeWdtpInterfacePointer_UserFree(nullptr), "WdtpInterfacePointer_UserFree[null]");
    ExpectPtrNull(CB::InvokeWdtpInterfacePointer_UserMarshal(nullptr, 0U, nullptr, nullptr, nullptr), "WdtpInterfacePointer_UserMarshal[null]");
    ExpectValEq(CB::InvokeWdtpInterfacePointer_UserSize(0U, 0U, 0U, nullptr, nullptr), 0ULL, "WdtpInterfacePointer_UserSize[null]");

#if defined(_M_X64)
    // WdtpInterfacePointer_User*64 (x64-only exports)
    ExpectVoidOk(CB::InvokeWdtpInterfacePointer_UserFree64(nullptr), "WdtpInterfacePointer_UserFree64[null]");
    {
        struct LocalMockUnk64 final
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
            virtual ~LocalMockUnk64() = default;
        } mockUnk;
        ExpectVoidOk(CB::InvokeWdtpInterfacePointer_UserFree64(&mockUnk), "WdtpInterfacePointer_UserFree64[live_release]");
        EXPECT_EQ(mockUnk.releases, 1U);
    }

    ExpectPtrNull(CB::InvokeWdtpInterfacePointer_UserMarshal64(nullptr, 0U, nullptr, nullptr, nullptr), "WdtpInterfacePointer_UserMarshal64[null]");
    {
        std::uint32_t mFlags = 3U;
        std::array<std::uint8_t, 64U> wire{};
        const auto rWm = CB::InvokeWdtpInterfacePointer_UserMarshal64(&mFlags, 3U, wire.data(), nullptr, &kIidIUnknown);
        ASSERT_TRUE(rWm.has_value());
        EXPECT_EQ(*rWm, wire.data());
    }

    ExpectValEq(CB::InvokeWdtpInterfacePointer_UserSize64(nullptr, 0U, 0U, nullptr, nullptr), 0ULL, "WdtpInterfacePointer_UserSize64[null]");
    {
        std::uint32_t mFlags = 3U;
        ExpectValEq(CB::InvokeWdtpInterfacePointer_UserSize64(&mFlags, 3U, 16U, nullptr, &kIidIUnknown), 16ULL, "WdtpInterfacePointer_UserSize64[null_unk_off16]");
    }

    // Shifted x64-only combase ordinals (must NOT execute on SysWOW64)
    std::uint32_t strRefCount = 0U;
    ExpectHrErr(CB::InvokeOrdinal_63(0U, &strRefCount), "Ordinal_63[null_hs_1]");
    std::uint32_t strRefCount2 = 1U;
    ExpectHrErr(CB::InvokeOrdinal_63(0U, &strRefCount2), "Ordinal_63[null_hs_2]");

    std::uint32_t strCount1 = 0U;
    std::uint32_t strCount2 = 0U;
    ExpectValEq(CB::InvokeOrdinal_64(&strCount1), 0ULL, "Ordinal_64[stub1]");
    ExpectValEq(CB::InvokeOrdinal_64(&strCount2), 0ULL, "Ordinal_64[stub2]");

    ScopedHString extHs(L"Cbnt.FakeContract");
    void* extRegOut = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_65(nullptr, nullptr, nullptr, &extRegOut), "Ordinal_65[null]");
    ExpectHrErr(CB::InvokeOrdinal_65(extHs.Get(), extHs.Get(), extHs.Get(), &extRegOut), "Ordinal_65[fake]");

    std::uint32_t sharedSvcId1 = 0U;
    std::uint32_t sharedSvcId2 = 0U;
    ExpectHrOk(CB::InvokeOrdinal_66(&sharedSvcId1), "Ordinal_66[query1]");
    ExpectHrOk(CB::InvokeOrdinal_66(&sharedSvcId2), "Ordinal_66[query2]");

    ExpectValEq(CB::InvokeOrdinal_67(0x37U), 0xFFFFFFFFULL, "Ordinal_67[missing_37]");
    ExpectValEq(CB::InvokeOrdinal_67(0x61U), 0xFFFFFFFFULL, "Ordinal_67[missing_61]");

    ExpectHrErr(CB::InvokeOrdinal_79(nullptr, nullptr, &extRegOut), "Ordinal_79[null]");
    ExpectHrErr(CB::InvokeOrdinal_79(extHs.Get(), extHs.Get(), &extRegOut), "Ordinal_79[fake]");

    std::int32_t designMode1 = -1;
    std::int32_t designMode2 = -1;
    ExpectHrOk(CB::InvokeOrdinal_90(&designMode1), "Ordinal_90[query1]");
    ExpectHrOk(CB::InvokeOrdinal_90(&designMode2), "Ordinal_90[query2]");

    ExpectBoolFalse(CB::InvokeOrdinal_133(0), "Ordinal_133[prio0]");
    ExpectBoolFalse(CB::InvokeOrdinal_133(1), "Ordinal_133[prio1]");

    void* pkgInst = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_135(nullptr, nullptr, &pkgInst), "Ordinal_135[null]");

    std::array<std::uint8_t, 64U> rundownBuf1{};
    std::array<std::uint8_t, 64U> rundownBuf2{};
    ExpectVoidOk(CB::InvokeOrdinal_138(rundownBuf1.data()), "Ordinal_138[buf1]");
    ExpectVoidOk(CB::InvokeOrdinal_138(rundownBuf2.data()), "Ordinal_138[buf2]");

    ExpectHrErr(CB::InvokeOrdinal_140(nullptr, nullptr), "Ordinal_140[null]");
    ExpectHrErr(CB::InvokeOrdinal_140(rundownBuf1.data(), rundownBuf2.data()), "Ordinal_140[invalid]");

    ExpectHrErr(CB::InvokeOrdinal_147(nullptr, 0ULL, &pkgInst), "Ordinal_147[null]");
    ExpectHrErr(CB::InvokeOrdinal_148(nullptr, 0ULL, &kIidIUnknown, &pkgInst), "Ordinal_148[null]");

    void* storeCtx = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_153(0x41, INVALID_HANDLE_VALUE, 0U, &kBogusIid, &storeCtx), "Ordinal_153[flags0]");
    ExpectHrErr(CB::InvokeOrdinal_153(0x41, INVALID_HANDLE_VALUE, 1U, &kBogusIid, &storeCtx), "Ordinal_153[flags1]");

    void* asUserOut = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_154(&kBogusClsid, nullptr, CLSCTX_INPROC_SERVER, 0ULL, &kIidIUnknown, &asUserOut), "Ordinal_154[inproc]");
    ExpectHrErr(CB::InvokeOrdinal_154(&kBogusClsid, nullptr, CLSCTX_LOCAL_SERVER, 1ULL, &kIidIUnknown, &asUserOut), "Ordinal_154[local]");

    std::int32_t designV2_1 = -1;
    std::int32_t designV2_2 = -1;
    ExpectHrOk(CB::InvokeOrdinal_157(&designV2_1), "Ordinal_157[query1]");
    ExpectHrOk(CB::InvokeOrdinal_157(&designV2_2), "Ordinal_157[query2]");

    ExpectHrErr(CB::InvokeOrdinal_159(nullptr, nullptr, 0U, 0U, &extRegOut), "Ordinal_159[flags0]");
    ExpectHrErr(CB::InvokeOrdinal_159(nullptr, nullptr, 1U, 1U, &extRegOut), "Ordinal_159[flags1]");

    ExpectHrErr(CB::InvokeOrdinal_160(&extRegOut), "Ordinal_160[unregistered_1]");
    void* extRegOut2 = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_160(&extRegOut2), "Ordinal_160[unregistered_2]");

    std::uint32_t impOut = 0U;
    ExpectHrOk(CB::InvokeOrdinal_168(nullptr, &impOut), "Ordinal_168[null_obj]");

    std::uint32_t reqSize1 = 0U;
    std::uint64_t reqData1 = 0ULL;
    ExpectHrOk(CB::InvokeOrdinal_173(&reqSize1, &reqData1), "Ordinal_173[query1]");
    std::uint32_t reqSize2 = 0U;
    std::uint64_t reqData2 = 0ULL;
    ExpectHrOk(CB::InvokeOrdinal_173(&reqSize2, &reqData2), "Ordinal_173[query2]");

    std::uint32_t respSize1 = 0U;
    std::uint64_t respData1 = 0ULL;
    ExpectHrOk(CB::InvokeOrdinal_175(&respSize1, &respData1), "Ordinal_175[query1]");
    std::uint32_t respSize2 = 0U;
    std::uint64_t respData2 = 0ULL;
    ExpectHrOk(CB::InvokeOrdinal_175(&respSize2, &respData2), "Ordinal_175[query2]");

    std::array<std::uint8_t, 64U> marshBuf1{};
    std::array<std::uint8_t, 64U> marshBuf2{};
    ExpectValEq(CB::InvokeOrdinal_180(marshBuf1.data()), 0ULL, "Ordinal_180[query1]");
    ExpectValEq(CB::InvokeOrdinal_180(marshBuf2.data()), 0ULL, "Ordinal_180[query2]");

    ExpectValEq(CB::InvokeOrdinal_181(marshBuf1.data()), 1ULL, "Ordinal_181[query1]");
    ExpectValEq(CB::InvokeOrdinal_181(marshBuf2.data()), 1ULL, "Ordinal_181[query2]");

    std::uint32_t locOut = 0U;
    ExpectHrOk(CB::InvokeOrdinal_184(nullptr, &locOut), "Ordinal_184[null_obj]");

    // ComBase user-marshal size ordinals (185, 189, 193, 197, 201, 221)
    std::array<std::uint8_t, 64U> umFlagsBytes{};
    void* nullHandle = nullptr;
    ExpectValEq(CB::InvokeOrdinal_185(umFlagsBytes.data(), 0U, &nullHandle), 8ULL, "Ordinal_185[off0]");
    ExpectValEq(CB::InvokeOrdinal_185(umFlagsBytes.data(), 16U, &nullHandle), 24ULL, "Ordinal_185[off16]");

    ExpectValEq(CB::InvokeOrdinal_189(umFlagsBytes.data(), 0U, &nullHandle), 8ULL, "Ordinal_189[off0]");
    ExpectValEq(CB::InvokeOrdinal_189(nullptr, 0U, nullptr), 0ULL, "Ordinal_189[null]");

    ExpectValEq(CB::InvokeOrdinal_193(umFlagsBytes.data(), 0U, &nullHandle), 8ULL, "Ordinal_193[off0]");
    ExpectValEq(CB::InvokeOrdinal_193(umFlagsBytes.data(), 16U, &nullHandle), 24ULL, "Ordinal_193[off16]");

    std::uint32_t snbFlags = 0U;
    wchar_t** nullSnb = nullptr;
    ExpectValEq(CB::InvokeOrdinal_197(&snbFlags, 1U, &nullSnb), 16ULL, "Ordinal_197[off1]");
    ExpectValEq(CB::InvokeOrdinal_197(nullptr, 0U, nullptr), 0ULL, "Ordinal_197[null]");

    std::uint32_t stgFlags = 0U;
    STGMEDIUM emptyStg{};
    ExpectValEq(CB::InvokeOrdinal_201(&stgFlags, 0U, &emptyStg), 8ULL, "Ordinal_201[off0]");
    ExpectValEq(CB::InvokeOrdinal_201(&stgFlags, 16U, &emptyStg), 24ULL, "Ordinal_201[off16]");

    ExpectValEq(CB::InvokeOrdinal_221(&stgFlags, 0U, &emptyStg), 16ULL, "Ordinal_221[off0]");
    ExpectValEq(CB::InvokeOrdinal_221(&stgFlags, 256U, &emptyStg), 272ULL, "Ordinal_221[off256]");

    GUID mutClsid = kBogusClsid;
    GUID treatOut{};
    ExpectHrIn(CB::InvokeOrdinal_226(&mutClsid, 0, &treatOut), { S_FALSE }, "Ordinal_226[missing]");

    wchar_t pkgImplBuf[] = L"Cbnt.NonExistent.Pkg";
    void* pkgClsOut = nullptr;
    ExpectHrErr(CB::InvokeOrdinal_227(pkgImplBuf, &mutClsid, 0U, nullptr, &mutClsid, &pkgClsOut), "Ordinal_227[flags0]");
    ExpectHrErr(CB::InvokeOrdinal_227(pkgImplBuf, &mutClsid, 1U, nullptr, &mutClsid, &pkgClsOut), "Ordinal_227[flags1]");
#else
    {
        const auto mFree = CB::ResolveWdtpInterfacePointer_UserFree64();
        ASSERT_FALSE(mFree.has_value());
        EXPECT_EQ(mFree.error().code, CbNt::LoadErrorCode::ExportNotFound);
        const auto mMarsh = CB::ResolveWdtpInterfacePointer_UserMarshal64();
        ASSERT_FALSE(mMarsh.has_value());
        EXPECT_EQ(mMarsh.error().code, CbNt::LoadErrorCode::ExportNotFound);
        const auto mSize = CB::ResolveWdtpInterfacePointer_UserSize64();
        ASSERT_FALSE(mSize.has_value());
        EXPECT_EQ(mSize.error().code, CbNt::LoadErrorCode::ExportNotFound);
        // SysWOW64\combase.dll omits 56 *64 NDR64 exports, shifting Ordinal 221 to named 2-arg __stdcall CoCopyProxy
        // (incompatible with x64 unnamed 3-arg STGMEDIUM_UserSize64); verify presence only and do not invoke via x64 ABI.
        const auto mOrd221 = CB::ResolveOrdinal_221();
        EXPECT_TRUE(mOrd221.has_value());
    }
#endif
}
