#include "TestHelpers.h"

#include <algorithm>
#include <array>
#include <string>

namespace
{
    struct AdvApi32TestConfig
    {
        static constexpr std::uint32_t RandomSampleSize = 64U;
    };
} // namespace

TEST(AdvApi32Registry, ReadCurrentVersionKeyAndErrorOnMissingSubkey)
{
    auto fnOpen = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnRegOpenKeyExW>("RegOpenKeyExW");
    auto fnQuery = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnRegQueryValueExW>("RegQueryValueExW");
    ASSERT_TRUE(fnOpen.has_value());
    ASSERT_TRUE(fnQuery.has_value());

    CbNt::Testing::UniqueRegKey key;
    const LSTATUS openRes = (*fnOpen)(
        HKEY_LOCAL_MACHINE,
        LR"(SOFTWARE\Microsoft\Windows NT\CurrentVersion)",
        0U,
        KEY_READ,
        key.Put());
    ASSERT_EQ(openRes, ERROR_SUCCESS);

    std::array<wchar_t, 64> buildBuf{};
    DWORD type{ 0 };
    DWORD cbData = static_cast<DWORD>(buildBuf.size() * sizeof(wchar_t));
    const LSTATUS qRes = (*fnQuery)(
        key.Get(),
        L"CurrentBuildNumber",
        nullptr,
        &type,
        reinterpret_cast<std::uint8_t*>(buildBuf.data()),
        &cbData);
    ASSERT_EQ(qRes, ERROR_SUCCESS);
    EXPECT_EQ(type, static_cast<DWORD>(REG_SZ));
    EXPECT_GT(cbData, sizeof(wchar_t));

    CbNt::Testing::UniqueRegKey missing;
    EXPECT_EQ(
        (*fnOpen)(HKEY_LOCAL_MACHINE, LR"(SOFTWARE\WindowsAPI_NonExistent_Subkey_9999)", 0U, KEY_READ, missing.Put()),
        ERROR_FILE_NOT_FOUND);
}

TEST(AdvApi32SecurityAndEntropy, WellKnownSidProcessTokenAndSystemFunction036)
{
    auto fnSid = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnCreateWellKnownSid>("CreateWellKnownSid");
    auto fnValid = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnIsValidSid>("IsValidSid");
    auto fnEqual = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnEqualSid>("EqualSid");
    auto fnLen = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnGetLengthSid>("GetLengthSid");
    auto fnToStr = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnConvertSidToStringSidW>(
        "ConvertSidToStringSidW");
    auto fnOpenTok = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnOpenProcessToken>("OpenProcessToken");
    auto fnTokInfo = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnGetTokenInformation>(
        "GetTokenInformation");
    auto fnPriv = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnLookupPrivilegeValueW>(
        "LookupPrivilegeValueW");
    auto fnRand = CbNt::AdvApi32::Resolve<CbNt::AdvApi32::TFnSystemFunction036>("SystemFunction036");

    ASSERT_TRUE(fnSid.has_value());
    ASSERT_TRUE(fnValid.has_value());
    ASSERT_TRUE(fnEqual.has_value());
    ASSERT_TRUE(fnLen.has_value());
    ASSERT_TRUE(fnToStr.has_value());
    ASSERT_TRUE(fnOpenTok.has_value());
    ASSERT_TRUE(fnTokInfo.has_value());
    ASSERT_TRUE(fnPriv.has_value());
    ASSERT_TRUE(fnRand.has_value());

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> sidBuf{};
    DWORD sidSize = static_cast<DWORD>(sidBuf.size());
    ASSERT_NE((*fnSid)(WinWorldSid, nullptr, sidBuf.data(), &sidSize), 0);
    EXPECT_NE((*fnValid)(sidBuf.data()), 0);
    EXPECT_NE((*fnEqual)(sidBuf.data(), sidBuf.data()), 0);
    EXPECT_EQ((*fnLen)(sidBuf.data()), sidSize);

    wchar_t* sidStr{ nullptr };
    ASSERT_NE((*fnToStr)(sidBuf.data(), &sidStr), 0);
    ASSERT_NE(sidStr, nullptr);
    const std::wstring sidCopy{ sidStr };
    ::LocalFree(sidStr);
    EXPECT_EQ(sidCopy, L"S-1-1-0");

    CbNt::Testing::UniqueWin32Handle token;
    ASSERT_NE((*fnOpenTok)(::GetCurrentProcess(), TOKEN_QUERY, token.Put()), 0);
    TOKEN_TYPE tokType{};
    DWORD retLen{ 0 };
    ASSERT_NE((*fnTokInfo)(token.Get(), TokenType, &tokType, sizeof(tokType), &retLen), 0);
    EXPECT_EQ(tokType, TokenPrimary);

    LUID luid{};
    ASSERT_NE((*fnPriv)(nullptr, SE_CHANGE_NOTIFY_NAME, &luid), 0);
    EXPECT_TRUE(luid.LowPart != 0U || luid.HighPart != 0);

    std::array<std::uint8_t, AdvApi32TestConfig::RandomSampleSize> sample{};
    ASSERT_NE((*fnRand)(sample.data(), static_cast<std::uint32_t>(sample.size())), 0U);
    const bool anyNonZero = std::any_of(sample.begin(), sample.end(), [](const std::uint8_t b) { return b != 0U; });
    EXPECT_TRUE(anyNonZero);
}
