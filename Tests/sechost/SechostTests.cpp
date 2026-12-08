#include "TestHelpers.h"

#include <array>
#include <string>

TEST(SecHostScmAndLsa, OpenCloseScmLsaPolicyAndSidStringRoundTrip)
{
    auto fnOpenScm = CbNt::SecHost::Resolve<CbNt::SecHost::TFnOpenSCManagerW>("OpenSCManagerW");
    auto fnCloseSvc = CbNt::SecHost::Resolve<CbNt::SecHost::TFnCloseServiceHandle>("CloseServiceHandle");
    auto fnSidFromStr = CbNt::SecHost::Resolve<CbNt::SecHost::TFnConvertStringSidToSidW>(
        "ConvertStringSidToSidW");
    auto fnStrFromSid = CbNt::SecHost::Resolve<CbNt::SecHost::TFnConvertSidToStringSidW>(
        "ConvertSidToStringSidW");
    auto fnLookupLocal = CbNt::SecHost::Resolve<CbNt::SecHost::TFnLookupAccountSidLocalW>(
        "LookupAccountSidLocalW");
    auto fnLsaOpen = CbNt::SecHost::Resolve<CbNt::SecHost::TFnLsaOpenPolicy>("LsaOpenPolicy");
    auto fnLsaClose = CbNt::SecHost::Resolve<CbNt::SecHost::TFnLsaClose>("LsaClose");

    ASSERT_TRUE(fnOpenScm.has_value());
    ASSERT_TRUE(fnCloseSvc.has_value());
    ASSERT_TRUE(fnSidFromStr.has_value());
    ASSERT_TRUE(fnStrFromSid.has_value());
    ASSERT_TRUE(fnLookupLocal.has_value());
    ASSERT_TRUE(fnLsaOpen.has_value());
    ASSERT_TRUE(fnLsaClose.has_value());

    // Read-only SCM connection
    CbNt::SecHost::ScHandle scm = (*fnOpenScm)(
        nullptr, nullptr, CbNt::SecHost::ScManagerConnectAccess);
    ASSERT_NE(scm, nullptr);
    EXPECT_NE((*fnCloseSvc)(scm), 0);

    // Read-only LSA policy open/close
    CbNt::SecHost::LsaObjectAttributes lsaOa{};
    CbNt::SecHost::LsaHandle policy{ nullptr };
    ASSERT_EQ(
        (*fnLsaOpen)(nullptr, &lsaOa, CbNt::SecHost::PolicyViewLocalInformation, &policy),
        CbNt::StatusCode::Success);
    ASSERT_NE(policy, nullptr);
    EXPECT_EQ((*fnLsaClose)(policy), CbNt::StatusCode::Success);

    // Well-known SYSTEM SID (S-1-5-18) string <-> binary <-> local account name round-trip
    void* sid{ nullptr };
    ASSERT_NE((*fnSidFromStr)(L"S-1-5-18", &sid), 0);
    struct ScopedLocalMem
    {
        void* ptr;
        ~ScopedLocalMem() noexcept
        {
            if (ptr != nullptr)
            {
                ::LocalFree(ptr);
            }
        }
    } sidGuard{ sid };

    wchar_t* roundTripStr{ nullptr };
    ASSERT_NE((*fnStrFromSid)(sid, &roundTripStr), 0);
    ScopedLocalMem strGuard{ roundTripStr };
    EXPECT_EQ(std::wstring(roundTripStr), L"S-1-5-18");

    std::array<wchar_t, 128> acctName{};
    std::array<wchar_t, 128> domName{};
    std::uint32_t acctLen = static_cast<std::uint32_t>(acctName.size());
    std::uint32_t domLen = static_cast<std::uint32_t>(domName.size());
    std::uint32_t sidUse{ 0 };
    ASSERT_NE((*fnLookupLocal)(sid, acctName.data(), &acctLen, domName.data(), &domLen, &sidUse), 0);
    EXPECT_GT(acctLen, 0U);
}

TEST(SecHostExportAvailability, CoreSecurityHostExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::SecHost::ModuleName, "OpenSCManagerW"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::SecHost::ModuleName, "CloseServiceHandle"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::SecHost::ModuleName, "LsaOpenPolicy"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::SecHost::ModuleName, "LookupAccountSidLocalW"));
}
