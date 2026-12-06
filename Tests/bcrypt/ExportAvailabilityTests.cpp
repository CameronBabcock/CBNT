#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kBCryptExports{
        "BCryptOpenAlgorithmProvider",
        "BCryptCloseAlgorithmProvider",
        "BCryptGetProperty",
        "BCryptEnumAlgorithms",
        "BCryptFreeBuffer",
        "BCryptCreateHash",
        "BCryptHashData",
        "BCryptFinishHash",
        "BCryptDestroyHash",
        "BCryptHash",
        "BCryptDeriveKeyPBKDF2",
        "BCryptGenRandom",
    };
} // namespace

TEST(BCryptExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* name : kBCryptExports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::BCrypt::ModuleName, name))
            << "Missing bcrypt export: " << name;
    }
}
