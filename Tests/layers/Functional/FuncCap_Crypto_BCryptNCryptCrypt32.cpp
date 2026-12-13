/// @file FuncCap_Crypto_BCryptNCryptCrypt32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining BCrypt, NCrypt (including
///        all BCrypt forwarders, KSP persisted keys, ECDH, DPAPI-NG streams, Schannel SSL),
///        and Crypt32 (memory/collection stores, CRLs, CTLs, offline chains, PKCS#7/CMS,
///        ASN.1, OIDs, SIP, and internal I_Crypt helpers) exports.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/BCryptExports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/NCryptExports.h>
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
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace BC = CbNt::Layers::BCrypt;
namespace NC = CbNt::Layers::NCrypt;
namespace C32 = CbNt::Layers::Crypt32;
namespace A32 = CbNt::Layers::AdvApi32;

constexpr bool NtOk(std::int32_t st) noexcept
{
    return st >= 0;
}

constexpr std::uint32_t kCryptLocal = 1U;
constexpr std::uint32_t kCryptUm = 1U;
constexpr std::uint32_t kCryptAllProviders = 1U;
constexpr std::uint32_t kBCryptCipherInterface = 1U;
constexpr std::uint32_t kBCryptHashInterface = 2U;
constexpr std::uint32_t kBCryptHashOp = 0x00000002U;
constexpr std::uint32_t kBCryptMultiFlag = 0x00000040U;
constexpr std::uint32_t kBCryptUseSystemRng = 0x00000002U;
constexpr std::uint32_t kBCryptOpTypeHash = 1U;
constexpr std::uint32_t kBCryptHashOpData = 1U;
constexpr std::uint32_t kBCryptHashOpFinish = 2U;
constexpr std::uint32_t kKdfHashAlgorithm = 0U;
constexpr std::uint32_t kBCryptBufferVersion = 0U;
constexpr std::uint32_t kNCryptAllowExport = 0x00000001U;
constexpr std::uint32_t kNCryptAllowPlaintextExport = 0x00000002U;
constexpr std::uint32_t kNCryptOverwriteKeyFlag = 0x00000080U;
constexpr std::uint32_t kNCryptProtectLocalSystem = 0U;
constexpr std::uint32_t kX509AsnEncoding = 0x00000001U;
constexpr std::uint32_t kPkcs7AsnEncoding = 0x00010000U;
constexpr std::uint32_t kEncBoth = kX509AsnEncoding | kPkcs7AsnEncoding;
constexpr std::uint32_t kCertX500NameStr = 3U;
constexpr std::uint32_t kCertStoreAddReplaceExisting = 3U;
constexpr std::uint32_t kCertStoreAddAlways = 4U;
constexpr std::uint32_t kCertFriendlyNamePropId = 11U;
constexpr std::uint32_t kCertStoreLocalizedNamePropId = 0x1000U;
constexpr std::uint32_t kCertStoreProvMemory = 2U;
constexpr std::uint32_t kCertStoreProvCollection = 11U;
constexpr std::uint32_t kCertStoreSaveAsStore = 1U;
constexpr std::uint32_t kCertStoreSaveToMemory = 2U;
constexpr std::uint32_t kCertFindAny = 0U;
constexpr std::uint32_t kCertFindSubjectStrW = 0x00080007U;
constexpr std::uint32_t kCertChainCacheOnlyUrlRetrieval = 0x00000004U;
constexpr std::uint32_t kCertContextType = 1U;
constexpr std::uint32_t kX509Integer = 27U;
constexpr std::uint32_t kX509CrlToBeSigned = 3U;
constexpr std::uint32_t kCryptOidInfoOidKey = 1U;
constexpr std::uint32_t kCryptObjTypeBlob = 2U;
constexpr std::uint32_t kCertQueryContentFlagAll = 0x3FFFU;
constexpr std::uint32_t kCertQueryFormatFlagAll = 0x000EU;
constexpr std::uint32_t kCalgSha256 = 0x0000800CU;
constexpr std::uint32_t kExportPrivateKeys = 0x00000004U;
constexpr std::uint32_t kCmsgData = 1U;
constexpr std::uint32_t kCmsgCtrlVerifySignature = 1U;

struct LocalCryptoBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
};

struct LocalBitBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
    std::uint32_t cUnusedBits;
};

struct LocalAlgId
{
    const char* pszObjId;
    LocalCryptoBlob parameters;
};

struct LocalPubKeyInfo
{
    LocalAlgId algorithm;
    LocalBitBlob publicKey;
};

struct LocalCertExtension
{
    const char* pszObjId;
    std::int32_t fCritical;
    LocalCryptoBlob value;
};

struct LocalCertAttribute
{
    const char* pszObjId;
    std::uint32_t cValue;
    LocalCryptoBlob* rgValue;
};

struct LocalCertInfo
{
    std::uint32_t dwVersion;
    LocalCryptoBlob serialNumber;
    LocalAlgId signatureAlgorithm;
    LocalCryptoBlob issuer;
    FILETIME notBefore;
    FILETIME notAfter;
    LocalCryptoBlob subject;
    LocalPubKeyInfo subjectPublicKeyInfo;
    LocalBitBlob issuerUniqueId;
    LocalBitBlob subjectUniqueId;
    std::uint32_t cExtension;
    LocalCertExtension* rgExtension;
};

struct LocalCertContext
{
    std::uint32_t dwCertEncodingType;
    std::uint8_t* pbCertEncoded;
    std::uint32_t cbCertEncoded;
    LocalCertInfo* pCertInfo;
    void* hCertStore;
};

struct LocalCrlEntry
{
    LocalCryptoBlob serialNumber;
    FILETIME revocationDate;
    std::uint32_t cExtension;
    LocalCertExtension* rgExtension;
};

struct LocalCrlInfo
{
    std::uint32_t dwVersion;
    LocalAlgId signatureAlgorithm;
    LocalCryptoBlob issuer;
    FILETIME thisUpdate;
    FILETIME nextUpdate;
    std::uint32_t cCRLEntry;
    LocalCrlEntry* rgCRLEntry;
    std::uint32_t cExtension;
    LocalCertExtension* rgExtension;
};

struct LocalCrlContext
{
    std::uint32_t dwCertEncodingType;
    std::uint8_t* pbCrlEncoded;
    std::uint32_t cbCrlEncoded;
    LocalCrlInfo* pCrlInfo;
    void* hCertStore;
};

struct LocalCtlEntry
{
    LocalCryptoBlob subjectIdentifier;
    std::uint32_t cAttribute;
    LocalCertAttribute* rgAttribute;
};

struct LocalCtlUsage
{
    std::uint32_t cUsageIdentifier;
    const char** rgpszUsageIdentifier;
};

struct LocalCtlInfo
{
    std::uint32_t dwVersion;
    LocalCtlUsage subjectUsage;
    LocalCryptoBlob listIdentifier;
    LocalCryptoBlob sequenceNumber;
    FILETIME thisUpdate;
    FILETIME nextUpdate;
    LocalAlgId subjectAlgorithm;
    std::uint32_t cCTLEntry;
    LocalCtlEntry* rgCTLEntry;
    std::uint32_t cExtension;
    LocalCertExtension* rgExtension;
};

struct LocalCertId
{
    std::uint32_t dwIdChoice;
    union
    {
        struct
        {
            LocalCryptoBlob issuer;
            LocalCryptoBlob serialNumber;
        } issuerSerialNumber;
        LocalCryptoBlob keyId;
        LocalCryptoBlob hashId;
    };
};

struct LocalChainUsageMatch
{
    std::uint32_t dwType;
    LocalCtlUsage usage;
};

struct LocalChainPara
{
    std::uint32_t cbSize;
    LocalChainUsageMatch requestedUsage;
};

struct LocalChainPolicyPara
{
    std::uint32_t cbSize;
    std::uint32_t dwFlags;
    void* pvExtraPolicyPara;
};

struct LocalChainPolicyStatus
{
    std::uint32_t cbSize;
    std::uint32_t dwError;
    std::int32_t lChainIndex;
    std::int32_t lElementIndex;
    void* pvExtraPolicyStatus;
};

struct LocalChainEngineConfig
{
    std::uint32_t cbSize;
    void* hRestrictedRoot;
    void* hRestrictedTrust;
    void* hRestrictedOther;
    std::uint32_t cAdditionalStore;
    void** rghAdditionalStore;
    std::uint32_t dwFlags;
    std::uint32_t dwUrlRetrievalTimeout;
    std::uint32_t maximumCachedCertificates;
    std::uint32_t cycleDetectionModulus;
};

struct LocalCryptHashMsgPara
{
    std::uint32_t cbSize;
    std::uint32_t dwMsgEncodingType;
    std::uintptr_t hCryptProv;
    LocalAlgId hashAlgorithm;
    void* pvHashAuxInfo;
};

struct LocalCryptSignMsgPara
{
    std::uint32_t cbSize;
    std::uint32_t dwMsgEncodingType;
    const void* pSigningCert;
    LocalAlgId hashAlgorithm;
    void* pvHashAuxInfo;
    std::uint32_t cMsgCert;
    const void** rgpMsgCert;
    std::uint32_t cMsgCrl;
    const void** rgpMsgCrl;
    std::uint32_t cAuthAttr;
    LocalCertAttribute* rgAuthAttr;
    std::uint32_t cUnauthAttr;
    LocalCertAttribute* rgUnauthAttr;
    std::uint32_t dwFlags;
    std::uint32_t dwInnerContentType;
};

struct LocalCryptVerifyMsgPara
{
    std::uint32_t cbSize;
    std::uint32_t dwMsgAndCertEncodingType;
    std::uintptr_t hCryptProv;
    void* pfnGetSignerCertificate;
    void* pvGetArg;
};

struct LocalCryptEncryptMsgPara
{
    std::uint32_t cbSize;
    std::uint32_t dwMsgEncodingType;
    std::uintptr_t hCryptProv;
    LocalAlgId contentEncryptionAlgorithm;
    void* pvEncryptionAuxInfo;
    std::uint32_t dwFlags;
    std::uint32_t dwInnerContentType;
};

struct LocalCryptDecryptMsgPara
{
    std::uint32_t cbSize;
    std::uint32_t dwMsgAndCertEncodingType;
    std::uint32_t cCertStore;
    void** rghCertStore;
};

struct LocalCmsgSignedEncodeInfo
{
    std::uint32_t cbSize;
    std::uint32_t cSigners;
    void* rgSigners;
    std::uint32_t cCertEncoded;
    LocalCryptoBlob* rgCertEncoded;
    std::uint32_t cCrlEncoded;
    LocalCryptoBlob* rgCrlEncoded;
};

struct LocalBCryptBuf
{
    std::uint32_t cbBuffer;
    std::uint32_t bufferType;
    void* pvBuffer;
};

struct LocalBCryptBufDesc
{
    std::uint32_t ulVersion;
    std::uint32_t cBuffers;
    LocalBCryptBuf* pBuffers;
};

struct LocalMultiHashOp
{
    std::uint32_t iHash;
    std::uint32_t hashOperation;
    std::uint8_t* pbBuffer;
    std::uint32_t cbBuffer;
};

struct LocalAuthCipherModeInfo
{
    std::uint32_t cbSize;
    std::uint32_t dwInfoVersion;
    std::uint8_t* pbNonce;
    std::uint32_t cbNonce;
    std::uint8_t* pbAuthData;
    std::uint32_t cbAuthData;
    std::uint8_t* pbTag;
    std::uint32_t cbTag;
    std::uint8_t* pbMacContext;
    std::uint32_t cbMacContext;
    std::uint32_t cbAAD;
    std::uint64_t cbData;
    std::uint32_t dwFlags;
};

struct LocalProtectStreamInfo
{
    std::int32_t(WINAPI* pfnStreamOutput)(void* pvCallbackCtxt, const std::uint8_t* pbData, std::size_t cbData, std::int32_t fFinal);
    void* pvCallbackCtxt;
};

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

void* UnconstPtr(const void* p) noexcept
{
    return std::bit_cast<void*>(std::bit_cast<std::uintptr_t>(p));
}

std::int32_t WINAPI CollectStreamCallback(void* pvCtxt, const std::uint8_t* pbData, std::size_t cbData, std::int32_t /*fFinal*/)
{
    auto* out = static_cast<std::vector<std::uint8_t>*>(pvCtxt);
    if (out != nullptr && pbData != nullptr && cbData > 0U)
    {
        out->insert(out->end(), pbData, pbData + cbData);
    }
    return 0;
}

std::int32_t WINAPI CountEnumCallback1(const void* /*pInfo*/, void* pvArg)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t WINAPI CountEnumCallback3(const wchar_t* /*pwsz*/, std::uint32_t /*dwFlags*/, void* /*pvReserved*/, void* pvArg)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t WINAPI CountEnumStoreCallback(const void* /*pvSys*/, std::uint32_t /*dwFlags*/, const void* /*pStoreInfo*/, void* /*pvReserved*/, void* pvArg)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t WINAPI CountEnumPhysCallback(const void* /*pvSys*/, std::uint32_t /*dwFlags*/, const wchar_t* /*pwszStore*/, const void* /*pStoreInfo*/, void* /*pvReserved*/, void* pvArg)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t WINAPI CountOidFuncCallback(std::uint32_t /*dwEnc*/, const char* /*pszFunc*/, const char* /*pszOid*/, std::uint32_t /*cVal*/, const std::uint32_t* /*rgTypes*/, const wchar_t* const* /*rgNames*/, const std::uint8_t* const* /*rgData*/, const std::uint32_t* /*rgCb*/, void* pvArg)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t WINAPI CountKeyIdCallback(const void* /*pKeyId*/, std::uint32_t /*dwFlags*/, void* /*pvReserved*/, void* pvArg, std::uint32_t /*cProp*/, std::uint32_t* /*rgProp*/, void** /*rgData*/, std::uint32_t* /*rgCb*/)
{
    auto* cnt = static_cast<std::uint32_t*>(pvArg);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 4U) ? 1 : 0;
}

struct ScopedTestCert
{
    void* hStore{ nullptr };
    const void* pCert{ nullptr };
    std::uintptr_t hProv{ 0U };
    std::uintptr_t hCapiKey{ 0U };
    std::uintptr_t hKsp{ 0U };
    std::uintptr_t hCertKey{ 0U };

    ScopedTestCert()
    {
        // Ephemeral CAPI RSA keypair kept alive for legacy CryptExportPublicKeyInfo / CryptImportPublicKeyInfo
        if (const auto acq = A32::InvokeCryptAcquireContextW(&hProv, nullptr, nullptr, 24U /*PROV_RSA_AES*/, 0xF0000000U /*CRYPT_VERIFYCONTEXT*/); acq && *acq != 0)
        {
            static_cast<void>(A32::InvokeCryptGenKey(hProv, 1U /*AT_KEYEXCHANGE*/, (2048U << 16U) | 0x0001U /*CRYPT_EXPORTABLE*/, &hCapiKey));
        }

        // Ephemeral CNG RSA-2048 key in MS Software KSP for CertCreateSelfSignCertificate + CMS + CRL signing
        const auto op = NC::InvokeNCryptOpenStorageProvider(&hKsp, L"Microsoft Software Key Storage Provider", 0U);
        if (!op || !NtOk(*op) || hKsp == 0U)
        {
            return;
        }
        const auto ck = NC::InvokeNCryptCreatePersistedKey(hKsp, &hCertKey, L"RSA", nullptr, 0U, 0U);
        if (!ck || !NtOk(*ck) || hCertKey == 0U)
        {
            return;
        }
        std::uint32_t keyBits = 2048U;
        static_cast<void>(NC::InvokeNCryptSetProperty(hCertKey, L"Length", std::bit_cast<std::uint8_t*>(&keyBits), sizeof(keyBits), 0U));
        std::uint32_t expPolicy = 0x00000001U /*NCRYPT_ALLOW_EXPORT_FLAG*/ | 0x00000002U /*NCRYPT_ALLOW_PLAINTEXT_EXPORT_FLAG*/;
        static_cast<void>(NC::InvokeNCryptSetProperty(hCertKey, L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), sizeof(expPolicy), 0U));
        const auto fk = NC::InvokeNCryptFinalizeKey(hCertKey, 0U);
        if (!fk || !NtOk(*fk))
        {
            return;
        }

        std::uint32_t cbName = 0U;
        const auto s1 = C32::InvokeCertStrToNameW(kX509AsnEncoding, L"CN=CBNT-Cap-Test", kCertX500NameStr, nullptr, nullptr, &cbName, nullptr);
        if (!s1 || *s1 == 0 || cbName == 0U)
        {
            return;
        }
        std::vector<std::uint8_t> nameBuf(cbName);
        const auto s2 = C32::InvokeCertStrToNameW(kX509AsnEncoding, L"CN=CBNT-Cap-Test", kCertX500NameStr, nullptr, nameBuf.data(), &cbName, nullptr);
        if (!s2 || *s2 == 0)
        {
            return;
        }
        LocalCryptoBlob subjectBlob{ cbName, nameBuf.data() };
        LocalAlgId sigAlg{ "1.2.840.113549.1.1.11", { 0U, nullptr } };
        auto cert = C32::InvokeCertCreateSelfSignCertificate(hCertKey, &subjectBlob, 2U /*CERT_CREATE_SELFSIGN_NO_KEY_INFO*/, nullptr, &sigAlg, nullptr, nullptr, nullptr);
        if (cert && *cert != nullptr)
        {
            pCert = *cert;
            static_cast<void>(C32::InvokeCertSetCertificateContextProperty(
                pCert, 78U /*CERT_NCRYPT_KEY_HANDLE_PROP_ID*/, 1U /*CERT_STORE_NO_CRYPT_RELEASE_FLAG*/, std::bit_cast<const void*>(hCertKey)));
            auto st = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(kCertStoreProvMemory)), 0U, 0U, 0U, nullptr);
            if (st && *st != nullptr)
            {
                hStore = *st;
                const void* pStoreCert = nullptr;
                static_cast<void>(C32::InvokeCertAddCertificateContextToStore(hStore, pCert, kCertStoreAddReplaceExisting, &pStoreCert));
                if (pStoreCert != nullptr)
                {
                    static_cast<void>(C32::InvokeCertSetCertificateContextProperty(
                        pStoreCert, 78U /*CERT_NCRYPT_KEY_HANDLE_PROP_ID*/, 1U /*CERT_STORE_NO_CRYPT_RELEASE_FLAG*/, std::bit_cast<const void*>(hCertKey)));
                    static_cast<void>(C32::InvokeCertFreeCertificateContext(pStoreCert));
                }
            }
        }
    }

    ~ScopedTestCert() noexcept
    {
        if (pCert != nullptr)
        {
            static_cast<void>(C32::InvokeCertFreeCertificateContext(pCert));
        }
        if (hStore != nullptr)
        {
            static_cast<void>(C32::InvokeCertCloseStore(hStore, 0U));
        }
        if (hCertKey != 0U)
        {
            static_cast<void>(NC::InvokeNCryptFreeObject(hCertKey));
        }
        if (hKsp != 0U)
        {
            static_cast<void>(NC::InvokeNCryptFreeObject(hKsp));
        }
        if (hCapiKey != 0U)
        {
            static_cast<void>(A32::InvokeCryptDestroyKey(hCapiKey));
        }
        if (hProv != 0U)
        {
            static_cast<void>(A32::InvokeCryptReleaseContext(hProv, 0U));
        }
    }
};

} // namespace

// ============================================================================
// 1. BCrypt Remaining Capabilities (CAPI KDF, HKDF, Config Queries, Notify, ML-KEM gate)
// ============================================================================
TEST(Func_CapCrypto_BCrypt, KdfCapiHkdfConfigQueriesAndNotify)
{
    // A. BCryptDeriveKeyCapi: happy path + determinism + negative flow
    void* hSha = nullptr;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hSha, L"SHA256", nullptr, 0U).value_or(-1)));
    void* hAes = nullptr;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hAes, L"AES", nullptr, 0U).value_or(-1)));
    void* hHash1 = nullptr;
    void* hHash2 = nullptr;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptCreateHash(hSha, &hHash1, nullptr, 0U, nullptr, 0U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(BC::InvokeBCryptCreateHash(hSha, &hHash2, nullptr, 0U, nullptr, 0U, 0U).value_or(-1)));
    std::array<std::uint8_t, 8> pwd = { 'c', 'b', 'n', 't', '2', '0', '2', '6' };
    ASSERT_TRUE(NtOk(BC::InvokeBCryptHashData(hHash1, pwd.data(), static_cast<std::uint32_t>(pwd.size()), 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(BC::InvokeBCryptHashData(hHash2, pwd.data(), static_cast<std::uint32_t>(pwd.size()), 0U).value_or(-1)));

    std::array<std::uint8_t, 16> dk1{};
    std::array<std::uint8_t, 16> dk2{};
    ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKeyCapi(hHash1, hAes, dk1.data(), 16U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKeyCapi(hHash2, hAes, dk2.data(), 16U, 0U).value_or(-1)));
    EXPECT_EQ(dk1, dk2);
    EXPECT_FALSE(NtOk(BC::InvokeBCryptDeriveKeyCapi(nullptr, hAes, dk1.data(), 16U, 0U).value_or(0)));
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptDestroyHash(hHash1), 0ULL, "InvokeBCryptDestroyHash");
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptDestroyHash(hHash2), 0ULL, "InvokeBCryptDestroyHash");
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptCloseAlgorithmProvider(hAes, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptCloseAlgorithmProvider(hSha, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    // B. BCryptKeyDerivation (RFC 5869 HKDF): happy path + alternate output length + negative flow
    void* hHkdf = nullptr;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hHkdf, L"HKDF", nullptr, 0U).value_or(-1)));
    std::array<std::uint8_t, 22> ikm{};
    ikm.fill(0x0BU);
    void* hKey = nullptr;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptGenerateSymmetricKey(hHkdf, &hKey, nullptr, 0U, ikm.data(), static_cast<std::uint32_t>(ikm.size()), 0U).value_or(-1)));
    wchar_t hashNameBuf[] = L"SHA256";
    ASSERT_TRUE(NtOk(BC::InvokeBCryptSetProperty(
        hKey, L"HkdfHashAlgorithm", std::bit_cast<std::uint8_t*>(&hashNameBuf[0]),
        static_cast<std::uint32_t>(sizeof(hashNameBuf)), 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(BC::InvokeBCryptSetProperty(hKey, L"HkdfSaltAndFinalize", nullptr, 0U, 0U).value_or(-1)));

    std::array<std::uint8_t, 32> okm32{};
    std::array<std::uint8_t, 16> okm16{};
    std::uint32_t cbRes = 0U;
    ASSERT_TRUE(NtOk(BC::InvokeBCryptKeyDerivation(hKey, nullptr, okm32.data(), 32U, &cbRes, 0U).value_or(-1)));
    EXPECT_EQ(cbRes, 32U);
    ASSERT_TRUE(NtOk(BC::InvokeBCryptKeyDerivation(hKey, nullptr, okm16.data(), 16U, &cbRes, 0U).value_or(-1)));
    EXPECT_EQ(cbRes, 16U);
    EXPECT_EQ(std::memcmp(okm32.data(), okm16.data(), 16U), 0);
    EXPECT_FALSE(NtOk(BC::InvokeBCryptKeyDerivation(nullptr, nullptr, okm32.data(), 32U, &cbRes, 0U).value_or(0)));
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptDestroyKey(hKey), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(BC::InvokeBCryptCloseAlgorithmProvider(hHkdf, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    // C. BCryptQueryContextFunctionConfiguration + BCryptQueryContextFunctionProperty
    std::uint32_t cbCfg = 0U;
    void* pCfg = nullptr;
    const auto qCfg = BC::InvokeBCryptQueryContextFunctionConfiguration(kCryptLocal, L"SSL", 0x00010002U, L"SSL", &cbCfg, &pCfg);
    ASSERT_TRUE(qCfg.has_value());
    if (NtOk(*qCfg) && pCfg != nullptr)
    {
        EXPECT_GT(cbCfg, 0U);
        static_cast<void>(BC::InvokeBCryptFreeBuffer(pCfg));
    }
    EXPECT_FALSE(NtOk(BC::InvokeBCryptQueryContextFunctionConfiguration(kCryptLocal, L"CBNT_NONEXISTENT_CTX", kBCryptCipherInterface, L"AES", &cbCfg, &pCfg).value_or(0)));

    std::uint32_t cbProp = 0U;
    void* pProp = nullptr;
    const auto qProp = BC::InvokeBCryptQueryContextFunctionProperty(kCryptLocal, L"SSL", 0x00010002U, L"SSL", L"Functions", &cbProp, &pProp);
    ASSERT_TRUE(qProp.has_value());
    if (NtOk(*qProp) && pProp != nullptr)
    {
        static_cast<void>(BC::InvokeBCryptFreeBuffer(pProp));
    }
    EXPECT_FALSE(NtOk(BC::InvokeBCryptQueryContextFunctionProperty(kCryptLocal, L"CBNT_NONEXISTENT_CTX", kBCryptCipherInterface, L"AES", L"Functions", &cbProp, &pProp).value_or(0)));

    // D. BCryptRegisterConfigChangeNotify + BCryptUnregisterConfigChangeNotify
    HANDLE hNotify = nullptr;
    const auto reg = BC::InvokeBCryptRegisterConfigChangeNotify(&hNotify);
    ASSERT_TRUE(reg.has_value());
    if (NtOk(*reg))
    {
        EXPECT_NE(hNotify, nullptr);
        EXPECT_TRUE(NtOk(BC::InvokeBCryptUnregisterConfigChangeNotify(hNotify).value_or(-1)));
    }
    EXPECT_FALSE(NtOk(BC::InvokeBCryptRegisterConfigChangeNotify(nullptr).value_or(0)));
    EXPECT_FALSE(NtOk(BC::InvokeBCryptUnregisterConfigChangeNotify(nullptr).value_or(0)));

    // E. Build-26340 ML-KEM gate: BCryptEncapsulate / BCryptDecapsulate
    const auto rEnc = BC::ResolveBCryptEncapsulate();
    const auto rDec = BC::ResolveBCryptDecapsulate();
    if (rEnc.has_value() && rDec.has_value())
    {
        std::uint32_t cbSec = 0U;
        std::uint32_t cbCt = 0U;
        EXPECT_FALSE(NtOk(BC::InvokeBCryptEncapsulate(nullptr, nullptr, 0U, &cbSec, nullptr, 0U, &cbCt, 0U).value_or(0)));
        EXPECT_FALSE(NtOk(BC::InvokeBCryptDecapsulate(nullptr, nullptr, 0U, nullptr, 0U, &cbSec, 0U).value_or(0)));
    }
    else
    {
        EXPECT_FALSE(rEnc.has_value());
        EXPECT_FALSE(rDec.has_value());
    }
}

// ============================================================================
// 2. NCrypt -> BCrypt Forwarders Full End-to-End Parity
// ============================================================================
TEST(Func_CapCrypto_NCrypt, BCryptForwardersFullParity)
{
    std::array<std::uint8_t, 32> rnd1{};
    std::array<std::uint8_t, 32> rnd2{};
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenRandom(nullptr, rnd1.data(), 32U, kBCryptUseSystemRng).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenRandom(nullptr, rnd2.data(), 32U, kBCryptUseSystemRng).value_or(-1)));
    EXPECT_NE(rnd1, rnd2);
    std::uint8_t fips = 0xFFU;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGetFipsAlgorithmMode(&fips).value_or(-1)));
    EXPECT_TRUE(fips == 0U || fips == 1U);

    // SHA-256 streaming + duplicate + multi-hash + one-shot BCryptHash + PBKDF2 + CAPI KDF
    void* hSha = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hSha, L"SHA256", nullptr, 0U).value_or(-1)));
    std::uint32_t hashLen = 0U;
    std::uint32_t cbGot = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGetProperty(hSha, L"HashDigestLength", std::bit_cast<std::uint8_t*>(&hashLen), 4U, &cbGot, 0U).value_or(-1)));
    EXPECT_EQ(hashLen, 32U);

    void* hHash = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptCreateHash(hSha, &hHash, nullptr, 0U, nullptr, 0U, 0U).value_or(-1)));
    std::array<std::uint8_t, 3> abc = { 'a', 'b', 'c' };
    ASSERT_TRUE(NtOk(NC::InvokeBCryptHashData(hHash, abc.data(), 3U, 0U).value_or(-1)));
    void* hDup = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDuplicateHash(hHash, &hDup, nullptr, 0U, 0U).value_or(-1)));
    std::array<std::uint8_t, 32> d1{};
    std::array<std::uint8_t, 32> d2{};
    std::array<std::uint8_t, 32> d3{};
    ASSERT_TRUE(NtOk(NC::InvokeBCryptFinishHash(hHash, d1.data(), 32U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptFinishHash(hDup, d2.data(), 32U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptHash(hSha, nullptr, 0U, abc.data(), 3U, d3.data(), 32U).value_or(-1)));
    EXPECT_EQ(d1, d2);
    EXPECT_EQ(d1, d3);
    EXPECT_EQ(d1[0], 0xBAU);
    EXPECT_EQ(d1[1], 0x78U);
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyHash(hHash), 0ULL, "InvokeBCryptDestroyHash");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyHash(hDup), 0ULL, "InvokeBCryptDestroyHash");

    void* hShaM = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hShaM, L"SHA256", nullptr, kBCryptMultiFlag).value_or(-1)));
    void* hMulti = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptCreateMultiHash(hShaM, &hMulti, 1U, nullptr, 0U, nullptr, 0U, 0U).value_or(-1)));
    std::array<std::uint8_t, 32> dMulti{};
    std::array<LocalMultiHashOp, 2> ops{};
    ops[0] = { 0U, kBCryptHashOpData, abc.data(), 3U };
    ops[1] = { 0U, kBCryptHashOpFinish, dMulti.data(), 32U };
    ASSERT_TRUE(NtOk(NC::InvokeBCryptProcessMultiOperations(hMulti, kBCryptOpTypeHash, ops.data(), static_cast<std::uint32_t>(sizeof(ops)), 0U).value_or(-1)));
    EXPECT_EQ(dMulti, d1);
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyHash(hMulti), 0ULL, "InvokeBCryptDestroyHash");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hShaM, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    void* hHmac = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hHmac, L"SHA256", nullptr, 8U).value_or(-1)));
    std::array<std::uint8_t, 32> pbkdf{};
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDeriveKeyPBKDF2(hHmac, abc.data(), 3U, abc.data(), 3U, 1000ULL, pbkdf.data(), 32U, 0U).value_or(-1)));
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hHmac, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    void* hCapiH = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptCreateHash(hSha, &hCapiH, nullptr, 0U, nullptr, 0U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptHashData(hCapiH, abc.data(), 3U, 0U).value_or(-1)));
    void* hAes = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hAes, L"AES", nullptr, 0U).value_or(-1)));
    std::array<std::uint8_t, 16> capiKey{};
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDeriveKeyCapi(hCapiH, hAes, capiKey.data(), 16U, 0U).value_or(-1)));
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyHash(hCapiH), 0ULL, "InvokeBCryptDestroyHash");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hSha, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    // AES-128-GCM encrypt/decrypt/duplicate/export/import through NCrypt
    wchar_t gcmBuf[] = L"ChainingModeGCM";
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSetProperty(hAes, L"ChainingMode", std::bit_cast<std::uint8_t*>(&gcmBuf[0]), static_cast<std::uint32_t>(sizeof(gcmBuf)), 0U).value_or(-1)));
    void* hSym = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenerateSymmetricKey(hAes, &hSym, nullptr, 0U, capiKey.data(), 16U, 0U).value_or(-1)));
    void* hSymDup = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDuplicateKey(hSym, &hSymDup, nullptr, 0U, 0U).value_or(-1)));
    std::uint32_t cbBlob = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptExportKey(hSym, nullptr, L"KeyDataBlob", nullptr, 0U, &cbBlob, 0U).value_or(-1)));
    std::vector<std::uint8_t> keyBlob(cbBlob);
    ASSERT_TRUE(NtOk(NC::InvokeBCryptExportKey(hSym, nullptr, L"KeyDataBlob", keyBlob.data(), cbBlob, &cbBlob, 0U).value_or(-1)));
    void* hSymImp = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptImportKey(hAes, nullptr, L"KeyDataBlob", &hSymImp, nullptr, 0U, keyBlob.data(), cbBlob, 0U).value_or(-1)));

    std::array<std::uint8_t, 12> nonce = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    std::array<std::uint8_t, 16> tag{};
    std::array<std::uint8_t, 16> plain = { 'C', 'B', 'N', 'T', '_', 'N', 'C', 'R', 'Y', 'P', 'T', '_', 'G', 'C', 'M', '!' };
    std::array<std::uint8_t, 16> cipher{};
    std::array<std::uint8_t, 16> dec{};
    LocalAuthCipherModeInfo ai{};
    ai.cbSize = sizeof(ai);
    ai.dwInfoVersion = 1U;
    ai.pbNonce = nonce.data();
    ai.cbNonce = 12U;
    ai.pbTag = tag.data();
    ai.cbTag = 16U;
    std::uint32_t cbOut = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptEncrypt(hSym, plain.data(), 16U, &ai, nullptr, 0U, cipher.data(), 16U, &cbOut, 0U).value_or(-1)));
    EXPECT_NE(cipher, plain);
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDecrypt(hSymImp, cipher.data(), 16U, &ai, nullptr, 0U, dec.data(), 16U, &cbOut, 0U).value_or(-1)));
    EXPECT_EQ(dec, plain);
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hSym), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hSymDup), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hSymImp), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hAes, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    // ECDSA P-256 + ECDH P-256 + HKDF through NCrypt
    void* hEcdsa = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hEcdsa, L"ECDSA_P256", nullptr, 0U).value_or(-1)));
    void* hSignKey = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenerateKeyPair(hEcdsa, &hSignKey, 256U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptFinalizeKeyPair(hSignKey, 0U).value_or(-1)));
    std::uint32_t cbSig = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSignHash(hSignKey, nullptr, d1.data(), 32U, nullptr, 0U, &cbSig, 0U).value_or(-1)));
    std::vector<std::uint8_t> sig(cbSig);
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSignHash(hSignKey, nullptr, d1.data(), 32U, sig.data(), cbSig, &cbSig, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptVerifySignature(hSignKey, nullptr, d1.data(), 32U, sig.data(), cbSig, 0U).value_or(-1)));
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hSignKey), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hEcdsa, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    void* hEcdh = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hEcdh, L"ECDH_P256", nullptr, 0U).value_or(-1)));
    void* hPrivA = nullptr;
    void* hPrivB = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenerateKeyPair(hEcdh, &hPrivA, 256U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptFinalizeKeyPair(hPrivA, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenerateKeyPair(hEcdh, &hPrivB, 256U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptFinalizeKeyPair(hPrivB, 0U).value_or(-1)));
    std::uint32_t cbPubB = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptExportKey(hPrivB, nullptr, L"ECCPUBLICBLOB", nullptr, 0U, &cbPubB, 0U).value_or(-1)));
    std::vector<std::uint8_t> pubB(cbPubB);
    ASSERT_TRUE(NtOk(NC::InvokeBCryptExportKey(hPrivB, nullptr, L"ECCPUBLICBLOB", pubB.data(), cbPubB, &cbPubB, 0U).value_or(-1)));
    void* hImpPubB = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptImportKeyPair(hEcdh, nullptr, L"ECCPUBLICBLOB", &hImpPubB, pubB.data(), cbPubB, 0U).value_or(-1)));
    void* hSec = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSecretAgreement(hPrivA, hImpPubB, &hSec, 0U).value_or(-1)));
    wchar_t sha256Buf[] = L"SHA256";
    LocalBCryptBuf kdfBuf{ static_cast<std::uint32_t>(sizeof(sha256Buf)), kKdfHashAlgorithm, &sha256Buf[0] };
    LocalBCryptBufDesc kdfDesc{ kBCryptBufferVersion, 1U, &kdfBuf };
    std::array<std::uint8_t, 32> agreed{};
    std::uint32_t cbAg = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptDeriveKey(hSec, L"HASH", &kdfDesc, agreed.data(), 32U, &cbAg, 0U).value_or(-1)));
    EXPECT_EQ(cbAg, 32U);
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroySecret(hSec), 0ULL, "InvokeBCryptDestroySecret");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hImpPubB), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hPrivA), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hPrivB), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hEcdh, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    void* hHkdf = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptOpenAlgorithmProvider(&hHkdf, L"HKDF", nullptr, 0U).value_or(-1)));
    void* hHkdfKey = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptGenerateSymmetricKey(hHkdf, &hHkdfKey, nullptr, 0U, capiKey.data(), 16U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSetProperty(hHkdfKey, L"HkdfHashAlgorithm", std::bit_cast<std::uint8_t*>(&sha256Buf[0]), static_cast<std::uint32_t>(sizeof(sha256Buf)), 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeBCryptSetProperty(hHkdfKey, L"HkdfSaltAndFinalize", nullptr, 0U, 0U).value_or(-1)));
    std::array<std::uint8_t, 32> hkdfOut{};
    std::uint32_t cbHkdf = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptKeyDerivation(hHkdfKey, nullptr, hkdfOut.data(), 32U, &cbHkdf, 0U).value_or(-1)));
    EXPECT_EQ(cbHkdf, 32U);
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptDestroyKey(hHkdfKey), 0ULL, "InvokeBCryptDestroyKey");
    CbNt::Testing::ExpectValEq(NC::InvokeBCryptCloseAlgorithmProvider(hHkdf, 0U), 0ULL, "InvokeBCryptCloseAlgorithmProvider");

    // Enumeration & config queries through NCrypt
    std::uint32_t algCnt = 0U;
    void* pAlgs = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptEnumAlgorithms(kBCryptHashOp, &algCnt, &pAlgs, 0U).value_or(-1)));
    EXPECT_GT(algCnt, 0U);
    static_cast<void>(NC::InvokeBCryptFreeBuffer(pAlgs));

    std::uint32_t cbProv = 0U;
    void* pProv = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptEnumRegisteredProviders(&cbProv, &pProv).value_or(-1)));
    EXPECT_GT(cbProv, 0U);
    static_cast<void>(NC::InvokeBCryptFreeBuffer(pProv));

    std::uint32_t provCnt = 0U;
    void* pProvs = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptEnumProviders(L"SHA256", &provCnt, &pProvs, 0U).value_or(-1)));
    EXPECT_GT(provCnt, 0U);
    static_cast<void>(NC::InvokeBCryptFreeBuffer(pProvs));

    std::uint32_t cbCtx = 0U;
    void* pCtx = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeBCryptEnumContexts(kCryptLocal, &cbCtx, &pCtx).value_or(-1)));
    static_cast<void>(NC::InvokeBCryptFreeBuffer(pCtx));

    std::uint32_t cbFn = 0U;
    void* pFn = nullptr;
    if (NtOk(NC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"SSL", 0x00010002U, &cbFn, &pFn).value_or(-1)) && pFn != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pFn));
    }
    std::uint32_t cbCfp = 0U;
    void* pCfp = nullptr;
    if (NtOk(NC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"SSL", 0x00010002U, L"SSL", &cbCfp, &pCfp).value_or(-1)) && pCfp != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pCfp));
    }
    std::uint32_t cbQ = 0U;
    void* pQ = nullptr;
    if (NtOk(NC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"SSL", &cbQ, &pQ).value_or(-1)) && pQ != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pQ));
    }
    cbQ = 0U;
    pQ = nullptr;
    if (NtOk(NC::InvokeBCryptQueryContextFunctionConfiguration(kCryptLocal, L"SSL", 0x00010002U, L"SSL", &cbQ, &pQ).value_or(-1)) && pQ != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pQ));
    }
    cbQ = 0U;
    pQ = nullptr;
    if (NtOk(NC::InvokeBCryptQueryContextFunctionProperty(kCryptLocal, L"SSL", 0x00010002U, L"SSL", L"Functions", &cbQ, &pQ).value_or(-1)) && pQ != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pQ));
    }
    cbQ = 0U;
    pQ = nullptr;
    if (NtOk(NC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptHashInterface, &cbQ, &pQ).value_or(-1)) && pQ != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pQ));
    }
    cbQ = 0U;
    pQ = nullptr;
    if (NtOk(NC::InvokeBCryptResolveProviders(nullptr, kBCryptHashInterface, L"SHA256", nullptr, kCryptUm, kCryptAllProviders, &cbQ, &pQ).value_or(-1)) && pQ != nullptr)
    {
        static_cast<void>(NC::InvokeBCryptFreeBuffer(pQ));
    }
    HANDLE hNotif = nullptr;
    if (NtOk(NC::InvokeBCryptRegisterConfigChangeNotify(&hNotif).value_or(-1)) && hNotif != nullptr)
    {
        EXPECT_TRUE(NtOk(NC::InvokeBCryptUnregisterConfigChangeNotify(hNotif).value_or(-1)));
    }
}

// ============================================================================
// 3. NCrypt KSP (Persisted Key, ECDH Agreement, DPAPI-NG Streams) & Schannel SSL
// ============================================================================
TEST(Func_CapCrypto_NCrypt, KspPersistedEcdhDpapiNgAndSchannel)
{
    std::uintptr_t hProv = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptOpenStorageProvider(&hProv, L"Microsoft Software Key Storage Provider", 0U).value_or(-1)));
    ASSERT_NE(hProv, 0U);

    // Persisted key create -> finalize -> free -> open -> enum -> delete
    const std::wstring keyName = L"cbnt_cap_ksp_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(::GetTickCount64());
    std::uintptr_t hPersisted = 0U;
    const auto cr = NC::InvokeNCryptCreatePersistedKey(hProv, &hPersisted, L"ECDSA_P256", keyName.c_str(), 0U, kNCryptOverwriteKeyFlag);
    ASSERT_TRUE(cr.has_value());
    if (NtOk(*cr) && hPersisted != 0U)
    {
        if (NtOk(NC::InvokeNCryptFinalizeKey(hPersisted, 0U).value_or(-1)))
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hPersisted), "InvokeNCryptFreeObject");
            hPersisted = 0U;
            std::uintptr_t hOpened = 0U;
            EXPECT_TRUE(NtOk(NC::InvokeNCryptOpenKey(hProv, &hOpened, keyName.c_str(), 0U, 0U).value_or(-1)));
            void* pKeyName = nullptr;
            void* pEnumState = nullptr;
            const auto en = NC::InvokeNCryptEnumKeys(hProv, nullptr, &pKeyName, &pEnumState, 0U);
            ASSERT_TRUE(en.has_value());
            if (NtOk(*en) && pKeyName != nullptr)
            {
                CbNt::Testing::ExpectValEq(NC::InvokeNCryptFreeBuffer(pKeyName), 0ULL, "InvokeNCryptFreeBuffer");
            }
            if (pEnumState != nullptr)
            {
                CbNt::Testing::ExpectValEq(NC::InvokeNCryptFreeBuffer(pEnumState), 0ULL, "InvokeNCryptFreeBuffer");
            }
            if (hOpened != 0U)
            {
                EXPECT_TRUE(NtOk(NC::InvokeNCryptDeleteKey(hOpened, 0U).value_or(-1)));
            }
        }
        else
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hPersisted), "InvokeNCryptFreeObject");
        }
    }
    std::uintptr_t hMissing = 0U;
    EXPECT_FALSE(NtOk(NC::InvokeNCryptOpenKey(hProv, &hMissing, L"cbnt_does_not_exist_key_99999", 0U, 0U).value_or(0)));

    // ECDH P-256 agreement + NCryptDeriveKey (verify both peers match byte-for-byte!)
    std::uintptr_t hKa = 0U;
    std::uintptr_t hKb = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptCreatePersistedKey(hProv, &hKa, L"ECDH_P256", nullptr, 0U, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptCreatePersistedKey(hProv, &hKb, L"ECDH_P256", nullptr, 0U, 0U).value_or(-1)));
    std::uint32_t expPolicy = kNCryptAllowExport | kNCryptAllowPlaintextExport;
    CbNt::Testing::ExpectValEq(NC::InvokeNCryptSetProperty(hKa, L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), 4U, 0U), 0ULL, "InvokeNCryptSetProperty");
    CbNt::Testing::ExpectValEq(NC::InvokeNCryptSetProperty(hKb, L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), 4U, 0U), 0ULL, "InvokeNCryptSetProperty");
    ASSERT_TRUE(NtOk(NC::InvokeNCryptFinalizeKey(hKa, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptFinalizeKey(hKb, 0U).value_or(-1)));

    std::uint32_t cbPubA = 0U;
    std::uint32_t cbPubB = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptExportKey(hKa, 0U, L"ECCPUBLICBLOB", nullptr, nullptr, 0U, &cbPubA, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptExportKey(hKb, 0U, L"ECCPUBLICBLOB", nullptr, nullptr, 0U, &cbPubB, 0U).value_or(-1)));
    std::vector<std::uint8_t> pubA(cbPubA);
    std::vector<std::uint8_t> pubB(cbPubB);
    ASSERT_TRUE(NtOk(NC::InvokeNCryptExportKey(hKa, 0U, L"ECCPUBLICBLOB", nullptr, pubA.data(), cbPubA, &cbPubA, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptExportKey(hKb, 0U, L"ECCPUBLICBLOB", nullptr, pubB.data(), cbPubB, &cbPubB, 0U).value_or(-1)));

    std::uintptr_t hPubA = 0U;
    std::uintptr_t hPubB = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptImportKey(hProv, 0U, L"ECCPUBLICBLOB", nullptr, &hPubA, pubA.data(), cbPubA, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptImportKey(hProv, 0U, L"ECCPUBLICBLOB", nullptr, &hPubB, pubB.data(), cbPubB, 0U).value_or(-1)));

    std::uintptr_t hSecAB = 0U;
    std::uintptr_t hSecBA = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptSecretAgreement(hKa, hPubB, &hSecAB, 0U).value_or(-1)));
    ASSERT_TRUE(NtOk(NC::InvokeNCryptSecretAgreement(hKb, hPubA, &hSecBA, 0U).value_or(-1)));

    wchar_t sha256Buf[] = L"SHA256";
    LocalBCryptBuf kdfBuf{ static_cast<std::uint32_t>(sizeof(sha256Buf)), kKdfHashAlgorithm, &sha256Buf[0] };
    LocalBCryptBufDesc kdfDesc{ kBCryptBufferVersion, 1U, &kdfBuf };
    std::array<std::uint8_t, 32> keyAB{};
    std::array<std::uint8_t, 32> keyBA{};
    std::uint32_t cbDer = 0U;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptDeriveKey(hSecAB, L"HASH", &kdfDesc, keyAB.data(), 32U, &cbDer, 0U).value_or(-1)));
    EXPECT_EQ(cbDer, 32U);
    ASSERT_TRUE(NtOk(NC::InvokeNCryptDeriveKey(hSecBA, L"HASH", &kdfDesc, keyBA.data(), 32U, &cbDer, 0U).value_or(-1)));
    EXPECT_EQ(keyAB, keyBA);

    // Negative flows for NCryptKeyDerivation / Claim / TranslateHandle
    std::uint32_t cbDummy = 0U;
    EXPECT_FALSE(NtOk(NC::InvokeNCryptKeyDerivation(0U, nullptr, nullptr, 0U, &cbDummy, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeNCryptCreateClaim(0U, 0U, 0U, nullptr, nullptr, 0U, &cbDummy, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeNCryptVerifyClaim(0U, 0U, 0U, nullptr, nullptr, 0U, nullptr, 0U).value_or(0)));
    std::uintptr_t trProv = 0U;
    std::uintptr_t trKey = 0U;
    EXPECT_FALSE(NtOk(NC::InvokeNCryptTranslateHandle(&trProv, &trKey, 0U, 0U, 0U, 0U).value_or(0)));

    HANDLE hNotif = nullptr;
    const auto nck = NC::InvokeNCryptNotifyChangeKey(hProv, &hNotif, 0x00000001U);
    ASSERT_TRUE(nck.has_value());
    if (NtOk(*nck) && hNotif != nullptr)
    {
        CbNt::Testing::ExpectValEq(NC::InvokeNCryptNotifyChangeKey(hProv, &hNotif, 0x00000002U), 0ULL, "InvokeNCryptNotifyChangeKey");
    }

    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hSecAB), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hSecBA), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hPubA), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hPubB), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hKa), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hKb), "InvokeNCryptFreeObject");
    CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hProv), "InvokeNCryptFreeObject");

    // DPAPI-NG Protection Descriptor + Secret + Streaming Encrypt/Decrypt
    void* hDesc = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptCreateProtectionDescriptor(L"LOCAL=user", kNCryptProtectLocalSystem, &hDesc).value_or(-1)));
    ASSERT_NE(hDesc, nullptr);
    void* pDescInfo = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeNCryptGetProtectionDescriptorInfo(hDesc, nullptr, 1U, &pDescInfo).value_or(-1)));
    ASSERT_NE(pDescInfo, nullptr);
    EXPECT_NE(std::wstring_view(static_cast<const wchar_t*>(pDescInfo)).find(L"LOCAL=user"), std::wstring_view::npos);
    ::LocalFree(pDescInfo);

    const std::string secretMsg = "CBNT-DPAPI-NG-Verified-Secret-2026!";
    std::uint8_t* pProtBlob = nullptr;
    std::uint32_t cbProt = 0U;
    const auto ps = NC::InvokeNCryptProtectSecret(
        hDesc, 0U, std::bit_cast<const std::uint8_t*>(secretMsg.data()),
        static_cast<std::uint32_t>(secretMsg.size()), nullptr, nullptr, &pProtBlob, &cbProt);
    ASSERT_TRUE(ps.has_value());
    if (NtOk(*ps) && pProtBlob != nullptr && cbProt > 0U)
    {
        std::uint8_t* pUnprot = nullptr;
        std::uint32_t cbUnprot = 0U;
        void* hOutDesc = nullptr;
        ASSERT_TRUE(NtOk(NC::InvokeNCryptUnprotectSecret(
            &hOutDesc, 0U, static_cast<const std::uint8_t*>(pProtBlob), cbProt,
            nullptr, nullptr, &pUnprot, &cbUnprot).value_or(-1)));
        ASSERT_EQ(cbUnprot, secretMsg.size());
        EXPECT_EQ(std::memcmp(pUnprot, secretMsg.data(), secretMsg.size()), 0);
        ::LocalFree(pUnprot);
        if (hOutDesc != nullptr)
        {
            CbNt::Testing::ExpectValEq(NC::InvokeNCryptCloseProtectionDescriptor(hOutDesc), 0ULL, "InvokeNCryptCloseProtectionDescriptor");
        }
        ::LocalFree(pProtBlob);
    }

    std::vector<std::uint8_t> streamCipher;
    LocalProtectStreamInfo protInfo{ &CollectStreamCallback, &streamCipher };
    void* hProtStream = nullptr;
    const auto sp = NC::InvokeNCryptStreamOpenToProtect(hDesc, 0U, nullptr, &protInfo, &hProtStream);
    ASSERT_TRUE(sp.has_value());
    if (NtOk(*sp) && hProtStream != nullptr)
    {
        const std::string chunk1 = "CBNT-Stream-Chunk1-";
        const std::string chunk2 = "Chunk2-Final!";
        EXPECT_TRUE(NtOk(NC::InvokeNCryptStreamUpdate(hProtStream, std::bit_cast<const std::uint8_t*>(chunk1.data()), chunk1.size(), 0).value_or(-1)));
        EXPECT_TRUE(NtOk(NC::InvokeNCryptStreamUpdate(hProtStream, std::bit_cast<const std::uint8_t*>(chunk2.data()), chunk2.size(), 1).value_or(-1)));
        EXPECT_TRUE(NtOk(NC::InvokeNCryptStreamClose(hProtStream).value_or(-1)));
        ASSERT_FALSE(streamCipher.empty());

        std::vector<std::uint8_t> streamPlain;
        LocalProtectStreamInfo unprotInfo{ &CollectStreamCallback, &streamPlain };
        void* hUnprotStream = nullptr;
        ASSERT_TRUE(NtOk(NC::InvokeNCryptStreamOpenToUnprotect(&unprotInfo, 0U, nullptr, &hUnprotStream).value_or(-1)));
        ASSERT_TRUE(NtOk(NC::InvokeNCryptStreamUpdate(hUnprotStream, streamCipher.data(), streamCipher.size(), 1).value_or(-1)));
        ASSERT_TRUE(NtOk(NC::InvokeNCryptStreamClose(hUnprotStream).value_or(-1)));
        const std::string expected = chunk1 + chunk2;
        ASSERT_EQ(streamPlain.size(), expected.size());
        EXPECT_EQ(std::memcmp(streamPlain.data(), expected.data(), expected.size()), 0);
    }
    void* hBadStream = nullptr;
    EXPECT_FALSE(NtOk(NC::InvokeNCryptStreamOpenToUnprotectEx(nullptr, 0U, nullptr, &hBadStream).value_or(0)));
    std::size_t cchDescName = 0U;
    EXPECT_FALSE(NtOk(NC::InvokeNCryptQueryProtectionDescriptorName(L"CBNT_NONEXISTENT_RULE", nullptr, &cchDescName, 0U).value_or(0)));
    EXPECT_TRUE(NtOk(NC::InvokeNCryptCloseProtectionDescriptor(hDesc).value_or(-1)));
    EXPECT_FALSE(NtOk(NC::InvokeNCryptCloseKeyProtector(nullptr).value_or(0)));

    // Schannel SSL Protocol Provider (Ssl* APIs)
    std::uint32_t sslProvCnt = 0U;
    void* pSslProvs = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeSslEnumProtocolProviders(&sslProvCnt, &pSslProvs, 0).value_or(-1)));
    EXPECT_GT(sslProvCnt, 0U);
    if (pSslProvs != nullptr)
    {
        EXPECT_TRUE(NtOk(NC::InvokeSslFreeBuffer(pSslProvs).value_or(-1)));
    }

    void* hSslProvPtr = nullptr;
    ASSERT_TRUE(NtOk(NC::InvokeSslOpenProvider(&hSslProvPtr, L"Microsoft SSL Protocol Provider", 0U).value_or(-1)));
    ASSERT_NE(hSslProvPtr, nullptr);
    const std::uintptr_t hSslProv = std::bit_cast<std::uintptr_t>(hSslProvPtr);

    EXPECT_TRUE(NtOk(NC::InvokeSslIncrementProviderReferenceCount(std::bit_cast<std::uint32_t*>(hSslProv)).value_or(-1)));
    EXPECT_TRUE(NtOk(NC::InvokeSslDecrementProviderReferenceCount(hSslProv).value_or(-1)));

    std::uint32_t curveCnt = 0U;
    void* pCurves = nullptr;
    if (NtOk(NC::InvokeSslEnumEccCurves(hSslProv, &curveCnt, &pCurves, 0U).value_or(-1)) && pCurves != nullptr)
    {
        EXPECT_GT(curveCnt, 0U);
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeBuffer(pCurves), "InvokeSslFreeBuffer");
    }
    std::uint32_t grpCnt = 0U;
    void* pGrps = nullptr;
    if (NtOk(NC::InvokeSslEnumGroups(hSslProv, &pGrps, &grpCnt, 0U).value_or(-1)) && pGrps != nullptr)
    {
        EXPECT_GT(grpCnt, 0U);
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeBuffer(pGrps), "InvokeSslFreeBuffer");
    }

    std::uint64_t pCipherSuiteSlot = 0U;
    std::uint64_t pEnumStateSlot = 0U;
    const auto ecs = NC::InvokeSslEnumCipherSuites(std::bit_cast<std::uint32_t*>(hSslProv), 0U, &pCipherSuiteSlot, &pEnumStateSlot, 0);
    ASSERT_TRUE(ecs.has_value());
    if (NtOk(*ecs) && pCipherSuiteSlot != 0U)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(pCipherSuiteSlot))), "InvokeSslFreeBuffer");
    }
    if (pEnumStateSlot != 0U)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(pEnumStateSlot))), "InvokeSslFreeBuffer");
    }

    std::array<wchar_t, 64> prfName{};
    const auto prf = NC::InvokeSslGetCipherSuitePRFHashAlgorithm(hSslProv, 0x0303U, 0xC02FU, 0U, prfName.data(), 0U);
    ASSERT_TRUE(prf.has_value());
    if (NtOk(*prf))
    {
        EXPECT_STREQ(prfName.data(), L"SHA256");
    }

    std::uint64_t hHsHashSlot = 0U;
    const auto chh = NC::InvokeSslCreateHandshakeHash(hSslProv, &hHsHashSlot, 0x0303U, 0xC02FU, 0);
    ASSERT_TRUE(chh.has_value());
    if (NtOk(*chh) && hHsHashSlot != 0U)
    {
        const std::uintptr_t hHsHash = static_cast<std::uintptr_t>(hHsHashSlot);
        std::array<std::uint8_t, 4> hsData = { 0x01, 0x00, 0x00, 0x00 };
        EXPECT_TRUE(NtOk(NC::InvokeSslHashHandshake(hSslProv, hHsHash, hsData.data(), 4U, 0U).value_or(-1)));
        std::uintptr_t hDupHash = 0U;
        if (NtOk(NC::InvokeSslDuplicateTranscriptHash(hSslProv, hHsHash, &hDupHash, 0U).value_or(-1)) && hDupHash != 0U)
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeObject(std::bit_cast<std::int32_t*>(hDupHash), 0U), "InvokeSslFreeObject");
        }
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeObject(std::bit_cast<std::int32_t*>(hHsHash), 0U), "InvokeSslFreeObject");
    }

    std::uint32_t hdrSize = 0U;
    CbNt::Testing::ExpectValEq(NC::InvokeSslGetSessionTicketProtectionHeaderSize(hSslProv, 0U, &hdrSize, 0U), 0ULL, "InvokeSslGetSessionTicketProtectionHeaderSize");
    std::uint32_t cbSslOut = 0U;
    EXPECT_FALSE(NtOk(NC::InvokeSslEncryptPacket(hSslProv, 0U, nullptr, 0U, nullptr, 0U, &cbSslOut, 0ULL, 23U, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslDecryptPacket(hSslProv, 0U, nullptr, 0U, nullptr, 0U, &cbSslOut, 0ULL, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslExportKey(hSslProv, 0U, L"OPAQUEKEYBLOB", nullptr, 0U, &cbSslOut, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslSignHash(hSslProv, 0U, nullptr, 0U, nullptr, 0U, &cbSslOut, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslVerifySignature(hSslProv, 0U, nullptr, 0U, nullptr, 0U, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslExportKeyingMaterial(hSslProv, 0U, "EXPORTER", nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslProtectSessionTicket(hSslProv, 0U, nullptr, 0U, nullptr, 0U, &cbSslOut).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslUnprotectSessionTicket(hSslProv, 0U, nullptr, 0U, nullptr, 0U, &cbSslOut).value_or(0)));
    EXPECT_FALSE(NtOk(NC::InvokeSslGetKeyProperty(0U, L"Algorithm Name", nullptr, &cbSslOut, 0U).value_or(0)));

    EXPECT_TRUE(NtOk(NC::InvokeSslFreeObject(std::bit_cast<std::int32_t*>(hSslProv), 0U).value_or(-1)));
}

// ============================================================================
// 4. Crypt32 Stores, Certs, Links, Serialization, EKU, Chains, CRL, CTL
// ============================================================================
TEST(Func_CapCrypto_Crypt32, StoresCertsChainsCrlAndCtl)
{
    ScopedTestCert tc;
    ASSERT_NE(tc.pCert, nullptr);
    ASSERT_NE(tc.hStore, nullptr);
    const auto* certCtx = static_cast<const LocalCertContext*>(tc.pCert);
    ASSERT_NE(certCtx->pCertInfo, nullptr);

    void* hCol = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(kCertStoreProvCollection)), 0U, 0U, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(hCol, nullptr);
    ASSERT_NE(C32::InvokeCertAddStoreToCollection(hCol, tc.hStore, 0U, 0U).value_or(0), 0);

    std::wstring storeLabel = L"CBNT-Test-Store";
    LocalCryptoBlob lblBlob{ static_cast<std::uint32_t>((storeLabel.size() + 1U) * sizeof(wchar_t)), std::bit_cast<std::uint8_t*>(storeLabel.data()) };
    EXPECT_NE(C32::InvokeCertSetStoreProperty(tc.hStore, kCertStoreLocalizedNamePropId, 0U, &lblBlob).value_or(0), 0);
    std::uint32_t cbLbl = 0U;
    EXPECT_NE(C32::InvokeCertGetStoreProperty(tc.hStore, kCertStoreLocalizedNamePropId, nullptr, &cbLbl).value_or(0), 0);
    EXPECT_EQ(cbLbl, lblBlob.cbData);

    LocalCryptoBlob savedStore{ 0U, nullptr };
    ASSERT_NE(C32::InvokeCertSaveStore(tc.hStore, kEncBoth, kCertStoreSaveAsStore, kCertStoreSaveToMemory, &savedStore, 0U).value_or(0), 0);
    ASSERT_GT(savedStore.cbData, 0U);
    std::vector<std::uint8_t> storeBytes(savedStore.cbData);
    savedStore.pbData = storeBytes.data();
    ASSERT_NE(C32::InvokeCertSaveStore(tc.hStore, kEncBoth, kCertStoreSaveAsStore, kCertStoreSaveToMemory, &savedStore, 0U).value_or(0), 0);

    CbNt::Testing::ExpectValEq(C32::InvokeCertControlStore(tc.hStore, 0U, 1U, nullptr), 0ULL, "InvokeCertControlStore");
    void* hMirror = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(kCertStoreProvMemory)), 0U, 0U, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(hMirror, nullptr);
    CbNt::Testing::ExpectBoolTrue(C32::InvokeI_CertUpdateStore(hMirror, tc.hStore, 0U, nullptr), "InvokeI_CertUpdateStore");
    CbNt::Testing::ExpectBoolTrue(C32::InvokeI_CertSyncStore(tc.hStore, hMirror), "InvokeI_CertSyncStore");

    if (void* hSysA = C32::InvokeCertOpenSystemStoreA(0U, "MY").value_or(nullptr); hSysA != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hSysA, 0U), "InvokeCertCloseStore");
    }
    if (void* hSysW = C32::InvokeCertOpenSystemStoreW(0U, L"MY").value_or(nullptr); hSysW != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hSysW, 0U), "InvokeCertCloseStore");
    }

    std::uint32_t locCnt = 0U;
    EXPECT_NE(C32::InvokeCertEnumSystemStoreLocation(0U, &locCnt, std::bit_cast<void*>(&CountEnumCallback3)).value_or(0), 0);
    EXPECT_GT(locCnt, 0U);
    std::uint32_t sysCnt = 0U;
    CbNt::Testing::ExpectValEq(C32::InvokeCertEnumSystemStore(0x00010000U, nullptr, &sysCnt, std::bit_cast<void*>(&CountEnumStoreCallback)), 0ULL, "InvokeCertEnumSystemStore");
    std::uint32_t physCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertEnumPhysicalStore(L"MY", 0x00010000U, &physCnt, std::bit_cast<void*>(&CountEnumPhysCallback)), "InvokeCertEnumPhysicalStore");

    const void* pCreated = C32::InvokeCertCreateCertificateContext(kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded).value_or(nullptr);
    ASSERT_NE(pCreated, nullptr);
    const void* pCreated2 = C32::InvokeCertCreateContext(kCertContextType, kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(pCreated2, nullptr);
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pCreated2), "InvokeCertFreeCertificateContext");

    const void* pAdded = nullptr;
    ASSERT_NE(C32::InvokeCertAddEncodedCertificateToStore(hMirror, kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded, kCertStoreAddReplaceExisting, &pAdded).value_or(0), 0);
    ASSERT_NE(pAdded, nullptr);
    const void* pLinked = nullptr;
    ASSERT_NE(C32::InvokeCertAddCertificateLinkToStore(hMirror, tc.pCert, kCertStoreAddAlways, &pLinked).value_or(0), 0);
    if (pLinked != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pLinked), "InvokeCertFreeCertificateContext");
    }

    std::uint32_t cbSer = 0U;
    ASSERT_NE(C32::InvokeCertSerializeCertificateStoreElement(tc.pCert, 0U, nullptr, &cbSer).value_or(0), 0);
    std::vector<std::uint8_t> serBuf(cbSer);
    ASSERT_NE(C32::InvokeCertSerializeCertificateStoreElement(tc.pCert, 0U, serBuf.data(), &cbSer).value_or(0), 0);
    std::uint32_t ctxType = 0U;
    void* pDeser = nullptr;
    ASSERT_NE(C32::InvokeCertAddSerializedElementToStore(hMirror, serBuf.data(), cbSer, kCertStoreAddReplaceExisting, 0U, 2U /*CERT_STORE_CERTIFICATE_CONTEXT_FLAG*/, &ctxType, &pDeser).value_or(0), 0);
    EXPECT_EQ(ctxType, kCertContextType);
    if (pDeser != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pDeser), "InvokeCertFreeCertificateContext");
    }

    const void* pFound = C32::InvokeCertFindCertificateInStore(hCol, kEncBoth, 0U, kCertFindSubjectStrW, L"CBNT-Cap-Test", nullptr).value_or(nullptr);
    ASSERT_NE(pFound, nullptr);
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pFound), "InvokeCertFreeCertificateContext");

    LocalCertId cid{};
    cid.dwIdChoice = 1U;
    cid.issuerSerialNumber.issuer = certCtx->pCertInfo->issuer;
    cid.issuerSerialNumber.serialNumber = certCtx->pCertInfo->serialNumber;
    const void* pSubj = C32::InvokeCertGetSubjectCertificateFromStore(tc.hStore, kX509AsnEncoding, certCtx->pCertInfo).value_or(nullptr);
    ASSERT_NE(pSubj, nullptr);
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pSubj), "InvokeCertFreeCertificateContext");

    std::uint32_t issFlags = 0U;
    ::SetLastError(0U);
    const void* pIss = C32::InvokeCertGetIssuerCertificateFromStore(tc.hStore, tc.pCert, nullptr, &issFlags).value_or(nullptr);
    if (pIss != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pIss), "InvokeCertFreeCertificateContext");
    }
    else
    {
        // Self-signed certificates return NULL + CRYPT_E_SELF_SIGNED (0x80092007) per MSDN.
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(0x80092007U));
    }

    EXPECT_NE(C32::InvokeCertCompareIntegerBlob(&certCtx->pCertInfo->serialNumber, &certCtx->pCertInfo->serialNumber).value_or(0), 0);
    EXPECT_GE(C32::InvokeCertGetPublicKeyLength(kX509AsnEncoding, &certCtx->pCertInfo->subjectPublicKeyInfo).value_or(0U), 1024U);
    EXPECT_EQ(C32::InvokeCertVerifyValidityNesting(certCtx->pCertInfo, certCtx->pCertInfo).value_or(-1), 1);
    std::uint32_t verifyFlags = 0x00000003U;
    EXPECT_NE(C32::InvokeCertVerifySubjectCertificateContext(tc.pCert, tc.pCert, &verifyFlags).value_or(0), 0);
    EXPECT_EQ(verifyFlags, 0U);

    ASSERT_NE(C32::InvokeCertAddEnhancedKeyUsageIdentifier(pCreated, "1.3.6.1.5.5.7.3.1").value_or(0), 0);
    std::uint32_t cbEku = 0U;
    EXPECT_NE(C32::InvokeCertGetEnhancedKeyUsage(pCreated, 0U, nullptr, &cbEku).value_or(0), 0);
    EXPECT_GT(cbEku, 0U);
    EXPECT_NE(C32::InvokeCertRemoveEnhancedKeyUsageIdentifier(pCreated, "1.3.6.1.5.5.7.3.1").value_or(0), 0);
    const char* oidServer = "1.3.6.1.5.5.7.3.1";
    LocalCtlUsage ekuSet{ 1U, &oidServer };
    EXPECT_NE(C32::InvokeCertSetEnhancedKeyUsage(pCreated, &ekuSet).value_or(0), 0);
    std::int32_t cValidOids = 0;
    std::uint32_t cbValidOids = 0U;
    void* certArr[1] = { UnconstPtr(pCreated) };
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertGetValidUsages(1U, certArr, &cValidOids, nullptr, &cbValidOids), "InvokeCertGetValidUsages");
    std::uint8_t keyUsage = 0U;
    CbNt::Testing::ExpectValEq(C32::InvokeCertGetIntendedKeyUsage(kX509AsnEncoding, certCtx->pCertInfo, &keyUsage, 1U), 0ULL, "InvokeCertGetIntendedKeyUsage");

    std::array<char, 128> nameA{};
    const auto nLenA = C32::InvokeCertNameToStrA(kX509AsnEncoding, &certCtx->pCertInfo->subject, kCertX500NameStr, nameA.data(), 128U).value_or(0U);
    EXPECT_GT(nLenA, 1U);
    std::uint32_t cbEncA = 0U;
    EXPECT_NE(C32::InvokeCertStrToNameA(kX509AsnEncoding, "CN=CBNT-ANSI", kCertX500NameStr, nullptr, nullptr, &cbEncA, nullptr).value_or(0), 0);
    std::vector<std::uint8_t> encNameA(cbEncA);
    EXPECT_NE(C32::InvokeCertStrToNameA(kX509AsnEncoding, "CN=CBNT-ANSI", kCertX500NameStr, nullptr, encNameA.data(), &cbEncA, nullptr).value_or(0), 0);
    std::array<char, 64> rdnA{};
    std::array<wchar_t, 64> rdnW{};
    char helloRdn[] = "CBNT";
    LocalCryptoBlob rdnBlob{ 4U, std::bit_cast<std::uint8_t*>(&helloRdn[0]) };
    EXPECT_GT(C32::InvokeCertRDNValueToStrA(3U, &rdnBlob, rdnA.data(), 64U).value_or(0U), 1U);
    EXPECT_GT(C32::InvokeCertRDNValueToStrW(3U, &rdnBlob, rdnW.data(), 64U).value_or(0U), 1U);
    EXPECT_STREQ(rdnA.data(), "CBNT");
    EXPECT_STREQ(rdnW.data(), L"CBNT");
    EXPECT_EQ(C32::InvokeCertOIDToAlgId("1.3.14.3.2.26").value_or(0U), 0x00008004U /*CALG_SHA1*/);
    EXPECT_EQ(C32::InvokeCertOIDToAlgId("2.16.840.1.101.3.4.2.1").value_or(0U), 0xFFFFFFFFU /*CALG_OID_INFO_CNG_ONLY*/);
    const void* kSentinelPtr = std::bit_cast<const void*>(static_cast<std::uintptr_t>(1U));
    EXPECT_EQ(C32::InvokeCertFindAttribute("1.2.3", 0U, nullptr).value_or(kSentinelPtr), nullptr);
    EXPECT_EQ(C32::InvokeCertFindExtension("1.2.3", 0U, nullptr).value_or(kSentinelPtr), nullptr);
    struct LocalCertNameInfo { std::uint32_t cRDN; void* rgRDN; };
    LocalCertNameInfo emptyNameInfo{ 0U, nullptr };
    EXPECT_EQ(C32::InvokeCertFindRDNAttr("1.2.3", &emptyNameInfo).value_or(kSentinelPtr), nullptr);
    struct LocalStrongSignPara
    {
        std::uint32_t cbSize;
        std::uint32_t dwInfoChoice;
        const char* pszOID;
    };
    LocalStrongSignPara ssp{ sizeof(LocalStrongSignPara), 2U /*CERT_STRONG_SIGN_OID_INFO_CHOICE*/, "1.3.6.1.4.1.311.72.1.1" };
    EXPECT_NE(C32::InvokeCertIsStrongHashToSign(&ssp, L"SHA256", tc.pCert).value_or(0), 0);
    EXPECT_EQ(C32::InvokeCertIsWeakHash(1U, L"SHA256", 0U, nullptr, nullptr, nullptr).value_or(1), 0);
    CbNt::Testing::ExpectValEq(C32::InvokeCertIsWeakHash(1U, L"MD5", 0U, nullptr, nullptr, nullptr), 0ULL, "InvokeCertIsWeakHash");

    std::uint32_t cbTbsHash = 0U;
    ASSERT_NE(C32::InvokeCryptHashToBeSigned(0U, kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded, nullptr, &cbTbsHash).value_or(0), 0);
    std::vector<std::uint8_t> tbsHash(cbTbsHash);
    ASSERT_NE(C32::InvokeCryptHashToBeSigned(0U, kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded, tbsHash.data(), &cbTbsHash).value_or(0), 0);
    EXPECT_NE(C32::InvokeCryptVerifyCertificateSignature(0U, kX509AsnEncoding, certCtx->pbCertEncoded, certCtx->cbCertEncoded, &certCtx->pCertInfo->subjectPublicKeyInfo).value_or(0), 0);
    EXPECT_NE(C32::InvokeCryptVerifyCertificateSignatureEx(0U, kX509AsnEncoding, 2U, UnconstPtr(tc.pCert), 2U, UnconstPtr(tc.pCert), 0U, nullptr).value_or(0), 0);

    std::uint32_t cbPki = 0U;
    ASSERT_NE(C32::InvokeCryptExportPublicKeyInfo(tc.hProv, 1U, kX509AsnEncoding, nullptr, &cbPki).value_or(0), 0);
    std::vector<std::uint8_t> pkiBuf(cbPki);
    ASSERT_NE(C32::InvokeCryptExportPublicKeyInfo(tc.hProv, 1U, kX509AsnEncoding, pkiBuf.data(), &cbPki).value_or(0), 0);
    std::uint32_t cbPkiEx = 0U;
    ASSERT_NE(C32::InvokeCryptExportPublicKeyInfoEx(tc.hProv, 1U, kX509AsnEncoding, nullptr, 0U, nullptr, nullptr, &cbPkiEx).value_or(0), 0);
    std::uintptr_t hImp1 = 0U;
    if (C32::InvokeCryptImportPublicKeyInfo(tc.hProv, kX509AsnEncoding, pkiBuf.data(), &hImp1).value_or(0) != 0 && hImp1 != 0U)
    {
        CbNt::Testing::ExpectBoolTrue(A32::InvokeCryptDestroyKey(hImp1), "InvokeCryptDestroyKey");
    }
    std::uintptr_t hImp2 = 0U;
    if (C32::InvokeCryptImportPublicKeyInfoEx(tc.hProv, kX509AsnEncoding, pkiBuf.data(), 0U, 0U, nullptr, &hImp2).value_or(0) != 0 && hImp2 != 0U)
    {
        CbNt::Testing::ExpectBoolTrue(A32::InvokeCryptDestroyKey(hImp2), "InvokeCryptDestroyKey");
    }
    void* hBCryptPub = nullptr;
    if (C32::InvokeCryptImportPublicKeyInfoEx2(kX509AsnEncoding, pkiBuf.data(), 0U, nullptr, &hBCryptPub).value_or(0) != 0 && hBCryptPub != nullptr)
    {
        std::uint32_t cbFromBc = 0U;
        EXPECT_NE(C32::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(hBCryptPub, kX509AsnEncoding, nullptr, 0U, nullptr, nullptr, &cbFromBc).value_or(0), 0);
        CbNt::Testing::ExpectValEq(BC::InvokeBCryptDestroyKey(hBCryptPub), 0ULL, "InvokeBCryptDestroyKey");
    }

    std::uintptr_t hPrivKey = 0U;
    std::uint32_t keySpec = 0U;
    std::int32_t callerFree = 0;
    if (C32::InvokeCryptAcquireCertificatePrivateKey(tc.pCert, 0x00010040U /*ALLOW_NCRYPT|SILENT*/, nullptr, &hPrivKey, &keySpec, &callerFree).value_or(0) != 0 && callerFree != 0 && hPrivKey != 0U)
    {
        if (keySpec == 0xFFFFFFFFU)
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeNCryptFreeObject(hPrivKey), "InvokeNCryptFreeObject");
        }
        else
        {
            CbNt::Testing::ExpectBoolFlag(A32::InvokeCryptReleaseContext(hPrivKey, 0U), "InvokeCryptReleaseContext");
        }
    }
    CbNt::Testing::ExpectValEq(C32::InvokeCryptFindCertificateKeyProvInfo(tc.pCert, 0x00000041U /*USER|SILENT*/, nullptr), 0ULL, "InvokeCryptFindCertificateKeyProvInfo");
    LocalCryptoBlob pfxBlob{ 0U, nullptr };
    if (C32::InvokePFXExportCertStore(tc.hStore, &pfxBlob, L"cbnt-pass", kExportPrivateKeys).value_or(0) != 0 && pfxBlob.cbData > 0U)
    {
        std::vector<std::uint8_t> pfxData(pfxBlob.cbData);
        pfxBlob.pbData = pfxData.data();
        EXPECT_NE(C32::InvokePFXExportCertStore(tc.hStore, &pfxBlob, L"cbnt-pass", kExportPrivateKeys).value_or(0), 0);
    }

    // Offline Certificate Chain Engine + Chain + Policy
    LocalChainEngineConfig engCfg{};
    engCfg.cbSize = sizeof(engCfg);
    void* hEngine = nullptr;
    ASSERT_NE(C32::InvokeCertCreateCertificateChainEngine(&engCfg, &hEngine).value_or(0), 0);
    ASSERT_NE(hEngine, nullptr);
    EXPECT_NE(C32::InvokeCertResyncCertificateChainEngine(hEngine).value_or(0), 0);
    LocalChainPara cp{};
    cp.cbSize = sizeof(cp);
    const void* pChain = nullptr;
    ASSERT_NE(C32::InvokeCertGetCertificateChain(hEngine, tc.pCert, nullptr, tc.hStore, &cp, kCertChainCacheOnlyUrlRetrieval, nullptr, &pChain).value_or(0), 0);
    ASSERT_NE(pChain, nullptr);
    const void* pChainDup = C32::InvokeCertDuplicateCertificateChain(pChain).value_or(nullptr);
    ASSERT_NE(pChainDup, nullptr);
    EXPECT_TRUE(C32::InvokeCertFreeCertificateChain(pChainDup).has_value());
    LocalChainPolicyPara polPara{};
    polPara.cbSize = sizeof(polPara);
    LocalChainPolicyStatus polStatus{};
    polStatus.cbSize = sizeof(polStatus);
    EXPECT_NE(C32::InvokeCertVerifyCertificateChainPolicy(std::bit_cast<const char*>(static_cast<std::uintptr_t>(1U)), pChain, &polPara, &polStatus).value_or(0), 0);
    CbNt::Testing::ExpectValEq(C32::InvokeI_CertChainEngineIsDisallowedCertificate(hEngine, tc.pCert), 0ULL, "InvokeI_CertChainEngineIsDisallowedCertificate");
    EXPECT_TRUE(C32::InvokeCertFreeCertificateChain(pChain).has_value());
    EXPECT_TRUE(C32::InvokeCertFreeCertificateChainEngine(hEngine).has_value());

    // Signed X.509 CRL full lifecycle
    LocalCrlInfo crlInfo{};
    crlInfo.dwVersion = 1U;
    crlInfo.signatureAlgorithm = { "1.2.840.113549.1.1.11", { 0U, nullptr } };
    crlInfo.issuer = certCtx->pCertInfo->subject;
    crlInfo.thisUpdate = certCtx->pCertInfo->notBefore;
    crlInfo.nextUpdate = certCtx->pCertInfo->notAfter;
    std::uint32_t cbCrlEnc = 0U;
    ASSERT_NE(C32::InvokeCryptSignAndEncodeCertificate(tc.hCertKey, 0xFFFFFFFFU /*CERT_NCRYPT_KEY_SPEC*/, kX509AsnEncoding, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509CrlToBeSigned)), &crlInfo, &crlInfo.signatureAlgorithm, nullptr, nullptr, &cbCrlEnc).value_or(0), 0);
    std::vector<std::uint8_t> crlEnc(cbCrlEnc);
    ASSERT_NE(C32::InvokeCryptSignAndEncodeCertificate(tc.hCertKey, 0xFFFFFFFFU /*CERT_NCRYPT_KEY_SPEC*/, kX509AsnEncoding, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509CrlToBeSigned)), &crlInfo, &crlInfo.signatureAlgorithm, nullptr, crlEnc.data(), &cbCrlEnc).value_or(0), 0);

    const void* pCrl = C32::InvokeCertCreateCRLContext(kX509AsnEncoding, crlEnc.data(), cbCrlEnc).value_or(nullptr);
    ASSERT_NE(pCrl, nullptr);
    const void* pCrlDup = C32::InvokeCertDuplicateCRLContext(pCrl).value_or(nullptr);
    ASSERT_NE(pCrlDup, nullptr);
    EXPECT_NE(C32::InvokeCertFreeCRLContext(pCrlDup).value_or(0), 0);

    const void* pStoreCrl = nullptr;
    ASSERT_NE(C32::InvokeCertAddCRLContextToStore(hMirror, pCrl, kCertStoreAddReplaceExisting, &pStoreCrl).value_or(0), 0);
    ASSERT_NE(C32::InvokeCertAddEncodedCRLToStore(hMirror, kX509AsnEncoding, crlEnc.data(), cbCrlEnc, kCertStoreAddReplaceExisting, nullptr).value_or(0), 0);
    const void* pCrlLink = nullptr;
    ASSERT_NE(C32::InvokeCertAddCRLLinkToStore(hMirror, pStoreCrl, kCertStoreAddAlways, &pCrlLink).value_or(0), 0);
    if (pCrlLink != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pCrlLink), "InvokeCertFreeCRLContext");
    }
    const void* pEnumCrl = C32::InvokeCertEnumCRLsInStore(hMirror, nullptr).value_or(nullptr);
    ASSERT_NE(pEnumCrl, nullptr);
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pEnumCrl), "InvokeCertFreeCRLContext");
    const void* pFindCrl = C32::InvokeCertFindCRLInStore(hMirror, kX509AsnEncoding, 0U, kCertFindAny, nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(pFindCrl, nullptr);
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pFindCrl), "InvokeCertFreeCRLContext");
    std::uint32_t crlFlags = 0U;
    if (const void* pGotCrl = C32::InvokeCertGetCRLFromStore(hMirror, tc.pCert, nullptr, &crlFlags).value_or(nullptr); pGotCrl != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCRLContext(pGotCrl), "InvokeCertFreeCRLContext");
    }
    EXPECT_NE(C32::InvokeCertSetCRLContextProperty(pCrl, kCertFriendlyNamePropId, 0U, &lblBlob).value_or(0), 0);
    std::uint32_t cbCrlProp = 0U;
    EXPECT_NE(C32::InvokeCertGetCRLContextProperty(std::bit_cast<const wchar_t*>(pCrl), kCertFriendlyNamePropId, nullptr, &cbCrlProp).value_or(0), 0);
    EXPECT_NE(C32::InvokeCertEnumCRLContextProperties(pCrl, 0U).value_or(0U), 0U);
    std::uint32_t cbCrlSer = 0U;
    ASSERT_NE(C32::InvokeCertSerializeCRLStoreElement(pCrl, 0U, nullptr, &cbCrlSer).value_or(0), 0);
    EXPECT_GT(cbCrlSer, 0U);
    const auto* crlStruct = static_cast<const LocalCrlContext*>(pCrl);
    EXPECT_EQ(C32::InvokeCertVerifyCRLTimeValidity(nullptr, crlStruct->pCrlInfo).value_or(-1), 0);
    EXPECT_NE(C32::InvokeCertIsValidCRLForCertificate(tc.pCert, pCrl, 0U, nullptr).value_or(0), 0);
    void* pRevEntry = nullptr;
    EXPECT_NE(C32::InvokeCertFindCertificateInCRL(tc.pCert, pCrl, 0U, nullptr, &pRevEntry).value_or(0), 0);
    EXPECT_EQ(pRevEntry, nullptr);
    void* crlInfoArr[1] = { crlStruct->pCrlInfo };
    EXPECT_NE(C32::InvokeCertVerifyCRLRevocation(kX509AsnEncoding, certCtx->pCertInfo, 1U, crlInfoArr).value_or(0), 0);
    if (pStoreCrl != nullptr)
    {
        EXPECT_NE(C32::InvokeCertDeleteCRLFromStore(pStoreCrl).value_or(0), 0);
    }
    EXPECT_NE(C32::InvokeCertFreeCRLContext(pCrl).value_or(0), 0);

    // Signed CTL full lifecycle
    const char* ctlUsageOid = "1.3.6.1.5.5.7.3.1";
    LocalCtlInfo ctlInfo{};
    ctlInfo.dwVersion = 1U;
    ctlInfo.subjectUsage = { 1U, &ctlUsageOid };
    ctlInfo.thisUpdate = certCtx->pCertInfo->notBefore;
    ctlInfo.subjectAlgorithm = { "2.16.840.1.101.3.4.2.1", { 0U, nullptr } };
    LocalCmsgSignedEncodeInfo signInfo{};
    signInfo.cbSize = sizeof(signInfo);
    std::uint32_t cbCtlEnc = 0U;
    if (C32::InvokeCryptMsgEncodeAndSignCTL(kEncBoth, &ctlInfo, &signInfo, 0U, nullptr, &cbCtlEnc).value_or(0) != 0 && cbCtlEnc > 0U)
    {
        std::vector<std::uint8_t> ctlEnc(cbCtlEnc);
        ASSERT_NE(C32::InvokeCryptMsgEncodeAndSignCTL(kEncBoth, &ctlInfo, &signInfo, 0U, ctlEnc.data(), &cbCtlEnc).value_or(0), 0);
        const void* pCtl = C32::InvokeCertCreateCTLContext(kEncBoth, ctlEnc.data(), cbCtlEnc).value_or(nullptr);
        ASSERT_NE(pCtl, nullptr);
        const void* pCtlDup = C32::InvokeCertDuplicateCTLContext(pCtl).value_or(nullptr);
        ASSERT_NE(pCtlDup, nullptr);
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pCtlDup), "InvokeCertFreeCTLContext");
        const void* pStoreCtl = nullptr;
        ASSERT_NE(C32::InvokeCertAddCTLContextToStore(hMirror, pCtl, kCertStoreAddReplaceExisting, &pStoreCtl).value_or(0), 0);
        ASSERT_NE(C32::InvokeCertAddEncodedCTLToStore(hMirror, kEncBoth, ctlEnc.data(), cbCtlEnc, kCertStoreAddReplaceExisting, nullptr).value_or(0), 0);
        const void* pCtlLink = nullptr;
        ASSERT_NE(C32::InvokeCertAddCTLLinkToStore(hMirror, pStoreCtl, kCertStoreAddAlways, &pCtlLink).value_or(0), 0);
        if (pCtlLink != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pCtlLink), "InvokeCertFreeCTLContext");
        }
        if (const void* pEnumCtl = C32::InvokeCertEnumCTLsInStore(hMirror, nullptr).value_or(nullptr); pEnumCtl != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pEnumCtl), "InvokeCertFreeCTLContext");
        }
        if (const void* pFindCtl = C32::InvokeCertFindCTLInStore(hMirror, kEncBoth, 0U, kCertFindAny, nullptr, nullptr).value_or(nullptr); pFindCtl != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pFindCtl), "InvokeCertFreeCTLContext");
        }
        EXPECT_NE(C32::InvokeCertSetCTLContextProperty(pCtl, kCertFriendlyNamePropId, 0U, &lblBlob).value_or(0), 0);
        std::uint32_t cbCtlProp = 0U;
        EXPECT_NE(C32::InvokeCertGetCTLContextProperty(pCtl, kCertFriendlyNamePropId, nullptr, &cbCtlProp).value_or(0), 0);
        EXPECT_NE(C32::InvokeCertEnumCTLContextProperties(pCtl, 0U).value_or(0U), 0U);
        std::uint32_t cbCtlSer = 0U;
        EXPECT_NE(C32::InvokeCertSerializeCTLStoreElement(pCtl, 0U, nullptr, &cbCtlSer).value_or(0), 0);
        CbNt::Testing::ExpectPtrNull(C32::InvokeCertFindSubjectInCTL(kX509AsnEncoding, 2U /*CTL_CERT_SUBJECT_TYPE*/, UnconstPtr(tc.pCert), pCtl, 0U), "InvokeCertFindSubjectInCTL");
        if (pStoreCtl != nullptr)
        {
            EXPECT_NE(C32::InvokeCertDeleteCTLFromStore(pStoreCtl).value_or(0), 0);
        }
        EXPECT_NE(C32::InvokeCertFreeCTLContext(pCtl).value_or(0), 0);
    }

    EXPECT_TRUE(C32::InvokeCertRemoveStoreFromCollection(hCol, tc.hStore).has_value());
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pAdded), "InvokeCertFreeCertificateContext");
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pCreated), "InvokeCertFreeCertificateContext");
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hMirror, 0U), "InvokeCertCloseStore");
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hCol, 0U), "InvokeCertCloseStore");
}

// ============================================================================
// 5. Crypt32 PKCS#7/CMS, ASN.1, OIDs, Heap, Async, SIP, and Internal Helpers
// ============================================================================
TEST(Func_CapCrypto_Crypt32, CmsAsn1OidSipHeapAsyncAndInternalHelpers)
{
    ScopedTestCert tc;
    ASSERT_NE(tc.pCert, nullptr);
    ASSERT_NE(tc.hStore, nullptr);
    const auto* certCtx = static_cast<const LocalCertContext*>(tc.pCert);

    // ASN.1 CryptEncodeObject / CryptDecodeObject / CryptFormatObject round-trip
    std::int32_t inVal = 0x123456;
    std::uint32_t cbAsn = 0U;
    ASSERT_NE(C32::InvokeCryptEncodeObject(kX509AsnEncoding, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509Integer)), &inVal, nullptr, &cbAsn).value_or(0), 0);
    std::vector<std::uint8_t> asnBuf(cbAsn);
    ASSERT_NE(C32::InvokeCryptEncodeObject(kX509AsnEncoding, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509Integer)), &inVal, asnBuf.data(), &cbAsn).value_or(0), 0);
    std::int32_t outVal = 0;
    std::uint32_t cbOutVal = sizeof(outVal);
    ASSERT_NE(C32::InvokeCryptDecodeObject(kX509AsnEncoding, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509Integer)), asnBuf.data(), cbAsn, 0U, &outVal, &cbOutVal).value_or(0), 0);
    EXPECT_EQ(outVal, inVal);
    std::uint32_t cbFmt = 0U;
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptFormatObject(kX509AsnEncoding, 0U, 0U, nullptr, std::bit_cast<const char*>(static_cast<std::uintptr_t>(kX509Integer)), asnBuf.data(), cbAsn, nullptr, &cbFmt), "InvokeCryptFormatObject");

    // OID queries, function sets, localized names
    char sha256OidBuf[] = "2.16.840.1.101.3.4.2.1";
    const void* oidInfo = C32::InvokeCryptFindOIDInfo(kCryptOidInfoOidKey, &sha256OidBuf[0], 0U).value_or(nullptr);
    EXPECT_NE(oidInfo, nullptr);
    std::uint32_t oidCnt = 0U;
    CbNt::Testing::ExpectValEq(C32::InvokeCryptEnumOIDInfo(1U, 0U, &oidCnt, std::bit_cast<void*>(&CountEnumCallback1)), 0ULL, "InvokeCryptEnumOIDInfo");
    EXPECT_GT(oidCnt, 0U);
    std::uint32_t fnOidCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptEnumOIDFunction(kX509AsnEncoding, "CryptDllEncodeObject", nullptr, 0U, &fnOidCnt, std::bit_cast<void*>(&CountOidFuncCallback)), "InvokeCryptEnumOIDFunction");
    const wchar_t* locName = C32::InvokeCryptFindLocalizedName(L"Root").value_or(nullptr);
    EXPECT_NE(locName, nullptr);
    void* hFuncSet = C32::InvokeCryptInitOIDFunctionSet("CryptDllEncodeObject", 0U).value_or(nullptr);
    ASSERT_NE(hFuncSet, nullptr);
    std::uint32_t cchDlls = 0U;
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptGetDefaultOIDDllList(hFuncSet, kX509AsnEncoding, nullptr, &cchDlls), "InvokeCryptGetDefaultOIDDllList");
    void* pOidFnAddr = nullptr;
    void* hOidAddr = nullptr;
    if (C32::InvokeCryptGetOIDFunctionAddress(hFuncSet, kX509AsnEncoding, "2.5.29.15", 0U, &pOidFnAddr, &hOidAddr).value_or(0) != 0 && hOidAddr != nullptr)
    {
        EXPECT_NE(pOidFnAddr, nullptr);
        EXPECT_NE(C32::InvokeCryptFreeOIDFunctionAddress(hOidAddr, 0U).value_or(0), 0);
    }
    std::uint32_t valType = 0U;
    std::uint32_t cbVal = 0U;
    CbNt::Testing::ExpectValEq(C32::InvokeCryptGetOIDFunctionValue(kX509AsnEncoding, "CryptDllEncodeObject", "2.5.29.15", L"Dll", &valType, nullptr, &cbVal), 0ULL, "InvokeCryptGetOIDFunctionValue");
    std::uint32_t keyIdCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptEnumKeyIdentifierProperties(nullptr, 0U, 0U, nullptr, nullptr, &keyIdCnt, std::bit_cast<void*>(&CountKeyIdCallback)), "InvokeCryptEnumKeyIdentifierProperties");

    // CryptMemAlloc / Realloc / Free + CryptCreateAsyncHandle / SetParam / GetParam / Close
    void* pMem = C32::InvokeCryptMemAlloc(64U).value_or(nullptr);
    ASSERT_NE(pMem, nullptr);
    std::memset(pMem, 0x5A, 64U);
    void* pMem2 = C32::InvokeCryptMemRealloc(pMem, 128U).value_or(nullptr);
    ASSERT_NE(pMem2, nullptr);
    EXPECT_EQ(static_cast<const std::uint8_t*>(pMem2)[0], 0x5AU);
    EXPECT_TRUE(C32::InvokeCryptMemFree(pMem2).has_value());

    void* hAsync = nullptr;
    ::SetLastError(0U);
    const auto asyncRes = C32::InvokeCryptCreateAsyncHandle(0U, &hAsync);
    ASSERT_TRUE(asyncRes.has_value());
    char paramOid[] = "1.2.3.4.5";
    std::uint32_t asyncVal = 0xCAFEBABEU;
    void* gotParam = nullptr;
    void* gotFree = nullptr;
    if (*asyncRes != 0 && hAsync != nullptr)
    {
        EXPECT_NE(C32::InvokeCryptSetAsyncParam(hAsync, paramOid, &asyncVal, nullptr).value_or(0), 0);
        EXPECT_NE(C32::InvokeCryptGetAsyncParam(hAsync, paramOid, &gotParam, &gotFree).value_or(0), 0);
        EXPECT_EQ(gotParam, &asyncVal);
        EXPECT_NE(C32::InvokeCryptCloseAsyncHandle(hAsync).value_or(0), 0);
    }
    else
    {
        // On Windows 11 / Server 2025, Crypt*Async* are retired stubs returning FALSE + ERROR_CALL_NOT_IMPLEMENTED (120).
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_CALL_NOT_IMPLEMENTED));
        EXPECT_EQ(C32::InvokeCryptSetAsyncParam(nullptr, paramOid, &asyncVal, nullptr).value_or(1), 0);
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_CALL_NOT_IMPLEMENTED));
        EXPECT_EQ(C32::InvokeCryptGetAsyncParam(nullptr, paramOid, &gotParam, &gotFree).value_or(1), 0);
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_CALL_NOT_IMPLEMENTED));
        EXPECT_EQ(C32::InvokeCryptCloseAsyncHandle(nullptr).value_or(1), 0);
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_CALL_NOT_IMPLEMENTED));
    }

    // PKCS#7 / CMS Hash, Sign, Verify, Encrypt, Decrypt, SignAndEncrypt, DecodeMessage
    std::string payload = "CBNT-CMS-Verified-Message-2026!";
    const std::uint8_t* msgArr[1] = { std::bit_cast<const std::uint8_t*>(payload.data()) };
    std::uint32_t msgSz[1] = { static_cast<std::uint32_t>(payload.size()) };

    LocalCryptHashMsgPara hmp{};
    hmp.cbSize = sizeof(hmp);
    hmp.dwMsgEncodingType = kEncBoth;
    hmp.hashAlgorithm = { sha256OidBuf, { 0U, nullptr } };
    std::uint32_t cbHashed = 0U;
    std::uint32_t cbDigest = 0U;
    ASSERT_NE(C32::InvokeCryptHashMessage(&hmp, 0, 1U, msgArr, msgSz, nullptr, &cbHashed, nullptr, &cbDigest).value_or(0), 0);
    std::vector<std::uint8_t> hashedBlob(cbHashed);
    std::vector<std::uint8_t> digest1(cbDigest);
    ASSERT_NE(C32::InvokeCryptHashMessage(&hmp, 0, 1U, msgArr, msgSz, hashedBlob.data(), &cbHashed, digest1.data(), &cbDigest).value_or(0), 0);
    EXPECT_EQ(cbDigest, 32U);
    std::uint32_t cbDecHash = 0U;
    std::uint32_t cbVerDigest = 32U;
    std::array<std::uint8_t, 32> digest2{};
    ASSERT_NE(C32::InvokeCryptVerifyMessageHash(&hmp, hashedBlob.data(), cbHashed, nullptr, &cbDecHash, digest2.data(), &cbVerDigest).value_or(0), 0);
    EXPECT_EQ(cbDecHash, payload.size());
    EXPECT_EQ(std::memcmp(digest1.data(), digest2.data(), 32U), 0);

    std::uint32_t cbDetHashed = 0U;
    ASSERT_NE(C32::InvokeCryptHashMessage(&hmp, 1, 1U, msgArr, msgSz, nullptr, &cbDetHashed, nullptr, nullptr).value_or(0), 0);
    std::vector<std::uint8_t> detHashed(cbDetHashed);
    ASSERT_NE(C32::InvokeCryptHashMessage(&hmp, 1, 1U, msgArr, msgSz, detHashed.data(), &cbDetHashed, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(C32::InvokeCryptVerifyDetachedMessageHash(&hmp, detHashed.data(), cbDetHashed, 1U, msgArr, msgSz, nullptr, nullptr).value_or(0), 0);

    LocalCryptSignMsgPara smp{};
    smp.cbSize = sizeof(smp);
    smp.dwMsgEncodingType = kEncBoth;
    smp.pSigningCert = tc.pCert;
    smp.hashAlgorithm = { sha256OidBuf, { 0U, nullptr } };
    smp.cMsgCert = 1U;
    smp.rgpMsgCert = &tc.pCert;
    std::uint32_t cbSigned = 0U;
    ASSERT_NE(C32::InvokeCryptSignMessage(&smp, 0, 1U, msgArr, msgSz, nullptr, &cbSigned).value_or(0), 0);
    std::vector<std::uint8_t> signedBlob(cbSigned);
    ASSERT_NE(C32::InvokeCryptSignMessage(&smp, 0, 1U, msgArr, msgSz, signedBlob.data(), &cbSigned).value_or(0), 0);

    EXPECT_EQ(C32::InvokeCryptGetMessageSignerCount(kEncBoth, signedBlob.data(), cbSigned).value_or(-1), 1);
    void* hMsgCerts = C32::InvokeCryptGetMessageCertificates(kEncBoth, 0U, 0U, signedBlob.data(), cbSigned).value_or(nullptr);
    EXPECT_NE(hMsgCerts, nullptr);
    if (hMsgCerts != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hMsgCerts, 0U), "InvokeCertCloseStore");
    }

    LocalCryptVerifyMsgPara vmp{};
    vmp.cbSize = sizeof(vmp);
    vmp.dwMsgAndCertEncodingType = kEncBoth;
    std::uint32_t cbVerified = 0U;
    ASSERT_NE(C32::InvokeCryptVerifyMessageSignature(&vmp, 0U, signedBlob.data(), cbSigned, nullptr, &cbVerified, nullptr).value_or(0), 0);
    std::vector<std::uint8_t> verifiedPlain(cbVerified);
    ASSERT_NE(C32::InvokeCryptVerifyMessageSignature(&vmp, 0U, signedBlob.data(), cbSigned, verifiedPlain.data(), &cbVerified, nullptr).value_or(0), 0);
    ASSERT_EQ(cbVerified, payload.size());
    EXPECT_EQ(std::memcmp(verifiedPlain.data(), payload.data(), payload.size()), 0);

    std::uint32_t msgType = 0U;
    std::uint32_t innerType = 0U;
    std::uint32_t cbDecoded = 0U;
    ASSERT_NE(C32::InvokeCryptDecodeMessage(0x00000004U /*CMSG_SIGNED_FLAG*/, nullptr, &vmp, 0U, signedBlob.data(), cbSigned, 0U, &msgType, &innerType, nullptr, &cbDecoded, nullptr, nullptr).value_or(0), 0);
    EXPECT_EQ(cbDecoded, payload.size());

    std::uint32_t cbDetSign = 0U;
    ASSERT_NE(C32::InvokeCryptSignMessage(&smp, 1, 1U, msgArr, msgSz, nullptr, &cbDetSign).value_or(0), 0);
    std::vector<std::uint8_t> detSign(cbDetSign);
    ASSERT_NE(C32::InvokeCryptSignMessage(&smp, 1, 1U, msgArr, msgSz, detSign.data(), &cbDetSign).value_or(0), 0);
    void* msgPtrsMut[1] = { payload.data() };
    EXPECT_NE(C32::InvokeCryptVerifyDetachedMessageSignature(&vmp, 0U, detSign.data(), cbDetSign, 1U, msgPtrsMut, msgSz, nullptr).value_or(0), 0);

    LocalCryptEncryptMsgPara emp{};
    emp.cbSize = sizeof(emp);
    emp.dwMsgEncodingType = kEncBoth;
    emp.contentEncryptionAlgorithm = { "2.16.840.1.101.3.4.1.2", { 0U, nullptr } };
    void* recipArr[1] = { UnconstPtr(tc.pCert) };
    std::uint32_t cbEncMsg = 0U;
    if (C32::InvokeCryptEncryptMessage(&emp, 1U, recipArr, msgArr[0], msgSz[0], nullptr, &cbEncMsg).value_or(0) != 0 && cbEncMsg > 0U)
    {
        std::vector<std::uint8_t> encMsg(cbEncMsg);
        ASSERT_NE(C32::InvokeCryptEncryptMessage(&emp, 1U, recipArr, msgArr[0], msgSz[0], encMsg.data(), &cbEncMsg).value_or(0), 0);
        LocalCryptDecryptMsgPara dmp{};
        dmp.cbSize = sizeof(dmp);
        dmp.dwMsgAndCertEncodingType = kEncBoth;
        dmp.cCertStore = 1U;
        dmp.rghCertStore = &tc.hStore;
        std::uint32_t cbDecMsg = 0U;
        if (C32::InvokeCryptDecryptMessage(&dmp, encMsg.data(), cbEncMsg, nullptr, &cbDecMsg, nullptr).value_or(0) != 0 && cbDecMsg > 0U)
        {
            std::vector<std::uint8_t> decMsg(cbDecMsg);
            ASSERT_NE(C32::InvokeCryptDecryptMessage(&dmp, encMsg.data(), cbEncMsg, decMsg.data(), &cbDecMsg, nullptr).value_or(0), 0);
            ASSERT_EQ(cbDecMsg, payload.size());
            EXPECT_EQ(std::memcmp(decMsg.data(), payload.data(), payload.size()), 0);
        }
    }
    std::uint32_t cbSeMsg = 0U;
    if (C32::InvokeCryptSignAndEncryptMessage(&smp, &emp, 1U, recipArr, msgArr[0], msgSz[0], nullptr, &cbSeMsg).value_or(0) != 0 && cbSeMsg > 0U)
    {
        std::vector<std::uint8_t> seMsg(cbSeMsg);
        ASSERT_NE(C32::InvokeCryptSignAndEncryptMessage(&smp, &emp, 1U, recipArr, msgArr[0], msgSz[0], seMsg.data(), &cbSeMsg).value_or(0), 0);
        LocalCryptDecryptMsgPara dmp{};
        dmp.cbSize = sizeof(dmp);
        dmp.dwMsgAndCertEncodingType = kEncBoth;
        dmp.cCertStore = 1U;
        dmp.rghCertStore = &tc.hStore;
        std::uint32_t cbDvm = 0U;
        if (C32::InvokeCryptDecryptAndVerifyMessageSignature(&dmp, &vmp, 0U, seMsg.data(), cbSeMsg, nullptr, &cbDvm, nullptr, nullptr).value_or(0) != 0 && cbDvm > 0U)
        {
            std::vector<std::uint8_t> dvm(cbDvm);
            ASSERT_NE(C32::InvokeCryptDecryptAndVerifyMessageSignature(&dmp, &vmp, 0U, seMsg.data(), cbSeMsg, dvm.data(), &cbDvm, nullptr, nullptr).value_or(0), 0);
            ASSERT_EQ(cbDvm, payload.size());
            EXPECT_EQ(std::memcmp(dvm.data(), payload.data(), payload.size()), 0);
        }
    }

    EXPECT_GT(C32::InvokeCryptMsgCalculateEncodedLength(kEncBoth, 0U, kCmsgData, nullptr, nullptr, 16U).value_or(0U), 16U);
    void* hMsg = C32::InvokeCryptMsgOpenToDecode(kEncBoth, 0U, 0U, 0U, nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(hMsg, nullptr);
    void* hMsgDup = C32::InvokeCryptMsgDuplicate(hMsg).value_or(nullptr);
    EXPECT_NE(hMsgDup, nullptr);
    ASSERT_NE(C32::InvokeCryptMsgUpdate(hMsg, signedBlob.data(), cbSigned, 1).value_or(0), 0);
    EXPECT_NE(C32::InvokeCryptMsgControl(hMsg, 0U, kCmsgCtrlVerifySignature, certCtx->pCertInfo).value_or(0), 0);
    std::uint32_t signerIdx = 0U;
    const void* pSignerCert = nullptr;
    EXPECT_NE(C32::InvokeCryptMsgGetAndVerifySigner(hMsg, 1U, &tc.hStore, 0U, &pSignerCert, &signerIdx).value_or(0), 0);
    if (pSignerCert != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pSignerCert), "InvokeCertFreeCertificateContext");
    }
    if (hMsgDup != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptMsgClose(hMsgDup), "InvokeCryptMsgClose");
    }
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptMsgClose(hMsg), "InvokeCryptMsgClose");

    // CryptQueryObject + SIP (RetrieveSubjectGuid + Load)
    LocalCryptoBlob certBlob{ certCtx->cbCertEncoded, certCtx->pbCertEncoded };
    std::uint32_t qEnc = 0U;
    std::uint32_t qContent = 0U;
    std::uint32_t qFormat = 0U;
    void* qCtx = nullptr;
    ASSERT_NE(C32::InvokeCryptQueryObject(kCryptObjTypeBlob, &certBlob, kCertQueryContentFlagAll, kCertQueryFormatFlagAll, 0U, &qEnc, &qContent, &qFormat, nullptr, nullptr, &qCtx).value_or(0), 0);
    EXPECT_EQ(qContent, 1U);
    if (qCtx != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(qCtx), "InvokeCertFreeCertificateContext");
    }

    std::array<wchar_t, MAX_PATH> sysDir{};
    const auto sysLen = ::GetSystemDirectoryW(sysDir.data(), MAX_PATH);
    ASSERT_GT(sysLen, 0U);
    const std::wstring ntdllPath = std::wstring(sysDir.data(), sysLen) + L"\\ntdll.dll";
    std::array<wchar_t, MAX_PATH> selfExe{};
    const auto selfLen = ::GetModuleFileNameW(nullptr, selfExe.data(), MAX_PATH);
    ASSERT_GT(selfLen, 0U);
    GUID sipGuid{};
    ASSERT_NE(C32::InvokeCryptSIPRetrieveSubjectGuid(selfExe.data(), nullptr, &sipGuid).value_or(0), 0);
    EXPECT_EQ(sipGuid.Data1, 0xC689AAB8U);
    LocalSipDispatch sipDisp{};
    sipDisp.cbSize = sizeof(sipDisp);
    EXPECT_NE(C32::InvokeCryptSIPLoad(&sipGuid, 0U, &sipDisp).value_or(0), 0);
    LocalSipDispatch sipDisp2{};
    sipDisp2.cbSize = sizeof(sipDisp2);
    EXPECT_NE(C32::InvokeCryptLoadSip(&sipGuid, 0U, &sipDisp2).value_or(0), 0);
    GUID catGuid{};
    CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(selfExe.data(), nullptr, &catGuid), "InvokeCryptSIPRetrieveSubjectGuidForCatalogFile");

    // Internal I_Crypt* helpers
    std::uint32_t verHi = 0U;
    std::uint32_t verLo = 0U;
    EXPECT_NE(C32::InvokeI_CryptGetFileVersion(ntdllPath.c_str(), &verHi, &verLo).value_or(0U), 0U);
    EXPECT_GE(verHi >> 16U, 6U);
    EXPECT_NE(C32::InvokeI_CryptGetDefaultCryptProv(0).value_or(0U), 0U);
    EXPECT_NE(C32::InvokeI_CryptGetDefaultCryptProvForEncrypt(0, 0, 0U).value_or(0U), 0U);

    const auto tlsSlot = C32::InvokeI_CryptAllocTls().value_or(0U);
    ASSERT_NE(tlsSlot, 0U);
    const HLOCAL tlsMarker = std::bit_cast<HLOCAL>(static_cast<std::uintptr_t>(0x12340000U));
    EXPECT_NE(C32::InvokeI_CryptSetTls(static_cast<std::int32_t>(tlsSlot), tlsMarker).value_or(0), 0);
    EXPECT_NE(C32::InvokeI_CryptGetTls(static_cast<std::int32_t>(tlsSlot)).value_or(0), 0);
    EXPECT_NE(C32::InvokeI_CryptSetTls(static_cast<std::int32_t>(tlsSlot), nullptr).value_or(0), 0);
    EXPECT_NE(C32::InvokeI_CryptFreeTls(tlsSlot, nullptr).value_or(0), 0);

    std::uint32_t tpVal = 0U;
    const wchar_t kPubKey[] = L"State";
    CbNt::Testing::ExpectValEq(C32::InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(std::bit_cast<const std::uint16_t*>(&kPubKey[0]), &tpVal), 0ULL, "InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry");
}
