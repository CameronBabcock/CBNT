/// @file FuncRaii_Crypto_Crypt32_CmsOidSip.cpp
/// @brief Strongly-typed C++23 RAII functional tests for Crypt32 Part 2 (drop_to_1 closure):
///        ASN.1 Decode/Format, PublicKey Import/Export/Hash/Verify, DefaultContext install/uninstall,
///        PKCS#7/CMS Message Sign/Decode/Verify/Hash/QueryObject, StringToBinary/DPAPI, OIDs/SIP,
///        Async/ObjectLocator/OCSP, and Internal I_Cert*/I_Crypt*/Ordinal_* helpers.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <wincrypt.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/BCryptExports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/NCryptExports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace BC = CbNt::Layers::BCrypt;
namespace C32 = CbNt::Layers::Crypt32;
namespace NC = CbNt::Layers::NCrypt;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;

constexpr std::uint32_t kX509Asn = X509_ASN_ENCODING;
constexpr std::uint32_t kEncBoth = X509_ASN_ENCODING | PKCS_7_ASN_ENCODING;
constexpr std::uint32_t kCertStoreProvMem = 2U;

void* UnconstPtr(const void* p) noexcept
{
    return std::bit_cast<void*>(std::bit_cast<std::uintptr_t>(p));
}

const char* IntResourceAnsi(std::uintptr_t id) noexcept
{
    return std::bit_cast<const char*>(id);
}

std::vector<std::uint16_t> MakeUtf16Z(const wchar_t* s)
{
    std::vector<std::uint16_t> out;
    if (s != nullptr)
    {
        while (*s != L'\0')
        {
            out.push_back(static_cast<std::uint16_t>(*s++));
        }
    }
    out.push_back(0U);
    return out;
}

std::int32_t WINAPI CmsCountOidInfoCb(const void* /*pInfo*/, void* pvArg) noexcept
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (cnt != nullptr && *cnt < 4U) ? 1 : 0;
}

std::int32_t WINAPI CmsCountKeyIdCb(
    const void*, std::uint32_t, void*, void* pvArg, std::uint32_t, std::uint32_t*, void**, std::uint32_t*) noexcept
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (cnt != nullptr && *cnt < 4U) ? 1 : 0;
}

std::uint32_t WINAPI CmsLruHashCb(const void* pRaw) noexcept
{
    const auto* pId = static_cast<const CRYPT_DATA_BLOB*>(pRaw);
    if (pId == nullptr || pId->pbData == nullptr || pId->cbData == 0U)
    {
        return 0U;
    }
    return static_cast<std::uint32_t>(pId->pbData[0]);
}

struct LocalSipDispatch
{
    std::uint32_t cbSize;
    HANDLE hSIP;
    void* pfGet;
    void* pfPut;
    void* pfCreate;
    void* pfVerify;
    void* pfRemove;
};

struct LocalLruCachePara
{
    std::uint32_t dwFlags;
    void(WINAPI* pfnFree)(void* pvData);
    std::uint32_t(WINAPI* pfnHash)(const void* pIdentifier);
    void(WINAPI* pfnOnRemoval)(void* pvData, void* pvRemovalContext);
    std::uint32_t cBuckets;
    std::uint32_t maxEntries;
};

class ScopedCertStore final
{
public:
    ScopedCertStore() noexcept = default;
    explicit ScopedCertStore(void* h) noexcept : m_h{ h } {}
    ~ScopedCertStore() noexcept { Reset(); }
    ScopedCertStore(const ScopedCertStore&) = delete;
    ScopedCertStore& operator=(const ScopedCertStore&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertCloseStore(m_h, 0U), "CertCloseStore[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedCertCtx final
{
public:
    ScopedCertCtx() noexcept = default;
    explicit ScopedCertCtx(const void* p) noexcept : m_p{ p } {}
    ~ScopedCertCtx() noexcept { Reset(); }
    ScopedCertCtx(const ScopedCertCtx&) = delete;
    ScopedCertCtx& operator=(const ScopedCertCtx&) = delete;

    void Reset(const void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertFreeCertificateContext(m_p), "CertFreeCertificateContext[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] const void* Get() const noexcept { return m_p; }
    [[nodiscard]] const CERT_CONTEXT* AsCert() const noexcept { return static_cast<const CERT_CONTEXT*>(m_p); }

private:
    const void* m_p{ nullptr };
};

class ScopedCryptMsg final
{
public:
    ScopedCryptMsg() noexcept = default;
    explicit ScopedCryptMsg(void* h) noexcept : m_h{ h } {}
    ~ScopedCryptMsg() noexcept { Reset(); }
    ScopedCryptMsg(const ScopedCryptMsg&) = delete;
    ScopedCryptMsg& operator=(const ScopedCryptMsg&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCryptMsgClose(m_h), "CryptMsgClose[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

struct ScopedCmsCertFixture final
{
    ScopedCertStore store;
    ScopedCertCtx cert;
    std::uintptr_t hCapiProv{ 0U };
    std::uintptr_t hKsp{ 0U };
    std::uintptr_t hCertKey{ 0U };

    ScopedCmsCertFixture()
    {
        ExpectBoolTrue(ADV::InvokeCryptAcquireContextW(&hCapiProv, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT), "CmsFix::AcquireCapi");
        const auto op = NC::InvokeNCryptOpenStorageProvider(&hKsp, L"Microsoft Software Key Storage Provider", 0U);
        ExpectNtOk(op, "CmsFix::OpenKsp");
        if (!op || *op < 0 || hKsp == 0U)
        {
            return;
        }
        const auto ck = NC::InvokeNCryptCreatePersistedKey(hKsp, &hCertKey, L"RSA", nullptr, 0U, 0U);
        ExpectNtOk(ck, "CmsFix::CreateKey");
        if (!ck || *ck < 0 || hCertKey == 0U)
        {
            return;
        }
        std::uint32_t bits = 2048U;
        ExpectNtOk(NC::InvokeNCryptSetProperty(hCertKey, L"Length", std::bit_cast<std::uint8_t*>(&bits), sizeof(bits), 0U), "CmsFix::Length");
        const auto fk = NC::InvokeNCryptFinalizeKey(hCertKey, 0U);
        ExpectNtOk(fk, "CmsFix::FinalizeKey");
        if (!fk || *fk < 0)
        {
            return;
        }

        std::uint32_t cbName = 0U;
        const auto s1 = C32::InvokeCertStrToNameW(kX509Asn, L"CN=CBNT-Raii-Cms", CERT_X500_NAME_STR, nullptr, nullptr, &cbName, nullptr);
        ExpectBoolTrue(s1, "CmsFix::CertStrToNameW[size]");
        if (!s1 || *s1 == 0 || cbName == 0U)
        {
            return;
        }
        std::vector<std::uint8_t> nameBuf(cbName);
        const auto s2 = C32::InvokeCertStrToNameW(kX509Asn, L"CN=CBNT-Raii-Cms", CERT_X500_NAME_STR, nullptr, nameBuf.data(), &cbName, nullptr);
        ExpectBoolTrue(s2, "CmsFix::CertStrToNameW[fill]");
        if (!s2 || *s2 == 0)
        {
            return;
        }
        CERT_NAME_BLOB nameBlob{ cbName, nameBuf.data() };
        char sigOid[] = "1.2.840.113549.1.1.11";
        CRYPT_ALGORITHM_IDENTIFIER sigAlg{ sigOid, { 0U, nullptr } };
        const auto rCert = C32::InvokeCertCreateSelfSignCertificate(hCertKey, &nameBlob, CERT_CREATE_SELFSIGN_NO_KEY_INFO, nullptr, &sigAlg, nullptr, nullptr, nullptr);
        if (!rCert || *rCert == nullptr)
        {
            return;
        }
        cert.Reset(*rCert);
        ExpectBoolTrue(
            C32::InvokeCertSetCertificateContextProperty(cert.Get(), CERT_NCRYPT_KEY_HANDLE_PROP_ID, CERT_STORE_NO_CRYPT_RELEASE_FLAG, std::bit_cast<const void*>(hCertKey)),
            "CmsFix::SetKeyProp");
        if (const auto rSt = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr); rSt && *rSt != nullptr)
        {
            store.Reset(*rSt);
            ExpectBoolTrue(C32::InvokeCertAddCertificateContextToStore(store.Get(), cert.Get(), CERT_STORE_ADD_REPLACE_EXISTING, nullptr), "CmsFix::AddCert");
        }
    }

    ~ScopedCmsCertFixture() noexcept
    {
        cert.Reset();
        store.Reset();
        if (hCertKey != 0U)
        {
            ExpectNtOk(NC::InvokeNCryptFreeObject(hCertKey), "CmsFix::FreeKey");
        }
        if (hKsp != 0U)
        {
            ExpectNtOk(NC::InvokeNCryptFreeObject(hKsp), "CmsFix::FreeKsp");
        }
        if (hCapiProv != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptReleaseContext(hCapiProv, 0U), "CmsFix::ReleaseCapi");
        }
    }

    ScopedCmsCertFixture(const ScopedCmsCertFixture&) = delete;
    ScopedCmsCertFixture& operator=(const ScopedCmsCertFixture&) = delete;

    [[nodiscard]] bool Valid() const noexcept
    {
        return cert.Get() != nullptr && store.Get() != nullptr && hCertKey != 0U && hCapiProv != 0U;
    }
};

} // namespace

// ============================================================================
// 1. ASN.1 Decode/Format, PublicKey Import/Export/Hash/Verify, DefaultContext, String/DPAPI
// ============================================================================

TEST(Func_Raii_Crypto_Crypt32, Asn1KeysHashVerifyDefaultCtxAndDpapi)
{
    ScopedCmsCertFixture fx;
    ASSERT_TRUE(fx.Valid());
    const CERT_CONTEXT* cctx = fx.cert.AsCert();
    ASSERT_NE(cctx->pCertInfo, nullptr);

    // A. CryptDecodeObject, CryptDecodeObjectEx, CryptFormatObject (2-phase buffer sizing + distinct flags!)
    {
        std::int32_t intVal = 0x123456;
        std::uint32_t cbEnc = 0U;
        ExpectBoolTrue(C32::InvokeCryptEncodeObjectEx(kX509Asn, IntResourceAnsi(27U /*X509_INTEGER*/), &intVal, 0U, nullptr, nullptr, &cbEnc), "EncodeInt[size]");
        std::vector<std::uint8_t> encInt(cbEnc);
        ExpectBoolTrue(C32::InvokeCryptEncodeObjectEx(kX509Asn, IntResourceAnsi(27U), &intVal, 0U, nullptr, encInt.data(), &cbEnc), "EncodeInt[fill]");

        std::uint32_t cbDec1 = 0U;
        ExpectBoolTrue(C32::InvokeCryptDecodeObject(kX509Asn, IntResourceAnsi(27U), encInt.data(), cbEnc, 0U, nullptr, &cbDec1), "CryptDecodeObject[size]");
        std::vector<std::uint8_t> dec1Buf(cbDec1);
        ExpectBoolTrue(C32::InvokeCryptDecodeObject(kX509Asn, IntResourceAnsi(27U), encInt.data(), cbEnc, 0U, dec1Buf.data(), &cbDec1), "CryptDecodeObject[fill]");
        ExpectBoolTrue(C32::InvokeCryptDecodeObject(kX509Asn, IntResourceAnsi(27U), encInt.data(), cbEnc, CRYPT_DECODE_NOCOPY_FLAG, dec1Buf.data(), &cbDec1), "CryptDecodeObject[nocopy]");

        std::uint32_t cbDec2 = 0U;
        ExpectBoolTrue(C32::InvokeCryptDecodeObjectEx(kX509Asn, IntResourceAnsi(27U), encInt.data(), cbEnc, 0U, nullptr, nullptr, &cbDec2), "CryptDecodeObjectEx[size]");
        std::vector<std::uint8_t> dec2Buf(cbDec2);
        ExpectBoolTrue(C32::InvokeCryptDecodeObjectEx(kX509Asn, IntResourceAnsi(27U), encInt.data(), cbEnc, CRYPT_DECODE_NOCOPY_FLAG, nullptr, dec2Buf.data(), &cbDec2), "CryptDecodeObjectEx[fill_nocopy]");

        std::uint32_t cbFmt = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptFormatObject(kX509Asn, 0U, 0U, nullptr, IntResourceAnsi(7U /*X509_NAME*/), cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData, nullptr, &cbFmt),
            "CryptFormatObject[size]");
        ASSERT_GT(cbFmt, 0U);
        std::vector<std::uint8_t> fmtBuf(cbFmt);
        ExpectBoolTrue(
            C32::InvokeCryptFormatObject(kX509Asn, 0U, 0U, nullptr, IntResourceAnsi(7U), cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData, fmtBuf.data(), &cbFmt),
            "CryptFormatObject[fill]");
        std::uint32_t cbFmtMulti = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptFormatObject(kX509Asn, 0U, CRYPT_FORMAT_STR_MULTI_LINE, nullptr, IntResourceAnsi(7U), cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData, nullptr, &cbFmtMulti),
            "CryptFormatObject[multiline_size]");
        ASSERT_GT(cbFmtMulti, 0U);
        std::vector<std::uint8_t> fmtMultiBuf(cbFmtMulti);
        ExpectBoolTrue(
            C32::InvokeCryptFormatObject(kX509Asn, 0U, CRYPT_FORMAT_STR_MULTI_LINE, nullptr, IntResourceAnsi(7U), cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData, fmtMultiBuf.data(), &cbFmtMulti),
            "CryptFormatObject[multiline]");
    }

    // B. CryptHashCertificate, CryptHashCertificate2, CryptHashPublicKeyInfo (2-phase sizing + distinct algs!)
    {
        std::uint32_t cbHash = 0U;
        ExpectBoolTrue(C32::InvokeCryptHashCertificate(0U, CALG_SHA_256, 0U, cctx->pbCertEncoded, cctx->cbCertEncoded, nullptr, &cbHash), "CryptHashCertificate[size]");
        ASSERT_EQ(cbHash, 32U);
        std::vector<std::uint8_t> h1(cbHash);
        ExpectBoolTrue(C32::InvokeCryptHashCertificate(0U, CALG_SHA_256, 0U, cctx->pbCertEncoded, cctx->cbCertEncoded, h1.data(), &cbHash), "CryptHashCertificate[fill]");

        std::uint32_t cbHash2 = 0U;
        ExpectBoolTrue(C32::InvokeCryptHashCertificate2(L"SHA256", 0U, nullptr, cctx->pbCertEncoded, cctx->cbCertEncoded, nullptr, &cbHash2), "CryptHashCertificate2[size]");
        ASSERT_EQ(cbHash2, 32U);
        std::vector<std::uint8_t> h2(cbHash2);
        ExpectBoolTrue(C32::InvokeCryptHashCertificate2(L"SHA256", 0U, nullptr, cctx->pbCertEncoded, cctx->cbCertEncoded, h2.data(), &cbHash2), "CryptHashCertificate2[fill]");
        EXPECT_EQ(h1, h2);

        std::uint32_t cbPkHash = 0U;
        ExpectBoolTrue(C32::InvokeCryptHashPublicKeyInfo(0U, CALG_SHA_256, 0U, kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, nullptr, &cbPkHash), "CryptHashPublicKeyInfo[size]");
        ASSERT_EQ(cbPkHash, 32U);
        std::vector<std::uint8_t> pkHash(cbPkHash);
        ExpectBoolTrue(C32::InvokeCryptHashPublicKeyInfo(0U, CALG_SHA_256, 0U, kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, pkHash.data(), &cbPkHash), "CryptHashPublicKeyInfo[fill]");
    }

    // C. PublicKey Import (ImportPublicKeyInfo, Ex, Ex2), ExportPublicKeyInfoFromBCryptKeyHandle (2-phase!), AcquireCertificatePrivateKey, VerifyCertificateSignature / Ex
    {
        std::uintptr_t hImpKey1 = 0U;
        ExpectBoolTrue(C32::InvokeCryptImportPublicKeyInfo(fx.hCapiProv, kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, &hImpKey1), "CryptImportPublicKeyInfo[live]");
        if (hImpKey1 != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hImpKey1), "DestroyKey[imp1]");
        }

        std::uintptr_t hImpKey2 = 0U;
        ExpectBoolTrue(C32::InvokeCryptImportPublicKeyInfoEx(fx.hCapiProv, kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, CALG_RSA_KEYX, 0U, nullptr, &hImpKey2), "CryptImportPublicKeyInfoEx[live]");
        if (hImpKey2 != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hImpKey2), "DestroyKey[imp2]");
        }

        void* hBCryptPub = nullptr;
        ExpectBoolTrue(C32::InvokeCryptImportPublicKeyInfoEx2(kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, 0U, nullptr, &hBCryptPub), "CryptImportPublicKeyInfoEx2[live]");
        ASSERT_NE(hBCryptPub, nullptr);

        std::uint32_t cbPubInfo = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(hBCryptPub, kX509Asn, nullptr, 0U, nullptr, nullptr, &cbPubInfo),
            "CryptExportPublicKeyInfoFromBCryptKeyHandle[size]");
        ASSERT_GT(cbPubInfo, 0U);
        std::vector<std::uint8_t> pubInfoBuf(cbPubInfo);
        ExpectBoolTrue(
            C32::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(hBCryptPub, kX509Asn, nullptr, 0U, nullptr, pubInfoBuf.data(), &cbPubInfo),
            "CryptExportPublicKeyInfoFromBCryptKeyHandle[fill]");
        ExpectNtOk(BC::InvokeBCryptDestroyKey(hBCryptPub), "BCryptDestroyKey[pub]");

        std::uintptr_t hPriv = 0U;
        std::uint32_t keySpec = 0U;
        std::int32_t callerFree = 0;
        ExpectBoolTrue(
            C32::InvokeCryptAcquireCertificatePrivateKey(
                fx.cert.Get(),
                CRYPT_ACQUIRE_CACHE_FLAG | CRYPT_ACQUIRE_ALLOW_NCRYPT_KEY_FLAG | CRYPT_ACQUIRE_SILENT_FLAG,
                nullptr,
                &hPriv,
                &keySpec,
                &callerFree),
            "CryptAcquireCertificatePrivateKey[allow_ncrypt]");
        EXPECT_EQ(hPriv, fx.hCertKey);
        EXPECT_EQ(keySpec, static_cast<std::uint32_t>(CERT_NCRYPT_KEY_SPEC));
        if (callerFree != 0 && hPriv != 0U)
        {
            if (keySpec == CERT_NCRYPT_KEY_SPEC)
            {
                ExpectNtOk(NC::InvokeNCryptFreeObject(hPriv), "NCryptFreeObject[priv]");
            }
            else
            {
                ExpectBoolTrue(ADV::InvokeCryptReleaseContext(hPriv, 0U), "CryptReleaseContext[priv]");
            }
        }
        const auto rBareCert = C32::InvokeCertCreateCertificateContext(kX509Asn, cctx->pbCertEncoded, cctx->cbCertEncoded);
        ExpectPtrNonNull(rBareCert, "CertCreateCertificateContext[bare_no_privkey]");
        ScopedCertCtx bareCert(rBareCert.value_or(nullptr));
        std::uintptr_t hPrivNeg = 0U;
        std::uint32_t keySpecNeg = 0U;
        std::int32_t callerFreeNeg = 0;
        ExpectBoolFalse(
            C32::InvokeCryptAcquireCertificatePrivateKey(
                bareCert.Get(),
                CRYPT_ACQUIRE_CACHE_FLAG | CRYPT_ACQUIRE_ALLOW_NCRYPT_KEY_FLAG | CRYPT_ACQUIRE_SILENT_FLAG,
                nullptr,
                &hPrivNeg,
                &keySpecNeg,
                &callerFreeNeg),
            "CryptAcquireCertificatePrivateKey[no_key_prop]");

        ExpectBoolTrue(
            C32::InvokeCryptVerifyCertificateSignature(0U, kX509Asn, cctx->pbCertEncoded, cctx->cbCertEncoded, &cctx->pCertInfo->SubjectPublicKeyInfo),
            "CryptVerifyCertificateSignature[self]");
        ExpectBoolTrue(
            C32::InvokeCryptVerifyCertificateSignatureEx(0U, kX509Asn, CRYPT_VERIFY_CERT_SIGN_SUBJECT_CERT, UnconstPtr(fx.cert.Get()), CRYPT_VERIFY_CERT_SIGN_ISSUER_CERT, UnconstPtr(fx.cert.Get()), 0U, nullptr),
            "CryptVerifyCertificateSignatureEx[self_cert]");
    }

    // D. CryptInstallDefaultContext + CryptUninstallDefaultContext (clean RAII pair with real CAPI provider, ZERO leak!)
    {
        void* hDefCtx = nullptr;
        char rsaSha256Oid[] = "1.2.840.113549.1.1.11";
        ExpectBoolTrue(
            C32::InvokeCryptInstallDefaultContext(fx.hCapiProv, CRYPT_DEFAULT_CONTEXT_CERT_SIGN_OID, rsaSha256Oid, 0U, nullptr, &hDefCtx),
            "CryptInstallDefaultContext[cert_sign_oid]");
        ASSERT_NE(hDefCtx, nullptr);
        ExpectBoolTrue(C32::InvokeCryptUninstallDefaultContext(hDefCtx, 0U, nullptr), "CryptUninstallDefaultContext[live]");

        void* hDefBad = nullptr;
        ExpectBoolFalse(C32::InvokeCryptInstallDefaultContext(0U, 0xFFFFU, nullptr, 0U, nullptr, &hDefBad), "CryptInstallDefaultContext[invalid_type]");
        ExpectBoolTrue(C32::InvokeCryptUninstallDefaultContext(nullptr, 0U, nullptr), "CryptUninstallDefaultContext[null]");
    }

    // E. CryptStringToBinaryA (2-phase + distinct flags: HEXRAW vs BASE64) + CryptUnprotectData (2-mode DPAPI round-trip)
    {
        const char hexStr[] = "43424E54";
        std::uint32_t cbBin = 0U;
        ExpectBoolTrue(C32::InvokeCryptStringToBinaryA(hexStr, 8U, CRYPT_STRING_HEXRAW, nullptr, &cbBin, nullptr, nullptr), "CryptStringToBinaryA[hex_size]");
        ASSERT_EQ(cbBin, 4U);
        std::vector<std::uint8_t> binBuf(cbBin);
        ExpectBoolTrue(C32::InvokeCryptStringToBinaryA(hexStr, 8U, CRYPT_STRING_HEXRAW, binBuf.data(), &cbBin, nullptr, nullptr), "CryptStringToBinaryA[hex_fill]");
        EXPECT_EQ(std::memcmp(binBuf.data(), "CBNT", 4U), 0);

        const char b64Str[] = "Q0JOVA==";
        std::uint32_t cbB64 = 0U;
        ExpectBoolTrue(C32::InvokeCryptStringToBinaryA(b64Str, 8U, CRYPT_STRING_BASE64, nullptr, &cbB64, nullptr, nullptr), "CryptStringToBinaryA[b64_size]");
        std::vector<std::uint8_t> b64Buf(cbB64);
        ExpectBoolTrue(C32::InvokeCryptStringToBinaryA(b64Str, 8U, CRYPT_STRING_BASE64, b64Buf.data(), &cbB64, nullptr, nullptr), "CryptStringToBinaryA[b64_fill]");
        EXPECT_EQ(std::memcmp(b64Buf.data(), "CBNT", 4U), 0);

        std::array<std::uint8_t, 12> secret{ 'C', 'b', 'N', 't', 'D', 'p', 'a', 'p', 'i', 'R', 'a', 'i' };
        CRYPT_DATA_BLOB inBlob{ 12U, secret.data() };
        CRYPT_DATA_BLOB encBlob{};
        CRYPT_DATA_BLOB decBlob{};
        std::uint32_t flags = CRYPTPROTECT_UI_FORBIDDEN;
        const auto rProt = C32::InvokeCryptProtectData(&inBlob, L"CbNtRaii", nullptr, nullptr, nullptr, flags, &encBlob);
        if (!rProt.has_value() || *rProt == 0)
        {
            flags |= CRYPTPROTECT_LOCAL_MACHINE;
            const auto rProtLm = C32::InvokeCryptProtectData(&inBlob, L"CbNtRaii", nullptr, nullptr, nullptr, flags, &encBlob);
            ExpectBoolTrue(rProtLm, "CryptProtectData[raii_lm]");
        }
        else
        {
            ExpectBoolTrue(rProt, "CryptProtectData[raii]");
        }
        wchar_t* descrOut = nullptr;
        ExpectBoolTrue(C32::InvokeCryptUnprotectData(&encBlob, &descrOut, nullptr, nullptr, nullptr, flags, &decBlob), "CryptUnprotectData[raii]");
        EXPECT_EQ(decBlob.cbData, 12U);
        if (decBlob.pbData != nullptr)
        {
            EXPECT_EQ(std::memcmp(decBlob.pbData, secret.data(), 12U), 0);
            ::LocalFree(decBlob.pbData);
        }
        if (encBlob.pbData != nullptr)
        {
            ::LocalFree(encBlob.pbData);
        }
        if (descrOut != nullptr)
        {
            ::LocalFree(descrOut);
        }
        CRYPT_DATA_BLOB badIn{ 4U, binBuf.data() };
        ExpectBoolFalse(C32::InvokeCryptUnprotectData(&badIn, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &decBlob), "CryptUnprotectData[bad]");
    }
}

// ============================================================================
// 2. PKCS#7/CMS Messages, OIDs, SIP Load/Retrieve, Async, ObjectLocator, & Internal I_Cert*/I_Crypt*
// ============================================================================

TEST(Func_Raii_Crypto_Crypt32, CmsMessagesOidsSipAsyncAndInternalHelpers)
{
    ScopedCmsCertFixture fx;
    ASSERT_TRUE(fx.Valid());
    const CERT_CONTEXT* cctx = fx.cert.AsCert();
    ASSERT_NE(cctx->pCertInfo, nullptr);

    // A. CMS Message CalculateEncodedLength, Duplicate, DecodeMessage, GetMessageCertificates, GetMessageSignerCount, VerifyMessageHash, VerifyDetachedMessageHash, VerifyDetachedMessageSignature, CryptQueryObject
    {
        char sha256Oid[] = "2.16.840.1.101.3.4.2.1";
        std::array<std::uint8_t, 16> payload{ 'C', 'B', 'N', 'T', '_', 'C', 'M', 'S', '_', 'P', 'A', 'Y', 'L', 'O', 'A', 'D' };
        const std::uint8_t* rgPb[1]{ payload.data() };
        std::uint32_t rgCb[1]{ 16U };

        // 1. CryptMsgCalculateEncodedLength (CMSG_DATA)
        const auto rCalcLen = C32::InvokeCryptMsgCalculateEncodedLength(kEncBoth, 0U, CMSG_DATA, nullptr, nullptr, 16U);
        ASSERT_TRUE(rCalcLen.has_value());
        EXPECT_GT(*rCalcLen, 16U);

        // 2. Attached signed message -> CryptGetMessageSignerCount, CryptGetMessageCertificates, CryptDecodeMessage, CryptMsgDuplicate, CryptQueryObject
        CRYPT_SIGN_MESSAGE_PARA signPara{};
        signPara.cbSize = sizeof(signPara);
        signPara.dwMsgEncodingType = kEncBoth;
        signPara.pSigningCert = cctx;
        signPara.HashAlgorithm.pszObjId = sha256Oid;
        signPara.cMsgCert = 1U;
        PCCERT_CONTEXT certArr[1]{ cctx };
        signPara.rgpMsgCert = certArr;

        std::uint32_t cbSigned = 0U;
        ExpectBoolTrue(C32::InvokeCryptSignMessage(&signPara, 0, 1U, rgPb, rgCb, nullptr, &cbSigned), "CryptSignMessage[att_size]");
        std::vector<std::uint8_t> signedMsg(cbSigned);
        ExpectBoolTrue(C32::InvokeCryptSignMessage(&signPara, 0, 1U, rgPb, rgCb, signedMsg.data(), &cbSigned), "CryptSignMessage[att_fill]");

        ExpectValEq(C32::InvokeCryptGetMessageSignerCount(kEncBoth, signedMsg.data(), cbSigned), 1ULL, "CryptGetMessageSignerCount[1]");
        const auto rMsgStore = C32::InvokeCryptGetMessageCertificates(kEncBoth, 0U, 0U, signedMsg.data(), cbSigned);
        ExpectPtrNonNull(rMsgStore, "CryptGetMessageCertificates[live]");
        ScopedCertStore msgStore(rMsgStore.value_or(nullptr));

        CRYPT_VERIFY_MESSAGE_PARA verPara{};
        verPara.cbSize = sizeof(verPara);
        verPara.dwMsgAndCertEncodingType = kEncBoth;
        std::uint32_t msgType = 0U;
        std::uint32_t innerType = 0U;
        std::uint32_t cbDecMsg = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptDecodeMessage(CMSG_SIGNED_FLAG, nullptr, &verPara, 0U, signedMsg.data(), cbSigned, 0U, &msgType, &innerType, nullptr, &cbDecMsg, nullptr, nullptr),
            "CryptDecodeMessage[size]");
        std::vector<std::uint8_t> decMsg(cbDecMsg);
        void* pSigner = nullptr;
        ExpectBoolTrue(
            C32::InvokeCryptDecodeMessage(CMSG_SIGNED_FLAG, nullptr, &verPara, 0U, signedMsg.data(), cbSigned, 0U, &msgType, &innerType, decMsg.data(), &cbDecMsg, nullptr, &pSigner),
            "CryptDecodeMessage[fill]");
        ScopedCertCtx signerCtx(pSigner);
        EXPECT_EQ(cbDecMsg, 16U);
        EXPECT_EQ(std::memcmp(decMsg.data(), payload.data(), 16U), 0);

        const auto rMsg = C32::InvokeCryptMsgOpenToDecode(kEncBoth, 0U, 0U, 0U, nullptr, nullptr);
        ExpectPtrNonNull(rMsg, "CryptMsgOpenToDecode");
        ScopedCryptMsg hMsg(rMsg.value_or(nullptr));
        const auto rMsgDup = C32::InvokeCryptMsgDuplicate(hMsg.Get());
        ExpectPtrNonNull(rMsgDup, "CryptMsgDuplicate[live]");
        ScopedCryptMsg hMsgDup(rMsgDup.value_or(nullptr));

        // 3. Detached signed message -> CryptVerifyDetachedMessageSignature
        std::uint32_t cbDetSign = 0U;
        ExpectBoolTrue(C32::InvokeCryptSignMessage(&signPara, 1, 1U, rgPb, rgCb, nullptr, &cbDetSign), "CryptSignMessage[det_size]");
        std::vector<std::uint8_t> detSign(cbDetSign);
        ExpectBoolTrue(C32::InvokeCryptSignMessage(&signPara, 1, 1U, rgPb, rgCb, detSign.data(), &cbDetSign), "CryptSignMessage[det_fill]");
        void* rgPbMut[1]{ payload.data() };
        void* pDetSigner = nullptr;
        ExpectBoolTrue(
            C32::InvokeCryptVerifyDetachedMessageSignature(&verPara, 0U, detSign.data(), cbDetSign, 1U, rgPbMut, rgCb, &pDetSigner),
            "CryptVerifyDetachedMessageSignature[live]");
        ScopedCertCtx detSignerCtx(pDetSigner);

        // 4. Attached & Detached hashed message -> CryptVerifyMessageHash & CryptVerifyDetachedMessageHash (2-phase!)
        CRYPT_HASH_MESSAGE_PARA hashPara{};
        hashPara.cbSize = sizeof(hashPara);
        hashPara.dwMsgEncodingType = kEncBoth;
        hashPara.HashAlgorithm.pszObjId = sha256Oid;

        std::uint32_t cbHashed = 0U;
        ExpectBoolTrue(C32::InvokeCryptHashMessage(&hashPara, 0, 1U, rgPb, rgCb, nullptr, &cbHashed, nullptr, nullptr), "CryptHashMessage[att_size]");
        std::vector<std::uint8_t> hashedMsg(cbHashed);
        ExpectBoolTrue(C32::InvokeCryptHashMessage(&hashPara, 0, 1U, rgPb, rgCb, hashedMsg.data(), &cbHashed, nullptr, nullptr), "CryptHashMessage[att_fill]");
        std::uint32_t cbVerPlain = 0U;
        std::uint32_t cbVerHash = 0U;
        ExpectBoolTrue(C32::InvokeCryptVerifyMessageHash(&hashPara, hashedMsg.data(), cbHashed, nullptr, &cbVerPlain, nullptr, &cbVerHash), "CryptVerifyMessageHash[size]");
        std::vector<std::uint8_t> verPlain(cbVerPlain);
        std::vector<std::uint8_t> verHash(cbVerHash);
        ExpectBoolTrue(C32::InvokeCryptVerifyMessageHash(&hashPara, hashedMsg.data(), cbHashed, verPlain.data(), &cbVerPlain, verHash.data(), &cbVerHash), "CryptVerifyMessageHash[fill]");

        std::uint32_t cbDetHash = 0U;
        ExpectBoolTrue(C32::InvokeCryptHashMessage(&hashPara, 1, 1U, rgPb, rgCb, nullptr, &cbDetHash, nullptr, nullptr), "CryptHashMessage[det_size]");
        std::vector<std::uint8_t> detHash(cbDetHash);
        ExpectBoolTrue(C32::InvokeCryptHashMessage(&hashPara, 1, 1U, rgPb, rgCb, detHash.data(), &cbDetHash, nullptr, nullptr), "CryptHashMessage[det_fill]");
        std::uint32_t cbDetComp = 0U;
        ExpectBoolTrue(C32::InvokeCryptVerifyDetachedMessageHash(&hashPara, detHash.data(), cbDetHash, 1U, rgPb, rgCb, nullptr, &cbDetComp), "CryptVerifyDetachedMessageHash[size]");
        std::vector<std::uint8_t> detComp(cbDetComp);
        ExpectBoolTrue(C32::InvokeCryptVerifyDetachedMessageHash(&hashPara, detHash.data(), cbDetHash, 1U, rgPb, rgCb, detComp.data(), &cbDetComp), "CryptVerifyDetachedMessageHash[fill]");

        // 5. CryptQueryObject on DER cert blob
        CRYPT_DATA_BLOB certBlob{ cctx->cbCertEncoded, cctx->pbCertEncoded };
        std::uint32_t qEnc = 0U;
        std::uint32_t qContent = 0U;
        std::uint32_t qFormat = 0U;
        void* qCtx = nullptr;
        ExpectBoolTrue(
            C32::InvokeCryptQueryObject(CERT_QUERY_OBJECT_BLOB, &certBlob, CERT_QUERY_CONTENT_FLAG_ALL, CERT_QUERY_FORMAT_FLAG_ALL, 0U, &qEnc, &qContent, &qFormat, nullptr, nullptr, &qCtx),
            "CryptQueryObject[cert_blob]");
        ScopedCertCtx qCert(qCtx);
    }

    // B. OIDs, LocalizedName, KeyId Enum, Async, SIP Retrieve/Load, ObjectLocator/OCSP drop_to_1
    {
        std::uint32_t oidCnt = 0U;
        ExpectBoolFalse(C32::InvokeCryptEnumOIDInfo(CRYPT_HASH_ALG_OID_GROUP_ID, 0U, &oidCnt, std::bit_cast<void*>(&CmsCountOidInfoCb)), "CryptEnumOIDInfo[hash_early_stop]");
        EXPECT_GT(oidCnt, 0U);
        char sha256Oid[] = "2.16.840.1.101.3.4.2.1";
        ExpectPtrNonNull(C32::InvokeCryptFindOIDInfo(CRYPT_OID_INFO_OID_KEY, sha256Oid, 0U), "CryptFindOIDInfo[sha256]");
        ExpectPtrNonNull(C32::InvokeCryptFindLocalizedName(L"Root"), "CryptFindLocalizedName[Root]");
        ExpectPtrNull(C32::InvokeCryptFindLocalizedName(L"CbntNoLocalizedName"), "CryptFindLocalizedName[missing]");

        std::uint32_t valType = 0U;
        std::uint32_t cbVal = 0U;
        ExpectBoolFalse(C32::InvokeCryptGetOIDFunctionValue(kX509Asn, "CbntNoFunc", sha256Oid, L"NoVal", &valType, nullptr, &cbVal), "CryptGetOIDFunctionValue[missing]");

        std::uint32_t kidCnt = 0U;
        ExpectBoolTrue(C32::InvokeCryptEnumKeyIdentifierProperties(nullptr, 0U, 0U, nullptr, nullptr, &kidCnt, std::bit_cast<void*>(&CmsCountKeyIdCb)), "CryptEnumKeyIdentifierProperties[enum]");

        // Admin OID register/unregister boundaries under restricted token + CryptInstallOIDFunctionAddress
        {
            std::optional<Fix::ScopedRestrictedThreadToken> restr;
            restr.emplace();
            if (!restr->Active())
            {
                restr.reset();
                FAIL() << "ScopedRestrictedThreadToken failed";
            }
            const auto rInstAddr = C32::InvokeCryptInstallOIDFunctionAddress(nullptr, kX509Asn, "CbntNoFunc", 0U, nullptr, 0U);
            const auto rRegDef = C32::InvokeCryptRegisterDefaultOIDFunction(kX509Asn, "CbntNoFunc", 0U, L"cbnt_nonexistent.dll");
            const auto rUnregDef = C32::InvokeCryptUnregisterDefaultOIDFunction(kX509Asn, "CbntNoFunc", L"cbnt_nonexistent.dll");
            const auto rUnregOid = C32::InvokeCryptUnregisterOIDFunction(kX509Asn, "CbntNoFunc", "1.2.3.4.5.99999");
            restr.reset();
            ExpectBoolTrue(rInstAddr, "CryptInstallOIDFunctionAddress[zero_entries]");
            ExpectBoolFalse(rRegDef, "CryptRegisterDefaultOIDFunction[restricted]");
            ExpectBoolFalse(rUnregDef, "CryptUnregisterDefaultOIDFunction[missing]");
            ExpectBoolFalse(rUnregOid, "CryptUnregisterOIDFunction[missing]");
        }

        // CryptCreateAsyncHandle (returns ERROR_CALL_NOT_IMPLEMENTED = 120)
        void* hAsync = nullptr;
        ExpectBoolFalse(C32::InvokeCryptCreateAsyncHandle(0U, &hAsync), "CryptCreateAsyncHandle[f0]");

        // SIP RetrieveSubjectGuid (on real system DLL) + RetrieveSubjectGuidForCatalogFile + CryptSIPLoad + CryptLoadSip
        std::array<wchar_t, MAX_PATH> sysDir{};
        const DWORD sysLen = ::GetSystemDirectoryW(sysDir.data(), MAX_PATH);
        ASSERT_GT(sysLen, 0U);
        const std::wstring ntdllPath = std::wstring(sysDir.data(), sysLen) + L"\\ntdll.dll";
        GUID sipGuid{};
        ExpectBoolTrue(C32::InvokeCryptSIPRetrieveSubjectGuid(ntdllPath.c_str(), nullptr, &sipGuid), "CryptSIPRetrieveSubjectGuid[ntdll]");
        GUID catGuid{};
        GUID zeroGuid{};
        ExpectBoolTrue(C32::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(ntdllPath.c_str(), nullptr, &catGuid), "CryptSIPRetrieveSubjectGuidForCatalogFile[ntdll]");
        EXPECT_NE(std::memcmp(&catGuid, &zeroGuid, sizeof(GUID)), 0);
        GUID missingCatGuid{};
        ExpectBoolFalse(C32::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(L"Z:\\cbnt_nonexistent_file.bin", nullptr, &missingCatGuid), "CryptSIPRetrieveSubjectGuidForCatalogFile[missing]");

        LocalSipDispatch disp{};
        disp.cbSize = sizeof(disp);
        ExpectBoolTrue(C32::InvokeCryptSIPLoad(&sipGuid, 0U, &disp), "CryptSIPLoad[pe_guid]");
        LocalSipDispatch disp2{};
        disp2.cbSize = sizeof(disp2);
        ExpectBoolTrue(C32::InvokeCryptLoadSip(&sipGuid, 0U, &disp2), "CryptLoadSip[pe_guid]");

        // OCSP / ObjectLocator drop_to_1
        ExpectVoidOk(C32::InvokeCertFreeServerOcspResponseContext(nullptr), "CertFreeServerOcspResponseContext[null]");
        ExpectPtrNull(C32::InvokeCertGetServerOcspResponseContext(nullptr, 0U, nullptr), "CertGetServerOcspResponseContext[null]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorGet(nullptr, 0U, nullptr), "CryptObjectLocatorGet[null]");
        ExpectBoolFalse(C32::InvokeCryptObjectLocatorIsChanged(nullptr), "CryptObjectLocatorIsChanged[null]");
        ExpectVoidOk(C32::InvokeCryptObjectLocatorFree(nullptr), "CryptObjectLocatorFree[null]");
        ExpectVoidOk(C32::InvokeCryptObjectLocatorRelease(0U, nullptr), "CryptObjectLocatorRelease[null]");
    }

    // C. Internal I_Cert* / I_Crypt* / Ordinal_1001 / Ordinal_1002 (all drop_to_1)
    {
        // I_CertUpdateStore / I_CertSyncStore
        const auto rMirror = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
        ExpectPtrNonNull(rMirror, "CertOpenStore[mirror]");
        ScopedCertStore mirrorStore(rMirror.value_or(nullptr));
        ExpectBoolTrue(C32::InvokeI_CertUpdateStore(mirrorStore.Get(), fx.store.Get(), 0U, nullptr), "I_CertUpdateStore[live]");
        ExpectBoolTrue(C32::InvokeI_CertSyncStore(fx.store.Get(), mirrorStore.Get()), "I_CertSyncStore[live]");

        // I_CertDiagControl, I_CertProtectFunction, I_CertSrvProtectFunction, I_CertWnfEnableFlushCache
        std::int64_t diagOut = 0LL;
        ExpectVoidOk(C32::InvokeI_CertDiagControl(0xFFFFFFFFU, nullptr, &diagOut), "I_CertDiagControl[invalid_flag]");
        std::uint32_t protOut = 0U;
        void* protPtr = nullptr;
        ExpectValEq(C32::InvokeI_CertProtectFunction(0xFFFFFFFFU, 0U, nullptr, nullptr, 0, &protPtr, &protOut), 0ULL, "I_CertProtectFunction[invalid]");
        std::uint8_t* srvOut = nullptr;
        std::uint32_t srvOutSz = 0U;
        ExpectWin32Err(C32::InvokeI_CertSrvProtectFunction(nullptr, 0xFFFFFFFFU, 0U, nullptr, nullptr, 0U, &srvOut, &srvOutSz, nullptr, nullptr), "I_CertSrvProtectFunction[invalid]");
        const auto rWnf = C32::InvokeI_CertWnfEnableFlushCache();
        ASSERT_TRUE(rWnf.has_value());
        EXPECT_TRUE(*rWnf == 0 || *rWnf == 1);

        // I_CryptAllocTls -> I_CryptSetTls -> I_CryptGetTls -> I_CryptDetachTls -> I_CryptFreeTls
        const auto rTls = C32::InvokeI_CryptAllocTls();
        ASSERT_TRUE(rTls.has_value());
        EXPECT_NE(*rTls, 0);
        if (*rTls != 0)
        {
            std::uint32_t tlsVal = 0x5A5AU;
            ExpectBoolTrue(C32::InvokeI_CryptSetTls(*rTls, &tlsVal), "I_CryptSetTls[live]");
            ExpectValNe(C32::InvokeI_CryptGetTls(*rTls), 0ULL, "I_CryptGetTls[live]");
            ExpectBoolTrue(C32::InvokeI_CryptDetachTls(*rTls), "I_CryptDetachTls[live]");
            ExpectBoolTrue(C32::InvokeI_CryptFreeTls(static_cast<std::uint32_t>(*rTls), nullptr), "I_CryptFreeTls[live]");
        }

        // I_CryptCreateLruCache -> I_CryptCreateLruEntry -> I_CryptGetLruEntryIdentifier -> release/free
        LocalLruCachePara lruPara{};
        lruPara.pfnFree = nullptr;
        lruPara.pfnHash = &CmsLruHashCb;
        lruPara.pfnOnRemoval = nullptr;
        lruPara.cBuckets = 8U;
        lruPara.maxEntries = 8U;
        void* hCache = nullptr;
        ExpectBoolTrue(C32::InvokeI_CryptCreateLruCache(std::bit_cast<std::uintptr_t>(&lruPara), &hCache), "I_CryptCreateLruCache[live]");
        if (hCache != nullptr)
        {
            std::array<std::uint8_t, 4> keyBytes{ 1U, 2U, 3U, 4U };
            CRYPT_DATA_BLOB keyBlob{ 4U, keyBytes.data() };
            void* hEntry = nullptr;
            ExpectBoolTrue(C32::InvokeI_CryptCreateLruEntry(std::bit_cast<std::uintptr_t>(hCache), std::bit_cast<void**>(&keyBlob), keyBytes.data(), &hEntry), "I_CryptCreateLruEntry[live]");
            if (hEntry != nullptr)
            {
                ExpectValNe(C32::InvokeI_CryptGetLruEntryIdentifier(std::bit_cast<std::uintptr_t>(hEntry)), 0ULL, "I_CryptGetLruEntryIdentifier[live]");
                ExpectVoidOk(C32::InvokeI_CryptReleaseLruEntry(hEntry), "I_CryptReleaseLruEntry[live]");
            }
            ExpectPtrNonNull(C32::InvokeI_CryptFreeLruCache(hCache, 0, nullptr), "I_CryptFreeLruCache[live]");
        }

        // I_CryptGetDefaultCryptProv, I_CryptGetFileVersion, I_CryptReadTrustedPublisherDWORDValueFromRegistry
        ExpectValNe(C32::InvokeI_CryptGetDefaultCryptProv(0), 0ULL, "I_CryptGetDefaultCryptProv[0]");
        std::array<wchar_t, MAX_PATH> sysDir{};
        const DWORD sysLen = ::GetSystemDirectoryW(sysDir.data(), MAX_PATH);
        ASSERT_GT(sysLen, 0U);
        const std::wstring crypt32Path = std::wstring(sysDir.data(), sysLen) + L"\\crypt32.dll";
        std::uint32_t verHi = 0U;
        std::uint32_t verLo = 0U;
        ExpectBoolTrue(C32::InvokeI_CryptGetFileVersion(crypt32Path.c_str(), &verHi, &verLo), "I_CryptGetFileVersion[crypt32]");
        EXPECT_GT(verHi, 0U);

        auto u16PubVal = MakeUtf16Z(L"CbntNonexistentDwordVal");
        std::uint32_t dwPubOut = 0U;
        ExpectBoolFalse(C32::InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(u16PubVal.data(), &dwPubOut), "I_CryptReadTrustedPublisherDWORDValueFromRegistry[missing]");

        // OSS / ASN1 / SmartCard / Ordinal_1001 & 1002
        ExpectPtrNull(C32::InvokeI_CryptGetAsn1Encoder(0U), "I_CryptGetAsn1Encoder[0]");
        ExpectPtrNull(C32::InvokeI_CryptGetAsn1Decoder(0U), "I_CryptGetAsn1Decoder[0]");
        ExpectValEq(C32::InvokeI_CryptInstallOssGlobal(0U, 0U, 0U), 0ULL, "I_CryptInstallOssGlobal[0]");
        ExpectPtrNull(C32::InvokeI_CryptGetOssGlobal(0U), "I_CryptGetOssGlobal[0]");
        ExpectBoolFalse(C32::InvokeI_CryptUninstallOssGlobal(0U), "I_CryptUninstallOssGlobal[0]");
        ExpectBoolFalse(C32::InvokeI_CryptRegisterSmartCardStore(0U, 0U, 0U, 0U, 0U), "I_CryptRegisterSmartCardStore[0]");
        ExpectBoolFalse(C32::InvokeI_CryptUnregisterSmartCardStore(0U), "I_CryptUnregisterSmartCardStore[0]");
        ExpectPtrNull(C32::InvokeI_CryptFindSmartCardCertInStore(nullptr, nullptr, 0U, nullptr), "I_CryptFindSmartCardCertInStore[null]");
        ExpectValEq(C32::InvokeOrdinal_1001(nullptr), 1ULL, "Ordinal_1001[null]");
        ExpectValEq(C32::InvokeOrdinal_1002(), 0ULL, "Ordinal_1002[call]");
    }
}
