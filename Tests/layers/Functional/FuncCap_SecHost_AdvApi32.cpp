/// @file FuncCap_SecHost_AdvApi32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining sechost.dll and advapi32.dll
///        exports: Audit policy enumeration, read-only SCM/Service queries, Credential marshaling
///        & read-only enum, read-only LSA policy/SID/name lookup, local account & capability checks,
///        MD4/MD5/SHA-1 RFC test vectors, SystemFunction001/002/006/007/032/033/036/040/041,
///        SID/ACL/ACE/SD/Trustee/ExplicitAccess/Impersonation/FileSec, volatile HKCU Registry CRUD,
///        read-only EventLog & PerfCounters v2, and ETW EventWrite* / QueryAllTraces*.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/SecHostExports.h>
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

namespace SH = CbNt::Layers::SecHost;
namespace A32 = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

struct LocalLsaUnicodeString
{
    std::uint16_t length;
    std::uint16_t maximumLength;
    wchar_t* buffer;
};

struct LocalLsaObjectAttributes
{
    std::uint32_t length;
    HANDLE rootDirectory;
    LocalLsaUnicodeString* objectName;
    std::uint32_t attributes;
    void* securityDescriptor;
    void* securityQualityOfService;
};

struct LocalUString
{
    std::uint32_t length;
    std::uint32_t maximumLength;
    std::uint8_t* buffer;
};

struct LocalTrusteeA
{
    void* pMultipleTrustee;
    std::uint32_t multipleTrusteeOperation;
    std::uint32_t trusteeForm;
    std::uint32_t trusteeType;
    char* ptstrName;
};

struct LocalTrusteeW
{
    void* pMultipleTrustee;
    std::uint32_t multipleTrusteeOperation;
    std::uint32_t trusteeForm;
    std::uint32_t trusteeType;
    wchar_t* ptstrName;
};

struct LocalExplicitAccessA
{
    std::uint32_t grfAccessPermissions;
    std::uint32_t grfAccessMode;
    std::uint32_t grfInheritance;
    LocalTrusteeA trustee;
};

struct LocalExplicitAccessW
{
    std::uint32_t grfAccessPermissions;
    std::uint32_t grfAccessMode;
    std::uint32_t grfInheritance;
    LocalTrusteeW trustee;
};

struct LocalValEntA
{
    char* ve_valuename;
    std::uint32_t ve_valuelen;
    std::uintptr_t ve_valueptr;
    std::uint32_t ve_type;
};

struct LocalValEntW
{
    wchar_t* ve_valuename;
    std::uint32_t ve_valuelen;
    std::uintptr_t ve_valueptr;
    std::uint32_t ve_type;
};

struct LocalEventDescriptor
{
    std::uint16_t id;
    std::uint8_t version;
    std::uint8_t channel;
    std::uint8_t level;
    std::uint8_t opcode;
    std::uint16_t task;
    std::uint64_t keyword;
};

struct LocalEventDataDescriptor
{
    std::uint64_t ptr;
    std::uint32_t size;
    std::uint32_t reserved;
};

} // namespace

// ============================================================================
// 1. SecHost: Audit, Read-Only SCM, Cred Marshal/Enum, LSA, Local Account, Capability, Traces
// ============================================================================
TEST(Func_CapSecHost, AuditScmCredLsaAccountCapabilityAndTraces)
{
    // A. Audit policy enumeration & name resolution
    GUID* pCats = nullptr;
    std::uint32_t catCnt = 0U;
    ASSERT_NE(SH::InvokeAuditEnumerateCategories(&pCats, &catCnt).value_or(std::uint8_t{ 0 }), 0U);
    ASSERT_GT(catCnt, 0U);
    ASSERT_NE(pCats, nullptr);
    const auto* catGuids = static_cast<const GUID*>(pCats);

    wchar_t* catName = nullptr;
    ASSERT_NE(SH::InvokeAuditLookupCategoryNameW(&catGuids[0], &catName).value_or(std::uint8_t{ 0 }), 0U);
    ASSERT_NE(catName, nullptr);
    EXPECT_GT(std::wcslen(catName), 0U);
    EXPECT_TRUE(SH::InvokeAuditFree(catName).has_value());

    GUID* pSubCats = nullptr;
    std::uint32_t subCnt = 0U;
    ASSERT_NE(SH::InvokeAuditEnumerateSubCategories(&catGuids[0], 0U, &pSubCats, &subCnt).value_or(std::uint8_t{ 0 }), 0U);
    ASSERT_GT(subCnt, 0U);
    ASSERT_NE(pSubCats, nullptr);
    const auto* subGuids = static_cast<const GUID*>(pSubCats);

    wchar_t* subName = nullptr;
    ASSERT_NE(SH::InvokeAuditLookupSubCategoryNameW(&subGuids[0], &subName).value_or(std::uint8_t{ 0 }), 0U);
    ASSERT_NE(subName, nullptr);
    EXPECT_GT(std::wcslen(subName), 0U);
    EXPECT_TRUE(SH::InvokeAuditFree(subName).has_value());

    void* pPol = nullptr;
    if (SH::InvokeAuditQuerySystemPolicy(&subGuids[0], 1U, &pPol).value_or(std::uint8_t{ 0 }) != 0U && pPol != nullptr)
    {
        EXPECT_TRUE(SH::InvokeAuditFree(pPol).has_value());
    }
    EXPECT_TRUE(SH::InvokeAuditFree(pSubCats).has_value());
    EXPECT_TRUE(SH::InvokeAuditFree(pCats).has_value());

    // B. Local account lookup (A/W) for Everyone / SYSTEM
    std::array<std::uint8_t, 68> sidA{};
    std::uint32_t cbSidA = 68U;
    std::array<char, 64> domA{};
    std::uint32_t cchDomA = 64U;
    std::uint32_t snuA = 0U;
    ASSERT_NE(SH::InvokeLookupAccountNameLocalA("Everyone", sidA.data(), &cbSidA, domA.data(), &cchDomA, &snuA).value_or(0), 0);
    std::array<char, 64> backNameA{};
    std::uint32_t cchNameA = 64U;
    cchDomA = 64U;
    ASSERT_NE(SH::InvokeLookupAccountSidLocalA(sidA.data(), backNameA.data(), &cchNameA, domA.data(), &cchDomA, &snuA).value_or(0), 0);
    EXPECT_STREQ(backNameA.data(), "Everyone");

    std::array<std::uint8_t, 68> sidW{};
    std::uint32_t cbSidW = 68U;
    std::array<wchar_t, 64> domW{};
    std::uint32_t cchDomW = 64U;
    std::uint32_t snuW = 0U;
    ASSERT_NE(SH::InvokeLookupAccountNameLocalW(L"Everyone", sidW.data(), &cbSidW, domW.data(), &cchDomW, &snuW).value_or(0), 0);
    std::array<wchar_t, 64> backNameW{};
    std::uint32_t cchNameW = 64U;
    cchDomW = 64U;
    ASSERT_NE(SH::InvokeLookupAccountSidLocalW(sidW.data(), backNameW.data(), &cchNameW, domW.data(), &cchDomW, &snuW).value_or(0), 0);
    EXPECT_STREQ(backNameW.data(), L"Everyone");

    // C. CapabilityCheck / CapabilityCheckForSingleSessionSku + ConvertStringSDToSDDomainA/W
    std::uint8_t hasCap = 0xFFU;
    wchar_t capName[] = L"internetClient";
    EXPECT_GE(SH::InvokeCapabilityCheck(nullptr, capName, &hasCap).value_or(-1), 0);
    EXPECT_GE(SH::InvokeCapabilityCheckForSingleSessionSku(nullptr, capName, &hasCap).value_or(-1), 0);

    void* pSdDomA = nullptr;
    std::uint32_t cbSdDomA = 0U;
    if (SH::InvokeConvertStringSDToSDDomainA(sidA.data(), sidA.data(), "D:(A;;GA;;;WD)", 1, &pSdDomA, &cbSdDomA).value_or(0) != 0 && pSdDomA != nullptr)
    {
        EXPECT_GT(cbSdDomA, 0U);
        ::LocalFree(pSdDomA);
    }
    void* pSdDomW = nullptr;
    std::uint32_t cbSdDomW = 0U;
    wchar_t sddlW[] = L"D:(A;;GA;;;WD)";
    if (SH::InvokeConvertStringSDToSDDomainW(sidW.data(), sidW.data(), sddlW, 1, &pSdDomW, &cbSdDomW).value_or(0) != 0 && pSdDomW != nullptr)
    {
        EXPECT_GT(cbSdDomW, 0U);
        ::LocalFree(pSdDomW);
    }

    // D. Read-only SCM & Service queries via SecHost (never mutates any service!)
    SC_HANDLE hScm = SH::InvokeOpenSCManagerA(nullptr, nullptr, 0x0001U /*SC_MANAGER_CONNECT*/ | 0x0004U /*SC_MANAGER_ENUMERATE_SERVICE*/).value_or(nullptr);
    ASSERT_NE(hScm, nullptr);
    SC_HANDLE hSvc = SH::InvokeOpenServiceA(hScm, "EventLog", 0x0001U /*SERVICE_QUERY_CONFIG*/ | 0x0004U /*SERVICE_QUERY_STATUS*/ | 0x0008U /*SERVICE_ENUMERATE_DEPENDENTS*/ | READ_CONTROL).value_or(nullptr);
    if (hSvc != nullptr)
    {
        std::uint32_t needed = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeQueryServiceConfigA(hSvc, nullptr, 0U, &needed), 0ULL, "InvokeQueryServiceConfigA");
        if (needed > 0U)
        {
            std::vector<std::uint8_t> cfgBuf(needed);
            EXPECT_NE(SH::InvokeQueryServiceConfigA(hSvc, std::bit_cast<QUERY_SERVICE_CONFIGA*>(cfgBuf.data()), needed, &needed).value_or(0), 0);
        }
        needed = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeQueryServiceConfig2A(hSvc, 1U /*SERVICE_CONFIG_DESCRIPTION*/, nullptr, 0U, &needed), 0ULL, "InvokeQueryServiceConfig2A");
        if (needed > 0U)
        {
            std::vector<std::uint8_t> cfg2Buf(needed);
            EXPECT_NE(SH::InvokeQueryServiceConfig2A(hSvc, 1U, cfg2Buf.data(), needed, &needed).value_or(0), 0);
        }
        needed = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeQueryServiceObjectSecurity(hSvc, DACL_SECURITY_INFORMATION, nullptr, 0U, &needed), 0ULL, "InvokeQueryServiceObjectSecurity");
        if (needed > 0U)
        {
            std::vector<std::uint8_t> secBuf(needed);
            EXPECT_NE(SH::InvokeQueryServiceObjectSecurity(hSvc, DACL_SECURITY_INFORMATION, secBuf.data(), needed, &needed).value_or(0), 0);
        }
        std::uint32_t depNeed = 0U;
        std::uint32_t depCnt = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeEnumDependentServicesW(hSvc, 3U /*SERVICE_STATE_ALL*/, nullptr, 0U, &depNeed, &depCnt), 0ULL, "InvokeEnumDependentServicesW");
        CbNt::Testing::ExpectBoolTrue(SH::InvokeCloseServiceHandle(hSvc), "InvokeCloseServiceHandle");
    }
    std::array<wchar_t, 128> dispW{};
    std::uint32_t dispLenW = 128U;
    if (SH::InvokeGetServiceDisplayNameW(hScm, L"EventLog", dispW.data(), &dispLenW).value_or(0) != 0)
    {
        std::array<wchar_t, 128> keyW{};
        std::uint32_t keyLenW = 128U;
        EXPECT_NE(SH::InvokeGetServiceKeyNameW(hScm, dispW.data(), keyW.data(), &keyLenW).value_or(0), 0);
    }
    CbNt::Testing::ExpectBoolTrue(SH::InvokeCloseServiceHandle(hScm), "InvokeCloseServiceHandle");

    // E. Credential Manager pure marshal/unmarshal round-trip & read-only queries
    std::array<std::uint32_t, 7> maxPersists{};
    ::SetLastError(0U);
    const auto gst = SH::InvokeCredGetSessionTypes(static_cast<std::uint32_t>(maxPersists.size()), maxPersists.data());
    ASSERT_TRUE(gst.has_value());
    if (*gst == 0)
    {
        // Headless SSH/CI logon sessions have no interactive credential session (ERROR_NO_SUCH_LOGON_SESSION = 1312)
        const DWORD err = ::GetLastError();
        EXPECT_TRUE(err == ERROR_NO_SUCH_LOGON_SESSION || err == ERROR_NOT_SUPPORTED || err == ERROR_INVALID_PARAMETER);
    }
    std::uint32_t credCnt = 0U;
    void** pCreds = nullptr;
    if (SH::InvokeCredEnumerateA(nullptr, 0U, &credCnt, &pCreds).value_or(0) != 0 && pCreds != nullptr)
    {
        EXPECT_TRUE(SH::InvokeCredFree(pCreds).has_value());
    }
    credCnt = 0U;
    pCreds = nullptr;
    if (SH::InvokeCredEnumerateW(nullptr, 0U, &credCnt, &pCreds).value_or(0) != 0 && pCreds != nullptr)
    {
        EXPECT_TRUE(SH::InvokeCredFree(pCreds).has_value());
    }

    struct LocalUsernameTargetA { const char* userName; };
    struct LocalUsernameTargetW { const wchar_t* userName; };
    LocalUsernameTargetA utA{ "cbnt_user" };
    char* marshA = nullptr;
    ASSERT_NE(SH::InvokeCredMarshalCredentialA(2U /*UsernameTargetCredential*/, &utA, &marshA).value_or(0), 0);
    ASSERT_NE(marshA, nullptr);
    std::uint32_t unmTypeA = 0U;
    void* unmCredA = nullptr;
    ASSERT_NE(SH::InvokeCredUnmarshalCredentialA(marshA, &unmTypeA, &unmCredA).value_or(0), 0);
    EXPECT_EQ(unmTypeA, 2U);
    if (unmCredA != nullptr)
    {
        EXPECT_TRUE(SH::InvokeCredFree(unmCredA).has_value());
    }
    EXPECT_TRUE(SH::InvokeCredFree(marshA).has_value());

    LocalUsernameTargetW utW{ L"cbnt_user" };
    wchar_t* marshW = nullptr;
    ASSERT_NE(SH::InvokeCredMarshalCredentialW(2U, &utW, &marshW).value_or(0), 0);
    ASSERT_NE(marshW, nullptr);
    EXPECT_NE(SH::InvokeCredIsMarshaledCredentialW(marshW).value_or(0), 0);
    EXPECT_EQ(SH::InvokeCredIsMarshaledCredentialW(L"not_marshaled").value_or(1), 0);
    std::uint32_t unmTypeW = 0U;
    void* unmCredW = nullptr;
    ASSERT_NE(SH::InvokeCredUnmarshalCredentialW(marshW, &unmTypeW, &unmCredW).value_or(0), 0);
    EXPECT_EQ(unmTypeW, 2U);
    if (unmCredW != nullptr)
    {
        EXPECT_TRUE(SH::InvokeCredFree(unmCredW).has_value());
    }
    EXPECT_TRUE(SH::InvokeCredFree(marshW).has_value());

    // F. Read-only LSA policy query, SID lookup, and name lookup
    LocalLsaObjectAttributes loa{};
    loa.length = sizeof(loa);
    void* hPol = nullptr;
    ASSERT_EQ(SH::InvokeLsaOpenPolicy(nullptr, &loa, 0x00000001U /*POLICY_VIEW_LOCAL_INFORMATION*/ | 0x00000800U /*POLICY_LOOKUP_NAMES*/, &hPol).value_or(-1), 0);
    ASSERT_NE(hPol, nullptr);
    void* pAccDom = nullptr;
    if (SH::InvokeLsaQueryInformationPolicy(hPol, 5U /*PolicyAccountDomainInformation*/, &pAccDom).value_or(-1) == 0 && pAccDom != nullptr)
    {
        EXPECT_EQ(SH::InvokeLsaFreeMemory(pAccDom).value_or(-1), 0);
    }
    void* sidList[1] = { sidW.data() };
    void* refDoms = nullptr;
    void* transNames = nullptr;
    if (SH::InvokeLsaLookupSids(hPol, 1U, sidList, &refDoms, &transNames).value_or(-1) >= 0)
    {
        if (refDoms != nullptr) CbNt::Testing::ExpectValEq(SH::InvokeLsaFreeMemory(refDoms), 0, "InvokeLsaFreeMemory");
        if (transNames != nullptr) CbNt::Testing::ExpectValEq(SH::InvokeLsaFreeMemory(transNames), 0, "InvokeLsaFreeMemory");
    }
    wchar_t evName[] = L"Everyone";
    LocalLsaUnicodeString luName{ static_cast<std::uint16_t>(8U * sizeof(wchar_t)), static_cast<std::uint16_t>(9U * sizeof(wchar_t)), evName };
    refDoms = nullptr;
    void* transSids = nullptr;
    if (SH::InvokeLsaLookupNames2(hPol, 0U, 1U, &luName, &refDoms, &transSids).value_or(-1) >= 0)
    {
        if (refDoms != nullptr) CbNt::Testing::ExpectValEq(SH::InvokeLsaFreeMemory(refDoms), 0, "InvokeLsaFreeMemory");
        if (transSids != nullptr) CbNt::Testing::ExpectValEq(SH::InvokeLsaFreeMemory(transSids), 0, "InvokeLsaFreeMemory");
    }
    EXPECT_EQ(SH::InvokeLsaClose(hPol).value_or(-1), 0);

    // G. Read-only ETW queries
    std::uint32_t loggerCnt = 0U;
    CbNt::Testing::ExpectWin32Err(SH::InvokeQueryAllTracesA(nullptr, 0U, &loggerCnt), "InvokeQueryAllTracesA");
    CbNt::Testing::ExpectWin32Err(SH::InvokeQueryAllTracesW(nullptr, 0U, &loggerCnt), "InvokeQueryAllTracesW");
    GUID testProvGuid = { 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
    std::uint32_t sdSz = 0U;
    CbNt::Testing::ExpectWin32Err(SH::InvokeEventAccessQuery(&testProvGuid, nullptr, &sdSz), "InvokeEventAccessQuery");
}

// ============================================================================
// 2. AdvApi32: MD4/MD5/SHA-1 Vectors & SystemFunction001..041 Pure In-Memory Crypto
// ============================================================================
TEST(Func_CapAdvApi32, HashVectorsAndSystemFunctionCrypto)
{
    std::uint8_t abc[]{ 'a', 'b', 'c' };

    // RFC 1320 MD4("abc") = a448017aaf21d8525fc10ae87aa6729d
    CbNt::Md4Context md4{};
    ASSERT_TRUE(A32::InvokeMD4Init(&md4).has_value());
    ASSERT_TRUE(A32::InvokeMD4Update(&md4, abc, 3U).has_value());
    ASSERT_TRUE(A32::InvokeMD4Final(&md4).has_value());
    const std::array<std::uint8_t, 16> expMd4 = {
        0xA4U, 0x48U, 0x01U, 0x7AU, 0xAFU, 0x21U, 0xD8U, 0x52U,
        0x5FU, 0xC1U, 0x0AU, 0xE8U, 0x7AU, 0xA6U, 0x72U, 0x9DU
    };
    EXPECT_EQ(std::memcmp(md4.digest, expMd4.data(), 16U), 0);

    // RFC 1321 MD5("abc") = 900150983cd24fb0d6963f7d28e17f72
    CbNt::Md5Context md5{};
    ASSERT_TRUE(A32::InvokeMD5Init(&md5).has_value());
    ASSERT_TRUE(A32::InvokeMD5Update(&md5, abc, 3U).has_value());
    ASSERT_TRUE(A32::InvokeMD5Final(&md5).has_value());
    const std::array<std::uint8_t, 16> expMd5 = {
        0x90U, 0x01U, 0x50U, 0x98U, 0x3CU, 0xD2U, 0x4FU, 0xB0U,
        0xD6U, 0x96U, 0x3FU, 0x7DU, 0x28U, 0xE1U, 0x7FU, 0x72U
    };
    EXPECT_EQ(std::memcmp(md5.digest, expMd5.data(), 16U), 0);

    // FIPS 180-4 SHA-1("abc") = a9993e364706816aba3e25717850c26c9cd0d89d
    CbNt::Sha1Context sha{};
    ASSERT_TRUE(A32::InvokeA_SHAInit(&sha).has_value());
    ASSERT_TRUE(A32::InvokeA_SHAUpdate(&sha, abc, 3U).has_value());
    std::array<std::uint8_t, 20> shaOut{};
    ASSERT_TRUE(A32::InvokeA_SHAFinal(&sha, shaOut.data()).has_value());
    const std::array<std::uint8_t, 20> expSha1 = {
        0xA9U, 0x99U, 0x3EU, 0x36U, 0x47U, 0x06U, 0x81U, 0x6AU, 0xBAU, 0x3EU,
        0x25U, 0x71U, 0x78U, 0x50U, 0xC2U, 0x6CU, 0x9CU, 0xD0U, 0xD8U, 0x9DU
    };
    EXPECT_EQ(std::memcmp(shaOut.data(), expSha1.data(), 20U), 0);

    // SystemFunction001 / SystemFunction002 (DES-ECB 8-byte block encrypt + decrypt round-trip)
    std::array<std::uint8_t, 8> desPlain = { 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U };
    std::array<std::uint8_t, 7> desKey = { 0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xABU, 0xCDU };
    std::array<std::uint8_t, 8> desCipher{};
    std::array<std::uint8_t, 8> desBack{};
    ASSERT_EQ(A32::InvokeSystemFunction001(desPlain.data(), desKey.data(), desCipher.data()).value_or(1U), 0U);
    EXPECT_NE(desCipher, desPlain);
    ASSERT_EQ(A32::InvokeSystemFunction002(std::bit_cast<std::uint32_t*>(desCipher.data()), desKey.data(), std::bit_cast<std::uint32_t*>(desBack.data())).value_or(-1), 0);
    EXPECT_EQ(desBack, desPlain);

    // SystemFunction006 (LM OWF) & SystemFunction007 (NT OWF = MD4(UTF-16LE))
    std::array<std::uint8_t, 16> lmInput = { 'A', 'B', 'C', 0 };
    std::array<std::uint8_t, 16> lmHash{};
    ASSERT_EQ(A32::InvokeSystemFunction006(lmInput.data(), lmHash.data()).value_or(-1), 0);
    std::uint8_t lmOr = 0U;
    for (const auto b : lmHash) lmOr |= b;
    EXPECT_NE(lmOr, 0U);

    wchar_t ntPass[] = L"cbnt";
    LocalLsaUnicodeString ntStr{ static_cast<std::uint16_t>(4U * sizeof(wchar_t)), static_cast<std::uint16_t>(5U * sizeof(wchar_t)), ntPass };
    std::array<std::uint8_t, 16> ntHash{};
    ASSERT_EQ(A32::InvokeSystemFunction007(std::bit_cast<std::uint16_t*>(&ntStr), ntHash.data()).value_or(-1), 0);
    std::uint8_t ntOr = 0U;
    for (const auto b : ntHash) ntOr |= b;
    EXPECT_NE(ntOr, 0U);

    // SystemFunction032 / SystemFunction033 (RC4 encrypt + decrypt round-trip)
    std::array<std::uint8_t, 16> rc4Orig = { 'C','B','N','T','-','R','C','4','-','T','E','S','T','1','2','3' };
    std::array<std::uint8_t, 16> rc4Buf = rc4Orig;
    std::array<std::uint8_t, 8> rc4KeyBytes = { 0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE };
    LocalUString rc4Data{ 16U, 16U, rc4Buf.data() };
    LocalUString rc4Key{ 8U, 8U, rc4KeyBytes.data() };
    ASSERT_EQ(A32::InvokeSystemFunction032(&rc4Data, &rc4Key).value_or(-1), 0);
    EXPECT_NE(rc4Buf, rc4Orig);
    ASSERT_EQ(A32::InvokeSystemFunction033(&rc4Data, &rc4Key).value_or(-1), 0);
    EXPECT_EQ(rc4Buf, rc4Orig);

    // SystemFunction036 (RtlGenRandom)
    std::array<std::uint8_t, 32> rnd{};
    ASSERT_NE(A32::InvokeSystemFunction036(rnd.data(), 32U).value_or(std::uint8_t{ 0 }), 0U);
    std::uint8_t rndOr = 0U;
    for (const auto b : rnd) rndOr |= b;
    EXPECT_NE(rndOr, 0U);

    // SystemFunction040 / SystemFunction041 (RtlEncryptMemory / RtlDecryptMemory, 16-byte aligned)
    std::array<std::uint8_t, 16> memOrig = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    std::array<std::uint8_t, 16> memBuf = memOrig;
    ASSERT_EQ(A32::InvokeSystemFunction040(memBuf.data(), 16U, 0U /*RTL_ENCRYPT_OPTION_SAME_PROCESS*/).value_or(-1), 0);
    EXPECT_NE(memBuf, memOrig);
    ASSERT_EQ(A32::InvokeSystemFunction041(memBuf.data(), 16U, 0U).value_or(-1), 0);
    EXPECT_EQ(memBuf, memOrig);
}

// ============================================================================
// 3. AdvApi32: SID, ACL, ACE, SD, Trustee, ExplicitAccess, Impersonation & FileSec
// ============================================================================
TEST(Func_CapAdvApi32, SidAclSecurityDescriptorTrusteeImpersonationAndFileSec)
{
    // A. SID construction & inspection
    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    std::array<std::uint8_t, 32> worldSid{};
    ASSERT_NE(A32::InvokeInitializeSid(worldSid.data(), &worldAuth, 1U).value_or(0), 0);
    const auto rSub0 = A32::InvokeGetSidSubAuthority(worldSid.data(), 0U);
    CbNt::Testing::ExpectPtrNonNull(rSub0, "GetSidSubAuthority[world]");
    auto* sub0 = static_cast<std::uint32_t*>(rSub0.value_or(nullptr));
    ASSERT_NE(sub0, nullptr);
    *sub0 = 0U; // S-1-1-0 Everyone
    const auto rAuthOut = A32::InvokeGetSidIdentifierAuthority(worldSid.data());
    CbNt::Testing::ExpectPtrNonNull(rAuthOut, "GetSidIdentifierAuthority[world]");
    const auto* authOut = static_cast<const SID_IDENTIFIER_AUTHORITY*>(rAuthOut.value_or(nullptr));
    ASSERT_NE(authOut, nullptr);
    EXPECT_EQ(authOut->Value[5], 1U);
    EXPECT_NE(A32::InvokeEqualPrefixSid(worldSid.data(), worldSid.data()).value_or(0), 0);
    EXPECT_NE(A32::InvokeIsWellKnownSid(worldSid.data(), 1U /*WinWorldSid*/).value_or(0), 0);

    // LUID & Access mask checks
    LUID luid1{};
    LUID luid2{};
    ASSERT_NE(A32::InvokeAllocateLocallyUniqueId(&luid1).value_or(0), 0);
    ASSERT_NE(A32::InvokeAllocateLocallyUniqueId(&luid2).value_or(0), 0);
    EXPECT_TRUE(luid1.LowPart != luid2.LowPart || luid1.HighPart != luid2.HighPart);
    EXPECT_NE(A32::InvokeAreAllAccessesGranted(0x00000007U, 0x00000003U).value_or(0), 0);
    EXPECT_EQ(A32::InvokeAreAllAccessesGranted(0x00000001U, 0x00000003U).value_or(1), 0);
    EXPECT_NE(A32::InvokeAreAnyAccessesGranted(0x00000001U, 0x00000003U).value_or(0), 0);

    // B. ACL / ACE manipulation (AddAccessDeniedAce / Ex / AddAce / FindFirstFreeAce / DeleteAce / SACL / Mandatory)
    alignas(8) std::array<std::uint8_t, 512> daclBuf{};
    PACL pDacl = std::bit_cast<PACL>(daclBuf.data());
    ASSERT_NE(A32::InvokeInitializeAcl(pDacl, 512U, ACL_REVISION).value_or(0), 0);
    EXPECT_NE(A32::InvokeAddAccessDeniedAce(pDacl, ACL_REVISION, FILE_WRITE_DATA, worldSid.data()).value_or(0), 0);
    EXPECT_NE(A32::InvokeAddAccessDeniedAceEx(pDacl, ACL_REVISION, 0U, FILE_DELETE_CHILD, worldSid.data()).value_or(0), 0);
    void* pFirstFree = nullptr;
    EXPECT_NE(A32::InvokeFindFirstFreeAce(pDacl, &pFirstFree).value_or(0), 0);
    EXPECT_NE(pFirstFree, nullptr);
    void* pAce0 = nullptr;
    ASSERT_NE(A32::InvokeGetAce(pDacl, 0U, &pAce0).value_or(0), 0);
    ASSERT_NE(pAce0, nullptr);
    const auto* aceHdr = static_cast<const ACE_HEADER*>(pAce0);
    EXPECT_NE(A32::InvokeAddAce(pDacl, ACL_REVISION, 0xFFFFFFFFU, pAce0, aceHdr->AceSize).value_or(0), 0);
    EXPECT_NE(A32::InvokeDeleteAce(pDacl, 0U).value_or(0), 0);

    alignas(8) std::array<std::uint8_t, 256> saclBuf{};
    PACL pSacl = std::bit_cast<PACL>(saclBuf.data());
    ASSERT_NE(A32::InvokeInitializeAcl(pSacl, 256U, ACL_REVISION).value_or(0), 0);
    EXPECT_NE(A32::InvokeAddAuditAccessAce(pSacl, ACL_REVISION, FILE_READ_DATA, worldSid.data(), 1, 0).value_or(0), 0);
    SID_IDENTIFIER_AUTHORITY mlAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
    std::array<std::uint8_t, 32> mlSid{};
    ASSERT_NE(A32::InvokeInitializeSid(mlSid.data(), &mlAuth, 1U).value_or(0), 0);
    const auto rMlSub0 = A32::InvokeGetSidSubAuthority(mlSid.data(), 0U);
    CbNt::Testing::ExpectPtrNonNull(rMlSub0, "GetSidSubAuthority[ml]");
    ASSERT_NE(rMlSub0.value_or(nullptr), nullptr);
    *static_cast<std::uint32_t*>(*rMlSub0) = SECURITY_MANDATORY_MEDIUM_RID;
    EXPECT_NE(A32::InvokeAddMandatoryAce(pSacl, ACL_REVISION, 0U, 1U /*SYSTEM_MANDATORY_LABEL_NO_WRITE_UP*/, mlSid.data()).value_or(0), 0);

    // C. Security Descriptor full property set/get + self-relative validation + MakeAbsoluteSD2
    alignas(8) std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> sdBuf{};
    ASSERT_NE(A32::InvokeInitializeSecurityDescriptor(sdBuf.data(), SECURITY_DESCRIPTOR_REVISION).value_or(0), 0);
    EXPECT_NE(A32::InvokeSetSecurityDescriptorOwner(sdBuf.data(), worldSid.data(), 0).value_or(0), 0);
    EXPECT_NE(A32::InvokeSetSecurityDescriptorGroup(sdBuf.data(), worldSid.data(), 0).value_or(0), 0);
    EXPECT_NE(A32::InvokeSetSecurityDescriptorSacl(sdBuf.data(), 1, pSacl, 0).value_or(0), 0);
    EXPECT_NE(A32::InvokeSetSecurityDescriptorDacl(sdBuf.data(), 1, pDacl, 0).value_or(0), 0);
    EXPECT_NE(A32::InvokeSetSecurityDescriptorControl(sdBuf.data(), SE_DACL_PROTECTED, SE_DACL_PROTECTED).value_or(0), 0);
    std::uint8_t rmSet = 0x15U;
    EXPECT_EQ(A32::InvokeSetSecurityDescriptorRMControl(sdBuf.data(), &rmSet).value_or(1U), 0U);

    void* gotOwner = nullptr;
    std::int32_t ownerDef = -1;
    EXPECT_NE(A32::InvokeGetSecurityDescriptorOwner(sdBuf.data(), &gotOwner, &ownerDef).value_or(0), 0);
    EXPECT_EQ(gotOwner, worldSid.data());
    void* gotGroup = nullptr;
    std::int32_t grpDef = -1;
    EXPECT_NE(A32::InvokeGetSecurityDescriptorGroup(sdBuf.data(), &gotGroup, &grpDef).value_or(0), 0);
    EXPECT_EQ(gotGroup, worldSid.data());
    std::int32_t saclPres = 0;
    ACL* gotSacl = nullptr;
    std::int32_t saclDef = 0;
    EXPECT_NE(A32::InvokeGetSecurityDescriptorSacl(sdBuf.data(), &saclPres, &gotSacl, &saclDef).value_or(0), 0);
    EXPECT_NE(saclPres, 0);
    std::uint16_t sdCtrl = 0U;
    std::uint32_t sdRev = 0U;
    EXPECT_NE(A32::InvokeGetSecurityDescriptorControl(sdBuf.data(), &sdCtrl, &sdRev).value_or(0), 0);
    EXPECT_NE(sdCtrl & SE_DACL_PROTECTED, 0U);
    std::uint8_t rmGot = 0U;
    EXPECT_EQ(A32::InvokeGetSecurityDescriptorRMControl(sdBuf.data(), &rmGot).value_or(1U), 0U);
    EXPECT_EQ(rmGot, 0x15U);

    std::uint32_t relSz = 0U;
    CbNt::Testing::ExpectValEq(A32::InvokeMakeSelfRelativeSD(sdBuf.data(), nullptr, &relSz), 0ULL, "InvokeMakeSelfRelativeSD");
    ASSERT_GT(relSz, 0U);
    std::vector<std::uint8_t> relSd(relSz + 64U);
    ASSERT_NE(A32::InvokeMakeSelfRelativeSD(sdBuf.data(), relSd.data(), &relSz).value_or(0), 0);
    EXPECT_NE(A32::InvokeIsValidRelativeSecurityDescriptor(relSd.data(), relSz, OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION).value_or(0), 0);
    std::uint32_t abs2Sz = static_cast<std::uint32_t>(relSd.size());
    EXPECT_NE(A32::InvokeMakeAbsoluteSD2(relSd.data(), &abs2Sz).value_or(0), 0);

    // D. Trustees, ExplicitAccess, SetEntriesInAcl, GetExplicitEntriesFromAcl, GetEffectiveRightsFromAcl (A/W)
    char evA[] = "EVERYONE";
    LocalTrusteeA trA{};
    EXPECT_TRUE(A32::InvokeBuildTrusteeWithNameA(&trA, evA).has_value());
    EXPECT_EQ(A32::InvokeGetTrusteeFormA(&trA).value_or(99U), 1U /*TRUSTEE_IS_NAME*/);
    const char* gotTrA = A32::InvokeGetTrusteeNameA(&trA).value_or(nullptr);
    ASSERT_NE(gotTrA, nullptr);
    EXPECT_STREQ(gotTrA, "EVERYONE");
    EXPECT_EQ(A32::InvokeGetTrusteeTypeA(&trA).value_or(99U), 0U /*TRUSTEE_IS_UNKNOWN*/);
    LocalTrusteeA trSidA{};
    EXPECT_TRUE(A32::InvokeBuildTrusteeWithSidA(&trSidA, worldSid.data()).has_value());
    EXPECT_EQ(A32::InvokeGetTrusteeFormA(&trSidA).value_or(99U), 0U /*TRUSTEE_IS_SID*/);

    wchar_t evW[] = L"EVERYONE";
    LocalTrusteeW trW{};
    EXPECT_TRUE(A32::InvokeBuildTrusteeWithNameW(&trW, evW).has_value());
    EXPECT_EQ(A32::InvokeGetTrusteeFormW(&trW).value_or(99U), 1U);
    const wchar_t* gotTrW = A32::InvokeGetTrusteeNameW(&trW).value_or(nullptr);
    ASSERT_NE(gotTrW, nullptr);
    EXPECT_STREQ(gotTrW, L"EVERYONE");
    EXPECT_EQ(A32::InvokeGetTrusteeTypeW(&trW).value_or(99U), 0U);
    LocalTrusteeW trSidW{};
    EXPECT_TRUE(A32::InvokeBuildTrusteeWithSidW(&trSidW, worldSid.data()).has_value());
    EXPECT_EQ(A32::InvokeGetTrusteeFormW(&trSidW).value_or(99U), 0U);

    LocalExplicitAccessA eaA{};
    EXPECT_TRUE(A32::InvokeBuildExplicitAccessWithNameA(&eaA, evA, GENERIC_READ, 1U /*GRANT_ACCESS*/, 0U).has_value());
    ACL* newAclA = nullptr;
    ASSERT_EQ(A32::InvokeSetEntriesInAclA(1U, &eaA, nullptr, &newAclA).value_or(1U), 0U);
    ASSERT_NE(newAclA, nullptr);
    std::uint32_t expCntA = 0U;
    void* expListA = nullptr;
    ASSERT_EQ(A32::InvokeGetExplicitEntriesFromAclA(newAclA, &expCntA, &expListA).value_or(1U), 0U);
    EXPECT_EQ(expCntA, 1U);
    if (expListA != nullptr) ::LocalFree(expListA);
    std::uint32_t effRightsA = 0U;
    CbNt::Testing::ExpectValEq(A32::InvokeGetEffectiveRightsFromAclA(static_cast<PACL>(newAclA), &trSidA, &effRightsA), 0ULL, "InvokeGetEffectiveRightsFromAclA");
    ::LocalFree(newAclA);

    LocalExplicitAccessW eaW{};
    EXPECT_TRUE(A32::InvokeBuildExplicitAccessWithNameW(&eaW, evW, GENERIC_READ, 1U, 0U).has_value());
    ACL* newAclW = nullptr;
    ASSERT_EQ(A32::InvokeSetEntriesInAclW(1U, &eaW, nullptr, &newAclW).value_or(1U), 0U);
    ASSERT_NE(newAclW, nullptr);
    std::uint32_t expCntW = 0U;
    void* expListW = nullptr;
    ASSERT_EQ(A32::InvokeGetExplicitEntriesFromAclW(static_cast<PACL>(newAclW), &expCntW, &expListW).value_or(1U), 0U);
    EXPECT_EQ(expCntW, 1U);
    if (expListW != nullptr) ::LocalFree(expListW);
    std::uint32_t effRightsW = 0U;
    CbNt::Testing::ExpectValEq(A32::InvokeGetEffectiveRightsFromAclW(static_cast<PACL>(newAclW), &trSidW, &effRightsW), 0ULL, "InvokeGetEffectiveRightsFromAclW");
    ::LocalFree(newAclW);

    // E. LookupAccountName/Sid A/W + LookupPrivilege*A
    std::array<std::uint8_t, 68> lSid{};
    std::uint32_t cbLSid = 68U;
    std::array<char, 64> lDomA{};
    std::uint32_t cchLDomA = 64U;
    std::uint32_t snu = 0U;
    ASSERT_NE(A32::InvokeLookupAccountNameA(nullptr, "Everyone", lSid.data(), &cbLSid, lDomA.data(), &cchLDomA, &snu).value_or(0), 0);
    std::array<char, 64> lNameA{};
    std::uint32_t cchLNameA = 64U;
    cchLDomA = 64U;
    ASSERT_NE(A32::InvokeLookupAccountSidA(nullptr, lSid.data(), lNameA.data(), &cchLNameA, lDomA.data(), &cchLDomA, &snu).value_or(0), 0);
    EXPECT_STREQ(lNameA.data(), "Everyone");

    cbLSid = 68U;
    std::array<wchar_t, 64> lDomW{};
    std::uint32_t cchLDomW = 64U;
    ASSERT_NE(A32::InvokeLookupAccountNameW(nullptr, L"Everyone", lSid.data(), &cbLSid, lDomW.data(), &cchLDomW, &snu).value_or(0), 0);
    std::array<wchar_t, 64> lNameW{};
    std::uint32_t cchLNameW = 64U;
    cchLDomW = 64U;
    ASSERT_NE(A32::InvokeLookupAccountSidW(nullptr, lSid.data(), lNameW.data(), &cchLNameW, lDomW.data(), &cchLDomW, &snu).value_or(0), 0);
    EXPECT_STREQ(lNameW.data(), L"Everyone");

    LUID privLuid{};
    ASSERT_NE(A32::InvokeLookupPrivilegeValueA(nullptr, "SeChangeNotifyPrivilege", &privLuid).value_or(0), 0);
    std::array<char, 64> privNameA{};
    std::uint32_t cchPrivA = 64U;
    ASSERT_NE(A32::InvokeLookupPrivilegeNameA(nullptr, &privLuid, privNameA.data(), &cchPrivA).value_or(0), 0);
    EXPECT_STREQ(privNameA.data(), "SeChangeNotifyPrivilege");
    std::array<char, 128> privDispA{};
    std::uint32_t cchPrivDispA = 128U;
    std::uint32_t langId = 0U;
    EXPECT_NE(A32::InvokeLookupPrivilegeDisplayNameA(nullptr, "SeChangeNotifyPrivilege", privDispA.data(), &cchPrivDispA, &langId).value_or(0), 0);

    // F. ImpersonateSelf -> OpenThreadToken -> PrivilegeCheck -> RevertToSelf
    ASSERT_NE(A32::InvokeImpersonateSelf(2U /*SecurityImpersonation*/).value_or(0), 0);
    HANDLE hThreadTok = nullptr;
    const auto ott = A32::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY, 1, &hThreadTok).value_or(0);
    EXPECT_NE(ott, 0);
    if (ott != 0 && hThreadTok != nullptr)
    {
        PRIVILEGE_SET ps{};
        ps.PrivilegeCount = 1U;
        ps.Control = PRIVILEGE_SET_ALL_NECESSARY;
        ps.Privilege[0].Luid = privLuid;
        ps.Privilege[0].Attributes = 0U;
        std::int32_t hasPriv = 0;
        EXPECT_NE(A32::InvokePrivilegeCheck(hThreadTok, &ps, &hasPriv).value_or(0), 0);
        ::CloseHandle(hThreadTok);
    }
    EXPECT_NE(A32::InvokeRevertToSelf().value_or(0), 0);

    // G. GetNamedSecurityInfoA/W + GetSecurityInfo on temp file
    Fix::ScopedTempDir td(L"cbnt_a32_sec");
    ASSERT_TRUE(td.Valid());
    Fix::ScopedTempFile tf(td, L"sec_probe.txt", "sec");
    ASSERT_TRUE(tf.Valid());
    const std::wstring fPathW = tf.Path();
    std::string fPathA(fPathW.size(), '\0');
    for (std::size_t i = 0U; i < fPathW.size(); ++i) fPathA[i] = static_cast<char>(fPathW[i]);

    void* fSd1 = nullptr;
    EXPECT_EQ(A32::InvokeGetNamedSecurityInfoA(fPathA.c_str(), 1U /*SE_FILE_OBJECT*/, OWNER_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, &fSd1).value_or(1U), 0U);
    if (fSd1 != nullptr) ::LocalFree(fSd1);
    void* fSd2 = nullptr;
    EXPECT_EQ(A32::InvokeGetNamedSecurityInfoW(fPathW.c_str(), 1U, OWNER_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, &fSd2).value_or(1U), 0U);
    if (fSd2 != nullptr) ::LocalFree(fSd2);
    auto fHnd = tf.OpenRead();
    ASSERT_TRUE(fHnd.Valid());
    void* fSd3 = nullptr;
    EXPECT_EQ(A32::InvokeGetSecurityInfo(fHnd.Get(), 1U, OWNER_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, &fSd3).value_or(1U), 0U);
    if (fSd3 != nullptr) ::LocalFree(fSd3);
}

// ============================================================================
// 4. AdvApi32: Volatile HKCU Registry, EventLog, PerfV2, ETW, SCM/LSA/Cred Parity
// ============================================================================
TEST(Func_CapAdvApi32, VolatileRegistryEventLogPerfEtwAndForwarderParity)
{
    // A. Temporary HKCU Registry full CRUD (non-volatile root auto-deleted in RAII destructor so legacy RegCreateKeyA/W succeed without ERROR_CHILD_MUST_BE_VOLATILE)
    struct ScopedTempHkcuKey
    {
        std::wstring subPath;
        HKEY hKey{ nullptr };
        ScopedTempHkcuKey()
        {
            subPath = L"Software\\CBNT_CapReg_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(::GetTickCount64());
            static_cast<void>(::RegCreateKeyExW(HKEY_CURRENT_USER, subPath.c_str(), 0U, nullptr, 0U, KEY_ALL_ACCESS, nullptr, &hKey, nullptr));
        }
        ~ScopedTempHkcuKey() noexcept
        {
            if (hKey != nullptr)
            {
                ::RegCloseKey(hKey);
            }
            if (!subPath.empty())
            {
                static_cast<void>(::RegDeleteTreeW(HKEY_CURRENT_USER, subPath.c_str()));
            }
        }
        [[nodiscard]] HKEY Get() const noexcept { return hKey; }
        [[nodiscard]] bool Valid() const noexcept { return hKey != nullptr; }
    };
    ScopedTempHkcuKey root;
    ASSERT_TRUE(root.Valid());

    HKEY hkSubA = nullptr;
    ASSERT_EQ(A32::InvokeRegCreateKeyA(root.Get(), "SubA", &hkSubA).value_or(1), 0);
    ASSERT_NE(hkSubA, nullptr);
    EXPECT_EQ(A32::InvokeRegSetValueA(hkSubA, nullptr, REG_SZ, "valA", 5U).value_or(1), 0);
    std::array<char, 32> qValA{};
    std::int32_t qLenA = 32;
    EXPECT_EQ(A32::InvokeRegQueryValueA(hkSubA, nullptr, qValA.data(), &qLenA).value_or(1), 0);
    EXPECT_STREQ(qValA.data(), "valA");
    const char* kOne = "one";
    const char* kTwo = "two";
    EXPECT_EQ(A32::InvokeRegSetValueExA(hkSubA, "k1", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(kOne), 4U).value_or(1), 0);
    EXPECT_EQ(A32::InvokeRegSetValueExA(hkSubA, "k2", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(kTwo), 4U).value_or(1), 0);

    // RegQueryInfoKeyA, RegEnumKeyA, RegEnumValueA, RegQueryMultipleValuesA
    std::uint32_t cSub = 0U;
    std::uint32_t cVal = 0U;
    EXPECT_EQ(A32::InvokeRegQueryInfoKeyA(hkSubA, nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, &cVal, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_GE(cVal, 2U);

    std::array<char, 64> ekA{};
    EXPECT_EQ(A32::InvokeRegEnumKeyA(root.Get(), 0U, ekA.data(), 64U).value_or(1), 0);
    std::array<char, 64> evNameA{};
    std::uint32_t evNameLen = 64U;
    EXPECT_EQ(A32::InvokeRegEnumValueA(hkSubA, 0U, evNameA.data(), &evNameLen, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);

    char mv1[] = "k1";
    char mv2[] = "k2";
    std::array<LocalValEntA, 2> veA{};
    veA[0].ve_valuename = mv1;
    veA[1].ve_valuename = mv2;
    std::array<char, 128> mvBufA{};
    std::uint32_t mvSzA = 128U;
    EXPECT_EQ(A32::InvokeRegQueryMultipleValuesA(hkSubA, veA.data(), 2U, mvBufA.data(), &mvSzA).value_or(1), 0);

    // RegOpenKeyA + RegCopyTreeA + RegGetKeySecurity + RegSetKeySecurity + RegFlushKey + RegNotifyChangeKeyValue
    HKEY hkOpenA = nullptr;
    ASSERT_EQ(A32::InvokeRegOpenKeyA(root.Get(), "SubA", &hkOpenA).value_or(1), 0);
    ASSERT_NE(hkOpenA, nullptr);
    HKEY hkCopyA = nullptr;
    ASSERT_EQ(A32::InvokeRegCreateKeyA(root.Get(), "CopyA", &hkCopyA).value_or(1), 0);
    EXPECT_EQ(A32::InvokeRegCopyTreeA(root.Get(), "SubA", hkCopyA).value_or(1), 0);

    std::uint32_t ksdSz = 0U;
    CbNt::Testing::ExpectWin32Err(A32::InvokeRegGetKeySecurity(hkCopyA, DACL_SECURITY_INFORMATION, nullptr, &ksdSz), "InvokeRegGetKeySecurity");
    if (ksdSz > 0U)
    {
        std::vector<std::uint8_t> ksd(ksdSz);
        if (A32::InvokeRegGetKeySecurity(hkCopyA, DACL_SECURITY_INFORMATION, ksd.data(), &ksdSz).value_or(1) == 0)
        {
            EXPECT_EQ(A32::InvokeRegSetKeySecurity(hkCopyA, DACL_SECURITY_INFORMATION, ksd.data()).value_or(1), 0);
        }
    }
    EXPECT_EQ(A32::InvokeRegFlushKey(hkCopyA).value_or(1), 0);
    HANDLE hRegEvt = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ASSERT_NE(hRegEvt, nullptr);
    EXPECT_EQ(A32::InvokeRegNotifyChangeKeyValue(hkCopyA, 0, REG_NOTIFY_CHANGE_LAST_SET, hRegEvt, 1).value_or(1), 0);
    ::CloseHandle(hRegEvt);

    CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hkOpenA), 0ULL, "InvokeRegCloseKey");
    CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hkSubA), 0ULL, "InvokeRegCloseKey");
    CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hkCopyA), 0ULL, "InvokeRegCloseKey");
    EXPECT_EQ(A32::InvokeRegDeleteTreeA(root.Get(), "CopyA").value_or(1), 0);
    EXPECT_EQ(A32::InvokeRegDeleteKeyExA(root.Get(), "SubA", 0U, 0U).value_or(1), 0);

    // Wide RegCreateKeyW / RegOpenKeyW / RegSetValueW / RegQueryValueW / RegEnumKeyW / RegQueryMultipleValuesW / RegDeleteKeyA
    HKEY hkSubW = nullptr;
    ASSERT_EQ(A32::InvokeRegCreateKeyW(root.Get(), L"SubW", &hkSubW).value_or(1), 0);
    EXPECT_EQ(A32::InvokeRegSetValueW(hkSubW, nullptr, REG_SZ, L"valW", 10U).value_or(1), 0);
    std::array<wchar_t, 32> qValW{};
    std::int32_t qLenW = 64;
    EXPECT_EQ(A32::InvokeRegQueryValueW(hkSubW, nullptr, qValW.data(), &qLenW).value_or(1), 0);
    EXPECT_STREQ(qValW.data(), L"valW");
    std::array<wchar_t, 64> ekW{};
    EXPECT_EQ(A32::InvokeRegEnumKeyW(root.Get(), 0U, ekW.data(), 64U).value_or(1), 0);
    HKEY hkOpenW = nullptr;
    ASSERT_EQ(A32::InvokeRegOpenKeyW(root.Get(), L"SubW", &hkOpenW).value_or(1), 0);
    wchar_t emptyValW[] = L"";
    LocalValEntW veW{};
    veW.ve_valuename = emptyValW;
    std::array<wchar_t, 64> mvBufW{};
    std::uint32_t mvSzW = 128U;
    EXPECT_EQ(A32::InvokeRegQueryMultipleValuesW(hkOpenW, &veW, 1U, mvBufW.data(), &mvSzW).value_or(1), 0);
    CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hkOpenW), 0ULL, "InvokeRegCloseKey");
    CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hkSubW), 0ULL, "InvokeRegCloseKey");
    EXPECT_EQ(A32::InvokeRegDeleteKeyA(root.Get(), "SubW").value_or(1), 0);

    // Local RegConnectRegistryA / W (nullptr = local HKCU, read-only open + close)
    HKEY hConnA = nullptr;
    if (A32::InvokeRegConnectRegistryA(nullptr, HKEY_CURRENT_USER, &hConnA).value_or(1) == 0 && hConnA != nullptr)
    {
        CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hConnA), 0ULL, "InvokeRegCloseKey");
    }
    HKEY hConnW = nullptr;
    if (A32::InvokeRegConnectRegistryW(nullptr, HKEY_CURRENT_USER, &hConnW).value_or(1) == 0 && hConnW != nullptr)
    {
        CbNt::Testing::ExpectValEq(A32::InvokeRegCloseKey(hConnW), 0ULL, "InvokeRegCloseKey");
    }

    // B. Read-only EventLog queries on "Application"
    if (HANDLE hEvA = A32::InvokeOpenEventLogA(nullptr, "Application").value_or(nullptr); hEvA != nullptr)
    {
        std::uint32_t numRecs = 0U;
        std::uint32_t oldest = 0U;
        EXPECT_NE(A32::InvokeGetNumberOfEventLogRecords(hEvA, &numRecs).value_or(0), 0);
        EXPECT_NE(A32::InvokeGetOldestEventLogRecord(hEvA, &oldest).value_or(0), 0);
        std::array<std::uint8_t, 4096> evBuf{};
        std::uint32_t bytesRead = 0U;
        std::uint32_t minNeed = 0U;
        CbNt::Testing::ExpectBoolTrue(A32::InvokeReadEventLogA(hEvA, 0x0001U /*SEQUENTIAL*/ | 0x0008U /*BACKWARDS*/, 0U, evBuf.data(), 4096U, &bytesRead, &minNeed), "InvokeReadEventLogA");
        EXPECT_NE(A32::InvokeCloseEventLog(hEvA).value_or(0), 0);
    }
    if (HANDLE hEvW = A32::InvokeOpenEventLogW(nullptr, L"Application").value_or(nullptr); hEvW != nullptr)
    {
        std::array<std::uint8_t, 4096> evBuf{};
        std::uint32_t bytesRead = 0U;
        std::uint32_t minNeed = 0U;
        CbNt::Testing::ExpectBoolTrue(A32::InvokeReadEventLogW(hEvW, 0x0001U | 0x0008U, 0U, evBuf.data(), 4096U, &bytesRead, &minNeed), "InvokeReadEventLogW");
        EXPECT_NE(A32::InvokeCloseEventLog(hEvW).value_or(0), 0);
    }

    // C. Read-only Performance Counters v2 (PerfEnumerateCounterSet + PerfOpenQueryHandle + PerfCloseQueryHandle)
    std::uint32_t csCnt = 0U;
    CbNt::Testing::ExpectWin32Err(A32::InvokePerfEnumerateCounterSet(nullptr, nullptr, 0U, &csCnt), "InvokePerfEnumerateCounterSet");
    EXPECT_GT(csCnt, 0U);
    HANDLE hPerfQ = nullptr;
    ASSERT_EQ(A32::InvokePerfOpenQueryHandle(nullptr, &hPerfQ).value_or(1U), 0U);
    ASSERT_NE(hPerfQ, nullptr);
    EXPECT_EQ(A32::InvokePerfCloseQueryHandle(hPerfQ).value_or(1U), 0U);

    // D. ETW provider EventRegister -> EventWriteString / EventWriteTransfer / EventWriteEx / EventSetInformation / EventAccessQuery -> EventUnregister
    GUID etwProv = { 0xA1B2C3D4U, 0xE5F6U, 0x4789U, { 0x8AU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x11U, 0x22U } };
    std::uint64_t regHnd = 0ULL;
    ASSERT_EQ(A32::InvokeEventRegister(&etwProv, nullptr, nullptr, &regHnd).value_or(1U), 0U);
    ASSERT_NE(regHnd, 0ULL);
    CbNt::Testing::ExpectValEq(A32::InvokeEventWriteString(regHnd, 4U /*INFO*/, 0ULL, L"cbnt_etw_probe"), 0ULL, "InvokeEventWriteString");
    LocalEventDescriptor ed{};
    ed.id = 1U;
    ed.level = 4U;
    std::uint32_t payload = 42U;
    LocalEventDataDescriptor edd{ static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(&payload)), sizeof(payload), 0U };
    CbNt::Testing::ExpectValEq(A32::InvokeEventWriteTransfer(regHnd, &ed, nullptr, nullptr, 1U, &edd), 0ULL, "InvokeEventWriteTransfer");
    CbNt::Testing::ExpectValEq(A32::InvokeEventWriteEx(regHnd, &ed, 0ULL, 0U, nullptr, nullptr, 1U, &edd), 0ULL, "InvokeEventWriteEx");
    CbNt::Testing::ExpectValEq(A32::InvokeEventSetInformation(regHnd, 0U, nullptr, 0U), 0ULL, "InvokeEventSetInformation");
    std::uint32_t etwSdSz = 0U;
    CbNt::Testing::ExpectWin32Err(A32::InvokeEventAccessQuery(&etwProv, nullptr, &etwSdSz), "InvokeEventAccessQuery");
    EXPECT_EQ(A32::InvokeEventUnregister(regHnd).value_or(1U), 0U);

    std::uint32_t logCnt = 0U;
    CbNt::Testing::ExpectWin32Err(A32::InvokeQueryAllTracesA(nullptr, 0U, &logCnt), "InvokeQueryAllTracesA");
    CbNt::Testing::ExpectWin32Err(A32::InvokeQueryAllTracesW(nullptr, 0U, &logCnt), "InvokeQueryAllTracesW");

    // E. AdvApi32 forwarder parity for SCM, Audit, Cred, LSA
    EXPECT_EQ(A32::InvokeLsaNtStatusToWinError(0).value_or(1U), 0U);
    EXPECT_EQ(A32::InvokeLsaNtStatusToWinError(static_cast<std::int32_t>(0xC0000022U)).value_or(0U), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
    EXPECT_EQ(A32::InvokeCredIsMarshaledCredentialA("not_marshaled").value_or(1), 0);
    EXPECT_EQ(A32::InvokeCredIsMarshaledCredentialW(L"not_marshaled").value_or(1), 0);

    SC_HANDLE hScm2 = A32::InvokeOpenSCManagerA(nullptr, nullptr, 0x0001U | 0x0004U).value_or(nullptr);
    ASSERT_NE(hScm2, nullptr);
    std::uint32_t esNeed = 0U;
    std::uint32_t esRet = 0U;
    std::uint32_t esRes = 0U;
    CbNt::Testing::ExpectValEq(A32::InvokeEnumServicesStatusA(hScm2, 0x00000030U /*SERVICE_WIN32*/, 3U, nullptr, 0U, &esNeed, &esRet, &esRes), 0ULL, "InvokeEnumServicesStatusA");
    CbNt::Testing::ExpectValEq(A32::InvokeEnumServicesStatusW(hScm2, 0x00000030U, 3U, nullptr, 0U, &esNeed, &esRet, &esRes), 0ULL, "InvokeEnumServicesStatusW");
    CbNt::Testing::ExpectValEq(A32::InvokeEnumServicesStatusExA(hScm2, 0U /*SC_ENUM_PROCESS_INFO*/, 0x00000030U, 3U, nullptr, 0U, &esNeed, &esRet, &esRes, nullptr), 0ULL, "InvokeEnumServicesStatusExA");
    std::array<char, 128> dNameA{};
    std::uint32_t dLenA = 128U;
    if (A32::InvokeGetServiceDisplayNameA(hScm2, "EventLog", dNameA.data(), &dLenA).value_or(0) != 0)
    {
        std::array<char, 128> kNameA{};
        std::uint32_t kLenA = 128U;
        EXPECT_NE(A32::InvokeGetServiceKeyNameA(hScm2, dNameA.data(), kNameA.data(), &kLenA).value_or(0), 0);
    }
    CbNt::Testing::ExpectBoolTrue(A32::InvokeCloseServiceHandle(hScm2), "InvokeCloseServiceHandle");
}
