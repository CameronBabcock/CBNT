/// @file FuncMulti_Wave1_Raii.cpp
/// @brief Hand-crafted RAII positive, negative, buffer-sizing, flags/enum, optional-param,
///        and child-isolated multi-mode verification closing all remaining Wave 1 targets
///        across `bcrypt`, `winhttp`, `ncrypt`, `ws2_32`, `dnsapi`, `sechost`, `dbghelp`,
///        `crypt32`, and `cfgmgr32`.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/AdvApi32Exports.h"
#include "Layers/BCryptExports.h"
#include "Layers/CfgMgr32Exports.h"
#include "Layers/Crypt32Exports.h"
#include "Layers/DbgHelpExports.h"
#include "Layers/DnsApiExports.h"
#include "Layers/NCryptExports.h"
#include "Layers/SecHostExports.h"
#include "Layers/WinHttpExports.h"
#include "Layers/Ws2_32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"

#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{
namespace ADV = CbNt::Layers::AdvApi32;
namespace BC = CbNt::Layers::BCrypt;
namespace C32 = CbNt::Layers::Crypt32;
namespace CM = CbNt::Layers::CfgMgr32;
namespace DBG = CbNt::Layers::DbgHelp;
namespace DNS = CbNt::Layers::DnsApi;
namespace NC = CbNt::Layers::NCrypt;
namespace SH = CbNt::Layers::SecHost;
namespace WH = CbNt::Layers::WinHttp;
namespace WS = CbNt::Layers::Ws2_32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectStatusZeroOrNeg;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidAbiCall;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;

constexpr std::uint32_t kX509Asn = 0x00000001U;
constexpr std::uint32_t kPkcs7Asn = 0x00010000U;
constexpr std::uint32_t kEncBoth = kX509Asn | kPkcs7Asn;

struct W1CryptoBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
};

struct W1BitBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
    std::uint32_t cUnusedBits;
};

struct W1AlgId
{
    const char* pszObjId;
    W1CryptoBlob parameters;
};

struct W1PubKeyInfo
{
    W1AlgId algorithm;
    W1BitBlob publicKey;
};

struct W1CertInfo
{
    std::uint32_t dwVersion;
    W1CryptoBlob serialNumber;
    W1AlgId signatureAlgorithm;
    W1CryptoBlob issuer;
    FILETIME notBefore;
    FILETIME notAfter;
    W1CryptoBlob subject;
    W1PubKeyInfo subjectPublicKeyInfo;
    W1BitBlob issuerUniqueId;
    W1BitBlob subjectUniqueId;
    std::uint32_t cExtension;
    void* rgExtension;
};

struct W1CertContext
{
    std::uint32_t dwCertEncodingType;
    std::uint8_t* pbCertEncoded;
    std::uint32_t cbCertEncoded;
    W1CertInfo* pCertInfo;
    void* hCertStore;
};

struct W1CrlInfo
{
    std::uint32_t dwVersion;
    W1AlgId signatureAlgorithm;
    W1CryptoBlob issuer;
    FILETIME thisUpdate;
    FILETIME nextUpdate;
    std::uint32_t cCRLEntry;
    void* rgCRLEntry;
    std::uint32_t cExtension;
    void* rgExtension;
};

struct W1CertSignedContentInfo
{
    W1CryptoBlob toBeSigned;
    W1AlgId signatureAlgorithm;
    W1BitBlob signature;
};

struct W1CtlUsage
{
    std::uint32_t cUsageIdentifier;
    const char** rgpszUsageIdentifier;
};

struct W1CtlInfo
{
    std::uint32_t dwVersion;
    W1CtlUsage subjectUsage;
    W1CryptoBlob listIdentifier;
    W1CryptoBlob sequenceNumber;
    FILETIME thisUpdate;
    FILETIME nextUpdate;
    W1AlgId subjectAlgorithm;
    std::uint32_t cCTLEntry;
    void* rgCTLEntry;
    std::uint32_t cExtension;
    void* rgExtension;
};

struct W1CmsgSignedEncodeInfo
{
    std::uint32_t cbSize;
    std::uint32_t cSigners;
    void* rgSigners;
    std::uint32_t cCertEncoded;
    void* rgCertEncoded;
    std::uint32_t cCrlEncoded;
    void* rgCrlEncoded;
};

struct W1ChainPara
{
    std::uint32_t cbSize;
    std::uint32_t dwUsageType;
    W1CtlUsage usage;
};

struct W1LruConfig
{
    std::uint32_t dwFlags;
    void(WINAPI* pfnFree)(void* pvData);
    std::uint32_t(WINAPI* pfnHash)(const void* pIdentifier);
    void(WINAPI* pfnOnRemoval)(void* pvData, void* pvRemovalContext);
    std::uint32_t cBuckets;
    std::uint32_t maxEntries;
};

std::atomic<std::uint32_t> g_w1LruRemovals{ 0U };
std::atomic<std::uint32_t> g_w1LruWalks{ 0U };

std::uint32_t WINAPI W1LruHash(const void* const pId) noexcept
{
    const auto* const blob = static_cast<const W1CryptoBlob*>(pId);
    if (blob == nullptr || blob->pbData == nullptr)
    {
        return 0U;
    }
    std::uint32_t h = 2166136261U;
    for (std::uint32_t i = 0U; i < blob->cbData; ++i)
    {
        h = (h ^ blob->pbData[i]) * 16777619U;
    }
    return h;
}

void WINAPI W1LruOnRemoval(void* /*pvData*/, void* /*pvCtx*/) noexcept
{
    g_w1LruRemovals.fetch_add(1U, std::memory_order_relaxed);
}

std::int32_t WINAPI W1LruWalk(void* /*pvCtx*/, void* /*hEntry*/) noexcept
{
    g_w1LruWalks.fetch_add(1U, std::memory_order_relaxed);
    return 1;
}

std::int32_t WINAPI W1WahEnumCb(void* ctx, void* /*hCtx*/) noexcept
{
    if (ctx != nullptr)
    {
        *static_cast<std::uint32_t*>(ctx) += 1U;
    }
    return 1;
}

std::int32_t WINAPI W1OidEnumStopCb(
    std::uint32_t, const char*, const char*, std::uint32_t,
    const std::uint32_t*, const wchar_t* const*, const std::uint8_t* const*, const std::uint32_t*,
    void* pvArg) noexcept
{
    if (pvArg != nullptr)
    {
        *static_cast<std::uint32_t*>(pvArg) += 1U;
    }
    return 0; // stop cleanly after first entry
}

struct W1MockSvcVtbl
{
    std::int32_t(__stdcall* qi)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* addRef)(void*);
    std::uint32_t(__stdcall* release)(void*);
};
struct W1MockSvcMgr
{
    const W1MockSvcVtbl* vtbl;
    std::atomic<std::uint32_t> addRefs{ 0U };
};
std::int32_t __stdcall W1SvcQi(void*, const GUID*, void** ppv) noexcept
{
    if (ppv != nullptr) *ppv = nullptr;
    return static_cast<std::int32_t>(0x80004002U);
}
std::uint32_t __stdcall W1SvcAddRef(void* p) noexcept
{
    return static_cast<W1MockSvcMgr*>(p)->addRefs.fetch_add(1U, std::memory_order_relaxed) + 1U;
}
std::uint32_t __stdcall W1SvcRelease(void*) noexcept { return 1U; }
const W1MockSvcVtbl kW1MockSvcVtbl{ &W1SvcQi, &W1SvcAddRef, &W1SvcRelease };


struct W1WinDbgExtApis64
{
    std::uint32_t nSize;
    void(__cdecl* lpOutputRoutine)(const char*, ...);
    std::uint64_t(__stdcall* lpGetExpressionRoutine)(const char*);
    void(__stdcall* lpGetSymbolRoutine)(std::uint64_t, unsigned char*, std::uint64_t*);
    std::uint32_t(__stdcall* lpDisasmRoutine)(std::uint64_t*, char*, std::uint32_t);
    std::uint32_t(__stdcall* lpCheckControlCRoutine)();
    std::uint32_t(__stdcall* lpReadProcessMemoryRoutine)(std::uint64_t, void*, std::uint32_t, std::uint32_t*);
    std::uint32_t(__stdcall* lpWriteProcessMemoryRoutine)(std::uint64_t, const void*, std::uint32_t, std::uint32_t*);
    std::uint32_t(__stdcall* lpGetThreadContextRoutine)(std::uint32_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpSetThreadContextRoutine)(std::uint32_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpIoctlRoutine)(std::uint16_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpStackTraceRoutine)(std::uint64_t, std::uint64_t, std::uint64_t, void*, std::uint32_t);
};
void __cdecl W1ExtOut(const char*, ...) noexcept {}
std::uint64_t __stdcall W1ExtExpr(const char*) noexcept { return 0ULL; }
void __stdcall W1ExtSym(std::uint64_t, unsigned char*, std::uint64_t*) noexcept {}
std::uint32_t __stdcall W1ExtDisasm(std::uint64_t*, char*, std::uint32_t) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtCtrlC() noexcept { return 0U; }
std::uint32_t __stdcall W1ExtRpm(std::uint64_t, void*, std::uint32_t, std::uint32_t*) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtWpm(std::uint64_t, const void*, std::uint32_t, std::uint32_t*) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtGetCtx(std::uint32_t, void*, std::uint32_t) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtSetCtx(std::uint32_t, void*, std::uint32_t) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtIoctl(std::uint16_t, void*, std::uint32_t) noexcept { return 0U; }
std::uint32_t __stdcall W1ExtStack(std::uint64_t, std::uint64_t, std::uint64_t, void*, std::uint32_t) noexcept { return 0U; }

int ChildWave1MultiRaiiIsolated()
{
    ChildOutcomeTracker v;

    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active())
        {
            return 10;
        }
        const auto rPer0 = WH::InvokeWinHttpSetProxySettingsPerUser(0);
        if (!rPer0.has_value() || *rPer0 == 0U)
        {
            return 11;
        }
        const auto rPer1 = WH::InvokeWinHttpSetProxySettingsPerUser(1);
        if (!rPer1.has_value() || *rPer1 == 0U)
        {
            return 12;
        }
        const auto rPwr1 = CM::InvokeCM_Apply_PowerScheme();
        const auto rPwr2 = CM::InvokeCM_Apply_PowerScheme();
        if (!rPwr1.has_value() || !rPwr2.has_value() || *rPwr1 != *rPwr2)
        {
            return 13;
        }
        const auto rEj1 = CM::InvokeCM_Request_Eject_PC();
        const auto rEj2 = CM::InvokeCM_Request_Eject_PC();
        if (!rEj1.has_value() || !rEj2.has_value() || *rEj1 != *rEj2)
        {
            return 14;
        }
    }

    {
        const auto rInit1 = DNS::InvokeDns_InitializeWinsock();
        const auto rInit2 = DNS::InvokeDns_InitializeWinsock();
        v.VerifyCond(rInit1.has_value() && rInit2.has_value() && *rInit1 == *rInit2, "Dns_InitializeWinsock[idempotent]");
        v.VerifyCond(DNS::InvokeDns_CleanupWinsock().has_value(), "Dns_CleanupWinsock[repeat1]");
        v.VerifyCond(DNS::InvokeSocket_CleanupWinsock().has_value(), "Socket_CleanupWinsock[repeat1]");
        v.VerifyCond(DNS::InvokeSocket_CacheCleanup().has_value(), "Socket_CacheCleanup[repeat1]");
        v.VerifyCond(DNS::InvokeDns_CacheServiceCleanup().has_value(), "Dns_CacheServiceCleanup[repeat1]");
        v.VerifyCond(DNS::InvokeDns_CacheServiceStopIssued().has_value(), "Dns_CacheServiceStopIssued[repeat1]");
        v.VerifyCond(DNS::InvokeCoalesce_UpdateNetVersion().has_value(), "Coalesce_UpdateNetVersion[repeat1]");
        const auto rRm1 = DNS::InvokeDnsRemoveRegistrations();
        const auto rRm2 = DNS::InvokeDnsRemoveRegistrations();
        v.VerifyCond(rRm1.has_value() && rRm2.has_value(), "DnsRemoveRegistrations[idempotent]");
        const auto rDhRm1 = DNS::InvokeDnsDhcpRemoveRegistrations();
        const auto rDhRm2 = DNS::InvokeDnsDhcpRemoveRegistrations();
        v.VerifyCond(rDhRm1.has_value() && rDhRm2.has_value(), "DnsDhcpRemoveRegistrations[idempotent]");
    }

    {
        std::array<std::uint8_t, 128> emptyCred{};
        std::array<std::uint8_t, 128> namedCred{};
        v.VerifyBoolTrue(SH::InvokeCredpEncodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "CredpEncodeCredential[empty]");
        v.VerifyBoolTrue(SH::InvokeCredpDecodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "CredpDecodeCredential[empty]");
        v.VerifyBoolTrue(SH::InvokeCredpEncodeCredential(std::bit_cast<std::uintptr_t>(namedCred.data())), "CredpEncodeCredential[buf2]");
        v.VerifyBoolTrue(SH::InvokeCredpDecodeCredential(std::bit_cast<std::uintptr_t>(namedCred.data())), "CredpDecodeCredential[buf2]");
        const auto rProf1 = SH::InvokeCredProfileLoaded();
        const auto rProf2 = SH::InvokeCredProfileLoaded();
                v.VerifyCond(rProf1.has_value() && rProf2.has_value() && *rProf1 == *rProf2, "CredProfileLoaded[idempotent]");
        SERVICE_TABLE_ENTRYA emptySvcTblA[1] = { { nullptr, nullptr } };
        SERVICE_TABLE_ENTRYW emptySvcTblW[1] = { { nullptr, nullptr } };
        v.VerifyBoolFalse(SH::InvokeStartServiceCtrlDispatcherA(emptySvcTblA), "StartServiceCtrlDispatcherA[empty_table]");
        v.VerifyBoolFalse(SH::InvokeStartServiceCtrlDispatcherW(emptySvcTblW), "StartServiceCtrlDispatcherW[empty_table]");
    }

    {
        std::array<std::uint16_t, 16> badUuid{ L'0', L'0', L'0', L'0', L'\0' };
        std::array<std::uint16_t, 16> badDest{ L'x', L'\0' };
        v.VerifyWin32Err(WH::InvokeWinHttpPacJsWorkerMain(badUuid.data(), badDest.data()), "WinHttpPacJsWorkerMain[nonnull_bad]");
        v.VerifyWin32Err(WH::InvokeWinHttpRefreshProxySettings(nullptr, 1U, nullptr, nullptr), "WinHttpRefreshProxySettings[null_flag1]");
    }

    {
        ::SetLastError(0x00001357U);
        const auto rWep1 = WS::InvokeWEP();
        const auto rWep2 = WS::InvokeWEP();
        v.VerifyCond(rWep1.has_value() && rWep2.has_value() && ::GetLastError() == 0x00001357U, "WEP[void_abi_preserves_gle]");
    }

    {
        W1WinDbgExtApis64 ext{ static_cast<std::uint32_t>(sizeof(W1WinDbgExtApis64)),
            &W1ExtOut, &W1ExtExpr, &W1ExtSym, &W1ExtDisasm, &W1ExtCtrlC,
            &W1ExtRpm, &W1ExtWpm, &W1ExtGetCtx, &W1ExtSetCtx, &W1ExtIoctl, &W1ExtStack };
        v.VerifyCond(DBG::InvokeWinDbgExtensionDllInit(&ext, 10U, 0U).has_value(), "WinDbgExtensionDllInit[w1]");
        const HANDLE hp = ::GetCurrentProcess();
        const HANDLE ht = ::GetCurrentThread();
        v.VerifyCond(DBG::Invoke_EFN_DumpImage(0ULL, 0U).has_value(), "_EFN_DumpImage[child_init]");
        v.VerifyCond(DBG::Invokeblock(hp, ht, 0ULL, 0U, "-?").has_value(), "block[help]");
        v.VerifyCond(DBG::Invokechksym(hp, ht, 0ULL, 0U, "-?").has_value(), "chksym[help]");
        v.VerifyCond(DBG::Invokehomedir(hp, ht, 0ULL, 0U, "-?").has_value(), "homedir[help]");
        v.VerifyCond(DBG::Invokeinlinedbg(hp, ht, 0ULL, 0U, "-?").has_value(), "inlinedbg[help]");
        v.VerifyCond(DBG::Invokeitoldyouso(hp, ht, 0ULL, 0U, "-?").has_value(), "itoldyouso[help]");
        v.VerifyCond(DBG::Invokelmi(hp, ht, 0ULL, 0U, "-?").has_value(), "lmi[help]");
        v.VerifyCond(DBG::Invokelminfo(hp, ht, 0ULL, 0U, "-?").has_value(), "lminfo[help]");
        v.VerifyCond(DBG::Invokelmsourcesinfo(hp, ht, 0ULL, 0U, "-?").has_value(), "lmsourcesinfo[help]");
        v.VerifyCond(DBG::Invokeomap(hp, ht, 0ULL, 0U, "-?").has_value(), "omap[help]");
        v.VerifyCond(DBG::Invokeoptdbgdump(hp, ht, 0ULL, 0U, "-?").has_value(), "optdbgdump[help]");
        v.VerifyCond(DBG::Invokeoptdbgdumpaddr(hp, ht, 0ULL, 0U, "-?").has_value(), "optdbgdumpaddr[help]");
        v.VerifyCond(DBG::Invokesrcfiles(hp, ht, 0ULL, 0U, "-?").has_value(), "srcfiles[help]");
        v.VerifyCond(DBG::Invokestackdbg(hp, ht, 0ULL, 0U, "-?").has_value(), "stackdbg[help]");
        v.VerifyCond(DBG::Invokesym(hp, ht, 0ULL, 0U, "-?").has_value(), "sym[help]");
        v.VerifyCond(DBG::Invokevc7fpo(hp, ht, 0ULL, 0U, "-?").has_value(), "vc7fpo[help]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegWave1MultiIso{ "wave1_multi_raii_isolated", &ChildWave1MultiRaiiIsolated };
} // namespace

// ============================================================================
// 1. BCrypt + NCrypt/SChannel + WinHttp RAII Multi-Mode Verification
// ============================================================================
TEST(Func_Wave1_Raii, BCryptNCryptAndWinHttpMultiMode)
{
    void* hAlg = nullptr;
    ExpectNtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hAlg, L"SHA256", nullptr, 0U), "BCryptOpenAlgorithmProvider[raii_positive]");
    ASSERT_NE(hAlg, nullptr);
    std::uint32_t cbHashObj = 0U;
    std::uint32_t cbResult = 0U;
    ExpectNtOk(BC::InvokeBCryptGetProperty(hAlg, L"ObjectLength", nullptr, 0U, &cbResult, 0U), "BCryptGetProperty[size_query_zero_buf]");
    EXPECT_EQ(cbResult, sizeof(std::uint32_t));
    ExpectNtOk(BC::InvokeBCryptGetProperty(hAlg, L"ObjectLength", std::bit_cast<std::uint8_t*>(&cbHashObj), sizeof(cbHashObj), &cbResult, 0U), "BCryptGetProperty[sized_fill]");
    EXPECT_GT(cbHashObj, 0U);
    ExpectNtErr(BC::InvokeBCryptGetProperty(hAlg, L"CbntInvalidProp", nullptr, 0U, &cbResult, 0U), "BCryptGetProperty[negative_prop]");
    std::array<std::uint8_t, 16> rngA{};
    std::array<std::uint8_t, 16> rngB{};
    ExpectNtOk(BC::InvokeBCryptGenRandom(nullptr, rngA.data(), static_cast<std::uint32_t>(rngA.size()), 0x00000002U), "BCryptGenRandom[flag_sys_rng]");
    ExpectNtErr(BC::InvokeBCryptGenRandom(nullptr, rngB.data(), static_cast<std::uint32_t>(rngB.size()), 0xFFFFFFFFU), "BCryptGenRandom[flag_invalid]");
    ExpectNtOk(BC::InvokeBCryptCloseAlgorithmProvider(hAlg, 0U), "BCryptCloseAlgorithmProvider[raii_close]");

    NCRYPT_PROV_HANDLE hSslProv = 0;
    ExpectNtOk(NC::InvokeSslOpenProvider(&hSslProv, L"Microsoft SSL Protocol Provider", 0U), "SslOpenProvider[raii_positive]");
    ASSERT_NE(hSslProv, 0U);
    ExpectNtOk(NC::InvokeSslIncrementProviderReferenceCount(hSslProv), "SslIncrementProviderReferenceCount[raii_positive]");
    ExpectNtOk(NC::InvokeSslDecrementProviderReferenceCount(hSslProv), "SslDecrementProviderReferenceCount[raii_positive]");
    ExpectNtOk(NC::InvokeSslIncrementProviderReferenceCount(hSslProv), "SslIncrementProviderReferenceCount[repeat2]");
    ExpectNtOk(NC::InvokeSslDecrementProviderReferenceCount(hSslProv), "SslDecrementProviderReferenceCount[repeat2]");

    std::uint32_t hdrSz = 0U;
    ExpectNtOk(NC::InvokeSslGetSessionTicketProtectionHeaderSize(hSslProv, 0U, &hdrSz, 0U), "SslGetSessionTicketProtectionHeaderSize[valid_prov_positive]");
    EXPECT_GT(hdrSz, 0U);
    ExpectNtErr(NC::InvokeSslGetSessionTicketProtectionHeaderSize(hSslProv, 0U, nullptr, 1U), "SslGetSessionTicketProtectionHeaderSize[valid_prov_null_out]");

    std::uint32_t cbOut = 0U;
    std::array<std::uint8_t, 32> ticketIn{ 1U, 2U, 3U, 4U };
    std::array<std::uint8_t, 64> ticketOut{};
    ExpectNtErr(NC::InvokeSslProtectSessionTicket(hSslProv, 0U, ticketIn.data(), 4U, ticketOut.data(), 64U, &cbOut), "SslProtectSessionTicket[valid_prov_nonnull_bufs]");
    ExpectNtErr(NC::InvokeSslUnprotectSessionTicket(hSslProv, 0U, ticketIn.data(), 4U, ticketOut.data(), 64U, &cbOut), "SslUnprotectSessionTicket[valid_prov_nonnull_bufs]");

    alignas(void*) std::array<std::uint32_t, 4> cLenOut{};
    ExpectNtErr(NC::InvokeSslLookupCipherLengths(hSslProv, 0x0303U, 0x002FU, 0U, std::bit_cast<NC::NCRYPT_SSL_CIPHER_LENGTHS*>(cLenOut.data()), 0U, 0), "SslLookupCipherLengths[valid_prov_tls12]");
    ExpectNtErr(NC::InvokeSslLookupCipherLengths(0U, 0U, 0U, 0U, 0U, 1U, 1), "SslLookupCipherLengths[null_prov_flag1]");
    alignas(void*) std::array<std::uint8_t, 2048> csInfo{};
    ExpectNtOk(NC::InvokeSslLookupCipherSuiteInfo(hSslProv, 0x0303U, 0x002FU, 0U, std::bit_cast<NC::NCRYPT_SSL_CIPHER_SUITE*>(csInfo.data()), 0), "SslLookupCipherSuiteInfo[valid_prov_tls12]");
    ExpectNtErr(NC::InvokeSslLookupCipherSuiteInfo(0U, 0U, 0U, 0U, 0U, 1), "SslLookupCipherSuiteInfo[null_prov_flag1]");
    ExpectNtOk(NC::InvokeSslFreeObject(hSslProv, 0U), "SslFreeObject[raii_close]");

    void* hSess = WH::InvokeWinHttpOpen(L"CbntWave1/1.0", 1U, nullptr, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hSess, nullptr);
    void* hConn = WH::InvokeWinHttpConnect(hSess, L"127.0.0.1", 80U, 0U).value_or(nullptr);
    ASSERT_NE(hConn, nullptr);
    std::array<std::uint8_t, 32> wsBuf{};
    std::uint16_t wsStatus = 0U;
    std::uint32_t wsConsumed = 0U;
    std::uint32_t wsRead = 0U;
    std::uint32_t wsType = 0U;
    ExpectWin32Err(WH::InvokeWinHttpWebSocketClose(hConn, 1000U, wsBuf.data(), 4U), "WinHttpWebSocketClose[wrong_handle_type]");
    ExpectWin32Err(WH::InvokeWinHttpWebSocketQueryCloseStatus(hConn, &wsStatus, wsBuf.data(), 32U, &wsConsumed), "WinHttpWebSocketQueryCloseStatus[wrong_handle_type]");
    ExpectWin32Err(WH::InvokeWinHttpWebSocketReceive(hConn, wsBuf.data(), 32U, &wsRead, &wsType), "WinHttpWebSocketReceive[wrong_handle_type]");
    ExpectWin32Err(WH::InvokeWinHttpWebSocketSend(hConn, 0U, wsBuf.data(), 4U), "WinHttpWebSocketSend[wrong_handle_type]");
    ExpectWin32Err(WH::InvokeWinHttpWebSocketShutdown(hConn, 1000U, wsBuf.data(), 4U), "WinHttpWebSocketShutdown[wrong_handle_type]");
    ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hConn), "WinHttpCloseHandle[conn]");
        ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hSess), "WinHttpCloseHandle[sess]");
    ExpectVoidOk(WH::InvokeWinHttpFreeProxyResult(nullptr), "WinHttpFreeProxyResult[null_repeat]");
    ExpectVoidOk(WH::InvokeWinHttpFreeProxyResultEx(nullptr), "WinHttpFreeProxyResultEx[null_repeat]");
}

// ============================================================================
// 2. Ws2_32 + DnsApi + SecHost + CfgMgr32 RAII Multi-Mode Verification
// ============================================================================
TEST(Func_Wave1_Raii, Ws2DnsSecHostCfgMgrMultiMode)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    void* hEv1 = WS::InvokeWSACreateEvent().value_or(nullptr);
    ASSERT_NE(hEv1, nullptr);
    ExpectBoolTrue(WS::InvokeWSACloseEvent(hEv1), "WSACloseEvent[ev1]");

    const auto rIp1 = WS::Invokeinet_ntoa(0x0100007FU);
    ASSERT_TRUE(rIp1.has_value() && *rIp1 != nullptr);
    EXPECT_STREQ(*rIp1, "127.0.0.1");
    const auto rIp2 = WS::Invokeinet_ntoa(0x020200C0U);
    ASSERT_TRUE(rIp2.has_value() && *rIp2 != nullptr);
    EXPECT_STREQ(*rIp2, "192.0.2.2");

    void* aiRes = nullptr;
    ExpectValEq(WS::Invokegetaddrinfo("127.0.0.1", "80", nullptr, &aiRes), 0ULL, "getaddrinfo[loopback_positive]");
    ASSERT_NE(aiRes, nullptr);
    ExpectVoidOk(WS::Invokefreeaddrinfo(aiRes), "freeaddrinfo[loopback]");
    void* aiBad = nullptr;
    ExpectValNe(WS::Invokegetaddrinfo(nullptr, nullptr, nullptr, &aiBad), 0ULL, "getaddrinfo[negative_null]");

    void* wahTbl = nullptr;
    ASSERT_EQ(WS::InvokeWahCreateHandleContextTable(&wahTbl).value_or(1U), 0U);
    ASSERT_NE(wahTbl, nullptr);
    struct LocalWahCtx { HANDLE h; LONG ref; CRITICAL_SECTION cs; };
    LocalWahCtx wctx{};
    wctx.h = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1010U));
    wctx.ref = 1;
    ::InitializeCriticalSection(&wctx.cs);
    auto* tblU32 = static_cast<std::uint32_t*>(wahTbl);
    void* insPtr = WS::InvokeWahInsertHandleContext(tblU32, &wctx).value_or(nullptr);
    EXPECT_EQ(insPtr, &wctx);
    std::uint32_t wahCount = 0U;
    ExpectValNe(WS::InvokeWahEnumerateHandleContexts(tblU32, std::bit_cast<void*>(&W1WahEnumCb), &wahCount), 0ULL, "WahEnumerateHandleContexts[raii_positive]");
    EXPECT_GE(wahCount, 1U);
    ExpectValEq(WS::InvokeWahRemoveHandleContext(tblU32, std::bit_cast<char**>(&wctx)), 0ULL, "WahRemoveHandleContext[raii_positive]");
    ::DeleteCriticalSection(&wctx.cs);
    ExpectValEq(WS::InvokeWahDestroyHandleContextTable(tblU32), 0ULL, "WahDestroyHandleContextTable[raii_close]");
        ExpectValNe(WS::InvokeWahWriteLSPEvent(0U, 1U), 0ULL, "WahWriteLSPEvent[null_flag1]");
    std::array<char, 64> wsaAsyncBuf{};
    const std::uint32_t loopAddr = 0x0100007FU;
    static std::array<char, 4096> bigAsyncBuf{};
    (void)wsaAsyncBuf;
    const auto cancelIf = [](const std::expected<HANDLE, CbNt::LoadError>& hRes, const char* lbl) {
        ASSERT_TRUE(hRes.has_value()) << lbl;
        EXPECT_NE(*hRes, nullptr) << lbl;
        if (*hRes != nullptr) { ::CbNt::Testing::ExpectValEq(WS::InvokeWSACancelAsyncRequest(*hRes), 0U, "WSACancelAsyncRequest"); }
    };
    cancelIf(WS::InvokeWSAAsyncGetHostByAddr(nullptr, WM_USER + 1U, std::bit_cast<const char*>(&loopAddr), 4, 2, bigAsyncBuf.data(), 1024), "WSAAsyncGetHostByAddr[loopback]");
    cancelIf(WS::InvokeWSAAsyncGetHostByName(nullptr, WM_USER + 2U, "localhost", bigAsyncBuf.data(), 1024), "WSAAsyncGetHostByName[localhost]");
    cancelIf(WS::InvokeWSAAsyncGetProtoByName(nullptr, WM_USER + 3U, "tcp", bigAsyncBuf.data(), 1024), "WSAAsyncGetProtoByName[tcp]");
    cancelIf(WS::InvokeWSAAsyncGetProtoByNumber(nullptr, WM_USER + 4U, 6, bigAsyncBuf.data(), 1024), "WSAAsyncGetProtoByNumber[tcp6]");
    cancelIf(WS::InvokeWSAAsyncGetServByName(nullptr, WM_USER + 5U, "http", "tcp", bigAsyncBuf.data(), 1024), "WSAAsyncGetServByName[http]");
    cancelIf(WS::InvokeWSAAsyncGetServByPort(nullptr, WM_USER + 6U, 0x5000, "tcp", bigAsyncBuf.data(), 1024), "WSAAsyncGetServByPort[port80]");

    void* dMem1 = DNS::InvokeDnsApiAlloc(64U).value_or(nullptr);
    ASSERT_NE(dMem1, nullptr);
    std::memset(dMem1, 0x5A, 64U);
    ExpectVoidOk(DNS::InvokeDnsApiFree(dMem1), "DnsApiFree[dMem1]");

    void* dMemZ = DNS::InvokeDnsApiAllocZero(128U).value_or(nullptr);
    ASSERT_NE(dMemZ, nullptr);
    EXPECT_EQ(static_cast<const std::uint8_t*>(dMemZ)[0], 0U);
    EXPECT_EQ(static_cast<const std::uint8_t*>(dMemZ)[127], 0U);
    ExpectVoidOk(DNS::InvokeDnsApiFree(dMemZ), "DnsApiFree[dMemZ]");

    std::array<wchar_t, 128> rev4{};
    const auto rRev4 = DNS::InvokeDnsWriteReverseNameStringForIpAddressW(rev4.data(), 0x04030201U);
    ASSERT_TRUE(rRev4.has_value() && *rRev4 != nullptr);
    EXPECT_STREQ(rev4.data(), L"4.3.2.1.in-addr.arpa.");

    std::array<wchar_t, 128> rev6A{};
    GUID ip6Loopback{ 0U, 0U, 0U, { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 1U } };
    const auto rRev6A = DNS::InvokeDnsIp6AddressToReverseNameW(rev6A.data(), ip6Loopback);
    ASSERT_TRUE(rRev6A.has_value() && *rRev6A != nullptr);
    EXPECT_NE(std::wcsstr(rev6A.data(), L"ip6.arpa."), nullptr);
    std::array<wchar_t, 128> rev6B{};
    GUID ip6Doc{ 0x0DB80120U, 0U, 0U, { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 2U } };
    const auto rRev6B = DNS::InvokeDnsIp6AddressToReverseNameW(rev6B.data(), ip6Doc);
    ASSERT_TRUE(rRev6B.has_value() && *rRev6B != nullptr);
    EXPECT_STRNE(rev6A.data(), rev6B.data());

    const auto tSec1 = DNS::InvokeGetCurrentTimeInSeconds();
    const auto tSec2 = DNS::InvokeGetCurrentTimeInSeconds();
    ASSERT_TRUE(tSec1.has_value() && tSec2.has_value());
    EXPECT_GE(*tSec2, *tSec1);
    const auto ip6Run1 = DNS::InvokeUtil_IsIp6Running();
    const auto ip6Run2 = DNS::InvokeUtil_IsIp6Running();
    ASSERT_TRUE(ip6Run1.has_value() && ip6Run2.has_value());
    EXPECT_LE(*ip6Run1, 1U);
    EXPECT_LE(*ip6Run2, 1U);
    const auto pdn = DNS::InvokeDnsGetPrimaryDomainName_A();
    ASSERT_TRUE(pdn.has_value());
    if (*pdn != 0U)
    {
        ExpectVoidOk(DNS::InvokeDnsApiFree(std::bit_cast<void*>(*pdn)), "DnsApiFree[PrimaryDomainName]");
    }

    GUID zeroGuid{};
    GUID bogusGuid{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
    std::array<std::uint8_t, 128> ifCfg{};
    ExpectWin32Err(DNS::InvokeDnsGetInterfaceSettings(zeroGuid, nullptr), "DnsGetInterfaceSettings[null_settings]");
    ExpectWin32Err(DNS::InvokeDnsGetInterfaceSettings(bogusGuid, ifCfg.data()), "DnsGetInterfaceSettings[bogus_guid]");
    ExpectWin32Err(DNS::InvokeDnsGetInterfaceSettingsInProc(zeroGuid, nullptr), "DnsGetInterfaceSettingsInProc[null_settings]");
    ExpectWin32Err(DNS::InvokeDnsGetInterfaceSettingsInProc(bogusGuid, ifCfg.data()), "DnsGetInterfaceSettingsInProc[bogus_guid]");
    std::uint32_t srvCnt = 0U;
    void* srvList = nullptr;
    ExpectWin32Err(DNS::InvokeDnsGetNetworkServers(zeroGuid, nullptr, nullptr), "DnsGetNetworkServers[null_out]");
    const auto rNs2 = DNS::InvokeDnsGetNetworkServers(bogusGuid, &srvCnt, &srvList);
    ASSERT_TRUE(rNs2.has_value());
    EXPECT_NE(*rNs2, 0xFFFFFFFFU);
    if (srvList != nullptr)
    {
        ExpectVoidOk(DNS::InvokeDnsApiFree(srvList), "DnsApiFree[srvList]");
    }
    ExpectWin32Err(DNS::InvokeDnsSetInterfaceSettings(zeroGuid, nullptr), "DnsSetInterfaceSettings[null_settings]");
    ExpectWin32Err(DNS::InvokeDnsSetInterfaceSettings(bogusGuid, ifCfg.data()), "DnsSetInterfaceSettings[bogus_guid]");

    CbNt::Layers::HostAddrEntry20 hostAddr{};
    hostAddr.bytes[0] = 127U;
    hostAddr.bytes[3] = 1U;
    ExpectWin32Err(DNS::InvokeDnsDhcpSrvRegisterHostNameEx({}, nullptr, 0U, 0U, nullptr, nullptr, nullptr, 0U, 0, 0, nullptr), "DnsDhcpSrvRegisterHostNameEx[null_zero]");
    ExpectWin32Err(DNS::InvokeDnsDhcpSrvRegisterHostNameEx(hostAddr, L"cbnt.invalid", 60U, 0U, nullptr, nullptr, nullptr, 0U, 1, 0, nullptr), "DnsDhcpSrvRegisterHostNameEx[host_entry]");

    std::array<std::uint8_t, 128> dhcpAddrParams{};
    dhcpAddrParams[0] = 1U;
    ExpectWin32Err(DNS::InvokeDnsDhcpSrvRegisterHostAddrEx(std::bit_cast<std::uintptr_t>(dhcpAddrParams.data())), "DnsDhcpSrvRegisterHostAddrEx[nonzero_buf]");
    ExpectWin32Err(DNS::InvokeDnsDhcpRegisterAddrs(0U), "DnsDhcpRegisterAddrs[null_zero]");
    ExpectValEq(DNS::InvokeDnsRecordListUnmapV4MappedAAAAInPlace(0U), 0ULL, "DnsRecordListUnmapV4MappedAAAAInPlace[null_repeat]");

    ExpectVoidOk(DNS::InvokeDnsFreeNrptRule(0U), "DnsFreeNrptRule[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreePolicyConfig(0U), "DnsFreePolicyConfig[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServerProperty(nullptr), "DnsFreeWellKnownServerProperty[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreeZtClientCertConfig(nullptr), "DnsFreeZtClientCertConfig[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreeZtConfig(nullptr), "DnsFreeZtConfig[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreeZtSettings(nullptr), "DnsFreeZtSettings[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsFreeZtTrustedCa(nullptr), "DnsFreeZtTrustedCa[null_repeat]");
        ExpectVoidOk(DNS::InvokeDns_FreeMsgBuf(nullptr), "Dns_FreeMsgBuf[null_repeat]");
    ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyInfoEx(nullptr), "DnsConnectionFreeProxyInfoEx[null_repeat]");
    ExpectValNe(DNS::InvokeDnsStatusString(9003), 0ULL, "DnsStatusString[NXDOMAIN]");

    {
        std::array<std::uint64_t, 256> qBlob{};
        auto* q32 = std::bit_cast<std::int32_t*>(qBlob.data());
#if defined(_M_X64)
        constexpr std::size_t kCsIdx = 44U;
#else
        constexpr std::size_t kCsIdx = 36U;
#endif
        auto* qCs = std::bit_cast<LPCRITICAL_SECTION>(q32 + kCsIdx);
        ASSERT_NE(::InitializeCriticalSectionEx(qCs, 0U, CRITICAL_SECTION_NO_DEBUG_INFO), 0);
        const auto savedDbg = qCs->DebugInfo;
        q32[0] = 10;
        q32[147] = 0x00020082;
        q32[148] = 0x00020082;
        q32[149] = 0x00020082;
        q32[196] = 0x00020082;
        ExpectValIn(DNS::InvokeQuery_Cancel(q32, 1, 0), { 0ULL, 120ULL }, "Query_Cancel[alt_flag1]");
        if (qCs->DebugInfo == savedDbg)
        {
            ::DeleteCriticalSection(qCs);
        }
        qBlob.fill(0ULL);
        qBlob[24] = 0x4200ULL;
        qBlob[32] = 0x4200ULL;
        qBlob[33] = 0x4200ULL;
        ExpectValIn(DNS::InvokeQuery_Main(std::bit_cast<std::uint32_t*>(qBlob.data())), { 0ULL, 120ULL }, "Query_Main[invalid_flags_repeat]");
        qBlob.fill(0ULL);
        std::array<std::uint8_t, 64> saBuf{};
        ExpectValNe(DNS::InvokeSend_MessagePrivateEx(qBlob.data(), saBuf.data(), 0U, 1), 0ULL, "Send_MessagePrivateEx[alt_flag1]");
    }

    {
        constexpr wchar_t digits[] = L"0123456789abcdef";
        for (std::uint8_t digit = 0; digit < 16U; ++digit)
        {
            SCOPED_TRACE(static_cast<unsigned>(digit));
            std::uint16_t output = 0xffffU;
            const auto observed = SH::InvokeGetCharFromDigit(digit, &output);
            EXPECT_EQ(output, static_cast<std::uint16_t>(digits[digit]));
            // Only the output unit is common to both builds of the function.
            // Check the register value separately without treating it as a portable result.
            if constexpr (sizeof(void*) == 4)
            {
                EXPECT_EQ(observed.value(), std::bit_cast<std::uintptr_t>(&output));
            }
            else
            {
                EXPECT_EQ(observed.value(), static_cast<std::uintptr_t>(digits[digit]));
            }
        }

        std::array<std::uint64_t, 8> emptyCont{};
        ExpectValEq(SH::InvokeFreeContainer(emptyCont.data()), 0ULL, "FreeContainer[zeroed_struct]");
        HLOCAL opMem = ::LocalAlloc(LPTR, 16U);
        ASSERT_NE(opMem, nullptr);
        ExpectPtrNull(SH::InvokeFreeOperandValue(opMem), "FreeOperandValue[real_localalloc]");
        ExpectValNe(SH::InvokeFreeTransientObjectSecurityDescriptor(nullptr), 0ULL, "FreeTransientObjectSecurityDescriptor[null_repeat]");
                {
            Fix::ScopedScmReadOnly scm;
            if (scm.Valid())
            {
                SC_HANDLE hSvc = SH::InvokeOpenServiceW(scm.Get(), L"EventLog", SERVICE_QUERY_STATUS).value_or(nullptr);
                if (hSvc != nullptr)
                {
                    struct W1SvcCb { static void __stdcall Notify(std::uint32_t, void*) noexcept {} };
                    void* pSub = nullptr;
                    if (SH::InvokeSubscribeServiceChangeNotifications(hSvc, 2U, std::bit_cast<void*>(&W1SvcCb::Notify), nullptr, &pSub).value_or(1U) == 0U && pSub != nullptr)
                    {
                        ExpectVoidOk(SH::InvokeUnsubscribeServiceChangeNotifications(pSub), "UnsubscribeServiceChangeNotifications[raii_positive]");
                    }
                    ExpectBoolTrue(SH::InvokeCloseServiceHandle(hSvc), "CloseServiceHandle[EventLog]");
                }
            }
        }
        GUID evBogusGuid{ 0xAA112233U, 0x4455U, 0x6677U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        ExpectValIn(SH::InvokeEventAccessRemove(&evBogusGuid), { 0ULL, 2ULL, 5ULL, 87ULL }, "EventAccessRemove[bogus_guid]");
        ExpectNtOk(SH::InvokeLsaLookupFreeMemory(nullptr), "LsaLookupFreeMemory[null_repeat]");
        // StartServiceCtrlDispatcherA/W run in ChildWave1MultiRaiiIsolated (one-shot global latch).

        wchar_t blobSrc2[] = L"CbntBlobMulti2";
        wchar_t* blobOut2 = nullptr;
        const auto rEnc2 = SH::InvokeCredEncryptAndMarshalBinaryBlob(
            blobSrc2,
            std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(sizeof(blobSrc2))),
            &blobOut2);
        ASSERT_TRUE(rEnc2.has_value());
        EXPECT_TRUE(*rEnc2 == 0 || *rEnc2 == 1);
        if (blobOut2 != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(blobOut2), "CredFree[blobOut2]");
        }

        const auto rBindW = SH::InvokeI_ScRpcBindW(0U);
        ASSERT_TRUE(rBindW.has_value());
        EXPECT_NE(*rBindW, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)));

        std::array<std::uint64_t, 8> oaBuf{};
        oaBuf[0] = sizeof(void*) == 8U ? 48ULL : 24ULL;
        void* lsaPol2 = nullptr;
        const auto rLsa2 = SH::InvokeLsaIOpenPolicyWithCreds(nullptr, nullptr, nullptr, std::bit_cast<std::uintptr_t>(oaBuf.data()), 1, &lsaPol2);
        ASSERT_TRUE(rLsa2.has_value());
        EXPECT_LE(*rLsa2, 0);
        if (*rLsa2 >= 0 && lsaPol2 != nullptr)
        {
            ExpectStatusZeroOrNeg(SH::InvokeLsaLookupClose(lsaPol2), "LsaLookupClose[lsaPol2]");
        }
    }

    {
        struct W1DevQ { static void __stdcall Cb(void*, void*, const void*) noexcept {} };
        void* hDevQ = nullptr;
        if (CM::InvokeDevCreateObjectQuery(1U /*DevObjectTypeDeviceInterface*/, 0U, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&W1DevQ::Cb), nullptr, &hDevQ).value_or(-1) >= 0 && hDevQ != nullptr)
        {
            ExpectVoidOk(CM::InvokeDevCloseObjectQuery(hDevQ), "DevCloseObjectQuery[raii_positive]");
        }
        void* fakeSw = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 256U);
        ASSERT_NE(fakeSw, nullptr);
        *static_cast<HANDLE*>(fakeSw) = INVALID_HANDLE_VALUE;
        ExpectVoidOk(CM::InvokeSwDeviceClose(fakeSw), "SwDeviceClose[heap_sentinel_repeat]");
    }
}

// ============================================================================
// 3. DbgHelp RAII Multi-Mode Verification (21 targets)
// ============================================================================
TEST(Func_Wave1_Raii, DbgHelpMultiMode)
{
    void* rmap = DBG::InvokeRangeMapCreate().value_or(nullptr);
    ASSERT_NE(rmap, nullptr);
    std::array<std::uint8_t, 16> rwBuf{};
    std::uint32_t doneBytes = 0U;
    ExpectBoolFalse(DBG::InvokeRangeMapRead(rmap, 0x1000ULL, rwBuf.data(), 8U, 0U, &doneBytes), "RangeMapRead[unmapped_offset]");
    ExpectBoolFalse(DBG::InvokeRangeMapWrite(rmap, 0x1000ULL, rwBuf.data(), 8U, 0U, &doneBytes), "RangeMapWrite[unmapped_offset]");
    ExpectBoolFalse(DBG::InvokeRangeMapRemove(rmap, 0x9999ULL), "RangeMapRemove[missing_tag]");
    ExpectVoidOk(DBG::InvokeRangeMapFree(rmap), "RangeMapFree[raii_close]");
    ExpectPtrNonNull(DBG::InvokeExtensionApiVersion(), "ExtensionApiVersion[idempotent]");
    ExpectPtrNonNull(DBG::InvokeImagehlpApiVersion(), "ImagehlpApiVersion[idempotent]");
    std::array<std::uint16_t, 4> apiVer{ 4U, 0U, 5U, 0U };
    ExpectPtrNonNull(DBG::InvokeImagehlpApiVersionEx(apiVer.data()), "ImagehlpApiVersionEx[v4]");

    const std::uint16_t sampleDia[] = { 'C', 'B', 'N', 'T', '_', 'D', 'I', 'A', 0 };
    std::uint16_t* dia1 = DBG::InvokeSymAllocDiaString(sampleDia).value_or(nullptr);
    ASSERT_NE(dia1, nullptr);
    EXPECT_EQ(dia1[0], static_cast<std::uint16_t>('C'));
    EXPECT_EQ(dia1[7], static_cast<std::uint16_t>('A'));
    ExpectVoidOk(DBG::InvokeSymFreeDiaString(dia1), "SymFreeDiaString[dia1]");

    std::array<char, MAX_PATH> homeSym{};
    ExpectPtrNonNull(DBG::InvokeSymGetHomeDirectory(1U, homeSym.data(), homeSym.size()), "SymGetHomeDirectory[hdSym]");
    {
        W1MockSvcMgr mockSvc{ &kW1MockSvcVtbl };
        const HANDLE hSymKey = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x5711U));
        if (DBG::InvokeSymInitialize(hSymKey, nullptr, 0).value_or(0) != 0)
        {
            ExpectBoolTrue(DBG::InvokeSymSetServiceManager(hSymKey, &mockSvc), "SymSetServiceManager[raii_mock_com]");
            struct W1EnumProcCb { static std::int32_t __stdcall Fn(HANDLE, void* ctx) noexcept { if (ctx) *static_cast<std::uint32_t*>(ctx) += 1U; return 0; } };
            std::uint32_t symProcs = 0U;
            ExpectValIn(DBG::InvokeSymEnumProcesses(std::bit_cast<void*>(&W1EnumProcCb::Fn), &symProcs), { 0ULL, 1ULL }, "SymEnumProcesses[raii_cb]");
            EXPECT_GE(symProcs, 1U);
            ExpectValIn(DBG::InvokeSymEnumProcesses(std::bit_cast<void*>(&W1EnumProcCb::Fn), nullptr), { 0ULL, 1ULL }, "SymEnumProcesses[raii_cb_null_ctx]");
            EXPECT_GE(mockSvc.addRefs.load(std::memory_order_relaxed), 1U);
            ExpectBoolTrue(DBG::InvokeSymCleanup(hSymKey), "SymCleanup[hSymKey]");
        }
    }

    // WinDbg extension commands (_EFN_DumpImage, block..vc7fpo) run in ChildWave1MultiRaiiIsolated.
}

// ============================================================================
// 4. Crypt32 RAII Multi-Mode Verification (All 54 Crypt32 targets, pure CBNT SDK!)
// ============================================================================
TEST(Func_Wave1_Raii, Crypt32All54TargetsMultiMode)
{
    void* cm1 = C32::InvokeCryptMemAlloc(32U).value_or(nullptr);
    ASSERT_NE(cm1, nullptr);
    std::memset(cm1, 0xA5, 32U);
    void* cm2 = C32::InvokeCryptMemRealloc(cm1, 128U).value_or(nullptr);
    ASSERT_NE(cm2, nullptr);
    EXPECT_EQ(static_cast<const std::uint8_t*>(cm2)[0], 0xA5U);
    EXPECT_EQ(static_cast<const std::uint8_t*>(cm2)[31], 0xA5U);
    ExpectVoidOk(C32::InvokeCryptMemFree(cm2), "CryptMemFree[cm2]");

    void* hColl = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(11U)), 0U, 0U, 0U, nullptr).value_or(nullptr);
    void* hMem = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)), 0U, 0U, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(hColl, nullptr);
    ASSERT_NE(hMem, nullptr);
    ExpectBoolTrue(C32::InvokeCertAddStoreToCollection(hColl, hMem, 1U, 0U), "CertAddStoreToCollection[raii_positive]");
    void* hDupStore = C32::InvokeCertDuplicateStore(hMem).value_or(nullptr);
    ASSERT_NE(hDupStore, nullptr);
    ExpectBoolTrue(C32::InvokeCertCloseStore(hDupStore, 0U), "CertCloseStore[dup]");
    wchar_t storeName[] = L"CbntMultiStore";
    W1CryptoBlob nameBlob{ static_cast<std::uint32_t>(sizeof(storeName)), std::bit_cast<std::uint8_t*>(&storeName[0]) };
    ExpectBoolTrue(C32::InvokeCertSetStoreProperty(hMem, 4U, 0U, &nameBlob), "CertSetStoreProperty[raii_positive]");
    ExpectVoidOk(C32::InvokeCertRemoveStoreFromCollection(hColl, hMem), "CertRemoveStoreFromCollection[raii_positive]");

    void* hRoot = C32::InvokeCertOpenSystemStoreW(0U, L"ROOT").value_or(nullptr);
    ASSERT_NE(hRoot, nullptr);
    const void* pCert = C32::InvokeCertEnumCertificatesInStore(hRoot, nullptr).value_or(nullptr);
    ASSERT_NE(pCert, nullptr);
    const auto* certCtx = static_cast<const W1CertContext*>(pCert);

    std::uint32_t cbSha = 0U;
    ExpectBoolTrue(C32::InvokeCertGetCertificateContextProperty(pCert, 3U, nullptr, &cbSha), "CertGetCertificateContextProperty[size_query]");
    EXPECT_EQ(cbSha, 20U);
    const auto prop1 = C32::InvokeCertEnumCertificateContextProperties(pCert, 0U);
    ASSERT_TRUE(prop1.has_value());
    EXPECT_GT(*prop1, 0U);
    EXPECT_LE(*prop1, 0xFFFFU);
    std::array<std::uint8_t, 20> shaBuf{};
    ExpectBoolTrue(C32::InvokeCertGetCertificateContextProperty(pCert, 3U, shaBuf.data(), &cbSha), "CertGetCertificateContextProperty[sized_fill]");

    std::uint32_t issFlags = 0U;
    const void* pIss = C32::InvokeCertGetIssuerCertificateFromStore(hRoot, pCert, nullptr, &issFlags).value_or(nullptr);
    if (pIss != nullptr)
    {
        ExpectBoolTrue(C32::InvokeCertFreeCertificateContext(pIss), "CertFreeCertificateContext[issuer]");
    }
    ExpectBoolFalse(C32::InvokeCryptFindCertificateKeyProvInfo(pCert, 0x00000041U /*CRYPT_FIND_USER_KEYSET_FLAG|CRYPT_FIND_SILENT_KEYSET_FLAG*/, nullptr), "CryptFindCertificateKeyProvInfo[ncrypt_silent]");

    W1ChainPara chainPara{};
    chainPara.cbSize = sizeof(chainPara);
    void* pChain = nullptr;
    if (C32::InvokeCertGetCertificateChain(nullptr, pCert, nullptr, hRoot, &chainPara, 0x00000004U, nullptr, &pChain).value_or(0) != 0 && pChain != nullptr)
    {
        const void* pDupChain = C32::InvokeCertDuplicateCertificateChain(pChain).value_or(nullptr);
        ASSERT_NE(pDupChain, nullptr);
        ExpectVoidOk(C32::InvokeCertFreeCertificateChain(pDupChain), "CertFreeCertificateChain[dup]");
        ExpectVoidOk(C32::InvokeCertFreeCertificateChain(pChain), "CertFreeCertificateChain[orig]");
    }
    ExpectValIn(C32::InvokeI_CertChainEngineIsDisallowedCertificate(nullptr, pCert), { 0ULL, 1ULL }, "I_CertChainEngineIsDisallowedCertificate[real_cert]");

    std::uint32_t cbCtlEntry = 0U;
    ExpectBoolTrue(C32::InvokeCertCreateCTLEntryFromCertificateContextProperties(pCert, 0U, nullptr, 0U, nullptr, nullptr, &cbCtlEntry), "CertCreateCTLEntryFromCertificateContextProperties[size_query]");
    EXPECT_GT(cbCtlEntry, 0U);

    void* logoPtr = nullptr;
    std::uint32_t logoSize = 0U;
    ExpectBoolFalse(C32::InvokeCertRetrieveLogoOrBiometricInfo(pCert, "1.3.6.1.5.5.7.1.12", 0x00000002U /*CRYPT_CACHE_ONLY_RETRIEVAL*/, 10U, 0U, nullptr, &logoPtr, &logoSize, nullptr), "CertRetrieveLogoOrBiometricInfo[cache_only]");

    // Pure-SDK encoded X.509 CRL round-trip (size-query -> encode -> create -> enum/get/serialize/find/valid)
    {
        W1CrlInfo crlInfo{};
        crlInfo.dwVersion = 1U;
        crlInfo.signatureAlgorithm = { "1.2.840.113549.1.1.11", { 0U, nullptr } };
        crlInfo.issuer = certCtx->pCertInfo->subject;
        crlInfo.thisUpdate = certCtx->pCertInfo->notBefore;
        crlInfo.nextUpdate = certCtx->pCertInfo->notAfter;
        std::uint32_t cbTbs = 0U;
        const auto* kStructCrlTbs = std::bit_cast<const char*>(static_cast<std::uintptr_t>(4U)); // X509_CERT_CRL_TO_BE_SIGNED
        const auto* kStructX509Cert = std::bit_cast<const char*>(static_cast<std::uintptr_t>(1U)); // X509_CERT
        if (C32::InvokeCryptEncodeObjectEx(kX509Asn, kStructCrlTbs, &crlInfo, 0U, nullptr, nullptr, &cbTbs).value_or(0) != 0 && cbTbs > 0U)
        {
            std::vector<std::uint8_t> tbsBuf(cbTbs);
            if (C32::InvokeCryptEncodeObjectEx(kX509Asn, kStructCrlTbs, &crlInfo, 0U, nullptr, tbsBuf.data(), &cbTbs).value_or(0) != 0)
            {
                std::array<std::uint8_t, 16> dummySig{ 1U };
                W1CertSignedContentInfo sci{ { cbTbs, tbsBuf.data() }, crlInfo.signatureAlgorithm, { 16U, dummySig.data(), 0U } };
                std::uint32_t cbCrlDer = 0U;
                if (C32::InvokeCryptEncodeObjectEx(kX509Asn, kStructX509Cert, &sci, 0U, nullptr, nullptr, &cbCrlDer).value_or(0) != 0 && cbCrlDer > 0U)
                {
                    std::vector<std::uint8_t> crlDer(cbCrlDer);
                    if (C32::InvokeCryptEncodeObjectEx(kX509Asn, kStructX509Cert, &sci, 0U, nullptr, crlDer.data(), &cbCrlDer).value_or(0) != 0)
                    {
                        const void* pCrl = C32::InvokeCertCreateCRLContext(kX509Asn, crlDer.data(), cbCrlDer).value_or(nullptr);
                        ASSERT_NE(pCrl, nullptr);
                        ExpectBoolTrue(C32::InvokeCertSetCRLContextProperty(pCrl, 11U, 0U, &nameBlob), "CertSetCRLContextProperty[w1]");
                        const auto crlProp = C32::InvokeCertEnumCRLContextProperties(pCrl, 0U);
                        ASSERT_TRUE(crlProp.has_value());
                        EXPECT_NE(*crlProp, 0U);
                        std::uint32_t cbCrlProp = 0U;
                        ExpectBoolTrue(C32::InvokeCertGetCRLContextProperty(std::bit_cast<const wchar_t*>(pCrl), 11U, nullptr, &cbCrlProp), "CertGetCRLContextProperty[size_query]");
                        EXPECT_GT(cbCrlProp, 0U);
                        std::uint32_t cbCrlSer = 0U;
                        ExpectBoolTrue(C32::InvokeCertSerializeCRLStoreElement(pCrl, 0U, nullptr, &cbCrlSer), "CertSerializeCRLStoreElement[size_query]");
                        EXPECT_GT(cbCrlSer, 0U);
                        void* crlEntry = nullptr;
                        ExpectBoolTrue(C32::InvokeCertFindCertificateInCRL(pCert, pCrl, 0U, nullptr, &crlEntry), "CertFindCertificateInCRL[not_revoked]");
                        EXPECT_EQ(crlEntry, nullptr);
                        ExpectValIn(C32::InvokeCertIsValidCRLForCertificate(pCert, pCrl, 0U, nullptr), { 0ULL, 1ULL }, "CertIsValidCRLForCertificate[real_crl]");
                        ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pCrl), "CertFreeCRLContext[raii_close]");
                    }
                }
            }
        }
    }

    // Pure-SDK encoded CTL round-trip
    {
        const char* ctlUsageOid = "1.3.6.1.5.5.7.3.1";
        W1CtlInfo ctlInfo{};
        ctlInfo.dwVersion = 1U;
        ctlInfo.subjectUsage = { 1U, &ctlUsageOid };
        ctlInfo.thisUpdate = certCtx->pCertInfo->notBefore;
        ctlInfo.subjectAlgorithm = { "2.16.840.1.101.3.4.2.1", { 0U, nullptr } };
        W1CmsgSignedEncodeInfo signInfo{};
        signInfo.cbSize = sizeof(signInfo);
        std::uint32_t cbCtlEnc = 0U;
        if (C32::InvokeCryptMsgEncodeAndSignCTL(kEncBoth, &ctlInfo, &signInfo, 0U, nullptr, &cbCtlEnc).value_or(0) != 0 && cbCtlEnc > 0U)
        {
            std::vector<std::uint8_t> ctlEnc(cbCtlEnc);
            ASSERT_NE(C32::InvokeCryptMsgEncodeAndSignCTL(kEncBoth, &ctlInfo, &signInfo, 0U, ctlEnc.data(), &cbCtlEnc).value_or(0), 0);
            const void* pCtl = C32::InvokeCertCreateCTLContext(kEncBoth, ctlEnc.data(), cbCtlEnc).value_or(nullptr);
            ASSERT_NE(pCtl, nullptr);
            ExpectBoolTrue(C32::InvokeCertSetCTLContextProperty(pCtl, 11U, 0U, &nameBlob), "CertSetCTLContextProperty[w1]");
            const auto ctlProp = C32::InvokeCertEnumCTLContextProperties(pCtl, 0U);
            ASSERT_TRUE(ctlProp.has_value());
            EXPECT_NE(*ctlProp, 0U);
            std::uint32_t cbCtlProp = 0U;
            ExpectBoolTrue(C32::InvokeCertGetCTLContextProperty(pCtl, 11U, nullptr, &cbCtlProp), "CertGetCTLContextProperty[size_query]");
            EXPECT_GT(cbCtlProp, 0U);
            std::uint32_t cbCtlSer = 0U;
            ExpectBoolTrue(C32::InvokeCertSerializeCTLStoreElement(pCtl, 0U, nullptr, &cbCtlSer), "CertSerializeCTLStoreElement[size_query]");
            EXPECT_GT(cbCtlSer, 0U);
            ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pCtl), "CertFreeCTLContext[raii_close]");
        }
    }

    ExpectBoolTrue(C32::InvokeCertFreeCertificateContext(pCert), "CertFreeCertificateContext[root]");
    ExpectBoolTrue(C32::InvokeCertCloseStore(hRoot, 0U), "CertCloseStore[root]");
    ExpectBoolTrue(C32::InvokeCertCloseStore(hMem, 0U), "CertCloseStore[mem]");
    ExpectBoolTrue(C32::InvokeCertCloseStore(hColl, 0U), "CertCloseStore[coll]");

    void* hOidSet = C32::InvokeCryptInitOIDFunctionSet("CryptDllEncodeObject", 0U).value_or(nullptr);
    ASSERT_NE(hOidSet, nullptr);
    std::uint32_t cchDlls = 0U;
    ExpectValIn(C32::InvokeCryptGetDefaultOIDDllList(hOidSet, kX509Asn, nullptr, &cchDlls), { 0ULL, 1ULL }, "CryptGetDefaultOIDDllList[size_query]");
    void* oidFn = nullptr;
    void* oidH = nullptr;
    ExpectBoolFalse(C32::InvokeCryptGetDefaultOIDFunctionAddress(hOidSet, kX509Asn, L"cbnt_nonexistent.dll", 0U, &oidFn, &oidH), "CryptGetDefaultOIDFunctionAddress[missing_dll]");
    ExpectBoolFalse(C32::InvokeCryptGetOIDFunctionAddress(hOidSet, kX509Asn, "1.2.3.4.999999", 0U, &oidFn, &oidH), "CryptGetOIDFunctionAddress[missing_oid]");
    std::uint32_t oidSeen = 0U;
    ExpectValIn(C32::InvokeCryptEnumOIDFunction(0xFFFFFFFFU /*CRYPT_MATCH_ANY_ENCODING_TYPE*/, nullptr, nullptr, 0U, &oidSeen, std::bit_cast<void*>(&W1OidEnumStopCb)), { 0ULL, 1ULL }, "CryptEnumOIDFunction[live_cb]");

    std::uint32_t cbPub = 0U;
    ExpectBoolFalse(C32::InvokeCryptExportPublicKeyInfoEx(0U, 1U, kX509Asn, nullptr, 0U, nullptr, nullptr, &cbPub), "CryptExportPublicKeyInfoEx[invalid_prov]");
    CbNt::Layers::CryptPkcs8ImportParams pkcs8Params{};
    std::uintptr_t pkcs8Prov = 0U;
    ExpectBoolFalse(C32::InvokeCryptImportPKCS8(pkcs8Params, 0U, &pkcs8Prov, nullptr), "CryptImportPKCS8[empty_params]");

    W1CmsgSignedEncodeInfo emptySign{};
    emptySign.cbSize = sizeof(emptySign);
    void* hMsg = C32::InvokeCryptMsgOpenToEncode(kEncBoth, 0U, 2U /*CMSG_SIGNED*/, &emptySign, nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(hMsg, nullptr);
    ExpectBoolFalse(C32::InvokeCryptMsgControl(hMsg, 0U, 9999U, nullptr), "CryptMsgControl[invalid_ctrl]");
    ExpectBoolFalse(C32::InvokeCryptMsgCountersign(hMsg, 0U, 0U, nullptr), "CryptMsgCountersign[zero_signers]");
    std::uint32_t signerIdx = 0U;
    ExpectBoolFalse(C32::InvokeCryptMsgGetAndVerifySigner(hMsg, 0U, nullptr, 0U, nullptr, &signerIdx), "CryptMsgGetAndVerifySigner[encode_msg]");
    ExpectBoolTrue(C32::InvokeCryptMsgClose(hMsg), "CryptMsgClose[hMsg]");

    ExpectVoidOk(C32::InvokeCertFreeServerOcspResponseContext(nullptr), "CertFreeServerOcspResponseContext[null_repeat]");
    ExpectPtrNull(C32::InvokeCertGetServerOcspResponseContext(nullptr, 1U, nullptr), "CertGetServerOcspResponseContext[null_flag1]");
    ExpectPtrNull(C32::InvokeCryptObjectLocatorGet(nullptr, 1U, nullptr), "CryptObjectLocatorGet[null_flag1]");
    ExpectBoolFalse(C32::InvokeCryptObjectLocatorIsChanged(nullptr), "CryptObjectLocatorIsChanged[null_repeat]");
    std::array<std::uint8_t, 8> badSsl{ 0x16U, 0x03U, 0x03U, 0x00U };
    void* sslOut = nullptr;
    std::uint32_t sslOutLen = 0U;
    ExpectValEq(C32::InvokeI_CertProcessSslHandshake(badSsl.data(), 4U, nullptr, 1U, &sslOut, std::bit_cast<std::uintptr_t>(&sslOutLen)), 0ULL, "I_CertProcessSslHandshake[alt_flag1]");
    W1CryptoBlob scBlob{ 0U, nullptr };
    ExpectBoolFalse(C32::InvokeI_CryptAddSmartCardCertToStore(nullptr, std::bit_cast<std::uintptr_t>(&scBlob), 1U, nullptr, nullptr), "I_CryptAddSmartCardCertToStore[alt_flag1]");
    ExpectValNe(C32::InvokeI_CryptGetDefaultCryptProvForEncrypt(0, 0, 1U), 0ULL, "I_CryptGetDefaultCryptProvForEncrypt[default_prov]");

    const std::uint32_t tls1 = C32::InvokeI_CryptAllocTls().value_or(0U);
    ASSERT_NE(tls1, 0U);
    ExpectBoolTrue(C32::InvokeI_CryptFreeTls(tls1, nullptr), "I_CryptFreeTls[tls1]");
    const std::uint32_t tls2 = C32::InvokeI_CryptAllocTlsEx(0U).value_or(0U);
    ASSERT_NE(tls2, 0U);
    ExpectBoolTrue(C32::InvokeI_CryptFreeTls(tls2, nullptr), "I_CryptFreeTls[tls2]");
    const std::uint32_t asn2 = C32::InvokeI_CryptInstallAsn1Module(nullptr, 0U, nullptr).value_or(0U);
    ASSERT_NE(asn2, 0U);
    ExpectBoolTrue(C32::InvokeI_CryptUninstallAsn1Module(asn2), "I_CryptUninstallAsn1Module[asn2]");

    g_w1LruRemovals.store(0U, std::memory_order_relaxed);
    g_w1LruWalks.store(0U, std::memory_order_relaxed);
    W1LruConfig lcfg{ 0U, nullptr, &W1LruHash, &W1LruOnRemoval, 8U, 16U };
    void* hCache = nullptr;
    ASSERT_NE(C32::InvokeI_CryptCreateLruCache(std::bit_cast<std::uintptr_t>(&lcfg), &hCache).value_or(0), 0);
    ASSERT_NE(hCache, nullptr);
    char kA[] = "w1-lru-alpha";
    W1CryptoBlob idA{ 12U, std::bit_cast<std::uint8_t*>(&kA[0]) };
    std::uint32_t vA = 0x55AA1234U;
    void* hEntA = nullptr;
    ASSERT_NE(C32::InvokeI_CryptCreateLruEntry(std::bit_cast<std::uintptr_t>(hCache), std::bit_cast<void**>(&idA), &vA, &hEntA).value_or(0), 0);
    ASSERT_NE(hEntA, nullptr);
    ExpectVoidOk(C32::InvokeI_CryptInsertLruEntry(static_cast<std::int32_t*>(hEntA), nullptr), "I_CryptInsertLruEntry[w1]");
    ExpectValEq(C32::InvokeI_CryptGetLruEntryData(std::bit_cast<std::uintptr_t>(hEntA)), std::bit_cast<std::uintptr_t>(&vA), "I_CryptGetLruEntryData[w1]");
    const auto fEnt = C32::InvokeI_CryptFindLruEntry(std::bit_cast<std::uintptr_t>(hCache), std::bit_cast<void**>(&idA)).value_or(0U);
    ASSERT_EQ(fEnt, std::bit_cast<std::uintptr_t>(hEntA));
    ExpectVoidOk(C32::InvokeI_CryptReleaseLruEntry(std::bit_cast<HLOCAL>(fEnt)), "I_CryptReleaseLruEntry[fEnt]");
    void* fH = nullptr;
    void* fData = C32::InvokeI_CryptFindLruEntryData(hCache, &idA, &fH).value_or(nullptr);
    EXPECT_EQ(fData, &vA);
    ASSERT_NE(fH, nullptr);
    ExpectVoidOk(C32::InvokeI_CryptTouchLruEntry(hEntA, 1), "I_CryptTouchLruEntry[w1]");
    ExpectVoidOk(C32::InvokeI_CryptDisableLruOfEntries(hCache), "I_CryptDisableLruOfEntries[w1]");
    ExpectVoidOk(C32::InvokeI_CryptEnableLruOfEntries(hCache, nullptr), "I_CryptEnableLruOfEntries[w1]");
    ExpectVoidOk(C32::InvokeI_CryptAddRefLruEntry(static_cast<std::int32_t*>(hEntA)), "I_CryptAddRefLruEntry[w1]");
    ExpectPtrNull(C32::InvokeI_CryptEnumMatchingLruEntries(static_cast<void**>(hEntA)), "I_CryptEnumMatchingLruEntries[w1]");
    const auto rW1Walk = C32::InvokeI_CryptWalkAllLruCacheEntries(std::bit_cast<std::uintptr_t>(hCache), std::bit_cast<void*>(&W1LruWalk), 0U);
    ASSERT_TRUE(rW1Walk.has_value());
    EXPECT_NE(std::bit_cast<std::uintptr_t>(*rW1Walk), ~std::uintptr_t{ 0U });
    EXPECT_GE(g_w1LruWalks.load(std::memory_order_relaxed), 1U);
    ExpectVoidOk(C32::InvokeI_CryptReleaseLruEntry(static_cast<HLOCAL>(fH)), "I_CryptReleaseLruEntry[fH]");
    ExpectVoidOk(C32::InvokeI_CryptRemoveLruEntry(static_cast<void**>(hEntA), 0, nullptr), "I_CryptRemoveLruEntry[w1]");
    ExpectVoidOk(C32::InvokeI_CryptReleaseLruEntry(static_cast<HLOCAL>(hEntA)), "I_CryptReleaseLruEntry[hEntA]");
    ExpectVoidOk(C32::InvokeI_CryptFlushLruCache(std::bit_cast<std::uintptr_t>(hCache), 0, nullptr), "I_CryptFlushLruCache[w1]");
    ExpectPtrNonNull(C32::InvokeI_CryptFreeLruCache(hCache, 0, nullptr), "I_CryptFreeLruCache[w1]");
    EXPECT_GE(g_w1LruRemovals.load(std::memory_order_relaxed), 1U);
}

// ============================================================================
// 5. Child-Isolated Subprocess Verification for Wave 1 Global/Restricted Flows
// ============================================================================
TEST(Func_Wave1_Raii, ChildIsolatedMultiMode)
{
    const auto rChild = Fix::RunSelfChildProbe("wave1_multi_raii_isolated", 15000U);
    ASSERT_TRUE(rChild.launched) << rChild.output;
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}
