#include "TestHelpers.h"

#include <algorithm>
#include <array>
#include <vector>

namespace
{
    struct BCryptTestConfig
    {
        static constexpr std::uint32_t Sha256DigestBytes = 32U;
        // NIST FIPS 180-4 SHA-256 test vector for "abc"
        static constexpr std::array<std::uint8_t, 32> ExpectedSha256Abc{
            0xBA, 0x78, 0x16, 0xBF, 0x8F, 0x01, 0xCF, 0xEA,
            0x41, 0x41, 0x40, 0xDE, 0x5D, 0xAE, 0x22, 0x23,
            0xB0, 0x03, 0x61, 0xA3, 0x96, 0x17, 0x7A, 0x9C,
            0xB4, 0x10, 0xFF, 0x61, 0xF2, 0x00, 0x15, 0xAD,
        };
    };
} // namespace

TEST(BCryptCrypto, Sha256KnownAnswerVectorEnumAndGenRandom)
{
    auto fnOpen = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptOpenAlgorithmProvider>(
        "BCryptOpenAlgorithmProvider");
    auto fnClose = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptCloseAlgorithmProvider>(
        "BCryptCloseAlgorithmProvider");
    auto fnProp = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptGetProperty>("BCryptGetProperty");
    auto fnCreateHash = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptCreateHash>("BCryptCreateHash");
    auto fnHashData = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptHashData>("BCryptHashData");
    auto fnFinish = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptFinishHash>("BCryptFinishHash");
    auto fnDestroy = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptDestroyHash>("BCryptDestroyHash");
    auto fnOneShot = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptHash>("BCryptHash");
    auto fnEnum = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptEnumAlgorithms>("BCryptEnumAlgorithms");
    auto fnFree = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptFreeBuffer>("BCryptFreeBuffer");
    auto fnRand = CbNt::BCrypt::Resolve<CbNt::BCrypt::TFnBCryptGenRandom>("BCryptGenRandom");

    ASSERT_TRUE(fnOpen.has_value());
    ASSERT_TRUE(fnClose.has_value());
    ASSERT_TRUE(fnProp.has_value());
    ASSERT_TRUE(fnCreateHash.has_value());
    ASSERT_TRUE(fnHashData.has_value());
    ASSERT_TRUE(fnFinish.has_value());
    ASSERT_TRUE(fnDestroy.has_value());
    ASSERT_TRUE(fnOneShot.has_value());
    ASSERT_TRUE(fnEnum.has_value());
    ASSERT_TRUE(fnFree.has_value());
    ASSERT_TRUE(fnRand.has_value());

    CbNt::BCrypt::AlgHandle alg{ nullptr };
    ASSERT_EQ((*fnOpen)(&alg, CbNt::BCrypt::Sha256Algorithm, nullptr, 0U), CbNt::StatusCode::Success);
    struct ScopedAlg
    {
        CbNt::BCrypt::TFnBCryptCloseAlgorithmProvider closeFn;
        CbNt::BCrypt::AlgHandle handle;
        ~ScopedAlg() noexcept
        {
            if (handle != nullptr)
            {
                static_cast<void>(closeFn(handle, 0U));
            }
        }
    } algGuard{ *fnClose, alg };

    std::uint32_t objLen{ 0 };
    std::uint32_t digestLen{ 0 };
    std::uint32_t resLen{ 0 };
    ASSERT_EQ(
        (*fnProp)(
            alg,
            CbNt::BCrypt::PropObjectLength,
            reinterpret_cast<std::uint8_t*>(&objLen),
            sizeof(objLen),
            &resLen,
            0U),
        CbNt::StatusCode::Success);
    ASSERT_EQ(
        (*fnProp)(
            alg,
            CbNt::BCrypt::PropHashDigestLength,
            reinterpret_cast<std::uint8_t*>(&digestLen),
            sizeof(digestLen),
            &resLen,
            0U),
        CbNt::StatusCode::Success);
    EXPECT_EQ(digestLen, BCryptTestConfig::Sha256DigestBytes);

    std::vector<std::uint8_t> hashObj(objLen);
    CbNt::BCrypt::HashHandle hashHandle{ nullptr };
    ASSERT_EQ(
        (*fnCreateHash)(alg, &hashHandle, hashObj.data(), objLen, nullptr, 0U, 0U),
        CbNt::StatusCode::Success);
    struct ScopedHash
    {
        CbNt::BCrypt::TFnBCryptDestroyHash destroyFn;
        CbNt::BCrypt::HashHandle handle;
        ~ScopedHash() noexcept
        {
            if (handle != nullptr)
            {
                static_cast<void>(destroyFn(handle));
            }
        }
    } hashGuard{ *fnDestroy, hashHandle };

    std::array<std::uint8_t, 3> input{ 'a', 'b', 'c' };
    ASSERT_EQ(
        (*fnHashData)(hashHandle, input.data(), static_cast<std::uint32_t>(input.size()), 0U),
        CbNt::StatusCode::Success);

    std::array<std::uint8_t, 32> digest{};
    ASSERT_EQ(
        (*fnFinish)(hashHandle, digest.data(), static_cast<std::uint32_t>(digest.size()), 0U),
        CbNt::StatusCode::Success);
    EXPECT_EQ(digest, BCryptTestConfig::ExpectedSha256Abc);

    // One-shot BCryptHash (introduced Windows 10) must match streaming result
    std::array<std::uint8_t, 32> oneShotDigest{};
    ASSERT_EQ(
        (*fnOneShot)(
            alg,
            nullptr,
            0U,
            input.data(),
            static_cast<std::uint32_t>(input.size()),
            oneShotDigest.data(),
            static_cast<std::uint32_t>(oneShotDigest.size())),
        CbNt::StatusCode::Success);
    EXPECT_EQ(oneShotDigest, BCryptTestConfig::ExpectedSha256Abc);

    // Enumerate hash algorithms
    std::uint32_t algCount{ 0 };
    CbNt::BCrypt::AlgorithmIdentifier* algList{ nullptr };
    ASSERT_EQ((*fnEnum)(CbNt::BCrypt::HashOperationType, &algCount, &algList, 0U), CbNt::StatusCode::Success);
    EXPECT_GT(algCount, 0U);
    ASSERT_NE(algList, nullptr);
    (*fnFree)(algList);

    // System preferred RNG
    std::array<std::uint8_t, 32> rnd{};
    ASSERT_EQ(
        (*fnRand)(
            nullptr,
            rnd.data(),
            static_cast<std::uint32_t>(rnd.size()),
            CbNt::BCrypt::UseSystemPreferredRngFlag),
        CbNt::StatusCode::Success);
    EXPECT_TRUE(std::any_of(rnd.begin(), rnd.end(), [](const std::uint8_t b) { return b != 0U; }));
}
