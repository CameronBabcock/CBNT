/// @file FuncBatch4_AdvApiSecHost.cpp
/// @brief End-to-end functional Google Tests for advapi32.dll + sechost.dll:
///        volatile HKCU registry CRUD A/W, Tokens/Privileges/SIDs/SDDL/ACLs/SD/AccessCheck,
///        read-only SCM queries (both AdvApi32 & SecHost twins), ephemeral CryptoAPI SHA-256/AES/RSA,
///        GetUserName A/W, SystemFunction036, and ETW EventRegister/ActivityIdControl/Unregister.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/SecHostExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
constexpr std::uint32_t kSddlRevision1 = 1U;
constexpr std::uint32_t kProvRsaAes = 24U;
constexpr std::uint32_t kCryptVerifyContext = 0xF0000000U;
constexpr std::uint32_t kCalgSha256 = 0x0000800CU;
constexpr std::uint32_t kCalgAes128 = 0x0000660EU;
constexpr std::uint32_t kHpHashVal = 2U;
constexpr std::uint32_t kAtKeyExchange = 1U;
constexpr std::uint32_t kPublicKeyBlob = 6U;

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace SEC = CbNt::Layers::SecHost;
using namespace CbNt::Testing;

} // namespace

TEST(Func_AdvApiSecHost, VolatileRegistryCrudAndSecurityRoundTrips)
{
    ScopedVolatileRegKey reg(L"adv");
    ASSERT_TRUE(reg.Valid());

    HKEY hSubW = nullptr;
    std::uint32_t disp = 0U;
    ASSERT_EQ(ADV::InvokeRegCreateKeyExW(
        reg.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubW, &disp).value(), ERROR_SUCCESS);
    ASSERT_NE(hSubW, nullptr);

    const std::uint32_t valW = 0xDEADBEEFU;
    EXPECT_EQ(ADV::InvokeRegSetValueExW(
        hSubW, L"ValW", 0U, REG_DWORD, std::bit_cast<const std::uint8_t*>(&valW), sizeof(valW)).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegSetValueExA(
        hSubW, "ValA", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(static_cast<const char*>("HelloReg")), 9U).value(), ERROR_SUCCESS);

    std::uint32_t ty = 0U, rdVal = 0U, rdSz = sizeof(rdVal);
    EXPECT_EQ(ADV::InvokeRegQueryValueExW(
        hSubW, L"ValW", nullptr, &ty, std::bit_cast<std::uint8_t*>(&rdVal), &rdSz).value(), ERROR_SUCCESS);
    EXPECT_EQ(ty, static_cast<std::uint32_t>(REG_DWORD));
    EXPECT_EQ(rdVal, valW);

    char strOut[32]{};
    rdSz = sizeof(strOut);
    EXPECT_EQ(ADV::InvokeRegQueryValueExA(
        hSubW, "ValA", nullptr, &ty, std::bit_cast<std::uint8_t*>(&strOut[0]), &rdSz).value(), ERROR_SUCCESS);
    EXPECT_STREQ(strOut, "HelloReg");

    rdVal = 0U;
    rdSz = sizeof(rdVal);
    EXPECT_EQ(ADV::InvokeRegGetValueW(reg.Get(), L"SubW", L"ValW", RRF_RT_REG_DWORD, &ty, &rdVal, &rdSz).value(), ERROR_SUCCESS);
    EXPECT_EQ(rdVal, valW);
    rdSz = sizeof(strOut);
    EXPECT_EQ(ADV::InvokeRegGetValueA(reg.Get(), "SubW", "ValA", RRF_RT_REG_SZ, &ty, strOut, &rdSz).value(), ERROR_SUCCESS);
    EXPECT_STREQ(strOut, "HelloReg");

    std::uint32_t subKeys = 0U, vals = 0U;
    EXPECT_EQ(ADV::InvokeRegQueryInfoKeyW(hSubW, nullptr, nullptr, nullptr, &subKeys, nullptr, nullptr, &vals, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);
    EXPECT_EQ(vals, 2U);
    EXPECT_EQ(ADV::InvokeRegQueryInfoKeyA(hSubW, nullptr, nullptr, nullptr, &subKeys, nullptr, nullptr, &vals, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);

    wchar_t wName[64]{};
    std::uint32_t wLen = 64U;
    EXPECT_EQ(ADV::InvokeRegEnumValueW(hSubW, 0U, wName, &wLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);
    char aName[64]{};
    std::uint32_t aLen = 64U;
    EXPECT_EQ(ADV::InvokeRegEnumValueA(hSubW, 0U, aName, &aLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);

    wLen = 64U;
    EXPECT_EQ(ADV::InvokeRegEnumKeyExW(reg.Get(), 0U, wName, &wLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);
    EXPECT_STREQ(wName, L"SubW");
    aLen = 64U;
    EXPECT_EQ(ADV::InvokeRegEnumKeyExA(reg.Get(), 0U, aName, &aLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);

    // RegCopyTreeW + RegFlushKey + RegGetKeySecurity
    HKEY hDest = nullptr;
    ASSERT_EQ(ADV::InvokeRegCreateKeyExA(
        reg.Get(), "SubCopy", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hDest, &disp).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegCopyTreeW(reg.Get(), L"SubW", hDest).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegFlushKey(hDest).value(), ERROR_SUCCESS);
    std::uint32_t sdSz = 0U;
    CbNt::Testing::ExpectWin32Err(ADV::InvokeRegGetKeySecurity(hDest, OWNER_SECURITY_INFORMATION, nullptr, &sdSz), "InvokeRegGetKeySecurity");
    if (sdSz > 0U)
    {
        std::vector<std::uint8_t> sdBuf(sdSz);
        EXPECT_EQ(ADV::InvokeRegGetKeySecurity(hDest, OWNER_SECURITY_INFORMATION, sdBuf.data(), &sdSz).value(), ERROR_SUCCESS);
    }

    HKEY hOpenW = nullptr, hOpenA = nullptr;
    EXPECT_EQ(ADV::InvokeRegOpenKeyExW(reg.Get(), L"SubCopy", 0U, KEY_READ, &hOpenW).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegCloseKey(hOpenW).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegOpenKeyExA(reg.Get(), "SubCopy", 0U, KEY_READ, &hOpenA).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegCloseKey(hOpenA).value(), ERROR_SUCCESS);

    EXPECT_EQ(ADV::InvokeRegDeleteValueW(hSubW, L"ValW").value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegDeleteValueA(hSubW, "ValA").value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegCloseKey(hSubW).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegCloseKey(hDest).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegDeleteKeyExW(reg.Get(), L"SubW", 0U, 0U).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegDeleteTreeA(reg.Get(), "SubCopy").value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeRegDeleteTreeW(reg.Get(), L"MissingSub").value(), ERROR_FILE_NOT_FOUND);
}

TEST(Func_AdvApiSecHost, TokensPrivilegesSidSddlAclSdAccessCheckAndScmTwins)
{
    // 1. Token, Privileges, SID, SDDL (ADV + SEC), ACL, Absolute/Self-Relative SD, AccessCheck
    {
        HANDLE hTok = nullptr;
        ASSERT_NE(ADV::InvokeOpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &hTok).value(), 0);
        ScopedWinHandle gTok(hTok);

        std::uint32_t len = 0U;
        CbNt::Testing::ExpectValEq(ADV::InvokeGetTokenInformation(hTok, TokenUser, nullptr, 0U, &len), 0ULL, "InvokeGetTokenInformation");
        ASSERT_GT(len, 0U);
        std::vector<std::uint8_t> tuBuf(len);
        EXPECT_NE(ADV::InvokeGetTokenInformation(hTok, TokenUser, tuBuf.data(), len, &len).value(), 0);

        HANDLE hImp1 = nullptr, hImp2 = nullptr;
        ASSERT_NE(ADV::InvokeDuplicateToken(hTok, SecurityImpersonation, &hImp1).value(), 0);
        ScopedWinHandle gImp1(hImp1);
        ASSERT_NE(ADV::InvokeDuplicateTokenEx(hTok, TOKEN_QUERY, nullptr, SecurityImpersonation, TokenImpersonation, &hImp2).value(), 0);
        ScopedWinHandle gImp2(hImp2);

        LUID privLuid{};
        EXPECT_NE(ADV::InvokeLookupPrivilegeValueW(nullptr, SE_CHANGE_NOTIFY_NAME, &privLuid).value(), 0);
        wchar_t privName[128]{};
        std::uint32_t pLen = 128U;
        EXPECT_NE(ADV::InvokeLookupPrivilegeNameW(nullptr, &privLuid, privName, &pLen).value(), 0);
        EXPECT_STREQ(privName, SE_CHANGE_NOTIFY_NAME);
        wchar_t dispName[256]{};
        std::uint32_t dLen = 256U, langId = 0U;
        EXPECT_NE(ADV::InvokeLookupPrivilegeDisplayNameW(nullptr, SE_CHANGE_NOTIFY_NAME, dispName, &dLen, &langId).value(), 0);

        SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
        void* worldSid = nullptr;
        ASSERT_NE(ADV::InvokeAllocateAndInitializeSid(&worldAuth, 1U, SECURITY_WORLD_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &worldSid).value(), 0);
        EXPECT_NE(ADV::InvokeIsValidSid(worldSid).value(), 0);
        const std::uint32_t sidLen = ADV::InvokeGetLengthSid(worldSid).value();
    EXPECT_EQ(sidLen, 12U); // SID header and one 32-bit subauthority.
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> sidCopy{}, wkSid{};
        EXPECT_NE(ADV::InvokeCopySid(static_cast<std::uint32_t>(sidCopy.size()), sidCopy.data(), worldSid).value(), 0);
        EXPECT_NE(ADV::InvokeEqualSid(worldSid, sidCopy.data()).value(), 0);
        std::uint32_t wkLen = static_cast<std::uint32_t>(wkSid.size());
        EXPECT_NE(ADV::InvokeCreateWellKnownSid(WinWorldSid, nullptr, wkSid.data(), &wkLen).value(), 0);
    EXPECT_EQ(wkLen, sidLen);
        std::int32_t isMem = 0;
        EXPECT_NE(ADV::InvokeCheckTokenMembership(hImp1, worldSid, &isMem).value(), 0);
        EXPECT_NE(isMem, 0);

        // SDDL SID conversions across BOTH AdvApi32 and SecHost
        wchar_t* sddl1 = nullptr;
        ASSERT_NE(ADV::InvokeConvertSidToStringSidW(worldSid, &sddl1).value(), 0);
        EXPECT_STREQ(sddl1, L"S-1-1-0");
        void* parsed1 = nullptr;
        ASSERT_NE(SEC::InvokeConvertStringSidToSidW(sddl1, &parsed1).value(), 0);
        EXPECT_NE(ADV::InvokeEqualSid(worldSid, parsed1).value(), 0);
        ::LocalFree(sddl1);
        ::LocalFree(parsed1);

        wchar_t* sddl2 = nullptr;
        ASSERT_NE(SEC::InvokeConvertSidToStringSidW(worldSid, &sddl2).value(), 0);
        EXPECT_STREQ(sddl2, L"S-1-1-0");
        void* parsed2 = nullptr;
        ASSERT_NE(ADV::InvokeConvertStringSidToSidW(sddl2, &parsed2).value(), 0);
        EXPECT_NE(ADV::InvokeEqualSid(worldSid, parsed2).value(), 0);
        ::LocalFree(sddl2);
        ::LocalFree(parsed2);

        // ACL + SD + MakeSelfRelativeSD + MakeAbsoluteSD + SDDL SD round-trip + AccessCheck
        alignas(ACL) std::array<std::uint8_t, 256U> aclBuf{};
        PACL pAcl = std::bit_cast<PACL>(aclBuf.data());
        EXPECT_NE(ADV::InvokeInitializeAcl(pAcl, 256U, ACL_REVISION).value(), 0);
        EXPECT_NE(ADV::InvokeAddAccessAllowedAce(pAcl, ACL_REVISION, FILE_GENERIC_READ, worldSid).value(), 0);
        EXPECT_NE(ADV::InvokeAddAccessAllowedAceEx(pAcl, ACL_REVISION, 0U, FILE_GENERIC_WRITE, worldSid).value(), 0);
        void* acePtr = nullptr;
        EXPECT_NE(ADV::InvokeGetAce(pAcl, 0U, &acePtr).value(), 0);
        ACL_SIZE_INFORMATION asi{};
        EXPECT_NE(ADV::InvokeGetAclInformation(pAcl, &asi, sizeof(asi), AclSizeInformation).value(), 0);
        EXPECT_EQ(asi.AceCount, 2U);

        SECURITY_DESCRIPTOR sd{};
        EXPECT_NE(ADV::InvokeInitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION).value(), 0);
        EXPECT_NE(ADV::InvokeSetSecurityDescriptorDacl(&sd, TRUE, pAcl, FALSE).value(), 0);
        EXPECT_NE(::SetSecurityDescriptorOwner(&sd, worldSid, FALSE), 0);
        EXPECT_NE(::SetSecurityDescriptorGroup(&sd, worldSid, FALSE), 0);
        EXPECT_NE(ADV::InvokeIsValidSecurityDescriptor(&sd).value(), 0);
        EXPECT_GT(ADV::InvokeGetSecurityDescriptorLength(&sd).value(), 0U);
        std::int32_t daclPres = 0, daclDef = 0;
        ACL* daclOut = nullptr;
        EXPECT_NE(ADV::InvokeGetSecurityDescriptorDacl(&sd, &daclPres, &daclOut, &daclDef).value(), 0);
        EXPECT_NE(daclPres, 0);

        std::uint32_t srLen = 0U;
        CbNt::Testing::ExpectValEq(ADV::InvokeMakeSelfRelativeSD(&sd, nullptr, &srLen), 0ULL, "InvokeMakeSelfRelativeSD");
        ASSERT_GT(srLen, 0U);
        std::vector<std::uint8_t> srBuf(srLen);
        EXPECT_NE(ADV::InvokeMakeSelfRelativeSD(&sd, srBuf.data(), &srLen).value(), 0);

        std::uint32_t absSdSz = 64U, dSz = 256U, sSz = 64U, oSz = 64U, gSz = 64U;
        std::array<std::uint8_t, 64U> absSd{}, sBuf{}, oBuf{}, gBuf{};
        std::array<std::uint8_t, 256U> dBuf{};
        EXPECT_NE(ADV::InvokeMakeAbsoluteSD(
            srBuf.data(), absSd.data(), &absSdSz, dBuf.data(), &dSz, sBuf.data(), &sSz, oBuf.data(), &oSz, gBuf.data(), &gSz).value(), 0);

        wchar_t* sdStr = nullptr;
        std::uint32_t sdStrLen = 0U;
        ASSERT_NE(ADV::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(
            srBuf.data(), kSddlRevision1, DACL_SECURITY_INFORMATION, &sdStr, &sdStrLen).value(), 0);
        void* sdFromStr = nullptr;
        std::uint32_t sdFromSz = 0U;
        ASSERT_NE(SEC::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(
            sdStr, kSddlRevision1, &sdFromStr, &sdFromSz).value(), 0);
        ::LocalFree(sdStr);
        ::LocalFree(sdFromStr);

        ASSERT_NE(SEC::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(
            srBuf.data(), kSddlRevision1, DACL_SECURITY_INFORMATION, &sdStr, &sdStrLen).value(), 0);
        ASSERT_NE(ADV::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(
            sdStr, kSddlRevision1, &sdFromStr, &sdFromSz).value(), 0);
        ::LocalFree(sdStr);
        ::LocalFree(sdFromStr);

        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        PRIVILEGE_SET ps{};
        std::uint32_t psLen = sizeof(ps), granted = 0U;
        std::int32_t accessOk = 0;
        EXPECT_NE(ADV::InvokeAccessCheck(srBuf.data(), hImp1, FILE_READ_DATA, &gm, &ps, &psLen, &granted, &accessOk).value(), 0);
        EXPECT_NE(accessOk, 0);
        EXPECT_NE(granted & FILE_READ_DATA, 0U);

        CbNt::Testing::ExpectPtrNull(ADV::InvokeFreeSid(worldSid), "InvokeFreeSid");
        }

    // 2. Read-only SCM queries across BOTH AdvApi32 and SecHost
    {
        SC_HANDLE scmAdv = ADV::InvokeOpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT | SC_MANAGER_ENUMERATE_SERVICE).value();
        ASSERT_NE(scmAdv, nullptr);
        SC_HANDLE scmSec = SEC::InvokeOpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT | SC_MANAGER_ENUMERATE_SERVICE).value();
        ASSERT_NE(scmSec, nullptr);
        SC_HANDLE scmA = ADV::InvokeOpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT).value();
        ASSERT_NE(scmA, nullptr);
        EXPECT_NE(SEC::InvokeCloseServiceHandle(scmA).value(), 0);

        std::uint32_t needed = 0U, count = 0U, resume = 0U;
        ::SetLastError(ERROR_SUCCESS);
        const auto serviceQuery = ADV::InvokeEnumServicesStatusExW(
            scmAdv, SC_ENUM_PROCESS_INFO, SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &needed, &count, &resume, nullptr);
        const DWORD serviceQueryError = ::GetLastError();
        ::CbNt::Testing::ExpectBoolFalse(serviceQuery, "EnumServicesStatusExW");
        EXPECT_EQ(serviceQueryError, static_cast<DWORD>(ERROR_MORE_DATA));
        ASSERT_GT(needed, 0U);
        std::vector<std::uint8_t> svcBuf(needed + 4096U);
        resume = 0U;
        EXPECT_NE(SEC::InvokeEnumServicesStatusExW(
            scmSec, SC_ENUM_PROCESS_INFO, SERVICE_WIN32, SERVICE_STATE_ALL, svcBuf.data(),
            static_cast<std::uint32_t>(svcBuf.size()), &needed, &count, &resume, nullptr).value(), 0);
        EXPECT_GT(count, 0U);

        SC_HANDLE hRpcAdv = ADV::InvokeOpenServiceW(scmAdv, L"RpcSs", SERVICE_QUERY_CONFIG | SERVICE_QUERY_STATUS).value();
        ASSERT_NE(hRpcAdv, nullptr);
        SC_HANDLE hRpcSec = SEC::InvokeOpenServiceW(scmSec, L"RpcSs", SERVICE_QUERY_CONFIG | SERVICE_QUERY_STATUS).value();
        ASSERT_NE(hRpcSec, nullptr);

        SERVICE_STATUS ss{};
        EXPECT_NE(ADV::InvokeQueryServiceStatus(hRpcAdv, &ss).value(), 0);
        EXPECT_NE(SEC::InvokeQueryServiceStatus(hRpcSec, &ss).value(), 0);
        SERVICE_STATUS_PROCESS ssp{};
        EXPECT_NE(ADV::InvokeQueryServiceStatusEx(hRpcAdv, SC_STATUS_PROCESS_INFO, std::bit_cast<std::uint8_t*>(&ssp), sizeof(ssp), &needed).value(), 0);
        EXPECT_NE(SEC::InvokeQueryServiceStatusEx(hRpcSec, SC_STATUS_PROCESS_INFO, std::bit_cast<std::uint8_t*>(&ssp), sizeof(ssp), &needed).value(), 0);

        std::vector<std::uint8_t> cfgBuf(8192U);
        EXPECT_NE(ADV::InvokeQueryServiceConfigW(hRpcAdv, std::bit_cast<QUERY_SERVICE_CONFIGW*>(cfgBuf.data()), 8192U, &needed).value(), 0);
        EXPECT_NE(SEC::InvokeQueryServiceConfigW(hRpcSec, std::bit_cast<QUERY_SERVICE_CONFIGW*>(cfgBuf.data()), 8192U, &needed).value(), 0);
        EXPECT_NE(ADV::InvokeQueryServiceConfig2W(hRpcAdv, SERVICE_CONFIG_DESCRIPTION, cfgBuf.data(), 8192U, &needed).value(), 0);
        EXPECT_NE(SEC::InvokeQueryServiceConfig2W(hRpcSec, SERVICE_CONFIG_DESCRIPTION, cfgBuf.data(), 8192U, &needed).value(), 0);

        wchar_t dispN[256]{}, keyN[256]{};
        std::uint32_t dsz = 256U, ksz = 256U;
        EXPECT_NE(ADV::InvokeGetServiceDisplayNameW(scmAdv, L"RpcSs", dispN, &dsz).value(), 0);
        EXPECT_NE(SEC::InvokeGetServiceKeyNameW(scmSec, dispN, keyN, &ksz).value(), 0);
        EXPECT_EQ(_wcsicmp(keyN, L"RpcSs"), 0);

        EXPECT_NE(ADV::InvokeCloseServiceHandle(hRpcAdv).value(), 0);
        EXPECT_NE(SEC::InvokeCloseServiceHandle(hRpcSec).value(), 0);
        EXPECT_NE(ADV::InvokeCloseServiceHandle(scmAdv).value(), 0);
        EXPECT_NE(SEC::InvokeCloseServiceHandle(scmSec).value(), 0);
    }
}

TEST(Func_AdvApiSecHost, EphemeralCryptoApiRoundTripsUserNameAndEtw)
{
    // 1. Ephemeral kCryptVerifyContext SHA-256 (exact FIPS 180-4 vector), AES-128 encrypt/decrypt, RSA export/import, RNG
    std::uintptr_t hProv = 0U;
    ASSERT_NE(ADV::InvokeCryptAcquireContextW(&hProv, nullptr, nullptr, kProvRsaAes, kCryptVerifyContext).value(), 0);

    std::array<std::uint8_t, 32U> rng1{}, rng2{};
    EXPECT_NE(ADV::InvokeCryptGenRandom(hProv, 32U, rng1.data()).value(), 0);
    EXPECT_NE(ADV::InvokeSystemFunction036(rng2.data(), 32U).value(), 0);
    EXPECT_NE(std::memcmp(rng1.data(), rng2.data(), 32U), 0);

    std::uintptr_t hHash = 0U;
    ASSERT_NE(ADV::InvokeCryptCreateHash(hProv, kCalgSha256, 0U, 0U, &hHash).value(), 0);
    EXPECT_NE(ADV::InvokeCryptHashData(hHash, std::bit_cast<const std::uint8_t*>(static_cast<const char*>("abc")), 3U, 0U).value(), 0);
    std::array<std::uint8_t, 32U> digest{};
    std::uint32_t dLen = 32U;
    EXPECT_NE(ADV::InvokeCryptGetHashParam(hHash, kHpHashVal, digest.data(), &dLen, 0U).value(), 0);
    EXPECT_EQ(dLen, 32U);
    // SHA-256("abc") = ba 78 16 bf 8f 01 cf ea ...
    EXPECT_EQ(digest[0], 0xBAU);
    EXPECT_EQ(digest[1], 0x78U);
    EXPECT_EQ(digest[2], 0x16U);
    EXPECT_EQ(digest[3], 0xBFU);

    // Derive AES-128 key from hash -> Encrypt -> Decrypt exact round-trip!
    std::uintptr_t hAes = 0U;
    ASSERT_NE(ADV::InvokeCryptDeriveKey(hProv, kCalgAes128, hHash, 0U, &hAes).value(), 0);
    std::array<std::uint8_t, 64U> cryptoBuf{};
    std::memcpy(cryptoBuf.data(), "CBNT_CRYPTO_OK!", 15U);
    std::uint32_t dataLen = 15U;
    ASSERT_NE(ADV::InvokeCryptEncrypt(hAes, 0U, TRUE, 0U, cryptoBuf.data(), &dataLen, 64U).value(), 0);
    EXPECT_GT(dataLen, 15U);
    EXPECT_NE(std::memcmp(cryptoBuf.data(), "CBNT_CRYPTO_OK!", 15U), 0);
    ASSERT_NE(ADV::InvokeCryptDecrypt(hAes, 0U, TRUE, 0U, cryptoBuf.data(), &dataLen).value(), 0);
    EXPECT_EQ(dataLen, 15U);
    EXPECT_EQ(std::memcmp(cryptoBuf.data(), "CBNT_CRYPTO_OK!", 15U), 0);
    EXPECT_NE(ADV::InvokeCryptDestroyKey(hAes).value(), 0);
    EXPECT_NE(ADV::InvokeCryptDestroyHash(hHash).value(), 0);

    // Ephemeral RSA keypair export/import
    std::uintptr_t hRsa = 0U;
    ASSERT_NE(ADV::InvokeCryptGenKey(hProv, kAtKeyExchange, (1024U << 16U), &hRsa).value(), 0);
    std::uint32_t blobLen = 0U;
    ASSERT_NE(ADV::InvokeCryptExportKey(hRsa, 0U, kPublicKeyBlob, 0U, nullptr, &blobLen).value(), 0);
    std::vector<std::uint8_t> pubBlob(blobLen);
    ASSERT_NE(ADV::InvokeCryptExportKey(hRsa, 0U, kPublicKeyBlob, 0U, pubBlob.data(), &blobLen).value(), 0);
    std::uintptr_t hImp = 0U;
    ASSERT_NE(ADV::InvokeCryptImportKey(hProv, pubBlob.data(), blobLen, 0U, 0U, &hImp).value(), 0);
    EXPECT_NE(ADV::InvokeCryptDestroyKey(hImp).value(), 0);
    EXPECT_NE(ADV::InvokeCryptDestroyKey(hRsa).value(), 0);
    EXPECT_NE(ADV::InvokeCryptReleaseContext(hProv, 0U).value(), 0);

    // 2. GetUserName A/W + ETW EventRegister/Enabled/ActivityId/Unregister
    wchar_t unW[256]{};
    char unA[256]{};
    std::uint32_t uLenW = 256U, uLenA = 256U;
    EXPECT_NE(ADV::InvokeGetUserNameW(unW, &uLenW).value(), 0);
    EXPECT_GT(uLenW, 1U);
    EXPECT_NE(ADV::InvokeGetUserNameA(unA, &uLenA).value(), 0);
    EXPECT_GT(uLenA, 1U);

    const GUID testProv{ 0x91A2B3C4U, 0xD5E6U, 0x47F8U, { 0x9AU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x11U, 0x22U } };
    std::uint64_t regH = 0ULL;
    ASSERT_EQ(ADV::InvokeEventRegister(&testProv, nullptr, nullptr, &regH).value(), ERROR_SUCCESS);
    EXPECT_NE(regH, 0ULL);
    std::array<std::uint8_t, 16U> evDesc{};
    CbNt::Testing::ExpectValEq(ADV::InvokeEventEnabled(regH, evDesc.data()), 0ULL, "InvokeEventEnabled");
    CbNt::Testing::ExpectValEq(ADV::InvokeEventProviderEnabled(regH, 4U, 0ULL), 0ULL, "InvokeEventProviderEnabled");
    GUID actId{};
    EXPECT_EQ(ADV::InvokeEventActivityIdControl(3U /* EVENT_ACTIVITY_CTRL_CREATE_ID */, &actId).value(), ERROR_SUCCESS);
    EXPECT_EQ(ADV::InvokeEventUnregister(regH).value(), ERROR_SUCCESS);
}
