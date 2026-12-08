#include "TestHelpers.h"

#include <array>
#include <cstring>
#include <string>
#include <vector>

TEST(Crypt32EncodingAndStores, Base64RoundTripDpapiAndMemoryCertStore)
{
    auto fnBinToStr = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCryptBinaryToStringW>(
        "CryptBinaryToStringW");
    auto fnStrToBin = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCryptStringToBinaryW>(
        "CryptStringToBinaryW");
    auto fnProtect = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCryptProtectData>("CryptProtectData");
    auto fnUnprotect = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCryptUnprotectData>("CryptUnprotectData");
    auto fnOpenStore = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCertOpenStore>("CertOpenStore");
    auto fnCloseStore = CbNt::Crypt32::Resolve<CbNt::Crypt32::TFnCertCloseStore>("CertCloseStore");

    ASSERT_TRUE(fnBinToStr.has_value());
    ASSERT_TRUE(fnStrToBin.has_value());
    ASSERT_TRUE(fnProtect.has_value());
    ASSERT_TRUE(fnUnprotect.has_value());
    ASSERT_TRUE(fnOpenStore.has_value());
    ASSERT_TRUE(fnCloseStore.has_value());

    // RFC 4648 Base64 known answer vector: "foobar" -> "Zm9vYmFy"
    const std::array<std::uint8_t, 6> raw{ 'f', 'o', 'o', 'b', 'a', 'r' };
    constexpr std::uint32_t kFlags = CbNt::Crypt32::CryptStringBase64 | CbNt::Crypt32::CryptStringNoCrLf;
    std::uint32_t outChars{ 0 };
    ASSERT_NE((*fnBinToStr)(raw.data(), static_cast<std::uint32_t>(raw.size()), kFlags, nullptr, &outChars), 0);
    std::wstring b64(outChars, L'\0');
    ASSERT_NE((*fnBinToStr)(raw.data(), static_cast<std::uint32_t>(raw.size()), kFlags, b64.data(), &outChars), 0);
    b64.resize(outChars);
    EXPECT_EQ(b64, L"Zm9vYmFy");

    std::uint32_t binLen{ 0 };
    ASSERT_NE((*fnStrToBin)(b64.c_str(), outChars, CbNt::Crypt32::CryptStringBase64, nullptr, &binLen, nullptr, nullptr), 0);
    std::vector<std::uint8_t> decoded(binLen);
    ASSERT_NE((*fnStrToBin)(b64.c_str(), outChars, CbNt::Crypt32::CryptStringBase64, decoded.data(), &binLen, nullptr, nullptr), 0);
    ASSERT_EQ(binLen, raw.size());
    EXPECT_EQ(std::string(std::bit_cast<const char*>(decoded.data()), binLen), "foobar");

    // In-memory certificate store lifecycle
    CbNt::Crypt32::CertStoreHandle store = (*fnOpenStore)(
        std::bit_cast<const char*>(static_cast<std::uintptr_t>(CbNt::Crypt32::CertStoreProvMemory)), 0U, 0U, 0U, nullptr);
    ASSERT_NE(store, nullptr);
    EXPECT_NE((*fnCloseStore)(store, 0U), 0);

    // DPAPI round-trip (user-scoped, UI forbidden)
    std::array<std::uint8_t, 12> secret{ 'W', 'i', 'n', '1', '1', '-', '2', '6', '3', '4', '0', '!' };
    CbNt::Crypt32::CryptoApiBlob inBlob{ static_cast<std::uint32_t>(secret.size()), secret.data() };
    CbNt::Crypt32::CryptoApiBlob encBlob{};
    if ((*fnProtect)(&inBlob, L"WinApiCompatTest", nullptr, nullptr, nullptr, CbNt::Crypt32::CryptProtectUiForbidden, &encBlob) != 0)
    {
        struct ScopedLocalBlob
        {
            void* ptr;
            ~ScopedLocalBlob() noexcept
            {
                if (ptr != nullptr)
                {
                    ::LocalFree(ptr);
                }
            }
        } encGuard{ encBlob.pbData };

        CbNt::Crypt32::CryptoApiBlob decBlob{};
        ASSERT_NE((*fnUnprotect)(&encBlob, nullptr, nullptr, nullptr, nullptr, CbNt::Crypt32::CryptProtectUiForbidden, &decBlob), 0);
        ScopedLocalBlob decGuard{ decBlob.pbData };
        ASSERT_EQ(decBlob.cbData, secret.size());
        EXPECT_EQ(std::memcmp(decBlob.pbData, secret.data(), secret.size()), 0);
    }
}

TEST(Crypt32ExportAvailability, CoreCryptoApiExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Crypt32::ModuleName, "CryptBinaryToStringW"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Crypt32::ModuleName, "CryptStringToBinaryW"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Crypt32::ModuleName, "CryptProtectData"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Crypt32::ModuleName, "CertOpenStore"));
}
