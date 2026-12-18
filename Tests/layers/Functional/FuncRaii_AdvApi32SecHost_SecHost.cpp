/// @file FuncRaii_AdvApi32SecHost_SecHost.cpp
/// @brief Strongly-typed RAII functional verification for `sechost.dll` covering Audit policy,
///        SDDL & conditional ACE helpers, read-only SCM/Service queries & boundaries,
///        LSA local policy & SID/name translation, Credential Manager marshal/protect/boundaries,
///        Capabilities, Identity Providers, LocalRpc, ETW/Traces, and Ordinals.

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
#include <wmistr.h>
#include <evntrace.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace
{

namespace SH = CbNt::Layers::SecHost;
namespace ADV = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectLowByteFalse;
using CbNt::Testing::ExpectLowByteTrue;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Local ABI-matched structs & strict RAII guards (zero leaks)
// ============================================================================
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

struct LocalUsernameTargetA
{
    const char* userName;
};

struct LocalUsernameTargetW
{
    const wchar_t* userName;
};

class ScopedAuditMem final
{
public:
    ScopedAuditMem() noexcept = default;
    explicit ScopedAuditMem(void* p) noexcept : m_p{ p } {}
    ~ScopedAuditMem() noexcept { Reset(); }
    ScopedAuditMem(const ScopedAuditMem&) = delete;
    ScopedAuditMem& operator=(const ScopedAuditMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(SH::InvokeAuditFree(m_p), "AuditFree[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedLocalMem final
{
public:
    ScopedLocalMem() noexcept = default;
    explicit ScopedLocalMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLocalMem() noexcept { Reset(); }
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ::LocalFree(m_p);
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedScHandle final
{
public:
    ScopedScHandle() noexcept = default;
    explicit ScopedScHandle(SC_HANDLE h) noexcept : m_h{ h } {}
    ~ScopedScHandle() noexcept { Reset(); }
    ScopedScHandle(const ScopedScHandle&) = delete;
    ScopedScHandle& operator=(const ScopedScHandle&) = delete;

    void Reset(SC_HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(SH::InvokeCloseServiceHandle(m_h), "CloseServiceHandle[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] SC_HANDLE Get() const noexcept { return m_h; }

private:
    SC_HANDLE m_h{ nullptr };
};

class ScopedLsaPolicy final
{
public:
    ScopedLsaPolicy() noexcept = default;
    explicit ScopedLsaPolicy(void* h) noexcept : m_h{ h } {}
    ~ScopedLsaPolicy() noexcept { Reset(); }
    ScopedLsaPolicy(const ScopedLsaPolicy&) = delete;
    ScopedLsaPolicy& operator=(const ScopedLsaPolicy&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(SH::InvokeLsaClose(m_h), "LsaClose[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedLsaLookupPolicy final
{
public:
    ScopedLsaLookupPolicy() noexcept = default;
    explicit ScopedLsaLookupPolicy(void* h) noexcept : m_h{ h } {}
    ~ScopedLsaLookupPolicy() noexcept { Reset(); }
    ScopedLsaLookupPolicy(const ScopedLsaLookupPolicy&) = delete;
    ScopedLsaLookupPolicy& operator=(const ScopedLsaLookupPolicy&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(SH::InvokeLsaLookupClose(m_h), "LsaLookupClose[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedLsaMem final
{
public:
    ScopedLsaMem() noexcept = default;
    explicit ScopedLsaMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLsaMem() noexcept { Reset(); }
    ScopedLsaMem(const ScopedLsaMem&) = delete;
    ScopedLsaMem& operator=(const ScopedLsaMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectNtOk(SH::InvokeLsaFreeMemory(m_p), "LsaFreeMemory[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedLsaLookupMem final
{
public:
    ScopedLsaLookupMem() noexcept = default;
    explicit ScopedLsaLookupMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLsaLookupMem() noexcept { Reset(); }
    ScopedLsaLookupMem(const ScopedLsaLookupMem&) = delete;
    ScopedLsaLookupMem& operator=(const ScopedLsaLookupMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectNtOk(SH::InvokeLsaLookupFreeMemory(m_p), "LsaLookupFreeMemory[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedCredMem final
{
public:
    ScopedCredMem() noexcept = default;
    explicit ScopedCredMem(void* p) noexcept : m_p{ p } {}
    ~ScopedCredMem() noexcept { Reset(); }
    ScopedCredMem(const ScopedCredMem&) = delete;
    ScopedCredMem& operator=(const ScopedCredMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(SH::InvokeCredFree(m_p), "CredFree[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

std::vector<std::uint8_t> BuildEveryoneSid()
{
    std::vector<std::uint8_t> sid(SECURITY_MAX_SID_SIZE, 0U);
    DWORD cb = static_cast<DWORD>(sid.size());
    if (::CreateWellKnownSid(WinWorldSid, nullptr, sid.data(), &cb) != 0)
    {
        sid.resize(cb);
    }
    else
    {
        sid.clear();
    }
    return sid;
}

std::uint32_t WINAPI SecHostEtwCtrlCb(std::uint32_t, void*, std::uint32_t*, void*) noexcept
{
    return 0U;
}

} // namespace

// ============================================================================
// 1. Audit Policy Enumeration/Boundaries + SDDL & Conditional ACE Helpers
// ============================================================================
TEST(Func_Raii_SecHost, AuditAndSddlConditionHelpers)
{
    // A. Live Audit Categories / SubCategories / Names / SystemPolicy + RAII AuditFree
    GUID* rawCats = nullptr;
    std::uint32_t catCount = 0U;
    ExpectLowByteTrue(SH::InvokeAuditEnumerateCategories(&rawCats, &catCount), "AuditEnumerateCategories[live]");
    ScopedAuditMem catsGuard{ rawCats };
    ASSERT_NE(rawCats, nullptr);
    ASSERT_GT(catCount, 0U);
    ExpectLowByteFalse(SH::InvokeAuditEnumerateCategories(nullptr, nullptr), "AuditEnumerateCategories[null]");

    // Lookup category name on last category (distinct from cat[0] in FuncCap_SecHost_AdvApi32) + null boundary
    wchar_t* rawCatName = nullptr;
    ExpectLowByteTrue(SH::InvokeAuditLookupCategoryNameW(&rawCats[catCount - 1U], &rawCatName), "AuditLookupCategoryNameW[last]");
    ScopedAuditMem catNameGuard{ rawCatName };
    ASSERT_NE(rawCatName, nullptr);
    EXPECT_GT(std::wcslen(rawCatName), 0U);
    GUID zeroGuid{};
    wchar_t* badCatName = nullptr;
    ExpectLowByteFalse(SH::InvokeAuditLookupCategoryNameW(&zeroGuid, &badCatName), "AuditLookupCategoryNameW[zero_guid]");

    // Enumerate all subcategories (bRetrieveAllSubCategories=1 vs 0)
    GUID* rawAllSubs = nullptr;
    std::uint32_t allSubCount = 0U;
    ExpectLowByteTrue(SH::InvokeAuditEnumerateSubCategories(nullptr, 1U, &rawAllSubs, &allSubCount), "AuditEnumerateSubCategories[all]");
    ScopedAuditMem allSubsGuard{ rawAllSubs };
    ASSERT_NE(rawAllSubs, nullptr);
    ASSERT_GT(allSubCount, 0U);

    GUID* rawCatSubs = nullptr;
    std::uint32_t catSubCount = 0U;
    ExpectLowByteTrue(SH::InvokeAuditEnumerateSubCategories(&rawCats[0], 0U, &rawCatSubs, &catSubCount), "AuditEnumerateSubCategories[cat0]");
    ScopedAuditMem catSubsGuard{ rawCatSubs };
    ASSERT_NE(rawCatSubs, nullptr);
    ASSERT_GT(catSubCount, 0U);

    // Lookup subcategory name (distinct index) + null boundary
    wchar_t* rawSubName = nullptr;
    ExpectLowByteTrue(SH::InvokeAuditLookupSubCategoryNameW(&rawAllSubs[allSubCount - 1U], &rawSubName), "AuditLookupSubCategoryNameW[last]");
    ScopedAuditMem subNameGuard{ rawSubName };
    ASSERT_NE(rawSubName, nullptr);
    EXPECT_GT(std::wcslen(rawSubName), 0U);
    ExpectLowByteFalse(SH::InvokeAuditLookupSubCategoryNameW(nullptr, nullptr), "AuditLookupSubCategoryNameW[null]");

    // AuditQuerySystemPolicy: invalid null + restricted/live check
    ExpectLowByteFalse(SH::InvokeAuditQuerySystemPolicy(nullptr, 0U, nullptr), "AuditQuerySystemPolicy[null]");
    {
        void* pSysPol = nullptr;
        const auto rSysPol = SH::InvokeAuditQuerySystemPolicy(&rawAllSubs[0], 1U, &pSysPol);
        ScopedAuditMem sysPolGuard{ pSysPol };
        ASSERT_TRUE(rSysPol.has_value());
        if (*rSysPol != 0U)
        {
            EXPECT_NE(pSysPol, nullptr);
        }
        else
        {
            EXPECT_EQ(pSysPol, nullptr);
        }
    }

    // AuditEnumeratePerUserPolicy: null boundary (2nd distinct call complementing FuncCap2_Wave2_SecHost)
    ExpectLowByteFalse(SH::InvokeAuditEnumeratePerUserPolicy(nullptr), "AuditEnumeratePerUserPolicy[null]");

    // AuditComputeEffectivePolicyBySid (drop_to_0): >= 2 distinct invalid/restricted flows
    auto everyoneSid = BuildEveryoneSid();
    ASSERT_FALSE(everyoneSid.empty());
    ExpectLowByteFalse(SH::InvokeAuditComputeEffectivePolicyBySid(nullptr, nullptr, 0U, nullptr), "AuditComputeEffectivePolicyBySid[null]");
    {
        std::array<std::uint8_t, 32> badSid{};
        void* pEffPol = nullptr;
        ExpectLowByteFalse(
            SH::InvokeAuditComputeEffectivePolicyBySid(badSid.data(), &zeroGuid, 1U, &pEffPol),
            "AuditComputeEffectivePolicyBySid[bad_sid]");
        ScopedAuditMem effGuard{ pEffPol };
        EXPECT_EQ(pEffPol, nullptr);
    }

    // AuditQueryPerUserPolicy (drop_to_0): >= 2 distinct invalid flows
    ExpectLowByteFalse(SH::InvokeAuditQueryPerUserPolicy(nullptr, nullptr, 0U, nullptr), "AuditQueryPerUserPolicy[null]");
    {
        std::array<std::uint8_t, 32> badSid{};
        void* pUserPol = nullptr;
        ExpectLowByteFalse(
            SH::InvokeAuditQueryPerUserPolicy(badSid.data(), &zeroGuid, 1U, &pUserPol),
            "AuditQueryPerUserPolicy[bad_sid]");
        ScopedAuditMem userPolGuard{ pUserPol };
        EXPECT_EQ(pUserPol, nullptr);
    }

    // AuditQueryGlobalSaclW (drop_to_0): >= 2 distinct invalid flows
    ExpectLowByteFalse(SH::InvokeAuditQueryGlobalSaclW(nullptr, nullptr), "AuditQueryGlobalSaclW[null]");
    {
        ACL* pGlobalSacl = nullptr;
        ExpectLowByteFalse(
            SH::InvokeAuditQueryGlobalSaclW(L"CbntNonexistentObjectType", &pGlobalSacl),
            "AuditQueryGlobalSaclW[missing_type]");
        ScopedAuditMem saclGuard{ pGlobalSacl };
        EXPECT_EQ(pGlobalSacl, nullptr);
    }

    // AuditQuerySecurity (drop_to_0): >= 2 distinct invalid securityInformation masks
    {
        void* pAuditSd = nullptr;
        ExpectLowByteFalse(SH::InvokeAuditQuerySecurity(0U, &pAuditSd), "AuditQuerySecurity[zero_mask]");
        EXPECT_EQ(pAuditSd, nullptr);
        ExpectLowByteFalse(SH::InvokeAuditQuerySecurity(0x41U, &pAuditSd), "AuditQuerySecurity[invalid_mask]");
        EXPECT_EQ(pAuditSd, nullptr);
    }

    // B. SDDL <-> SecurityDescriptor & SID conversion positive round-trips + Domain SD
    {
        void* pSd = nullptr;
        std::uint32_t cbSd = 0U;
        ExpectBoolTrue(
            SH::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"O:BAG:BAD:(A;;GR;;;WD)", 1U, &pSd, &cbSd),
            "ConvertStringSecurityDescriptorToSecurityDescriptorW[live]");
        ScopedLocalMem sdGuard{ pSd };
        ASSERT_NE(pSd, nullptr);
        EXPECT_GT(cbSd, 0U);

        void* pSdBad = nullptr;
        std::uint32_t cbSdBad = 0U;
        ExpectBoolFalse(
            SH::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"INVALID_SDDL", 1U, &pSdBad, &cbSdBad),
            "ConvertStringSecurityDescriptorToSecurityDescriptorW[invalid]");

        wchar_t* pStrSd = nullptr;
        std::uint32_t cchStrSd = 0U;
        ExpectBoolTrue(
            SH::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(
                pSd, 1U, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &pStrSd, &cchStrSd),
            "ConvertSecurityDescriptorToStringSecurityDescriptorW[owner_dacl]");
        ScopedLocalMem strSdGuard{ pStrSd };
        ASSERT_NE(pStrSd, nullptr);
        EXPECT_GT(cchStrSd, 0U);
        ExpectBoolFalse(
            SH::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(nullptr, 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr),
            "ConvertSecurityDescriptorToStringSecurityDescriptorW[null]");

        wchar_t* pSidStr = nullptr;
        ExpectBoolTrue(SH::InvokeConvertSidToStringSidW(everyoneSid.data(), &pSidStr), "ConvertSidToStringSidW[everyone]");
        ScopedLocalMem sidStrGuard{ pSidStr };
        ASSERT_NE(pSidStr, nullptr);
        EXPECT_STREQ(pSidStr, L"S-1-1-0");
        ExpectBoolFalse(SH::InvokeConvertSidToStringSidW(nullptr, nullptr), "ConvertSidToStringSidW[null]");

        void* pDomSdA = nullptr;
        std::uint32_t cbDomSdA = 0U;
        ExpectBoolTrue(
            SH::InvokeConvertStringSDToSDDomainA(everyoneSid.data(), everyoneSid.data(), "D:(A;;GR;;;WD)", 1, &pDomSdA, &cbDomSdA),
            "ConvertStringSDToSDDomainA[live]");
        ScopedLocalMem domSdAGuard{ pDomSdA };
        EXPECT_GT(cbDomSdA, 0U);
        ExpectBoolFalse(
            SH::InvokeConvertStringSDToSDDomainA(nullptr, nullptr, nullptr, 0, nullptr, nullptr),
            "ConvertStringSDToSDDomainA[null]");

        void* pDomSdW = nullptr;
        std::uint32_t cbDomSdW = 0U;
        wchar_t domSddlW[] = L"D:(A;;GR;;;WD)";
        ExpectBoolTrue(
            SH::InvokeConvertStringSDToSDDomainW(everyoneSid.data(), everyoneSid.data(), domSddlW, 1, &pDomSdW, &cbDomSdW),
            "ConvertStringSDToSDDomainW[live]");
        ScopedLocalMem domSdWGuard{ pDomSdW };
        EXPECT_GT(cbDomSdW, 0U);
        ExpectBoolFalse(
            SH::InvokeConvertStringSDToSDDomainW(nullptr, nullptr, nullptr, 0, nullptr, nullptr),
            "ConvertStringSDToSDDomainW[null]");
    }

    // C. SDDL Conditional ACE parser & token/operator helpers (all drop_to_0, >= 2 calls each)
    {
        // GetOperatorCodeAtIndex: valid indices 0 and 1 (never negative!)
        const auto rOp0 = SH::InvokeGetOperatorCodeAtIndex(0);
        ASSERT_TRUE(rOp0.has_value());
        EXPECT_EQ(static_cast<std::uint8_t>(*rOp0), 0x87U);
        const auto rOp1 = SH::InvokeGetOperatorCodeAtIndex(1);
        ASSERT_TRUE(rOp1.has_value());
        EXPECT_NE(static_cast<std::uint8_t>(*rOp1), 0U);

        // GetOperatorIndexByToken: live round-trip from op0 -> index 0, plus invalid 0 -> 0xFFFFFFFF
        ExpectValEq(SH::InvokeGetOperatorIndexByToken(*rOp0), 0ULL, "GetOperatorIndexByToken[op0]");
        ExpectValEq(SH::InvokeGetOperatorIndexByToken(0), 0xFFFFFFFFULL, "GetOperatorIndexByToken[0]");

        // GetOperatorUnaryAtIndex: valid indices 0 and 1
        ExpectValEq(SH::InvokeGetOperatorUnaryAtIndex(0), 1ULL, "GetOperatorUnaryAtIndex[0]");
        const auto rUn1 = SH::InvokeGetOperatorUnaryAtIndex(1);
        ASSERT_TRUE(rUn1.has_value());
        EXPECT_LE(static_cast<std::uint8_t>(*rUn1), 1U);

        // GetDigitFromChar: positive hex/dec digit + non-digit boundaries
        std::uint8_t digitVal = 0xFFU;
        ExpectLowByteTrue(SH::InvokeGetDigitFromChar(static_cast<std::uint16_t>(L'5'), &digitVal), "GetDigitFromChar[5]");
        EXPECT_EQ(digitVal, 5U);
        std::uint8_t badDigit = 0xFFU;
        ExpectLowByteFalse(SH::InvokeGetDigitFromChar(0U, &badDigit), "GetDigitFromChar[0]");
        ExpectLowByteFalse(SH::InvokeGetDigitFromChar(static_cast<std::uint16_t>(L'Z'), &badDigit), "GetDigitFromChar[Z]");

        // IsArrayType & IsValueSizeFixed (2 distinct byte values each)
        ExpectLowByteFalse(SH::InvokeIsArrayType(0U), "IsArrayType[0]");
        ExpectLowByteFalse(SH::InvokeIsArrayType(0xD6U), "IsArrayType[0xD6]");
        ExpectLowByteFalse(SH::InvokeIsValueSizeFixed(0U), "IsValueSizeFixed[0]");
        ExpectLowByteFalse(SH::InvokeIsValueSizeFixed(0xD6U), "IsValueSizeFixed[0xD6]");

        // EncodeAttributeName & DecodeAttributeName
        ExpectWin32Err(SH::InvokeEncodeAttributeName(nullptr, 0U, nullptr), "EncodeAttributeName[null]");
        std::array<std::uint16_t, 32> attrWords{};
        std::array<std::uint64_t, 16> attrOut{};
        ExpectWin32Err(SH::InvokeEncodeAttributeName(attrWords.data(), 0U, attrOut.data()), "EncodeAttributeName[zero_len]");

        ExpectWin32Err(SH::InvokeDecodeAttributeName(nullptr, 0U, nullptr), "DecodeAttributeName[null]");
        std::array<wchar_t, 32> decWords{};
        ExpectWin32Err(SH::InvokeDecodeAttributeName(decWords.data(), 0U, attrOut.data()), "DecodeAttributeName[zero_len]");

        // GetOperandValue & GetPrintableOperandValue
        std::array<wchar_t, 32> opStr{};
        std::array<std::uint64_t, 16> opCtx1{};
        std::array<std::uint64_t, 16> opCtx2{};
        std::array<std::uint64_t, 16> opSid{};
        std::array<std::uint64_t, 16> opItem{};
        std::uint32_t opOut = 0U;
        ExpectWin32Err(
            SH::InvokeGetOperandValue(opStr.data(), 0, 0, opCtx1.data(), &opOut, opCtx2.data(), opSid.data(), opItem.data(), 0),
            "GetOperandValue[zero_flags]");
        ExpectWin32Err(
            SH::InvokeGetOperandValue(opStr.data(), 1, 1, opCtx1.data(), &opOut, opCtx2.data(), opSid.data(), opItem.data(), 1),
            "GetOperandValue[flags_1]");

        std::array<std::uint8_t, 32> printIn{};
        std::int32_t printOut = 0;
        ExpectWin32Err(
            SH::InvokeGetPrintableOperandValue(nullptr, 0, nullptr, nullptr, nullptr, nullptr, nullptr, 0),
            "GetPrintableOperandValue[null]");
        ExpectWin32Err(
            SH::InvokeGetPrintableOperandValue(printIn.data(), 0, opCtx1.data(), &printOut, opCtx2.data(), opSid.data(), opItem.data(), 0),
            "GetPrintableOperandValue[empty]");

        // LocalGetConditionForString / LocalGetReferencedTokenTypesForCondition / LocalGetSidForString /
        // LocalGetStringForCondition / LocalGetStringForRelativeAttribute
        std::size_t condSize = 0U;
        void* condPtr = nullptr;
        ExpectWin32Err(
            SH::InvokeLocalGetConditionForString(nullptr, 0U, nullptr, &condSize, nullptr, nullptr, nullptr, 0, 0),
            "LocalGetConditionForString[null]");
        ExpectWin32Err(
            SH::InvokeLocalGetConditionForString(opStr.data(), 0U, &condPtr, &condSize, opCtx1.data(), opSid.data(), opItem.data(), 0, 0),
            "LocalGetConditionForString[empty]");
        ScopedLocalMem condGuard{ condPtr };

        std::array<std::uint32_t, 8> condBuf{};
        std::uint32_t refTypes = 0U;
        ExpectWin32Err(
            SH::InvokeLocalGetReferencedTokenTypesForCondition(condBuf.data(), 0U, &refTypes),
            "LocalGetReferencedTokenTypesForCondition[len0]");
        ExpectWin32Err(
            SH::InvokeLocalGetReferencedTokenTypesForCondition(condBuf.data(), 1U, &refTypes),
            "LocalGetReferencedTokenTypesForCondition[len1]");

        wchar_t* sidEndPtr = nullptr;
        std::array<std::uint8_t, 64> parsedSid{};
        ExpectWin32Err(
            SH::InvokeLocalGetSidForString(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, L"", 0),
            "LocalGetSidForString[null]");
        ExpectWin32Err(
            SH::InvokeLocalGetSidForString(opStr.data(), opCtx1.data(), &sidEndPtr, parsedSid.data(), opCtx2.data(), opSid.data(), L"Alpha", 0),
            "LocalGetSidForString[empty]");

        ExpectWin32Err(
            SH::InvokeLocalGetStringForCondition(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0),
            "LocalGetStringForCondition[null]");
        ExpectWin32Err(
            SH::InvokeLocalGetStringForCondition(condBuf.data(), 0U, opStr.data(), opCtx1.data(), opSid.data(), nullptr, 0),
            "LocalGetStringForCondition[empty]");

        std::size_t relAttrSize = 0U;
        ExpectWin32Err(
            SH::InvokeLocalGetStringForRelativeAttribute(nullptr, 0U, nullptr, nullptr, nullptr, 0, &relAttrSize),
            "LocalGetStringForRelativeAttribute[null]");
        ExpectWin32Err(
            SH::InvokeLocalGetStringForRelativeAttribute(condBuf.data(), 0U, opCtx1.data(), opSid.data(), nullptr, 0, &relAttrSize),
            "LocalGetStringForRelativeAttribute[empty]");
    }
}

// ============================================================================
// 2. Read-Only SCM / Service Two-Phase Buffer Sizing & Internal I_Sc* Boundaries
// ============================================================================
TEST(Func_Raii_SecHost, ScmReadOnlyAndBoundaries)
{
    // A. Live read-only SCM + EventLog & Winmgmt queries with 2-phase buffer sizing
    const auto rScm = SH::InvokeOpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT | SC_MANAGER_ENUMERATE_SERVICE);
    ExpectPtrNonNull(rScm, "OpenSCManagerA[connect_enum]");
    ScopedScHandle scm{ *rScm };

    const auto rSvc = SH::InvokeOpenServiceA(
        scm.Get(),
        "EventLog",
        SERVICE_QUERY_CONFIG | SERVICE_QUERY_STATUS | SERVICE_ENUMERATE_DEPENDENTS | READ_CONTROL);
    ExpectPtrNonNull(rSvc, "OpenServiceA[EventLog]");
    ScopedScHandle svc{ *rSvc };

    // QueryServiceConfigW: 2-phase size query -> allocated fill
    {
        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(SH::InvokeQueryServiceConfigW(svc.Get(), nullptr, 0U, &cbNeeded), "QueryServiceConfigW[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> cfgBuf(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            SH::InvokeQueryServiceConfigW(
                svc.Get(),
                std::bit_cast<QUERY_SERVICE_CONFIGW*>(cfgBuf.data()),
                static_cast<std::uint32_t>(cfgBuf.size()),
                &cbOut),
            "QueryServiceConfigW[fill]");
    }

    // QueryServiceConfig2W: 2-phase sizing for BOTH SERVICE_CONFIG_DESCRIPTION (1) and SERVICE_CONFIG_FAILURE_ACTIONS (2)
    for (const std::uint32_t level : { 1U, 2U })
    {
        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(SH::InvokeQueryServiceConfig2W(svc.Get(), level, nullptr, 0U, &cbNeeded), "QueryServiceConfig2W[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> cfg2Buf(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            SH::InvokeQueryServiceConfig2W(svc.Get(), level, cfg2Buf.data(), static_cast<std::uint32_t>(cfg2Buf.size()), &cbOut),
            "QueryServiceConfig2W[fill]");
    }

    // QueryServiceStatus & QueryServiceStatusEx (2-phase)
    {
        SERVICE_STATUS status{};
        ExpectBoolTrue(SH::InvokeQueryServiceStatus(svc.Get(), &status), "QueryServiceStatus[EventLog]");
        EXPECT_NE(status.dwServiceType, 0U);

        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(SH::InvokeQueryServiceStatusEx(svc.Get(), 0U /*SC_STATUS_PROCESS_INFO*/, nullptr, 0U, &cbNeeded), "QueryServiceStatusEx[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> stBuf(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            SH::InvokeQueryServiceStatusEx(svc.Get(), 0U, stBuf.data(), static_cast<std::uint32_t>(stBuf.size()), &cbOut),
            "QueryServiceStatusEx[fill]");
    }

    // EnumDependentServicesW: SERVICE_ACTIVE (1) & SERVICE_STATE_ALL (3), with 2-phase fill if dependents exist
    for (const std::uint32_t depState : { 1U, 3U })
    {
        std::uint32_t cbNeeded = 0U;
        std::uint32_t svcReturned = 0U;
        const auto rDep = SH::InvokeEnumDependentServicesW(svc.Get(), depState, nullptr, 0U, &cbNeeded, &svcReturned);
        ASSERT_TRUE(rDep.has_value());
        if (*rDep == 0 && cbNeeded > 0U)
        {
            std::vector<std::uint8_t> depBuf(cbNeeded, 0U);
            ExpectBoolTrue(
                SH::InvokeEnumDependentServicesW(
                    svc.Get(),
                    depState,
                    std::bit_cast<ENUM_SERVICE_STATUSW*>(depBuf.data()),
                    static_cast<std::uint32_t>(depBuf.size()),
                    &cbNeeded,
                    &svcReturned),
                "EnumDependentServicesW[fill]");
        }
        else
        {
            EXPECT_NE(*rDep, 0);
        }
    }

    // GetServiceDisplayNameW: 2-phase size query -> allocated fill
    {
        std::uint32_t cchNeeded = 0U;
        ExpectBoolFalse(SH::InvokeGetServiceDisplayNameW(scm.Get(), L"EventLog", nullptr, &cchNeeded), "GetServiceDisplayNameW[size]");
        ASSERT_GT(cchNeeded, 0U);
        std::vector<wchar_t> dispBuf(static_cast<std::size_t>(cchNeeded) + 1U, L'\0');
        std::uint32_t cchOut = cchNeeded + 1U;
        ExpectBoolTrue(SH::InvokeGetServiceDisplayNameW(scm.Get(), L"EventLog", dispBuf.data(), &cchOut), "GetServiceDisplayNameW[fill]");
        EXPECT_GT(std::wcslen(dispBuf.data()), 0U);
    }

    // B. drop_to_0 SCM state/directory/security/wait APIs (>= 2 distinct calls each;
    //    SC_HANDLE & SERVICE_STATUS_HANDLE are RPC context handles — pass nullptr or real scm with invalid enum, never ~0ULL!)
    {
        std::array<wchar_t, 64> pathBuf{};
        std::uint32_t reqLen = 0U;
        ExpectWin32Err(SH::InvokeGetServiceDirectory(nullptr, 0U, nullptr, 0U, nullptr), "GetServiceDirectory[null]");
        ExpectWin32Err(
            SH::InvokeGetServiceDirectory(nullptr, 1U, pathBuf.data(), 0U, &reqLen),
            "GetServiceDirectory[invalid_type]");

        ExpectValNe(SH::InvokeGetServiceProcessToken(0U, 0U, 0U), 0ULL, "GetServiceProcessToken[zero]");
        ExpectValNe(SH::InvokeGetServiceProcessToken(1U, 0U, 0U), 0ULL, "GetServiceProcessToken[one]");

        HKEY hStateKey = nullptr;
        ExpectWin32Err(SH::InvokeGetServiceRegistryStateKey(nullptr, 0U, 0U, nullptr), "GetServiceRegistryStateKey[null]");
        ExpectWin32Err(
            SH::InvokeGetServiceRegistryStateKey(nullptr, 2U, KEY_READ, &hStateKey),
            "GetServiceRegistryStateKey[invalid_type]");
        EXPECT_EQ(hStateKey, nullptr);

        ExpectWin32Err(SH::InvokeGetSharedServiceDirectory(nullptr, 0U, nullptr, 0U, nullptr), "GetSharedServiceDirectory[null_out]");
        ExpectWin32Err(
            SH::InvokeGetSharedServiceDirectory(scm.Get(), 1U, pathBuf.data(), 0U, &reqLen),
            "GetSharedServiceDirectory[unsupported_type]");

        ExpectWin32Err(SH::InvokeGetSharedServiceRegistryStateKey(nullptr, 0U, 0U, nullptr), "GetSharedServiceRegistryStateKey[null]");
        ExpectWin32Err(
            SH::InvokeGetSharedServiceRegistryStateKey(scm.Get(), 1U, KEY_READ, &hStateKey),
            "GetSharedServiceRegistryStateKey[unsupported_type]");
        EXPECT_EQ(hStateKey, nullptr);

        std::array<std::uint8_t, 256> iscBuf{};
        ExpectWin32Err(SH::InvokeI_ScQueryServiceConfig(nullptr, 0U, iscBuf.data()), "I_ScQueryServiceConfig[flags0]");
        ExpectWin32Err(SH::InvokeI_ScQueryServiceConfig(nullptr, 1U, iscBuf.data()), "I_ScQueryServiceConfig[flags1]");

        // sechost!QueryLocalUserServiceName & QueryUserServiceName unconditionally write *pcchBuffer
        // on the ERROR_INVALID_PARAMETER exit path; always pass a valid pcchBuffer pointer.
        std::array<char, 64> svcNameA{};
        std::uint32_t cbNameA = 0U;
        ExpectWin32Err(SH::InvokeQueryLocalUserServiceName(0U, nullptr, &cbNameA), "QueryLocalUserServiceName[null_name]");
        cbNameA = static_cast<std::uint32_t>(svcNameA.size());
        ExpectWin32Err(SH::InvokeQueryLocalUserServiceName(0U, svcNameA.data(), &cbNameA), "QueryLocalUserServiceName[zero_ctx]");

        cbNameA = 0U;
        ExpectWin32Err(SH::InvokeQueryUserServiceName(0U, 0U, 0, nullptr, &cbNameA), "QueryUserServiceName[null_name]");
        cbNameA = static_cast<std::uint32_t>(svcNameA.size());
        ExpectWin32Err(SH::InvokeQueryUserServiceName(0U, 0U, 1, svcNameA.data(), &cbNameA), "QueryUserServiceName[zero_ctx]");

        std::uint32_t cchCtxName = 0U;
        ExpectWin32Err(SH::InvokeQueryUserServiceNameForContext(nullptr, 0ULL, nullptr, nullptr), "QueryUserServiceNameForContext[null]");
        ExpectWin32Err(SH::InvokeQueryUserServiceNameForContext(L"", 0ULL, pathBuf.data(), &cchCtxName), "QueryUserServiceNameForContext[empty]");

        // sechost!SetServiceObjectSecurity calls ntdll!RtlMakeSelfRelativeSD(lpSecurityDescriptor, ...)
        // without null-checking lpSecurityDescriptor; always pass a valid initialized SD.
        SECURITY_DESCRIPTOR sd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION), 0);
        ExpectBoolFalse(SH::InvokeSetServiceObjectSecurity(nullptr, DACL_SECURITY_INFORMATION, &sd), "SetServiceObjectSecurity[null_dacl]");
        ExpectBoolFalse(SH::InvokeSetServiceObjectSecurity(nullptr, OWNER_SECURITY_INFORMATION, &sd), "SetServiceObjectSecurity[null_owner]");

        Fix::ScopedSyncEvent cancelEvt(true, false);
        ExpectValEq(SH::InvokeWaitServiceState(nullptr, 0U, 0U, nullptr), 0ULL, "WaitServiceState[null]");
        ExpectValEq(SH::InvokeWaitServiceState(nullptr, SERVICE_NOTIFY_RUNNING, 0U, cancelEvt.Get()), 0ULL, "WaitServiceState[null_evt]");
    }

    // C. Second distinct boundary calls for all drop_to_1 SCM mutators & internal I_Sc* exports
    {
        SERVICE_STATUS st{};
        SERVICE_DESCRIPTIONA descA{ nullptr };
        SERVICE_DESCRIPTIONW descW{ nullptr };
        ExpectBoolFalse(SH::InvokeChangeServiceConfig2A(nullptr, 1U, &descA), "ChangeServiceConfig2A[null]");
        ExpectBoolFalse(SH::InvokeChangeServiceConfig2W(nullptr, 1U, &descW), "ChangeServiceConfig2W[null]");
        ExpectBoolFalse(SH::InvokeChangeServiceConfigA(nullptr, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ChangeServiceConfigA[null]");
        ExpectBoolFalse(SH::InvokeChangeServiceConfigW(nullptr, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ChangeServiceConfigW[null]");
        ExpectBoolFalse(SH::InvokeControlService(nullptr, SERVICE_CONTROL_INTERROGATE, &st), "ControlService[null]");
        ExpectBoolFalse(SH::InvokeControlServiceExA(nullptr, SERVICE_CONTROL_INTERROGATE, 1U, nullptr), "ControlServiceExA[null]");
        ExpectBoolFalse(SH::InvokeControlServiceExW(nullptr, SERVICE_CONTROL_INTERROGATE, 1U, nullptr), "ControlServiceExW[null]");
        ExpectPtrNull(SH::InvokeCreateServiceA(nullptr, "CbntInvalidSvc", "CbntInvalidSvc", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "CreateServiceA[null]");
        ExpectPtrNull(SH::InvokeCreateServiceW(nullptr, L"CbntInvalidSvc", L"CbntInvalidSvc", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "CreateServiceW[null]");
        ExpectBoolFalse(SH::InvokeCreateServiceEx(nullptr, L"CbntInvalidSvc", L"CbntInvalidSvc", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "CreateServiceEx[null]");
        ExpectBoolFalse(SH::InvokeDeleteService(nullptr), "DeleteService[null]");
        ExpectWin32Err(SH::InvokeNotifyServiceStatusChange(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChange[null]");
        ExpectWin32Err(SH::InvokeNotifyServiceStatusChangeA(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChangeA[null]");
        ExpectWin32Err(SH::InvokeNotifyServiceStatusChangeW(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChangeW[null]");
        ExpectBoolFalse(SH::InvokeSetServiceStatus(nullptr, &st), "SetServiceStatus[null]");
        ExpectBoolFalse(SH::InvokeStartServiceA(nullptr, 0U, nullptr), "StartServiceA[null]");
        ExpectBoolFalse(SH::InvokeStartServiceW(nullptr, 0U, nullptr), "StartServiceW[null]");
        ExpectValNe(SH::InvokeReparseServiceConfig(1U, 0U, 0U), 0ULL, "ReparseServiceConfig[1]");
        std::array<std::uint8_t, 32> pwrEv{};
        std::uint32_t pwrRes = 0U;
        ExpectValEq(SH::InvokeScSendSynchronousPowerMessage(0ULL, 0U, pwrEv.data(), &pwrRes), 0ULL, "ScSendSynchronousPowerMessage[zero_ev]");

        // Internal I_Sc* & I_QueryTagInformation
        ExpectWin32Err(SH::InvokeI_QueryTagInformation(0U, 1U, 0U), "I_QueryTagInformation[flags1]");
        ExpectVoidOk(SH::InvokeI_ScIsSecurityProcess(), "I_ScIsSecurityProcess[call2]");
        ExpectValNe(SH::InvokeI_ScPnPGetServiceName(nullptr, nullptr, 1U), 0ULL, "I_ScPnPGetServiceName[flags1]");
        ExpectPtrNull(SH::InvokeI_ScRegisterDeviceNotification(nullptr, 1U, 1), "I_ScRegisterDeviceNotification[1]");
        ExpectValEq(SH::InvokeI_ScUnregisterDeviceNotification(0U), 0ULL, "I_ScUnregisterDeviceNotification[0]");
        ExpectWin32Err(SH::InvokeI_ScRegisterPreshutdownRestart(0U, 1), "I_ScRegisterPreshutdownRestart[1]");
        ExpectPtrNull(SH::InvokeI_ScRpcBindA(1U), "I_ScRpcBindA[inv1]");
        std::uint32_t pnpRes = 0U;
        ExpectWin32Err(SH::InvokeI_ScSendPnPMessage(0ULL, "CbntNone", 1U, 0U, nullptr, &pnpRes), "I_ScSendPnPMessage[none]");
        ExpectBoolFalse(SH::InvokeI_ScSetServiceBitsA(nullptr, 1U, 0, 0, nullptr), "I_ScSetServiceBitsA[flags1]");
        ExpectValEq(SH::InvokeI_ScSetServiceBitsW(nullptr, 1U, 0, 0, nullptr), 0ULL, "I_ScSetServiceBitsW[flags1]");
        std::uint64_t valOut = 0ULL;
        ExpectValNe(SH::InvokeI_ScValidatePnPService(0U, 0U, 1, &valOut), 0ULL, "I_ScValidatePnPService[1]");
    }
}

// ============================================================================
// 3. Local Account Two-Phase Lookups, Live LSA Policy/Translation, and Cred RAII
// ============================================================================
TEST(Func_Raii_SecHost, LsaLocalLookupAndCredRaii)
{
    // A. Two-phase buffer-sizing for LookupAccountNameLocalA/W and LookupAccountSidLocalA/W
    std::vector<std::uint8_t> adminSid;
    {
        std::uint32_t cbSid = 0U;
        std::uint32_t cchDom = 0U;
        std::uint32_t snu = 0U;
        ExpectBoolFalse(SH::InvokeLookupAccountNameLocalA("Administrators", nullptr, &cbSid, nullptr, &cchDom, &snu), "LookupAccountNameLocalA[size]");
        ASSERT_GT(cbSid, 0U);
        adminSid.assign(cbSid, 0U);
        std::vector<char> domA(static_cast<std::size_t>(cchDom) + 1U, '\0');
        std::uint32_t cbSidOut = cbSid;
        std::uint32_t cchDomOut = cchDom + 1U;
        ExpectBoolTrue(
            SH::InvokeLookupAccountNameLocalA("Administrators", adminSid.data(), &cbSidOut, domA.data(), &cchDomOut, &snu),
            "LookupAccountNameLocalA[fill]");

        std::uint32_t cchName = 0U;
        cchDom = 0U;
        ExpectBoolFalse(SH::InvokeLookupAccountSidLocalA(adminSid.data(), nullptr, &cchName, nullptr, &cchDom, &snu), "LookupAccountSidLocalA[size]");
        ASSERT_GT(cchName, 0U);
        std::vector<char> nameA(static_cast<std::size_t>(cchName) + 1U, '\0');
        domA.assign(static_cast<std::size_t>(cchDom) + 1U, '\0');
        std::uint32_t cchNameOut = cchName + 1U;
        cchDomOut = cchDom + 1U;
        ExpectBoolTrue(
            SH::InvokeLookupAccountSidLocalA(adminSid.data(), nameA.data(), &cchNameOut, domA.data(), &cchDomOut, &snu),
            "LookupAccountSidLocalA[fill]");
        EXPECT_STREQ(nameA.data(), "Administrators");
    }
    {
        std::uint32_t cbSid = 0U;
        std::uint32_t cchDom = 0U;
        std::uint32_t snu = 0U;
        ExpectBoolFalse(SH::InvokeLookupAccountNameLocalW(L"Administrators", nullptr, &cbSid, nullptr, &cchDom, &snu), "LookupAccountNameLocalW[size]");
        ASSERT_GT(cbSid, 0U);
        std::vector<std::uint8_t> sidW(cbSid, 0U);
        std::vector<wchar_t> domW(static_cast<std::size_t>(cchDom) + 1U, L'\0');
        std::uint32_t cbSidOut = cbSid;
        std::uint32_t cchDomOut = cchDom + 1U;
        ExpectBoolTrue(
            SH::InvokeLookupAccountNameLocalW(L"Administrators", sidW.data(), &cbSidOut, domW.data(), &cchDomOut, &snu),
            "LookupAccountNameLocalW[fill]");

        std::uint32_t cchName = 0U;
        cchDom = 0U;
        ExpectBoolFalse(SH::InvokeLookupAccountSidLocalW(sidW.data(), nullptr, &cchName, nullptr, &cchDom, &snu), "LookupAccountSidLocalW[size]");
        ASSERT_GT(cchName, 0U);
        std::vector<wchar_t> nameW(static_cast<std::size_t>(cchName) + 1U, L'\0');
        domW.assign(static_cast<std::size_t>(cchDom) + 1U, L'\0');
        std::uint32_t cchNameOut = cchName + 1U;
        cchDomOut = cchDom + 1U;
        ExpectBoolTrue(
            SH::InvokeLookupAccountSidLocalW(sidW.data(), nameW.data(), &cchNameOut, domW.data(), &cchDomOut, &snu),
            "LookupAccountSidLocalW[fill]");
        EXPECT_STREQ(nameW.data(), L"Administrators");
    }

    // B. Live LSA Policy + LsaLookupOpenLocalPolicy + LsaLookupSids2 / TranslateSids / TranslateNames / GetDomainInfo / AccountType
    auto everyoneSid = BuildEveryoneSid();
    ASSERT_FALSE(everyoneSid.empty());
    {
        LocalLsaObjectAttributes oa{};
        oa.length = sizeof(oa);
        void* rawPol = nullptr;
        ExpectNtOk(
            SH::InvokeLsaOpenPolicy(nullptr, &oa, 0x00000001U /*POLICY_VIEW_LOCAL_INFORMATION*/ | 0x00000800U /*POLICY_LOOKUP_NAMES*/, &rawPol),
            "LsaOpenPolicy[live]");
        ScopedLsaPolicy pol{ rawPol };
        ASSERT_NE(pol.Get(), nullptr);

        // Distinct info class: PolicyPrimaryDomainInformation (3)
        void* pPrimDom = nullptr;
        ExpectNtOk(SH::InvokeLsaQueryInformationPolicy(pol.Get(), 3U, &pPrimDom), "LsaQueryInformationPolicy[primary_dom]");
        ScopedLsaMem primDomGuard{ pPrimDom };
        EXPECT_NE(pPrimDom, nullptr);

        // LsaLookupSids (live on Administrators SID)
        void* sidArr[1] = { adminSid.data() };
        void* refDoms = nullptr;
        void* transNames = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupSids(pol.Get(), 1U, sidArr, &refDoms, &transNames), "LsaLookupSids[admins]");
        ScopedLsaMem refGuard1{ refDoms };
        ScopedLsaMem nameGuard1{ transNames };

        // LsaLookupSids2 (drop_to_0): live positive + invalid null boundary!
        void* refDoms2 = nullptr;
        void* transNames2 = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupSids2(pol.Get(), 0U, 1U, sidArr, &refDoms2, &transNames2), "LsaLookupSids2[admins]");
        ScopedLsaMem refGuard2{ refDoms2 };
        ScopedLsaMem nameGuard2{ transNames2 };
        ExpectNtErr(SH::InvokeLsaLookupSids2(nullptr, 0U, 0U, nullptr, nullptr, nullptr), "LsaLookupSids2[null]");

        // LsaLookupNames2 (live on Administrators + null boundary)
        wchar_t adminNameW[] = L"Administrators";
        LocalLsaUnicodeString luAdmin{ static_cast<std::uint16_t>(14U * sizeof(wchar_t)), static_cast<std::uint16_t>(15U * sizeof(wchar_t)), adminNameW };
        void* refDomsN = nullptr;
        void* transSidsN = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupNames2(pol.Get(), 0U, 1U, &luAdmin, &refDomsN, &transSidsN), "LsaLookupNames2[admins]");
        ScopedLsaMem refGuardN{ refDomsN };
        ScopedLsaMem sidGuardN{ transSidsN };

        // LsaLookupOpenLocalPolicy + LsaLookupGetDomainInfo / LsaLookupTranslateSids / LsaLookupTranslateNames / LsaLookupFreeMemory
        void* rawLookPol = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupOpenLocalPolicy(&oa, 0x00000001U | 0x00000800U, &rawLookPol), "LsaLookupOpenLocalPolicy[live]");
        ScopedLsaLookupPolicy lookPol{ rawLookPol };
        ASSERT_NE(lookPol.Get(), nullptr);

        // LsaLookupGetDomainInfo (drop_to_0): live positive (AccountDomainInformation = 5 per LsaLookup.h) + null negative
        void* domInfo = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupGetDomainInfo(lookPol.Get(), 5 /*AccountDomainInformation*/, &domInfo), "LsaLookupGetDomainInfo[account_dom]");
        ScopedLsaLookupMem domInfoGuard{ domInfo };
        EXPECT_NE(domInfo, nullptr);
        ExpectNtErr(SH::InvokeLsaLookupGetDomainInfo(nullptr, 0, nullptr), "LsaLookupGetDomainInfo[null]");

        // LsaLookupTranslateSids (drop_to_0): live positive + null negative
        void* lkRef1 = nullptr;
        void* lkNames1 = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupTranslateSids(lookPol.Get(), 1U, sidArr, &lkRef1, &lkNames1), "LsaLookupTranslateSids[admins]");
        ScopedLsaLookupMem lkRefGuard1{ lkRef1 };
        ScopedLsaLookupMem lkNameGuard1{ lkNames1 };
        ExpectNtErr(SH::InvokeLsaLookupTranslateSids(nullptr, 0U, nullptr, nullptr, nullptr), "LsaLookupTranslateSids[null]");

        // LsaLookupTranslateNames (drop_to_0): live positive + null negative
        void* lkRef2 = nullptr;
        void* lkSids2 = nullptr;
        ExpectNtOk(SH::InvokeLsaLookupTranslateNames(lookPol.Get(), 0U, 1U, &luAdmin, &lkRef2, &lkSids2), "LsaLookupTranslateNames[admins]");
        ScopedLsaLookupMem lkRefGuard2{ lkRef2 };
        ScopedLsaLookupMem lkSidGuard2{ lkSids2 };
        ExpectNtErr(SH::InvokeLsaLookupTranslateNames(nullptr, 0U, 0U, nullptr, nullptr, nullptr), "LsaLookupTranslateNames[null]");
    }

    // LsaLookupUserAccountType (drop_to_0): live positive on Everyone SID + invalid buffer
    {
        std::uint32_t acctType = 0xFFFFFFFFU;
        ExpectNtOk(SH::InvokeLsaLookupUserAccountType(everyoneSid.data(), &acctType), "LsaLookupUserAccountType[everyone]");
        std::array<std::uint8_t, 32> badSid{};
        ExpectNtErr(SH::InvokeLsaLookupUserAccountType(badSid.data(), &acctType), "LsaLookupUserAccountType[bad_sid]");
    }

    // LsaIC* (drop_to_0, >= 2 calls each) & drop_to_1 LSA mutator/secret boundaries
    {
        std::array<std::uint16_t, 32> credW{};
        std::array<std::uint8_t, 64> ctxBuf{};
        std::uint64_t q1 = 0ULL;
        std::uint64_t q2 = 0ULL;
        std::uint32_t outU32 = 0U;
        ExpectNtErr(SH::InvokeLsaICLookupNamesWithCreds(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0, 0U, nullptr, nullptr, 0, nullptr), "LsaICLookupNamesWithCreds[null]");
        ExpectNtErr(SH::InvokeLsaICLookupNamesWithCreds(L"", credW.data(), 0U, 0U, ctxBuf.data(), 0U, 0, 0U, &q1, &q2, 0, &outU32), "LsaICLookupNamesWithCreds[empty]");

        void* icRef = nullptr;
        void* icOut = nullptr;
        ExpectNtErr(SH::InvokeLsaICLookupSids(nullptr, 0U, nullptr, nullptr, nullptr, 0, 0, 0U, nullptr), "LsaICLookupSids[null]");
        ExpectNtErr(SH::InvokeLsaICLookupSids(nullptr, 0U, ctxBuf.data(), &icRef, &icOut, 0, 0, 0U, &outU32), "LsaICLookupSids[empty]");

        ExpectNtErr(SH::InvokeLsaICLookupSidsWithCreds(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0, 0U, nullptr, nullptr, 0, nullptr), "LsaICLookupSidsWithCreds[null]");
        ExpectNtErr(SH::InvokeLsaICLookupSidsWithCreds(L"", credW.data(), 0U, 0U, ctxBuf.data(), 0U, 0, 0U, &icRef, &icOut, 0, &outU32), "LsaICLookupSidsWithCreds[empty]");

        // drop_to_1 LSA mutators/secrets (LSA_HANDLE is dereferenced at [handle+8]; pass nullptr for clean STATUS_INVALID_HANDLE!)
        ExpectNtErr(SH::InvokeLsaAddAccountRights(nullptr, everyoneSid.data(), nullptr, 0U), "LsaAddAccountRights[null]");
        void* hSec = nullptr;
        ExpectNtErr(SH::InvokeLsaCreateSecret(nullptr, nullptr, 0U, &hSec), "LsaCreateSecret[null]");
        ExpectNtErr(SH::InvokeLsaDelete(nullptr), "LsaDelete[null]");
        void* rightsBuf = nullptr;
        std::uint32_t rightsCnt = 0U;
        ExpectNtErr(SH::InvokeLsaEnumerateAccountRights(nullptr, everyoneSid.data(), &rightsBuf, &rightsCnt), "LsaEnumerateAccountRights[null]");
        ExpectNtErr(SH::InvokeLsaEnumerateAccountsWithUserRight(nullptr, nullptr, &rightsBuf, &rightsCnt), "LsaEnumerateAccountsWithUserRight[null]");
        ExpectNtErr(SH::InvokeLsaICLookupNames(nullptr, 0, 0U, nullptr, &icRef, &icOut, 0, 0, 0U, nullptr), "LsaICLookupNames[null]");
        ExpectNtErr(SH::InvokeLsaLookupManageSidNameMapping(1U, 0U, &icOut), "LsaLookupManageSidNameMapping[1]");
        ExpectNtErr(SH::InvokeLsaOpenSecret(nullptr, nullptr, 0U, &hSec), "LsaOpenSecret[null]");
        LARGE_INTEGER curTime{};
        LARGE_INTEGER oldTime{};
        ExpectNtErr(SH::InvokeLsaQuerySecret(nullptr, &icRef, &curTime, &icOut, &oldTime), "LsaQuerySecret[null]");
        ExpectNtErr(SH::InvokeLsaRemoveAccountRights(nullptr, everyoneSid.data(), 1U, nullptr, 0U), "LsaRemoveAccountRights[null]");
        ExpectNtErr(SH::InvokeLsaRetrievePrivateData(nullptr, nullptr, &icOut), "LsaRetrievePrivateData[null]");
        ExpectNtErr(SH::InvokeLsaSetInformationPolicy(nullptr, 3U, nullptr), "LsaSetInformationPolicy[null]");
        ExpectNtErr(SH::InvokeLsaSetSecret(nullptr, nullptr, nullptr), "LsaSetSecret[null]");
        ExpectNtErr(SH::InvokeLsaStorePrivateData(nullptr, nullptr, nullptr), "LsaStorePrivateData[null]");
    }

    // C. Credential Manager RAII: Marshal/Unmarshal + CredProtectA/Ex 2-phase + CredParseUserNameWithType + boundaries
    {
        LocalUsernameTargetA utA{ "cbnt_raii_user_a" };
        char* rawMarshA = nullptr;
        ExpectBoolTrue(SH::InvokeCredMarshalCredentialA(2U, &utA, &rawMarshA), "CredMarshalCredentialA[live]");
        ScopedCredMem marshAGuard{ rawMarshA };
        ASSERT_NE(rawMarshA, nullptr);
        std::uint32_t credTypeA = 0U;
        void* rawUnmA = nullptr;
        ExpectBoolTrue(SH::InvokeCredUnmarshalCredentialA(rawMarshA, &credTypeA, &rawUnmA), "CredUnmarshalCredentialA[live]");
        ScopedCredMem unmAGuard{ rawUnmA };
        EXPECT_EQ(credTypeA, 2U);

        LocalUsernameTargetW utW{ L"cbnt_raii_user_w" };
        wchar_t* rawMarshW = nullptr;
        ExpectBoolTrue(SH::InvokeCredMarshalCredentialW(2U, &utW, &rawMarshW), "CredMarshalCredentialW[live]");
        ScopedCredMem marshWGuard{ rawMarshW };
        ASSERT_NE(rawMarshW, nullptr);
        std::uint32_t credTypeW = 0U;
        void* rawUnmW = nullptr;
        ExpectBoolTrue(SH::InvokeCredUnmarshalCredentialW(rawMarshW, &credTypeW, &rawUnmW), "CredUnmarshalCredentialW[live]");
        ScopedCredMem unmWGuard{ rawUnmW };
        EXPECT_EQ(credTypeW, 2U);

        // CredProtectA -> CredUnprotectA (2-phase sizing + fill if DPAPI key present)
        char clearA[] = "CbntCredProtectA1";
        std::uint32_t protLenA = 0U;
        std::uint32_t protTypeA = 0U;
        ExpectBoolFalse(SH::InvokeCredProtectA(0, clearA, 17U, nullptr, &protLenA, &protTypeA), "CredProtectA[size]");
        if (protLenA > 0U && protLenA < 4096U)
        {
            std::vector<char> protBufA(static_cast<std::size_t>(protLenA) + 1U, '\0');
            std::uint32_t protCapA = protLenA + 1U;
            if (SH::InvokeCredProtectA(0, clearA, 17U, protBufA.data(), &protCapA, &protTypeA).value_or(0) != 0)
            {
                std::uint32_t unprotLenA = 64U;
                std::array<char, 64> unprotBufA{};
                ExpectBoolTrue(SH::InvokeCredUnprotectA(0, protBufA.data(), protCapA, unprotBufA.data(), &unprotLenA), "CredUnprotectA[live]");
            }
            else
            {
                std::uint32_t zeroLen = 0U;
                ExpectBoolFalse(SH::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &zeroLen), "CredUnprotectA[null]");
            }
        }
        else
        {
            std::uint32_t zeroLen = 0U;
            ExpectBoolFalse(SH::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &zeroLen), "CredUnprotectA[null_fallback]");
        }

        // CredProtectEx -> CredUnprotectEx (2-phase sizing + fill if DPAPI key present)
        wchar_t clearW[] = L"CbntCredProtectEx";
        std::uint32_t protLenEx = 0U;
        std::uint32_t protTypeEx = 0U;
        ExpectBoolFalse(SH::InvokeCredProtectEx(0U, clearW, 17U, nullptr, &protLenEx, &protTypeEx), "CredProtectEx[size]");
        if (protLenEx > 0U && protLenEx < 4096U)
        {
            std::vector<wchar_t> protBufEx(static_cast<std::size_t>(protLenEx) + 1U, L'\0');
            std::uint32_t protCapEx = protLenEx + 1U;
            if (SH::InvokeCredProtectEx(0U, clearW, 17U, protBufEx.data(), &protCapEx, &protTypeEx).value_or(0) != 0)
            {
                std::uint32_t unprotLenEx = 64U;
                std::array<wchar_t, 64> unprotBufEx{};
                ExpectBoolTrue(SH::InvokeCredUnprotectEx(0U, protBufEx.data(), protCapEx, unprotBufEx.data(), &unprotLenEx), "CredUnprotectEx[live]");
            }
            else
            {
                std::uint32_t zeroLen = 0U;
                ExpectBoolFalse(SH::InvokeCredUnprotectEx(0U, nullptr, 0U, nullptr, &zeroLen), "CredUnprotectEx[null]");
            }
        }
        else
        {
            std::uint32_t zeroLen = 0U;
            ExpectBoolFalse(SH::InvokeCredUnprotectEx(0U, nullptr, 0U, nullptr, &zeroLen), "CredUnprotectEx[null_fallback]");
        }

        // CredParseUserNameWithType (drop_to_0): live positive + null negative
        {
            wchar_t alphaUser[] = L"Alpha";
            LocalLsaUnicodeString userPart{};
            LocalLsaUnicodeString domPart{};
            std::int32_t userType = 0;
            ExpectNtOk(SH::InvokeCredParseUserNameWithType(alphaUser, &userPart, &domPart, &userType), "CredParseUserNameWithType[alpha]");
            ExpectNtErr(SH::InvokeCredParseUserNameWithType(nullptr, nullptr, nullptr, nullptr), "CredParseUserNameWithType[null]");
        }

        // CredReadByTokenHandle (drop_to_0): >= 2 calls
        {
            void* credOut = nullptr;
            ExpectBoolFalse(SH::InvokeCredReadByTokenHandle(0U, "CbntMissingTokenCredA", 1, 0, &credOut), "CredReadByTokenHandle[missingA]");
            ExpectBoolFalse(SH::InvokeCredReadByTokenHandle(0U, "CbntMissingTokenCredB", 1, 0, &credOut), "CredReadByTokenHandle[missingB]");
        }

        // CredReadDomainCredentialsA/W (drop_to_0): >= 2 calls each
        {
            std::array<std::uint8_t, 64> tiBuf{};
            std::uint32_t cnt = 0U;
            void** creds = nullptr;
            ExpectBoolFalse(SH::InvokeCredReadDomainCredentialsA(nullptr, 0U, &cnt, &creds), "CredReadDomainCredentialsA[null]");
            ExpectBoolFalse(SH::InvokeCredReadDomainCredentialsA(tiBuf.data(), 0U, &cnt, &creds), "CredReadDomainCredentialsA[empty_ti]");
            ExpectBoolFalse(SH::InvokeCredReadDomainCredentialsW(nullptr, 0U, &cnt, &creds), "CredReadDomainCredentialsW[null]");
            ExpectBoolFalse(SH::InvokeCredReadDomainCredentialsW(tiBuf.data(), 0U, &cnt, &creds), "CredReadDomainCredentialsW[empty_ti]");
        }

        // drop_to_1 Cred* 2nd distinct flows
        {
            ExpectBoolFalse(SH::InvokeCredBackupCredentials(0U, "CbntNone", nullptr, 0U, 0), "CredBackupCredentials[none]");
            ExpectBoolFalse(SH::InvokeCredRestoreCredentials("CbntNone", nullptr, 0U, 0), "CredRestoreCredentials[none]");
            ExpectBoolFalse(SH::InvokeCredDeleteA("CBNT_RAII_MISSING_A", 1U, 0U), "CredDeleteA[missing]");
            ExpectBoolFalse(SH::InvokeCredDeleteW(L"CBNT_RAII_MISSING_W", 1U, 0U), "CredDeleteW[missing]");

            std::uint32_t enumCnt = 0U;
            void** enumCreds = nullptr;
            ExpectBoolFalse(SH::InvokeCredEnumerateA("CBNT_NO_MATCH_FILTER_*", 0U, &enumCnt, &enumCreds), "CredEnumerateA[no_match]");
            ExpectBoolFalse(SH::InvokeCredEnumerateW(L"CBNT_NO_MATCH_FILTER_*", 0U, &enumCnt, &enumCreds), "CredEnumerateW[no_match]");

            void* outCred = nullptr;
            ExpectBoolFalse(SH::InvokeCredFindBestCredentialA("CBNT_RAII_BEST_A", 1U, 0U, &outCred), "CredFindBestCredentialA[missing]");
            ExpectBoolFalse(SH::InvokeCredFindBestCredentialW(L"CBNT_RAII_BEST_W", 1U, 0U, &outCred), "CredFindBestCredentialW[missing]");
            ExpectBoolFalse(SH::InvokeCredGetTargetInfoA("CBNT_RAII_TI_A", 0U, &outCred), "CredGetTargetInfoA[missing]");
            ExpectBoolFalse(SH::InvokeCredGetTargetInfoW(L"CBNT_RAII_TI_W", 0U, &outCred), "CredGetTargetInfoW[missing]");
            ExpectBoolFalse(SH::InvokeCredReadA("CBNT_RAII_READ_A", 1U, 0U, &outCred), "CredReadA[missing]");
            ExpectBoolFalse(SH::InvokeCredReadW(L"CBNT_RAII_READ_W", 1U, 0U, &outCred), "CredReadW[missing]");
            ExpectBoolFalse(SH::InvokeCredWriteA(nullptr, 1U), "CredWriteA[null_f1]");
            ExpectBoolFalse(SH::InvokeCredWriteW(nullptr, 1U), "CredWriteW[null_f1]");
            ExpectBoolFalse(SH::InvokeCredWriteDomainCredentialsA(nullptr, nullptr, 1U), "CredWriteDomainCredentialsA[null_f1]");
            ExpectBoolFalse(SH::InvokeCredWriteDomainCredentialsW(nullptr, nullptr, 1U), "CredWriteDomainCredentialsW[null_f1]");
        }
    }
}

// ============================================================================
// 4. Capabilities, Identity Providers, LocalRpc, ETW/Traces, and Ordinals
// ============================================================================
TEST(Func_Raii_SecHost, CapabilitiesIdpRpcEtwAndOrdinals)
{
    // A. Capabilities + Sharing SD + Transient SD + Embedded Isolation/Mitigation
    {
        std::uint8_t hasCap = 0xFFU;
        wchar_t capName[] = L"privateNetworkClientServer";
        ExpectNtOk(SH::InvokeCapabilityCheck(nullptr, capName, &hasCap), "CapabilityCheck[privateNet]");
        ExpectNtOk(SH::InvokeCapabilityCheckForSingleSessionSku(nullptr, capName, &hasCap), "CapabilityCheckForSingleSessionSku[privateNet]");

        wchar_t emptyCap[] = L"";
        ExpectHrErr(SH::InvokeRpcClientCapabilityCheck(nullptr), "RpcClientCapabilityCheck[null]");
        ExpectHrErr(SH::InvokeRpcClientCapabilityCheck(emptyCap), "RpcClientCapabilityCheck[empty]");

        void* shareSd = nullptr;
        ExpectNtErr(SH::InvokeBuildSecurityDescriptorForSharingAccess(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, 0U, nullptr), "BuildSecurityDescriptorForSharingAccess[null_out]");
        ExpectNtErr(SH::InvokeBuildSecurityDescriptorForSharingAccess(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, GENERIC_READ, &shareSd), "BuildSecurityDescriptorForSharingAccess[inv]");
        ExpectNtErr(SH::InvokeBuildSecurityDescriptorForSharingAccessEx(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, 0U, 0, nullptr), "BuildSecurityDescriptorForSharingAccessEx[null_out]");
        ExpectNtErr(SH::InvokeBuildSecurityDescriptorForSharingAccessEx(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, GENERIC_READ, 1, &shareSd), "BuildSecurityDescriptorForSharingAccessEx[inv]");

        void* transSd = nullptr;
        ExpectNtErr(SH::InvokeQueryTransientObjectSecurityDescriptor(0, nullptr, nullptr), "QueryTransientObjectSecurityDescriptor[null]");
        ExpectNtErr(SH::InvokeQueryTransientObjectSecurityDescriptor(0, L"", &transSd), "QueryTransientObjectSecurityDescriptor[empty]");

        std::array<std::uint64_t, 8> embBuf{};
        std::int32_t mitOut = 0;
        ExpectNtErr(SH::InvokeGetEmbeddedContainerIsolationPolicy(nullptr, nullptr), "GetEmbeddedContainerIsolationPolicy[null]");
        ExpectNtErr(SH::InvokeGetEmbeddedContainerIsolationPolicy(embBuf.data(), nullptr), "GetEmbeddedContainerIsolationPolicy[empty]");
        ExpectNtErr(SH::InvokeGetEmbeddedImageMitigationPolicy(nullptr, nullptr, nullptr, nullptr), "GetEmbeddedImageMitigationPolicy[null]");
        ExpectNtErr(SH::InvokeGetEmbeddedImageMitigationPolicy(nullptr, nullptr, nullptr, &mitOut), "GetEmbeddedImageMitigationPolicy[out_ptr]");
    }

    // B. Identity Providers + LocalRpc
    {
        std::array<std::uint64_t, 32> idpBuf1{};
        ExpectValEq(SH::InvokeGetDefaultIdentityProvider(idpBuf1.data()), 0ULL, "GetDefaultIdentityProvider[zeroed]");
        std::array<std::uint64_t, 32> idpBuf2{};
        idpBuf2[0] = 32ULL;
        ExpectValEq(SH::InvokeGetDefaultIdentityProvider(idpBuf2.data()), 0ULL, "GetDefaultIdentityProvider[sized32]");

        std::uint64_t idpEnumCtx = 0ULL;
        std::array<std::uint64_t, 16> idpEnumOut{};
        ExpectNtOk(SH::InvokeEnumerateIdentityProviders(&idpEnumCtx, 1U, idpEnumOut.data()), "EnumerateIdentityProviders[flags1]");
        ExpectVoidOk(SH::InvokeReleaseIdentityProviderEnumContext(static_cast<std::uintptr_t>(idpEnumCtx)), "ReleaseIdentityProviderEnumContext[live]");

        std::array<std::uint64_t, 2> zeroGuidQ{ 0ULL, 0ULL };
        std::uint32_t idpLen = 0U;
        ExpectWin32Err(SH::InvokeGetIdentityProviderInfoByGUID(nullptr, nullptr, nullptr), "GetIdentityProviderInfoByGUID[null]");
        ExpectWin32Err(SH::InvokeGetIdentityProviderInfoByGUID(zeroGuidQ.data(), nullptr, &idpLen), "GetIdentityProviderInfoByGUID[missing]");

        wchar_t missingIdp[] = L"CbntNonexistentIdp";
        ExpectWin32Err(SH::InvokeGetIdentityProviderInfoByName(nullptr, nullptr, nullptr), "GetIdentityProviderInfoByName[null]");
        ExpectWin32Err(SH::InvokeGetIdentityProviderInfoByName(missingIdp, nullptr, &idpLen), "GetIdentityProviderInfoByName[missing]");

        std::array<std::uint64_t, 8> rpcBuf1{};
        std::array<std::uint64_t, 8> rpcBuf2{};
        std::array<std::uint64_t, 8> rpcBuf3{};
        void* rpcOut = nullptr;
        ExpectHrErr(SH::InvokeLocalRpcBindingCreateWithSecurity(nullptr, nullptr, nullptr, L"CbntRpc", nullptr), "LocalRpcBindingCreateWithSecurity[null]");
        ExpectHrErr(SH::InvokeLocalRpcBindingCreateWithSecurity(rpcBuf1.data(), rpcBuf2.data(), rpcBuf3.data(), L"", &rpcOut), "LocalRpcBindingCreateWithSecurity[empty]");

        ExpectHrErr(SH::InvokeLocalRpcBindingSetAuthInfoEx(nullptr, nullptr), "LocalRpcBindingSetAuthInfoEx[null]");
        ExpectHrErr(SH::InvokeLocalRpcBindingSetAuthInfoEx(INVALID_HANDLE_VALUE, L""), "LocalRpcBindingSetAuthInfoEx[inv]");
    }

    // C. ETW EventAccess*, QueryAllTracesA/W (live positive!), OpenTraceFrom*, RegisterTraceGuidsA, and Trace*
    {
        GUID randGuid{ 0x6B223344U, 0x5566U, 0x7788U, { 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U } };
        std::uint32_t evAclLen = 0U;
        ExpectWin32Err(SH::InvokeEventAccessQuery(&randGuid, nullptr, &evAclLen), "EventAccessQuery[missing]");
        ExpectWin32Err(SH::InvokeEventAccessRemove(&randGuid), "EventAccessRemove[missing]");

        std::array<std::uint8_t, 32> badSid{};
        ExpectWin32Err(SH::InvokeEventAccessControl(&randGuid, 0U, nullptr, 0U, 0U), "EventAccessControl[null_sid]");
        ExpectWin32Err(SH::InvokeEventAccessControl(&randGuid, 1U, badSid.data(), 0U, 1U), "EventAccessControl[bad_sid]");

        // QueryAllTracesW & QueryAllTracesA: live positive ETW session enumeration + null boundary
        {
            constexpr std::size_t kSlotBytes = 2048U;
            constexpr std::uint32_t kInitialSlots = 64U;
            auto initSlots = [](std::vector<std::array<std::uint8_t, kSlotBytes>>& storage, std::vector<void*>& ptrs, std::uint32_t count)
            {
                storage.assign(count, {});
                ptrs.resize(count);
                for (std::uint32_t i = 0U; i < count; ++i)
                {
                    auto* p = std::bit_cast<EVENT_TRACE_PROPERTIES*>(storage[i].data());
                    p->Wnode.BufferSize = static_cast<ULONG>(kSlotBytes);
                    p->LoggerNameOffset = sizeof(EVENT_TRACE_PROPERTIES);
                    p->LogFileNameOffset = sizeof(EVENT_TRACE_PROPERTIES) + 512U;
                    ptrs[i] = p;
                }
            };

            std::vector<std::array<std::uint8_t, kSlotBytes>> slotsW;
            std::vector<void*> ptrsW;
            initSlots(slotsW, ptrsW, kInitialSlots);
            std::uint32_t loggerCountW = 0U;
            const auto rAllW = SH::InvokeQueryAllTracesW(ptrsW.data(), kInitialSlots, &loggerCountW);
            ASSERT_TRUE(rAllW.has_value());
            if (*rAllW == ERROR_MORE_DATA && loggerCountW > kInitialSlots && loggerCountW <= 512U)
            {
                initSlots(slotsW, ptrsW, loggerCountW);
                std::uint32_t loggerCountW2 = 0U;
                ExpectWin32Ok(SH::InvokeQueryAllTracesW(ptrsW.data(), loggerCountW, &loggerCountW2), "QueryAllTracesW[resized]");
            }
            else
            {
                ExpectWin32Ok(rAllW, "QueryAllTracesW[live]");
            }
            ExpectWin32Err(SH::InvokeQueryAllTracesW(nullptr, 0U, nullptr), "QueryAllTracesW[null]");

            std::vector<std::array<std::uint8_t, kSlotBytes>> slotsA;
            std::vector<void*> ptrsA;
            initSlots(slotsA, ptrsA, kInitialSlots);
            std::uint32_t loggerCountA = 0U;
            const auto rAllA = SH::InvokeQueryAllTracesA(ptrsA.data(), kInitialSlots, &loggerCountA);
            ASSERT_TRUE(rAllA.has_value());
            if (*rAllA == ERROR_MORE_DATA && loggerCountA > kInitialSlots && loggerCountA <= 512U)
            {
                initSlots(slotsA, ptrsA, loggerCountA);
                std::uint32_t loggerCountA2 = 0U;
                ExpectWin32Ok(SH::InvokeQueryAllTracesA(ptrsA.data(), loggerCountA, &loggerCountA2), "QueryAllTracesA[resized]");
            }
            else
            {
                ExpectWin32Ok(rAllA, "QueryAllTracesA[live]");
            }
            ExpectWin32Err(SH::InvokeQueryAllTracesA(nullptr, 0U, nullptr), "QueryAllTracesA[null]");
        }

        // OpenTraceFromFile / OpenTraceFromRealTimeLogger / OpenTraceFromRealTimeLoggerWithAllocationOptions (drop_to_0, >= 2 calls each)
        std::array<std::uint8_t, 512> traceOpts{};
        std::array<std::uint8_t, 512> traceHdr{};

        ExpectValIn(SH::InvokeOpenTraceFromFile(L"", traceOpts.data(), traceHdr.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromFile[empty]");
        ExpectValIn(SH::InvokeOpenTraceFromFile(L"Z:\\CbntNonexistentTrace.etl", traceOpts.data(), traceHdr.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromFile[missing]");

        ExpectValIn(SH::InvokeOpenTraceFromRealTimeLogger(L"", traceOpts.data(), traceHdr.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLogger[empty]");
        ExpectValIn(SH::InvokeOpenTraceFromRealTimeLogger(L"CbntNonexistentRealtimeLogger", traceOpts.data(), traceHdr.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLogger[missing]");

        ExpectValIn(
            SH::InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(L"", traceOpts.data(), 0U, INVALID_HANDLE_VALUE, traceHdr.data()),
            { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL },
            "OpenTraceFromRealTimeLoggerWithAllocationOptions[empty]");
        ExpectValIn(
            SH::InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(L"CbntNonexistentRealtimeLogger", traceOpts.data(), 0U, INVALID_HANDLE_VALUE, traceHdr.data()),
            { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL },
            "OpenTraceFromRealTimeLoggerWithAllocationOptions[missing]");

        // RegisterTraceGuidsA live positive + UnregisterTraceGuids
        std::uint64_t traceRegH = 0ULL;
        ExpectWin32Ok(
            SH::InvokeRegisterTraceGuidsA(std::bit_cast<void*>(&SecHostEtwCtrlCb), nullptr, &randGuid, 0U, nullptr, nullptr, nullptr, &traceRegH),
            "RegisterTraceGuidsA[live]");
        if (traceRegH != 0ULL)
        {
            ExpectWin32Ok(ADV::InvokeUnregisterTraceGuids(traceRegH), "UnregisterTraceGuids[dtor]");
        }

        // TraceQueryInformation (drop_to_0, >= 2 calls) + drop_to_1 Trace* 2nd boundaries
        std::uint32_t retLen = 0U;
        ExpectWin32Err(SH::InvokeTraceQueryInformation(0ULL, 0U, nullptr, 0U, nullptr), "TraceQueryInformation[null_ret]");
        ExpectWin32Err(SH::InvokeTraceQueryInformation(0ULL, 0U, nullptr, 0U, &retLen), "TraceQueryInformation[with_ret]");

        constexpr std::uint64_t kInvalidTrace = static_cast<std::uintptr_t>(~static_cast<std::uintptr_t>(0U));
        ExpectValIn(SH::InvokeOpenTraceFromBufferStream(traceOpts.data(), nullptr, nullptr), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromBufferStream[empty_opts]");
        ExpectValIn(SH::InvokeOpenTraceW(traceHdr.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[empty_hdr]");
        ExpectWin32Err(SH::InvokeCloseTrace(0ULL), "CloseTrace[zero]");
        ExpectWin32Err(SH::InvokeControlTraceA(0ULL, "CbntNonexistentSession", traceHdr.data(), 0U), "ControlTraceA[missing]");
        ExpectWin32Err(SH::InvokeControlTraceW(0ULL, L"CbntNonexistentSession", traceHdr.data(), 0U), "ControlTraceW[missing]");
        ExpectWin32Err(SH::InvokeEnableTraceEx2(0ULL, &randGuid, 1U, 4U, 0ULL, 0ULL, 0U, nullptr), "EnableTraceEx2[enable_zero]");
        FILETIME ftStart{};
        FILETIME ftEnd{};
        ExpectWin32Err(SH::InvokeProcessTrace(nullptr, 0U, &ftStart, &ftEnd), "ProcessTrace[zero_count]");
        ExpectWin32Err(SH::InvokeProcessTraceAddBufferToBufferStream(0ULL, traceHdr.data(), 0U), "ProcessTraceAddBufferToBufferStream[zero]");
        ExpectWin32Err(SH::InvokeQueryTraceProcessingHandle(kInvalidTrace, 1U, nullptr, 0U, nullptr, 0U, &retLen), "QueryTraceProcessingHandle[class1]");
        std::uint64_t startH = 0ULL;
        ExpectWin32Err(SH::InvokeStartTraceA(&startH, "CbntNonexistentSession", nullptr), "StartTraceA[null_props]");
        ExpectWin32Err(SH::InvokeStartTraceW(&startH, L"CbntNonexistentSession", nullptr), "StartTraceW[null_props]");
        ExpectWin32Err(SH::InvokeStopTraceW(0ULL, L"CbntNonexistentSession", nullptr), "StopTraceW[null_props]");
        ExpectWin32Err(SH::InvokeTraceConfigureLastBranchRecord(0ULL, 1U, nullptr, 0U), "TraceConfigureLastBranchRecord[cfg1]");
        ExpectWin32Err(SH::InvokeTraceSetInformation(0ULL, 1U, nullptr, 0U), "TraceSetInformation[class1]");
    }

    // D. SecHost Ordinals 1000 / 1001 / 1002 (drop_to_0, >= 2 calls each)
    {
        std::uint32_t evLost = 0U;
        std::uint32_t bufLost = 0U;
        ExpectWin32Err(SH::InvokeOrdinal_1000(0ULL, nullptr, nullptr), "Ordinal_1000[null]");
        ExpectWin32Err(SH::InvokeOrdinal_1000(0x41ULL, &evLost, &bufLost), "Ordinal_1000[invalid_handle]");

        std::array<std::uint64_t, 32> ord1Buf1{};
        std::uint32_t ord1Out1 = 0U;
        ExpectValEq(SH::InvokeOrdinal_1001(ord1Buf1.data(), 0U, &ord1Out1), 0ULL, "Ordinal_1001[zeroed]");
        std::array<std::uint64_t, 32> ord1Buf2{};
        ord1Buf2[0] = 32ULL;
        std::uint32_t ord1Out2 = 32U;
        ExpectValEq(SH::InvokeOrdinal_1001(ord1Buf2.data(), 0U, &ord1Out2), 0ULL, "Ordinal_1001[sized32]");

        std::array<std::uint64_t, 32> ord2Ctx1{};
        std::array<std::uint8_t, 256> ord2Data{};
        std::array<std::uint64_t, 32> ord2Ctx2{};
        std::array<std::uint64_t, 32> ord2Ctx3{};
        ExpectWin32Err(SH::InvokeOrdinal_1002(ord2Ctx1.data(), ord2Data.data(), 0, ord2Ctx2.data(), ord2Ctx3.data()), "Ordinal_1002[zeroed]");
        ord2Ctx1[0] = 32ULL;
        ord2Data[0] = 32U;
        ExpectWin32Err(SH::InvokeOrdinal_1002(ord2Ctx1.data(), ord2Data.data(), 0, ord2Ctx2.data(), ord2Ctx3.data()), "Ordinal_1002[sized32]");
    }
}
