/// @file Func_Cap3_DualMode_Layers.cpp
/// @brief 2nd-mode boundary and idempotence verification for all 124 non-arena 1-call layer exports.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/AdvApi32Exports.h"
#include "Layers/ComBaseExports.h"
#include "Layers/Crypt32Exports.h"
#include "Layers/DbgHelpExports.h"
#include "Layers/DnsApiExports.h"
#include "Layers/Gdi32FullExports.h"
#include "Layers/Kernel32Exports.h"
#include "Layers/KernelBaseExports.h"
#include "Layers/NCryptExports.h"
#include "Layers/Ole32Exports.h"
#include "Layers/RpcRt4Exports.h"
#include "Layers/SecHostExports.h"
#include "Layers/Shell32Exports.h"
#include "Layers/ShlwApiExports.h"
#include "Layers/User32Exports.h"
#include "Layers/WinHttpExports.h"
#include "Layers/Ws2_32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstdint>
#include <thread>

namespace
{
namespace ADV = CbNt::Layers::AdvApi32;
namespace CB = CbNt::Layers::ComBase;
namespace C32 = CbNt::Layers::Crypt32;
namespace DBG = CbNt::Layers::DbgHelp;
namespace DNS = CbNt::Layers::DnsApi;
namespace GDI = CbNt::Layers::Gdi32Full;
namespace K32 = CbNt::Layers::Kernel32;
namespace KB = CbNt::Layers::KernelBase;
namespace NC = CbNt::Layers::NCrypt;
namespace OLE = CbNt::Layers::Ole32;
namespace RPC = CbNt::Layers::RpcRt4;
namespace SEC = CbNt::Layers::SecHost;
namespace S32 = CbNt::Layers::Shell32;
namespace SLW = CbNt::Layers::ShlwApi;
namespace U32 = CbNt::Layers::User32;
namespace WH = CbNt::Layers::WinHttp;
namespace WS2 = CbNt::Layers::Ws2_32;
using namespace CbNt::Testing;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_DualMode_Layers, KernelBaseAndKernel32SecondModes)
{
    // KernelBase 0-param queries (10)
    ExpectBoolFlag(KB::InvokeCheckAllowDecryptedRemoteDestinationPolicy(), "CheckAllowDecryptedRemoteDestinationPolicy[2]");
    {
        const auto p = KB::InvokeGetCurrentProcessorNumber();
        ASSERT_TRUE(p.has_value());
        EXPECT_GE(*p, 0);
        EXPECT_LT(*p, 1024);
    }
    { const auto dd = KB::InvokeGetDeveloperDriveEnablementState(); ASSERT_TRUE(dd.has_value()) << "GetDeveloperDriveEnablementState[2]"; EXPECT_LE(static_cast<std::uint32_t>(*dd), 4U); }
    ExpectVoidOk(KB::InvokeGetFeatureTogglesChangeToken(), "GetFeatureTogglesChangeToken[2]");
    ExpectBoolFlag(KB::InvokeGetIsEdpEnabled(), "GetIsEdpEnabled[2]");
    ExpectBoolFlag(KB::InvokeGetIsWdagEnabled(), "GetIsWdagEnabled[2]");
    ExpectBoolFlag(KB::InvokeIsDebuggerPresent(), "IsDebuggerPresent[2]");
    ExpectBoolFlag(KB::InvokeIsTimeZoneRedirectionEnabled(), "IsTimeZoneRedirectionEnabled[2]");
    ExpectValNe(KB::InvokeKernelBaseGetGlobalData(), 0ULL, "KernelBaseGetGlobalData[2]");
    ExpectBoolFlag(KB::InvokeSwitchToThread(), "KB::SwitchToThread[2]");

    // KernelBase >=1-param negative boundaries (10)
    CbNt::Layers::IoRingHandleRef nullHRef{};
    CbNt::Layers::IoRingBufferRef nullBRef{};
    ExpectHrErr(KB::InvokeBuildIoRingCancelRequest(nullptr, nullHRef, 0U, 0U), "BuildIoRingCancelRequest[null]");
    ExpectHrErr(KB::InvokeBuildIoRingFlushFile(nullptr, nullHRef, 0U, 0U, 0U), "BuildIoRingFlushFile[null]");
    ExpectHrErr(KB::InvokeBuildIoRingReadFile(nullptr, nullHRef, nullBRef, 0U, 0ULL, 0U, 0U), "BuildIoRingReadFile[null]");
    ExpectHrErr(KB::InvokeBuildIoRingReadFileScatter(nullptr, nullHRef, 0U, nullptr, 0U, 0ULL, 0U, 0U), "BuildIoRingReadFileScatter[null]");
    ExpectHrErr(KB::InvokeBuildIoRingRegisterBuffers(nullptr, 0U, nullptr, 0U), "BuildIoRingRegisterBuffers[null]");
    ExpectHrErr(KB::InvokeBuildIoRingWriteFile(nullptr, nullHRef, nullBRef, 0U, 0ULL, 0U, 0U, 0U), "BuildIoRingWriteFile[null]");
    ExpectHrErr(KB::InvokeBuildIoRingWriteFileGather(nullptr, nullHRef, 0U, nullptr, 0U, 0ULL, 0U, 0U, 0U), "BuildIoRingWriteFileGather[null]");
    ExpectBoolFalse(KB::InvokeClosePrivateNamespace(nullptr, 0U), "ClosePrivateNamespace[null]");
    wchar_t* depId = nullptr;
    ExpectHrErr(KB::InvokeTryCreatePackageDependency(nullptr, L"", 0ULL, 0U, 0U, nullptr, 0U, &depId), "TryCreatePackageDependency[empty]");
    ExpectHrErr(KB::InvokeTryCreatePackageDependency2(nullptr, L"", 0ULL, 0U, 0U, nullptr, 0U, nullptr, &depId), "TryCreatePackageDependency2[empty]");

    // Kernel32 0-param queries (14)
    {
        const auto g = K32::InvokeGetActiveProcessorGroupCount();
        ASSERT_TRUE(g.has_value());
        EXPECT_GE(*g, 1U);
    }
    ExpectValEq(K32::InvokeGetCurrentProcess(), static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(::GetCurrentProcess())), "GetCurrentProcess[2]");
    ExpectValEq(K32::InvokeGetCurrentProcessId(), ::GetCurrentProcessId(), "GetCurrentProcessId[2]");
    {
        const auto cpu = K32::InvokeGetCurrentProcessorNumber();
        ASSERT_TRUE(cpu.has_value());
        EXPECT_GE(*cpu, 0);
    }
    ExpectValEq(K32::InvokeGetCurrentThreadId(), ::GetCurrentThreadId(), "GetCurrentThreadId[2]");
    ExpectValEq(K32::InvokeGetProcessHeap(), static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(::GetProcessHeap())), "GetProcessHeap[2]");
    {
        const auto dep = K32::InvokeGetSystemDEPPolicy();
        ASSERT_TRUE(dep.has_value());
        EXPECT_LE(*dep, 3U);
    }
    {
        const auto xs = K32::InvokeGetThreadEnabledXStateFeatures();
        ASSERT_TRUE(xs.has_value());
        EXPECT_NE(*xs, 0ULL);
    }
    ExpectValNe(K32::InvokeGetVersion(), 0ULL, "GetVersion[2]");
    ExpectBoolFlag(K32::InvokeIsDebuggerPresent(), "K32::IsDebuggerPresent[2]");
    ExpectBoolFlag(K32::InvokeIsSystemResumeAutomatic(), "IsSystemResumeAutomatic[2]");
    ExpectBoolFlag(K32::InvokeSwitchToThread(), "K32::SwitchToThread[2]");
    {
        const auto slot = K32::InvokeTlsAlloc();
        ASSERT_TRUE(slot.has_value());
        ASSERT_NE(*slot, TLS_OUT_OF_INDEXES);
        EXPECT_NE(::TlsFree(*slot), 0);
    }
    {
        const auto t1 = K32::InvoketimeGetTime();
        const auto t2 = K32::InvoketimeGetTime();
        ASSERT_TRUE(t1.has_value());
        ASSERT_TRUE(t2.has_value());
        EXPECT_LE(static_cast<std::uint32_t>(*t2 - *t1), 60000U);
    }

    // Kernel32 >=1-param negative boundaries (3)
    char volA[16]{};
    wchar_t volW[16]{};
    ExpectBoolFalse(K32::InvokeFindNextVolumeMountPointA(INVALID_HANDLE_VALUE, volA, 16U), "FindNextVolumeMountPointA[invalid]");
    ExpectBoolFalse(K32::InvokeFindNextVolumeMountPointW(INVALID_HANDLE_VALUE, volW, 16U), "FindNextVolumeMountPointW[invalid]");
    ExpectBoolFalse(K32::InvokeFindVolumeMountPointClose(INVALID_HANDLE_VALUE), "FindVolumeMountPointClose[invalid]");
}

TEST(Func_Cap3_DualMode_Layers, UserGdiSecCryptoComShellNetSecondModes)
{
    ScopedComInit comGuard;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());

    // User32 & Gdi32Full 0-param (10)
    ExpectBoolFlag(U32::InvokeOrdinal_2613(), "User32::Ordinal_2613[2]");
    ExpectVoidOk(U32::InvokeAllowForegroundActivation(), "AllowForegroundActivation[2]");
    ExpectBoolFlag(U32::InvokeCancelShutdown(), "CancelShutdown[2]");
    ExpectBoolFalse(U32::InvokeCloseClipboard(), "CloseClipboard[2]");
    ExpectStatusZeroOrNeg(U32::InvokeDwmKernelShutdown(), "DwmKernelShutdown[2]");
    ExpectBoolFalse(U32::InvokeEmptyClipboard(), "EmptyClipboard[2]");
    ExpectValNe(U32::InvokeGetProcessWindowStation(), 0ULL, "GetProcessWindowStation[2]");
    {
        const auto w = U32::InvokeGetShellChangeNotifyWindow();
        ASSERT_TRUE(w.has_value());
        EXPECT_NE(std::bit_cast<std::uintptr_t>(*w), static_cast<std::uintptr_t>(-1));
    }
    {
        ASSERT_NE(::PostThreadMessageW(::GetCurrentThreadId(), WM_USER + 81U, 0U, 0), 0);
        ExpectBoolTrue(U32::InvokeWaitMessage(), "WaitMessage[2]");
        MSG msg{};
        EXPECT_NE(::PeekMessageW(&msg, nullptr, WM_USER + 81U, WM_USER + 81U, PM_REMOVE), 0);
    }
    { const auto vu = GDI::InvokeNtGdiDdQueryVisRgnUniqueness(); ASSERT_TRUE(vu.has_value()) << "GDI::NtGdiDdQueryVisRgnUniqueness[2]"; EXPECT_EQ(static_cast<std::uint64_t>(*vu) & ~0xFFFFFFFFULL, 0ULL); }

    // User32 >=1-param negative boundaries (7)
    ExpectBoolFalse(U32::InvokeDdeDisconnectList(nullptr), "DdeDisconnectList[null]");
    ExpectValEq(U32::InvokeEnumClipboardFormats(0xFFFFU), 0ULL, "EnumClipboardFormats[invalid]");
    ExpectBoolFalse(U32::InvokeShutdownBlockReasonDestroy(nullptr), "ShutdownBlockReasonDestroy[null]");
    std::uint32_t sbrLen = 0U;
    ExpectBoolFalse(U32::InvokeShutdownBlockReasonQuery(nullptr, nullptr, &sbrLen), "ShutdownBlockReasonQuery[null]");
    ExpectBoolFalse(U32::InvokeUnhookWindowsHook(-1, nullptr), "UnhookWindowsHook[invalid]");
    ExpectBoolFalse(U32::InvokeUnregisterPowerSettingNotification(nullptr), "UnregisterPowerSettingNotification[null]");
    ExpectBoolFalse(U32::InvokeUnregisterSuspendResumeNotification(nullptr), "UnregisterSuspendResumeNotification[null]");

    // AdvApi32 & SecHost (4)
    ExpectValEq(ADV::InvokePerfCreateInstance(nullptr, &kInvalidGuid, L"", 0U), 0ULL, "PerfCreateInstance[null]");
    ExpectValNe(ADV::InvokePerfStopProvider(nullptr), 0ULL, "PerfStopProvider[null]");
    std::uint32_t credOut = 0U;
    ExpectBoolFalse(SEC::InvokeCredUnprotectW(0, nullptr, 0U, nullptr, &credOut), "CredUnprotectW[null]");
    ExpectNtErr(SEC::InvokeLsaLookupClose(nullptr), "LsaLookupClose[null]");

    // Crypt32 & NCrypt (12) using a minimal valid DER X.509 CRL context (RAII freed)
    {
        constexpr std::array<std::uint8_t, 55U> kMinDerCrl{
            0x30U, 0x35U,
            0x30U, 0x26U,
            0x30U, 0x07U, 0x06U, 0x05U, 0x2BU, 0x0EU, 0x03U, 0x02U, 0x1AU,
            0x30U, 0x0CU, 0x31U, 0x0AU, 0x30U, 0x08U, 0x06U, 0x03U, 0x55U, 0x04U, 0x03U, 0x13U, 0x01U, 0x41U,
            0x17U, 0x0DU, '2', '6', '0', '1', '0', '1', '0', '0', '0', '0', '0', '0', 'Z',
            0x30U, 0x07U, 0x06U, 0x05U, 0x2BU, 0x0EU, 0x03U, 0x02U, 0x1AU,
            0x03U, 0x02U, 0x00U, 0x00U
        };
        const void* const pCrl = C32::InvokeCertCreateCRLContext(1U, kMinDerCrl.data(), static_cast<std::uint32_t>(kMinDerCrl.size())).value_or(nullptr);
        ASSERT_NE(pCrl, nullptr);
        ExpectValEq(C32::InvokeCertEnumCRLContextProperties(pCrl, 0U), 0ULL, "CertEnumCRLContextProperties[empty_crl]");
        void* crlEntry = nullptr;
        ExpectBoolTrue(C32::InvokeCertFindCertificateInCRL(nullptr, pCrl, 0U, nullptr, &crlEntry), "CertFindCertificateInCRL[empty_crl]");
        EXPECT_EQ(crlEntry, nullptr);
        std::uint32_t crlPropLen = 0U;
        ExpectBoolFalse(C32::InvokeCertGetCRLContextProperty(static_cast<const wchar_t*>(pCrl), 0xFFFFU, nullptr, &crlPropLen), "CertGetCRLContextProperty[unknown_prop]");
        ExpectBoolTrue(C32::InvokeCertIsValidCRLForCertificate(nullptr, pCrl, 0U, nullptr), "CertIsValidCRLForCertificate[empty_crl]");
        ExpectBoolTrue(C32::InvokeCertSerializeCRLStoreElement(pCrl, 0U, nullptr, &crlPropLen), "CertSerializeCRLStoreElement[size_query]");
        EXPECT_GT(crlPropLen, 0U);
        ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pCrl), "CertFreeCRLContext[cap3]");
    }
    ExpectBoolFalse(C32::InvokeCryptCloseAsyncHandle(nullptr), "CryptCloseAsyncHandle[null]");
    void* asyncVal = nullptr;
    ExpectBoolFalse(C32::InvokeCryptGetAsyncParam(nullptr, nullptr, &asyncVal, nullptr), "CryptGetAsyncParam[null]");
    ExpectBoolFalse(C32::InvokeCryptRegisterOIDFunction(0U, nullptr, nullptr, L"cbnt_none.dll", nullptr), "CryptRegisterOIDFunction[invalid_enc]");
    ExpectBoolFalse(C32::InvokeCryptSetAsyncParam(nullptr, nullptr, nullptr, nullptr), "CryptSetAsyncParam[null]");
    ExpectBoolFalse(C32::InvokeCryptSetOIDFunctionValue(0U, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "CryptSetOIDFunctionValue[null]");
    std::uintptr_t hKeyOut = 0U;
    ExpectNtErr(NC::InvokeNCryptOpenKey(0U, &hKeyOut, L"NonexistentCbntKey", 0U, 0U), "NCryptOpenKey[bad_prov]");
    {
        NCRYPT_PROV_HANDLE hSslProv = 0U;
        ExpectValEq(NC::InvokeSslOpenProvider(&hSslProv, L"Microsoft SSL Protocol Provider", 0U), 0ULL, "SslOpenProvider[cap3]");
        ASSERT_NE(hSslProv, 0U);
        ExpectNtErr(NC::InvokeSslDeriveSessionTicketKey(std::bit_cast<std::uint32_t*>(hSslProv), 0U, 0U, 0U, 0U, 0, nullptr, 0), "SslDeriveSessionTicketKey[null_context]");
        ExpectValEq(NC::InvokeSslFreeObject(hSslProv, 0U), 0ULL, "SslFreeObject[cap3]");
    }

    // Ole32 & ComBase & RpcRt4 (26)
    ExpectValNe(CB::InvokeCoGetCurrentProcess(), 0ULL, "CoGetCurrentProcess[2]");
    {
        const auto addR = OLE::InvokeCoAddRefServerProcess();
        ASSERT_TRUE(addR.has_value());
        EXPECT_GT(*addR, 0U);
        const auto relR = OLE::InvokeCoReleaseServerProcess();
        ASSERT_TRUE(relR.has_value());
        EXPECT_LT(*relR, *addR);
    }
    // Ensure rpcrt4!PerformRpcInitialization() has created hRpcHeap before calling I_RpcTransGetThreadEvent
    // (which allocates a per-thread RPC object via RpcpAllocate even when this test runs first/alone).
    {
        std::array<std::uint16_t, 8U> protSeq{ u'n', u'c', u'a', u'l', u'r', u'p', u'c', 0U };
        std::uint16_t* initSb = nullptr;
        ExpectValEq(RPC::InvokeRpcStringBindingComposeW(nullptr, protSeq.data(), nullptr, nullptr, nullptr, &initSb), 0ULL, "RpcStringBindingComposeW[init_rpc_heap]");
        if (initSb != nullptr)
        {
            ExpectValEq(RPC::InvokeRpcStringFreeW(&initSb), 0ULL, "RpcStringFreeW[init_rpc_heap]");
        }
    }
    ExpectValEq(RPC::InvokeI_RpcGetCurrentCallHandle(), 0ULL, "I_RpcGetCurrentCallHandle[2]");
    { const auto ev = RPC::InvokeI_RpcTransGetThreadEvent(); ASSERT_TRUE(ev.has_value()) << "I_RpcTransGetThreadEvent[2]"; EXPECT_EQ(*ev & 3U, 0U); }
    { const auto ev = RPC::InvokeI_RpcTransGetThreadEventThreadOptional(); ASSERT_TRUE(ev.has_value()) << "I_RpcTransGetThreadEventThreadOptional[2]"; EXPECT_EQ(*ev & 3U, 0U); }
    ExpectValEq(RPC::InvokeRpcSsGetThreadHandle(), 0ULL, "RpcSsGetThreadHandle[2]");
    ExpectStatusZeroOrNeg(RPC::InvokeNdrpReleaseTypeGenCookie(0U), "NdrpReleaseTypeGenCookie[0]");
    {
        std::array<std::uint32_t, 4U> fakeEpInq{};
        void** pFakeEpInq = std::bit_cast<void**>(fakeEpInq.data());
        ExpectValEq(RPC::InvokeRpcMgmtEpEltInqDone(&pFakeEpInq), 87ULL, "RpcMgmtEpEltInqDone[invalid_magic]");
    }

    ExpectStatusZeroOrNeg(OLE::InvokeCoRevokeClassObject(0xDEADBEEFU), "OLE::CoRevokeClassObject[bad]");
    ExpectValEq(OLE::InvokeCoVrfCheckThreadState(nullptr), 0ULL, "OLE::CoVrfCheckThreadState[null]");
    ExpectVoidOk(OLE::InvokeCoVrfReleaseThreadState(nullptr), "OLE::CoVrfReleaseThreadState[null]");
    {
        struct Cap3Dvtd32 { std::uint32_t tdSize; std::uint16_t drvOff; std::uint16_t devOff; std::uint16_t portOff; std::uint16_t extOff; wchar_t data[16]; };
        Cap3Dvtd32 dv32{};
        dv32.tdSize = sizeof(dv32);
        dv32.drvOff = 12U;
        dv32.devOff = 12U;
        dv32.portOff = 12U;
        std::array<std::uint32_t, 8U> dvInfo32{};
        ExpectValEq(OLE::InvokeUtGetDvtd32Info(&dv32, dvInfo32.data()), 0ULL, "UtGetDvtd32Info[cap3]");
        std::array<char, 256U> dv16{};
        ExpectValEq(OLE::InvokeUtConvertDvtd32toDvtd16(&dv32, std::bit_cast<std::int32_t*>(dvInfo32.data()), dv16.data()), 0ULL, "UtConvertDvtd32toDvtd16[cap3]");
        std::array<std::uint32_t, 8U> dvInfo16{};
        ExpectValEq(OLE::InvokeUtGetDvtd16Info(std::bit_cast<std::uintptr_t>(dv16.data()), dvInfo16.data()), 0ULL, "UtGetDvtd16Info[cap3]");
        std::array<wchar_t, 256U> dv32Back{};
        ExpectValEq(OLE::InvokeUtConvertDvtd16toDvtd32(std::bit_cast<std::uint16_t*>(dv16.data()), std::bit_cast<std::int32_t*>(dvInfo16.data()), dv32Back.data()), 0ULL, "UtConvertDvtd16toDvtd32[cap3]");
    }

    ExpectHrErr(CB::InvokeOrdinal_121(nullptr), "ComBase::Ordinal_121[null]");
    ExpectStatusZeroOrNeg(CB::InvokeCoRevokeClassObject(0xDEADBEEFU), "CB::CoRevokeClassObject[bad]");
    ExpectStatusZeroOrNeg(CB::InvokeCoRevokeConsoleHandles(0ULL), "CoRevokeConsoleHandles[0]");
    ExpectStatusZeroOrNeg(CB::InvokeCoRevokeDeviceCatalog(nullptr), "CoRevokeDeviceCatalog[null]");
    ExpectStatusZeroOrNeg(CB::InvokeCoRevokeRacActivationToken(0ULL), "CoRevokeRacActivationToken[0]");
    {
        const auto mem = CB::InvokeCoTaskMemAlloc(64U);
        ASSERT_TRUE(mem.has_value());
        ASSERT_NE(*mem, nullptr);
        ExpectVoidOk(CB::InvokeCoTaskMemFree(*mem), "CoTaskMemFree[cap3]");
    }
    void* unmOut = nullptr;
    ExpectHrErr(CB::InvokeCoUnmarshalInterface(nullptr, &kIUnknownIid, &unmOut), "CoUnmarshalInterface[null]");
    ExpectValEq(CB::InvokeCoVrfCheckThreadState(nullptr), 0ULL, "CB::CoVrfCheckThreadState[null]");
    ExpectVoidOk(CB::InvokeCoVrfReleaseThreadState(nullptr), "CB::CoVrfReleaseThreadState[null]");
    {
        struct Cap3UnkVtbl
        {
            std::int32_t(__stdcall* qi)(void*, const GUID*, void**);
            std::uint32_t(__stdcall* addRef)(void*);
            std::uint32_t(__stdcall* release)(void*);
        };
        static constexpr Cap3UnkVtbl kMockVtbl{
            [](void*, const GUID*, void** ppv) -> std::int32_t { if (ppv != nullptr) { *ppv = nullptr; } return static_cast<std::int32_t>(0x80004002U); },
            [](void*) -> std::uint32_t { return 2U; },
            [](void*) -> std::uint32_t { return 1U; }
        };
        struct Cap3Unk { const Cap3UnkVtbl* vtbl; };
        Cap3Unk mockUnk{ &kMockVtbl };
        GUID aggClsid{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x02U } };
        void* aggId = nullptr;
        ExpectValEq(CB::InvokeInternalCreateCAggId(&aggClsid, &aggId), 0ULL, "InternalCreateCAggId[cap3]");
        ASSERT_NE(aggId, nullptr);
        ExpectValEq(CB::InvokeInternalCAggIdSetHandler(aggId, &mockUnk), 0ULL, "InternalCAggIdSetHandler[cap3]");
        ExpectVoidOk(CB::InvokeInternalCAggIdRelease(static_cast<std::uint8_t*>(aggId)), "InternalCAggIdRelease[cap3]");
    }
    ExpectHrErr(CB::InvokeRoUnregisterForApartmentShutdown(nullptr), "RoUnregisterForApartmentShutdown[null]");

    // DbgHelp, Ws2_32, WinHttp, DnsApi, ShlwApi, Shell32 (27)
    {
        const auto symHome = DBG::InvokeSymSetHomeDirectoryW(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U)), L"");
        ASSERT_TRUE(symHome.has_value());
        EXPECT_NE(std::bit_cast<std::uintptr_t>(*symHome), static_cast<std::uintptr_t>(-1));
    }
    ExpectValEq(DBG::InvokeSymFunctionTableAccess64(nullptr, 0ULL), 0ULL, "SymFunctionTableAccess64[null]");
    ExpectValEq(DBG::InvokeSymFunctionTableAccess64(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U)), 0x1000ULL), 0ULL, "SymFunctionTableAccess64[invalid]");
    ExpectValEq(DBG::InvokeSymGetModuleBase64(nullptr, 0ULL), 0ULL, "SymGetModuleBase64[null]");
    ExpectValEq(DBG::InvokeSymGetModuleBase64(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U)), 0x1000ULL), 0ULL, "SymGetModuleBase64[invalid]");
    std::uint32_t wscBufLen = 0U;
    std::int32_t wscErr = 0;
    ExpectValIn(WS2::InvokeWSCEnumProtocolsEx(nullptr, nullptr, &wscBufLen, &wscErr, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "WSCEnumProtocolsEx[zero_buf]");
    ExpectValEq(WS2::InvokeWahCloseHandleHelper(0U), 87ULL, "WahCloseHandleHelper[null]");
    {
        std::array<void*, 4U> fakeWahHelper{};
        ExpectValIn(WS2::InvokeWahCloseHandleHelper(std::bit_cast<std::uintptr_t>(fakeWahHelper.data())), { 31ULL, 87ULL }, "WahCloseHandleHelper[null_thread]");
    }
    std::uint32_t whIdx = 0U;
    std::uint32_t whLen = 0U;
    void* whHdrs = nullptr;
    std::uint32_t whCount = 0U;
    ExpectValNe(WH::InvokeWinHttpQueryHeadersEx(nullptr, 22U, 0ULL, 0U, &whIdx, nullptr, nullptr, &whLen, &whHdrs, &whCount), 0ULL, "WinHttpQueryHeadersEx[null]");

    ExpectVoidOk(DNS::InvokeDnsFree(nullptr, 0U), "DnsFree[null]");
    std::array<void*, 64U> dummyNiPtrs{};
    ExpectVoidOk(DNS::InvokeNetInfo_Clean(dummyNiPtrs.data(), 0), "NetInfo_Clean[dummy]");
    ExpectVoidOk(DNS::InvokeNetInfo_Free(nullptr), "NetInfo_Free[null]");
    { const auto ai = DNS::InvokeNetInfo_GetAdapterByAddress(0U, nullptr, 0); ASSERT_TRUE(ai.has_value()) << "NetInfo_GetAdapterByAddress[null]"; EXPECT_GE(*ai, -1); EXPECT_LT(*ai, 4096); }
    ExpectBoolFlag(DNS::InvokeNetInfo_IsTcpipConfigChange(0U), "NetInfo_IsTcpipConfigChange[0]");
    ExpectVoidOk(DNS::InvokeNetInfo_ResetServerPriorities(nullptr, 0), "NetInfo_ResetServerPriorities[null]");
    ExpectValIn(DNS::InvokeNetInfo_UpdateDnsInterfaceConfigChange(0U), { 0ULL, 87ULL, 120ULL }, "NetInfo_UpdateDnsInterfaceConfigChange[0]");
    std::int64_t np64 = 0LL;
    std::uint32_t np32 = 0U;
    std::array<std::uint8_t, 256U> dummyNiBytes{};
    ExpectValIn(DNS::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, dummyNiBytes.data(), 0U, &np64, &np32), { 0ULL, 87ULL, 120ULL }, "NetInfo_UpdateNetworkProperties[dummy]");
    ExpectValIn(DNS::InvokeNetInfo_UpdateServerReachability(0U, 0U, nullptr), { 0ULL, 87ULL, 120ULL }, "NetInfo_UpdateServerReachability[null]");
    constexpr std::uintptr_t kBadSock = static_cast<std::uintptr_t>(-1);
    ExpectVoidOk(DNS::InvokeSocket_CloseEx(kBadSock, 0U), "Socket_CloseEx[invalid]");
    ExpectValNe(DNS::InvokeSocket_JoinMulticast(kBadSock, 0U, 2U, 0, 0), 0ULL, "Socket_JoinMulticast[invalid]");
    ExpectValNe(DNS::InvokeSocket_SetMulticastInterface(kBadSock, 2U, 0U, 0U), 0ULL, "Socket_SetMulticastInterface[invalid]");
    ExpectValNe(DNS::InvokeSocket_SetMulticastLoopBack(kBadSock, 2U, 0U), 0ULL, "Socket_SetMulticastLoopBack[invalid]");
    ExpectValNe(DNS::InvokeSocket_SetTtl(kBadSock, 2U, 4U, 0, 0), 0ULL, "Socket_SetTtl[invalid]");
    ExpectValNe(DNS::InvokeSocket_TcpListen(kBadSock), 0ULL, "Socket_TcpListen[invalid]");

    ExpectValEq(SLW::InvokeOrdinal_379(L"C:\\Windows\\System32\\shell32.dll", 0, 0U), 0ULL, "ShlwApi::Ordinal_379[shell32]");
    {
        constexpr std::array<std::uint8_t, 24U> kSharedDual{ 5U, 6U, 7U, 8U };
        const std::uint32_t selfPid = ::GetCurrentProcessId();
        const auto hSh = SLW::InvokeSHAllocShared(kSharedDual.data(), static_cast<std::uint32_t>(kSharedDual.size()), selfPid);
        ASSERT_TRUE(hSh.has_value());
        ASSERT_NE(*hSh, nullptr);
        const auto pLock = SLW::InvokeSHLockShared(*hSh, selfPid);
        ASSERT_TRUE(pLock.has_value());
        ASSERT_NE(*pLock, nullptr);
        ExpectBoolTrue(SLW::InvokeSHUnlockShared(*pLock), "SHUnlockShared[dual_arch]");
        ExpectBoolTrue(SLW::InvokeSHFreeShared(*hSh, selfPid), "SHFreeShared[dual_arch]");
    }
#if defined(_M_X64)
    {
        constexpr std::array<std::uint8_t, 24U> kSharedPayload{ 1U, 2U, 3U, 4U };
        const std::uint32_t selfPid = ::GetCurrentProcessId();
        const auto hSh = SLW::InvokeSHAllocShared(kSharedPayload.data(), static_cast<std::uint32_t>(kSharedPayload.size()), selfPid);
        ASSERT_TRUE(hSh.has_value());
        ASSERT_NE(*hSh, nullptr);
        const auto pLock = SLW::InvokeOrdinal_510(*hSh, selfPid, 0);
        ASSERT_TRUE(pLock.has_value());
        ASSERT_NE(*pLock, nullptr);
        const auto szSh = SLW::InvokeOrdinal_641(std::bit_cast<HANDLE>(*pLock));
        ASSERT_TRUE(szSh.has_value());
        EXPECT_GE(*szSh, kSharedPayload.size());
        ExpectBoolTrue(SLW::InvokeSHUnlockShared(*pLock), "SHUnlockShared[cap3]");
        ExpectBoolTrue(SLW::InvokeSHFreeShared(*hSh, selfPid), "SHFreeShared[cap3]");
    }
#endif
    ExpectValNe(S32::InvokeOrdinal_258(), 0ULL, "Shell32::Ordinal_258[2]");
    ExpectVoidOk(S32::InvokeFreeIconList(nullptr, 0), "FreeIconList[null]");
    {
        struct ComReleaseVtbl { void* qi; void* addRef; std::uint32_t(__stdcall* release)(void*); };
        struct ComQiVtbl { std::int32_t(__stdcall* qi)(void*, const GUID*, void**); };
        const auto releaseCom = [](void* p) {
            if (p != nullptr) { (*static_cast<const ComReleaseVtbl* const*>(p))->release(p); }
        };
        constexpr GUID kIidIPropSetStg{ 0x0000013AU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        constexpr GUID kFmtId{ 0x22334455U, 0x6677U, 0x8899U, { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U, 0x03U } };
        void* pLb = nullptr;
        void* pStg = nullptr;
        void* pPropSet = nullptr;
        void* pPropStg = nullptr;
        std::uint32_t cpOut = 0U;
        ExpectValEq(OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pLb), 0ULL, "CreateILockBytesOnHGlobal[cap3]");
        ASSERT_NE(pLb, nullptr);
        ExpectValEq(OLE::InvokeStgCreateDocfileOnILockBytes(pLb, 0x00001012U, 0U, &pStg), 0ULL, "StgCreateDocfileOnILockBytes[cap3]");
        ASSERT_NE(pStg, nullptr);
        ASSERT_EQ((*static_cast<const ComQiVtbl* const*>(pStg))->qi(pStg, &kIidIPropSetStg, &pPropSet), 0);
        ASSERT_NE(pPropSet, nullptr);
        ExpectValEq(S32::InvokeSHPropStgCreate(pPropSet, &kFmtId, nullptr, 0U, 0x00000012U, 0U, &pPropStg, &cpOut), 0ULL, "SHPropStgCreate[cap3]");
        ASSERT_NE(pPropStg, nullptr);
        ExpectValEq(S32::InvokeSHPropStgWriteMultiple(pPropStg, &cpOut, 0U, nullptr, nullptr, 2U), 0ULL, "SHPropStgWriteMultiple[cap3]");
        ExpectHrErr(S32::InvokeSHPropStgReadMultiple(pPropStg, cpOut, 0U, nullptr, nullptr), "SHPropStgReadMultiple[cap3]");
        releaseCom(pPropStg);
        releaseCom(pPropSet);
        releaseCom(pStg);
        releaseCom(pLb);
    }
    ExpectValNe(S32::InvokeShell_GetCachedImageIndex(L"C:\\Windows\\System32\\shell32.dll", 1, 0U), static_cast<std::uint64_t>(static_cast<std::int64_t>(-2)), "Shell_GetCachedImageIndex[idx1]");
    ExpectValNe(S32::InvokeShell_GetCachedImageIndexA("C:\\Windows\\System32\\shell32.dll", 1, 0U), static_cast<std::uint64_t>(static_cast<std::int64_t>(-2)), "Shell_GetCachedImageIndexA[idx1]");
    ExpectValNe(S32::InvokeShell_GetCachedImageIndexW(L"C:\\Windows\\System32\\shell32.dll", 1, 0U), static_cast<std::uint64_t>(static_cast<std::int64_t>(-2)), "Shell_GetCachedImageIndexW[idx1]");
}
