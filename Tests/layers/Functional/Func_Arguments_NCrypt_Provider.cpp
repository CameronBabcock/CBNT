/// @file Func_Arguments_NCrypt_Provider.cpp
/// @brief Local protocol provider references and transcript ownership. No sockets or external key material.
#include "Layers/NCryptExports.h"
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace
{
namespace NC = CbNt::Layers::NCrypt;
constexpr wchar_t ProviderName[] = L"Microsoft SSL Protocol Provider";
constexpr DWORD Tls12 = 0x0303;
constexpr DWORD Suite = 0xC02F;
constexpr SECURITY_STATUS BadHandle = static_cast<SECURITY_STATUS>(0x80090026U);
constexpr SECURITY_STATUS BadParameter = static_cast<SECURITY_STATUS>(0x80090027U);
constexpr SECURITY_STATUS BadFlags = static_cast<SECURITY_STATUS>(0x80090009U);
constexpr SECURITY_STATUS NotSupported = static_cast<SECURITY_STATUS>(0x80090029U);
constexpr SECURITY_STATUS InvalidHandleStatus = static_cast<SECURITY_STATUS>(0xC0000008U);
static_assert(std::is_same_v<NC::TFnSslOpenProvider, SECURITY_STATUS(WINAPI*)(NCRYPT_PROV_HANDLE*, LPCWSTR, DWORD)>);
static_assert(std::is_same_v<NC::TFnSslFreeObject, SECURITY_STATUS(WINAPI*)(NCRYPT_HANDLE, DWORD)>);
static_assert(std::is_same_v<NC::TFnSslEnumProtocolProviders, SECURITY_STATUS(WINAPI*)(DWORD*, NCryptProviderName**, DWORD)>);

struct ProviderObject final
{
    NCRYPT_HANDLE handle = 0;
    ProviderObject() = default;
    ProviderObject(const ProviderObject&) = delete;
    ProviderObject& operator=(const ProviderObject&) = delete;
    ~ProviderObject()
    {
        if (handle != 0)
        {
            const auto status = NC::InvokeSslFreeObject(handle, 0U);
            EXPECT_EQ(status.value_or(BadHandle), ERROR_SUCCESS);
        }
    }
};

template<class T>
struct ProviderBuffer final
{
    T* data = nullptr;
    ProviderBuffer() = default;
    ProviderBuffer(const ProviderBuffer&) = delete;
    ProviderBuffer& operator=(const ProviderBuffer&) = delete;
    ~ProviderBuffer()
    {
        if (data != nullptr)
        {
            const auto status = NC::InvokeSslFreeBuffer(data);
            EXPECT_EQ(status.value_or(BadHandle), ERROR_SUCCESS);
        }
    }
};

TEST(Func_Arguments_NCryptProvider, NotificationStubAndReservedFlags)
{
    const HANDLE event = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ASSERT_NE(event, nullptr);
    EXPECT_EQ(NC::InvokeSslChangeNotify(event, 0U).value(), NotSupported);
    EXPECT_EQ(NC::InvokeSslChangeNotify(nullptr, 1U).value(), NotSupported);
    EXPECT_EQ(::WaitForSingleObject(event, 0), WAIT_TIMEOUT);
    EXPECT_NE(::CloseHandle(event), FALSE);
}

TEST(Func_Arguments_NCryptProvider, EnumerateAndOwnProviderNames)
{
    ProviderBuffer<NCryptProviderName> names;
    DWORD count = 0;
    EXPECT_EQ(NC::InvokeSslEnumProtocolProviders(nullptr, &names.data, 0U).value(), BadParameter);
    EXPECT_EQ(NC::InvokeSslEnumProtocolProviders(&count, nullptr, 0U).value(), BadParameter);
    EXPECT_EQ(NC::InvokeSslEnumProtocolProviders(&count, &names.data, 1U).value(), BadFlags);
    ASSERT_EQ(names.data, nullptr);
    ASSERT_EQ(NC::InvokeSslEnumProtocolProviders(&count, &names.data, 0U).value(), ERROR_SUCCESS);
    ASSERT_GT(count, 0U);
    ASSERT_NE(names.data, nullptr);
    bool found = false;
    for (DWORD index = 0; index < count; ++index)
    {
        ASSERT_NE(names.data[index].pszName, nullptr);
        const std::wstring_view name(names.data[index].pszName);
        EXPECT_FALSE(name.empty());
        if (name == ProviderName) found = true;
    }
    EXPECT_TRUE(found);
}

TEST(Func_Arguments_NCryptProvider, NamedAndDefaultProviders)
{
    ProviderObject named, selected;
    EXPECT_EQ(NC::InvokeSslOpenProvider(nullptr, ProviderName, 0).value(), BadParameter);
    EXPECT_EQ(NC::InvokeSslOpenProvider(&named.handle, ProviderName, 1).value(), BadParameter);
    ASSERT_EQ(named.handle, 0U);
    ASSERT_EQ(NC::InvokeSslOpenProvider(&named.handle, ProviderName, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(named.handle, 0U);
    ASSERT_EQ(NC::InvokeSslOpenProvider(&selected.handle, nullptr, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(selected.handle, 0U);
    EXPECT_EQ(NC::InvokeSslFreeObject(0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslIncrementProviderReferenceCount(0).value(), InvalidHandleStatus);
    ASSERT_EQ(NC::InvokeSslIncrementProviderReferenceCount(named.handle).value(), ERROR_SUCCESS);
    EXPECT_EQ(NC::InvokeSslDecrementProviderReferenceCount(named.handle).value(), ERROR_SUCCESS);
    ASSERT_EQ(NC::InvokeSslIncrementProviderReferenceCount(selected.handle).value(), ERROR_SUCCESS);
    EXPECT_EQ(NC::InvokeSslDecrementProviderReferenceCount(selected.handle).value(), ERROR_SUCCESS);

    // A balanced extra reference must leave the original handle usable.
    std::array<wchar_t, 128> algorithm{};
    ASSERT_EQ(NC::InvokeSslGetCipherSuitePRFHashAlgorithm(named.handle, Tls12, Suite, 0, algorithm.data(), 0).value(),
              ERROR_SUCCESS);
    EXPECT_STREQ(algorithm.data(), L"SHA256");
    algorithm.fill(0);
    ASSERT_EQ(NC::InvokeSslGetCipherSuitePRFHashAlgorithm(selected.handle, Tls12, 0xC030, 0, algorithm.data(), 0).value(),
              ERROR_SUCCESS);
    EXPECT_STREQ(algorithm.data(), L"SHA384");
    EXPECT_EQ(NC::InvokeSslGetCipherSuitePRFHashAlgorithm(0, Tls12, Suite, 0, algorithm.data(), 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGetCipherSuitePRFHashAlgorithm(0, 0, 0, 0, nullptr, 1).value(), BadHandle);
}

TEST(Func_Arguments_NCryptProvider, CipherAndTranscriptOwnership)
{
    ProviderObject provider;
    ASSERT_EQ(NC::InvokeSslOpenProvider(&provider.handle, ProviderName, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(provider.handle, 0U);
    const auto h = provider.handle;
    ProviderBuffer<void> state;
    ProviderBuffer<NC::NCRYPT_SSL_CIPHER_SUITE> first, second;
    EXPECT_EQ(NC::InvokeSslEnumCipherSuites(0, 0, &first.data, &state.data, 0).value(), BadHandle);
    ASSERT_EQ(NC::InvokeSslEnumCipherSuites(h, 0, &first.data, &state.data, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(first.data, nullptr);
    ASSERT_NE(state.data, nullptr);
    ASSERT_EQ(NC::InvokeSslEnumCipherSuites(h, 0, &second.data, &state.data, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(second.data, nullptr);
    ASSERT_NE(second.data, first.data);
    EXPECT_EQ(NC::InvokeSslLookupCipherSuiteInfo(0, Tls12, Suite, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslLookupCipherSuiteInfo(0, 0, 0, 0, nullptr, 1).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslLookupCipherLengths(0, Tls12, Suite, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslLookupCipherLengths(0, 0, 0, 0, nullptr, 0, 1).value(), BadHandle);

    ProviderObject transcript;
    EXPECT_EQ(NC::InvokeSslCreateHandshakeHash(0, &transcript.handle, Tls12, Suite, 0).value(), BadHandle);
    ASSERT_EQ(NC::InvokeSslCreateHandshakeHash(h, &transcript.handle, Tls12, Suite, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(transcript.handle, 0U);
    std::array<BYTE, 4> header{1, 0, 0, 0};
    EXPECT_EQ(NC::InvokeSslHashHandshake(0, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslHashHandshake(h, 0, header.data(), 4, 0).value(), BadHandle);
    ASSERT_EQ(NC::InvokeSslHashHandshake(h, transcript.handle, header.data(), 4, 0).value(), ERROR_SUCCESS);
    std::uintptr_t duplicate = 0;
    EXPECT_EQ(NC::InvokeSslDuplicateTranscriptHash(0, transcript.handle, &duplicate, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslDuplicateTranscriptHash(h, transcript.handle, nullptr, 0).value(), BadParameter);
    EXPECT_EQ(NC::InvokeSslDuplicateTranscriptHash(h, transcript.handle, &duplicate, 1).value(), BadParameter);
    // The Microsoft provider rejects duplication of a TLS 1.2 handshake hash.
    EXPECT_EQ(NC::InvokeSslDuplicateTranscriptHash(h, transcript.handle, &duplicate, 0).value(), NotSupported);
    EXPECT_EQ(duplicate, 0U);
    header[0] = 2;
    EXPECT_EQ(NC::InvokeSslHashHandshake(h, transcript.handle, header.data(), 4, 0).value(), ERROR_SUCCESS);
}


TEST(Func_Arguments_NCryptProvider, MissingProviderAndKeyAreDistinguished)
{
    ProviderObject provider;
    ASSERT_EQ(NC::InvokeSslOpenProvider(&provider.handle, ProviderName, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(provider.handle, 0U);
    const auto h = provider.handle;
    std::array<BYTE, 64> input{};
    std::array<BYTE, 128> output{};
    output.fill(0xAC);
    const auto clean = output;
    DWORD count = 0;
    PBYTE record = input.data();
    char label[] = "test";
    // The missing provider must be rejected before any output is consumed.
    EXPECT_EQ(NC::InvokeSslComputeClientAuthHash(0, 0, 0, nullptr, nullptr, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslComputeClientAuthHash(h, 0, 0, L"SHA256", output.data(), 128, &count, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslComputeEapKeyBlock(0, 0, nullptr, 0, nullptr, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslComputeEapKeyBlock(h, 0, input.data(), 64, output.data(), 128, &count, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslComputeFinishedHash(0, 0, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslComputeFinishedHash(h, 0, 0, output.data(), 128, 1).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslDecryptPacket(0, 0, nullptr, 0, nullptr, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslDecryptPacket(h, 0, &record, 64, output.data(), 128, &count, 1, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslEncryptPacket(0, 0, nullptr, 0, nullptr, 0, nullptr, 0, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslEncryptPacket(h, 0, &record, 64, output.data(), 128, &count, 2, 23, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslExportKey(0, 0, nullptr, nullptr, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslExportKey(h, 0, L"OPAQUEKEYBLOB", output.data(), 128, &count, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslExportKeyingMaterial(0, 0, nullptr, nullptr, 0, nullptr, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslExportKeyingMaterial(h, 0, label, input.data(), 64, input.data(), 4, output.data(), 128, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGetKeyProperty(0, nullptr, nullptr, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGetKeyProperty(0, L"Algorithm Name", output.data(), &count, 0).value(), BadHandle);
    ProviderBuffer<void> state;
    EXPECT_EQ(NC::InvokeSslGetProviderProperty(0, nullptr, nullptr, nullptr, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGetProviderProperty(0, L"Algorithm Name", output.data(), &count, &state.data, 1).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslSignHash(0, 0, nullptr, 0, nullptr, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslSignHash(h, 0, input.data(), 32, output.data(), 128, &count, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslVerifySignature(0, 0, nullptr, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslVerifySignature(h, 0, input.data(), 32, output.data(), 64, 0).value(), BadHandle);
    EXPECT_EQ(record, input.data());
    EXPECT_EQ(output, clean);
    EXPECT_EQ(state.data, nullptr);
}

TEST(Func_Arguments_NCryptProvider, InvalidRequestsDoNotTransferOwnership)
{
    ProviderObject provider, key, readKey, writeKey, hash;
    ASSERT_EQ(NC::InvokeSslOpenProvider(&provider.handle, ProviderName, 0).value(), ERROR_SUCCESS);
    ASSERT_NE(provider.handle, 0U);
    const auto h = provider.handle;
    std::array<BYTE, 32> bytes{};
    NCryptBufferDesc parameters{};
    DWORD count = 0;
    EXPECT_EQ(NC::InvokeSslCreateClientAuthHash(0, nullptr, 0, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslCreateClientAuthHash(0, &hash.handle, Tls12, Suite, L"SHA256", 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslCreateEphemeralKey(0, nullptr, 0, 0, 0, 0, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslCreateEphemeralKey(0, &key.handle, Tls12, Suite, 0, 0, bytes.data(), 32, 1).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGenerateMasterKey(0, 0, 0, nullptr, 0, 0, nullptr, nullptr, 0, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGenerateMasterKey(h, 0, 0, &key.handle, Tls12, Suite, &parameters, bytes.data(), 32, &count, 0).value(), BadFlags);
    EXPECT_EQ(key.handle, 0U);
    EXPECT_EQ(NC::InvokeSslGenerateSessionKeys(0, 0, nullptr, nullptr, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslGenerateSessionKeys(h, 0, &readKey.handle, &writeKey.handle, &parameters, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslImportKey(0, nullptr, nullptr, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslImportKey(0, &key.handle, L"OPAQUEKEYBLOB", bytes.data(), 32, 1).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslImportMasterKey(0, 0, nullptr, 0, 0, nullptr, nullptr, 0, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslImportMasterKey(h, 0, &key.handle, Tls12, Suite, &parameters, bytes.data(), 32, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslOpenPrivateKey(0, nullptr, nullptr, 0).value(), BadHandle);
    EXPECT_EQ(NC::InvokeSslOpenPrivateKey(0, &key.handle, nullptr, 1).value(), BadHandle);
    EXPECT_EQ(key.handle, 0U);
    EXPECT_EQ(readKey.handle, 0U);
    EXPECT_EQ(writeKey.handle, 0U);
    EXPECT_EQ(hash.handle, 0U);
}
} // namespace
