/// @file FuncRaii_NtDll_RtlSecurityMemProc.cpp
/// @brief Strongly-typed C++23 RAII functional tests for ntdll.dll Rtl* Security/ACL/SID/SD,
///        Memory/Heap/Sync/Atom/Perf/Version/Placeholder/Unwind/NonVolatile, Process/ActCtx/
///        FeatureConfig/FLS/ExtendedContext/Wow64, and Tp* ThreadPool routines.
/// @note Zero legacy slot-arena, zero legacy calibrated macros, zero Cap3Fixtures,
///       zero reinterpret_cast/const_cast, 100% Session-0/Session-1/Win32/x64/FPH safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "../Common/TestHelpers.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using Fix::ExpectBoolTrue;
using Fix::ExpectLowByteFalse;
using Fix::ExpectLowByteTrue;
using Fix::ExpectNt26340OrErr;
using Fix::ExpectNt26340OrIn;
using Fix::ExpectNtErr;
using Fix::ExpectNtOk;
using Fix::ExpectPtrNonNull;
using Fix::ExpectValEq;
using Fix::ExpectValNe;
using Fix::ExpectVoidOk;

struct RestrictedCallGuard
{
    Fix::ScopedRestrictedThreadToken token;
    template <typename T>
    [[nodiscard]] T End(T&& value) noexcept
    {
        ::RevertToSelf();
        return std::forward<T>(value);
    }
};

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
}

template <typename T, typename ErrT>
inline void CheckNtErrOrMissing(const std::expected<T, ErrT>& res, const char* const label)
{
    if (res.has_value())
    {
        ExpectNtErr(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
    }
}

struct RtlProcCallbacks
{
    static void __stdcall FlsDtor(void*) noexcept {}

    static void __stdcall WaitDoneCb(void* ctx, BOOLEAN) noexcept
    {
        if (ctx != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(ctx));
        }
    }

    static void __stdcall TpWorkMayRunLongCb(PTP_CALLBACK_INSTANCE pci, void* ctx, PTP_WORK) noexcept
    {
        auto* statusOut = static_cast<std::atomic<std::int32_t>*>(ctx);
        const auto rLong = NT::InvokeTpCallbackMayRunLong(pci);
        if (rLong.has_value() && *rLong >= 0)
        {
            statusOut->store(1, std::memory_order_release);
        }
    }

    static void __stdcall TpWorkIndependentCb(PTP_CALLBACK_INSTANCE pci, void* ctx, PTP_WORK) noexcept
    {
        auto* statusOut = static_cast<std::atomic<std::int32_t>*>(ctx);
        const auto rInd = NT::InvokeTpCallbackIndependent(pci);
        if (rInd.has_value() && *rInd >= 0)
        {
            statusOut->store(1, std::memory_order_release);
        }
    }
};

// ============================================================================
// 1. Security: ACL, ACE, SD, SID, Dominance, Hash, and SecurityAttributes
// ============================================================================

TEST(Func_Raii_NtDll_RtlSecurityMemProc, SecurityAclAceSdSidAndAttributes)
{
    Fix::ScopedSecurityDescriptor sd;
    ASSERT_TRUE(sd.Valid());

    // Build real ACL and exercise RtlAddAce, RtlGetAce, RtlFindAceByType, RtlGetAcesBufferSize, RtlDeleteAce
    {
        std::array<std::uint8_t, 512> aclBuf{};
        ExpectNtOk(NT::InvokeRtlCreateAcl(aclBuf.data(), static_cast<std::uint32_t>(aclBuf.size()), ACL_REVISION), "Sec_create_acl");
        ExpectNtOk(
            NT::InvokeRtlAddAccessAllowedAce(aclBuf.data(), ACL_REVISION, GENERIC_READ, sd.UserSid()),
            "Sec_add_allowed_ace");

        // RtlAddAce (0-byte no-op append + negative null)
        ExpectNtOk(NT::InvokeRtlAddAce(aclBuf.data(), ACL_REVISION, 0U, nullptr, 0U), "RtlAddAce_empty_list");
        ExpectNtErr(NT::InvokeRtlAddAce(nullptr, ACL_REVISION, 0U, nullptr, 0U), "RtlAddAce_null_acl");

        // RtlGetAce (index 0 valid + index 99 out of range)
        void* acePtr = nullptr;
        ExpectNtOk(NT::InvokeRtlGetAce(aclBuf.data(), 0U, &acePtr), "RtlGetAce_idx0");
        EXPECT_NE(acePtr, nullptr);
        ExpectNtErr(NT::InvokeRtlGetAce(aclBuf.data(), 99U, &acePtr), "RtlGetAce_oob");

        // RtlFindAceByType (present ACCESS_ALLOWED_ACE_TYPE=0 -> non-null; absent ACCESS_DENIED_ACE_TYPE=1 -> 0)
        std::uint32_t aceIdx = 0U;
        ExpectPtrNonNull(NT::InvokeRtlFindAceByType(aclBuf.data(), ACCESS_ALLOWED_ACE_TYPE, &aceIdx), "RtlFindAceByType_found");
        aceIdx = 0U;
        ExpectValEq(NT::InvokeRtlFindAceByType(aclBuf.data(), ACCESS_DENIED_ACE_TYPE, &aceIdx), 0ULL, "RtlFindAceByType_absent");

        // RtlGetAcesBufferSize (live ACL -> 0; null -> STATUS_INVALID_PARAMETER)
        std::uint32_t acesSz = 0U;
        ExpectNtOk(NT::InvokeRtlGetAcesBufferSize(aclBuf.data(), &acesSz), "RtlGetAcesBufferSize_live");
        EXPECT_GT(acesSz, 0U);
        ExpectNtErr(NT::InvokeRtlGetAcesBufferSize(nullptr, nullptr), "RtlGetAcesBufferSize_null");

        // RtlDeleteAce (index 0 valid + index 0 again now empty -> error)
        ExpectNtOk(NT::InvokeRtlDeleteAce(aclBuf.data(), 0U), "RtlDeleteAce_idx0");
        ExpectNtErr(NT::InvokeRtlDeleteAce(aclBuf.data(), 0U), "RtlDeleteAce_empty");

        // RtlAddResourceAttributeAce / Build-26340-only RtlAddMandatoryAccessAllowedAce / RtlAddMandatoryAppAccessAllowedAce
        std::uint32_t raRet = 0U;
        ExpectNtErr(
            NT::InvokeRtlAddResourceAttributeAce(aclBuf.data(), ACL_REVISION, 0U, 0U, sd.UserSid(), nullptr, &raRet),
            "RtlAddResourceAttributeAce_null_attr");
        ExpectNt26340OrIn(
            NT::InvokeRtlAddMandatoryAccessAllowedAce(
                aclBuf.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, sd.UserSid(), 0U),
            { 0 },
            "RtlAddMandatoryAccessAllowedAce_live");
        ExpectNt26340OrErr(
            NT::InvokeRtlAddMandatoryAccessAllowedAce(
                aclBuf.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(0xFFU)), 0U, sd.UserSid(), 0U),
            "RtlAddMandatoryAccessAllowedAce_bad_rev");
        ExpectNt26340OrErr(
            NT::InvokeRtlAddMandatoryAppAccessAllowedAce(
                aclBuf.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, sd.UserSid(), sd.UserSid(), 0U),
            "RtlAddMandatoryAppAccessAllowedAce_boundary");
    }

    // SecurityDescriptor getters, length, self-relative conversion, and RtlConvertToAutoInheritSecurityObject
    {
        std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> absSd{};
        ExpectNtOk(NT::InvokeRtlCreateSecurityDescriptor(absSd.data(), SECURITY_DESCRIPTOR_REVISION), "Sd_create_abs");

        std::array<std::uint8_t, 256> daclBuf{};
        ExpectNtOk(NT::InvokeRtlCreateAcl(daclBuf.data(), static_cast<std::uint32_t>(daclBuf.size()), ACL_REVISION), "Sd_create_dacl");
        ExpectNtOk(NT::InvokeRtlSetDaclSecurityDescriptor(absSd.data(), 1U, daclBuf.data(), 0U), "Sd_set_dacl");
        ASSERT_NE(::SetSecurityDescriptorOwner(absSd.data(), sd.UserSid(), FALSE), 0);
        ASSERT_NE(::SetSecurityDescriptorGroup(absSd.data(), sd.UserSid(), FALSE), 0);

        NT::NtBoolean present = 0U;
        NT::NtBoolean defaulted = 0U;
        void* daclOut = nullptr;
        ExpectNtOk(NT::InvokeRtlGetDaclSecurityDescriptor(absSd.data(), &present, &daclOut, &defaulted), "RtlGetDaclSecurityDescriptor_live");
        EXPECT_EQ(present, 1U);
        EXPECT_EQ(daclOut, daclBuf.data());

        void* ownerOut = nullptr;
        ExpectNtOk(NT::InvokeRtlGetOwnerSecurityDescriptor(absSd.data(), &ownerOut, &defaulted), "RtlGetOwnerSecurityDescriptor_live");
        EXPECT_EQ(ownerOut, sd.UserSid());

        void* groupOut = nullptr;
        ExpectNtOk(NT::InvokeRtlGetGroupSecurityDescriptor(absSd.data(), &groupOut, &defaulted), "RtlGetGroupSecurityDescriptor_live");
        EXPECT_EQ(groupOut, sd.UserSid());

        ExpectValNe(NT::InvokeRtlLengthSecurityDescriptor(absSd.data()), 0ULL, "RtlLengthSecurityDescriptor_live");

        // RtlMakeSelfRelativeSD: two-phase buffer sizing
        std::uint32_t srReq = 0U;
        ExpectNtErr(NT::InvokeRtlMakeSelfRelativeSD(absSd.data(), nullptr, &srReq), "RtlMakeSelfRelativeSD_size_query");
        EXPECT_GT(srReq, 0U);
        std::vector<std::uint8_t> srBuf(static_cast<std::size_t>(srReq) + 32U, 0U);
        std::uint32_t srCap = static_cast<std::uint32_t>(srBuf.size());
        ExpectNtOk(
            NT::InvokeRtlMakeSelfRelativeSD(absSd.data(), std::bit_cast<std::uint32_t*>(srBuf.data()), &srCap),
            "RtlMakeSelfRelativeSD_fill");

        // RtlSelfRelativeToAbsoluteSD2: negative tiny-size & null boundaries
        std::uint32_t abs2Sz = 0U;
        ExpectNtErr(NT::InvokeRtlSelfRelativeToAbsoluteSD2(0U, &abs2Sz), "RtlSelfRelativeToAbsoluteSD2_null_sd");
        ExpectNtErr(
            NT::InvokeRtlSelfRelativeToAbsoluteSD2(std::bit_cast<NT::SizeT>(srBuf.data()), &abs2Sz),
            "RtlSelfRelativeToAbsoluteSD2_zero_cap");

        // RtlConvertToAutoInheritSecurityObject (void wrapper): safe boundary with GENERIC_MAPPING
        GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
        void* autoSd1 = nullptr;
        void* autoSd2 = nullptr;
        ExpectVoidOk(
            NT::InvokeRtlConvertToAutoInheritSecurityObject(nullptr, srBuf.data(), &autoSd1, nullptr, 0U, &gm),
            "RtlConvertToAutoInheritSecurityObject_file");
        if (autoSd1 != nullptr)
        {
            ExpectNtOk(NT::InvokeRtlDeleteSecurityObject(&autoSd1), "RtlConvertToAutoInherit_free1");
        }
        ExpectVoidOk(
            NT::InvokeRtlConvertToAutoInheritSecurityObject(nullptr, srBuf.data(), &autoSd2, nullptr, 1U, &gm),
            "RtlConvertToAutoInheritSecurityObject_dir");
        if (autoSd2 != nullptr)
        {
            ExpectNtOk(NT::InvokeRtlDeleteSecurityObject(&autoSd2), "RtlConvertToAutoInherit_free2");
        }
    }

    // SID Creation, Dominance, Hash, Capability, and SecurityAttributes
    {
        wchar_t svcName[] = L"CbNtRaiiService";
        NT::UnicodeString svcUs = NT::MakeUnicodeString(svcName);
        std::array<std::uint8_t, 64> svcSid{};
        std::uint32_t svcSidLen = static_cast<std::uint32_t>(svcSid.size());
        ExpectNtOk(
            NT::InvokeRtlCreateServiceSid(&svcUs, std::bit_cast<std::uint16_t*>(svcSid.data()), &svcSidLen),
            "RtlCreateServiceSid_live");
        EXPECT_GT(svcSidLen, 0U);

        std::uint32_t vaSidLen = static_cast<std::uint32_t>(svcSid.size());
        ExpectNtErr(
            NT::InvokeRtlCreateVirtualAccountSid(&svcUs, 0U, std::bit_cast<std::uint16_t*>(svcSid.data()), &vaSidLen),
            "RtlCreateVirtualAccountSid_null_domain");

        // Mandatory label SIDs (Medium S-1-16-8192 vs Low S-1-16-4096) for RtlSidDominates
        SID_IDENTIFIER_AUTHORITY mlAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
        std::array<std::uint8_t, 32> lowSid{};
        std::array<std::uint8_t, 32> medSid{};
        ExpectNtOk(NT::InvokeRtlInitializeSid(lowSid.data(), &mlAuth, 1U), "SidDom_init_low");
        ExpectNtOk(NT::InvokeRtlInitializeSid(medSid.data(), &mlAuth, 1U), "SidDom_init_med");
        auto subLow = NT::InvokeRtlSubAuthoritySid(lowSid.data(), 0U);
        auto subMed = NT::InvokeRtlSubAuthoritySid(medSid.data(), 0U);
        ASSERT_TRUE(subLow.has_value() && *subLow != nullptr);
        ASSERT_TRUE(subMed.has_value() && *subMed != nullptr);
        **subLow = SECURITY_MANDATORY_LOW_RID;
        **subMed = SECURITY_MANDATORY_MEDIUM_RID;

        NT::NtBoolean domOut = 0U;
        ExpectNtOk(NT::InvokeRtlSidDominates(medSid.data(), lowSid.data(), &domOut), "RtlSidDominates_med_over_low");
        EXPECT_EQ(domOut, 1U);
        ExpectNtErr(NT::InvokeRtlSidDominates(sd.UserSid(), lowSid.data(), &domOut), "RtlSidDominates_non_label_sid");

        // RtlSidDominatesForTrust: trust SID vs non-trust SID negative boundaries
        ExpectNtErr(
            NT::InvokeRtlSidDominatesForTrust(lowSid.data(), medSid.data(), &domOut),
            "RtlSidDominatesForTrust_non_trust_sids");
        ExpectNtErr(
            NT::InvokeRtlSidDominatesForTrust(
                static_cast<const std::uint8_t*>(sd.UserSid()),
                static_cast<const std::uint8_t*>(sd.UserSid()), &domOut),
            "RtlSidDominatesForTrust_user_sids");

        // RtlSidHashInitialize & RtlSidHashLookup
        SID_AND_ATTRIBUTES sidAttr{};
        sidAttr.Sid = lowSid.data();
        sidAttr.Attributes = 0U;
        alignas(8) std::array<std::uint8_t, 512> hashTbl{};
        ExpectNtOk(NT::InvokeRtlSidHashInitialize(&sidAttr, 1U, hashTbl.data()), "RtlSidHashInitialize_live");
        ExpectNtErr(NT::InvokeRtlSidHashInitialize(nullptr, 1U, nullptr), "RtlSidHashInitialize_null");

        ExpectPtrNonNull(NT::InvokeRtlSidHashLookup(hashTbl.data(), lowSid.data()), "RtlSidHashLookup_found");
        ExpectValEq(NT::InvokeRtlSidHashLookup(hashTbl.data(), medSid.data()), 0ULL, "RtlSidHashLookup_absent");

        // RtlCapabilityCheckForSingleSessionSku & RtlpConvert*SecurityAttribute
        std::uint8_t hasCap = 0U;
        ExpectNtOk(
            NT::InvokeRtlCapabilityCheckForSingleSessionSku(
                nullptr, std::bit_cast<const std::uint16_t*>(&svcUs), &hasCap),
            "RtlCapabilityCheckForSingleSessionSku_live");
        ExpectNtErr(
            NT::InvokeRtlCapabilityCheckForSingleSessionSku(nullptr, nullptr, nullptr),
            "RtlCapabilityCheckForSingleSessionSku_null_out");
        ExpectNtErr(
            NT::InvokeRtlCapabilityCheckForSingleSessionSku(BogusNtHandle(), nullptr, nullptr),
            "RtlCapabilityCheckForSingleSessionSku_bad_null_out");

        std::uint32_t saLen = 0U;
        ExpectNtErr(NT::InvokeRtlpConvertAbsoluteToRelativeSecurityAttribute(nullptr, nullptr, &saLen), "RtlpConvertAbsToRelSecAttr_null");
        ExpectNtErr(NT::InvokeRtlpConvertRelativeToAbsoluteSecurityAttribute(nullptr, 0U, nullptr, &saLen), "RtlpConvertRelToAbsSecAttr_null");
    }
}

// ============================================================================
// 2. Sync, Atom, Heap, Perf, Version, Placeholders, Unwind, and NonVolatile
// ============================================================================

TEST(Func_Raii_NtDll_RtlSecurityMemProc, SyncAtomHeapPerfVersionAndPlaceholders)
{
    // RtlInitializeCriticalSectionEx / RtlValidateHeap / RtlInitBarrier / RtlWaitOnAddress / RtlDeregisterWaitEx
    {
        NT::RtlCriticalSection cs{};
        ExpectNtOk(NT::InvokeRtlInitializeCriticalSectionEx(&cs, 200U, 0U), "RtlInitializeCriticalSectionEx_spin");
        ExpectNtOk(NT::InvokeRtlDeleteCriticalSection(&cs), "RtlInitializeCriticalSectionEx_delete");

        Fix::ScopedPrivateHeap heap(65536U, 0U);
        ASSERT_TRUE(heap.Valid());
        ExpectLowByteTrue(NT::InvokeRtlValidateHeap(heap.Get(), 0U, nullptr), "RtlValidateHeap_private_heap");

        SYNCHRONIZATION_BARRIER barr{};
        ExpectNtOk(NT::InvokeRtlInitBarrier(&barr, 1, 0), "RtlInitBarrier_live");
        ExpectVoidOk(NT::InvokeRtlDeleteBarrier(&barr), "RtlInitBarrier_delete");
        ExpectNtErr(NT::InvokeRtlInitBarrier(nullptr, 0, 0), "RtlInitBarrier_null");

        std::uint32_t val = 7U;
        std::uint32_t cmp = 8U;
        LARGE_INTEGER to0{};
        to0.QuadPart = 0LL;
        ExpectNtOk(NT::InvokeRtlWaitOnAddress(&val, &cmp, sizeof(val), &to0), "RtlWaitOnAddress_mismatch_fast");

        Fix::ScopedSyncEvent srcEv(true, true);
        Fix::ScopedSyncEvent dstEv(true, false);
        NT::NtHandle waitH = nullptr;
        const auto rReg = NT::InvokeRtlRegisterWait(
            &waitH, srcEv.Get(), std::bit_cast<NT::ULongPtr>(&RtlProcCallbacks::WaitDoneCb),
            dstEv.Get(), 1000U, WT_EXECUTEONLYONCE);
        if (rReg.has_value() && *rReg >= 0 && waitH != nullptr)
        {
            ::WaitForSingleObject(dstEv.Get(), 3000U);
            ExpectNtOk(NT::InvokeRtlDeregisterWaitEx(waitH, INVALID_HANDLE_VALUE), "RtlDeregisterWaitEx_live");
        }
        else
        {
            ExpectNtErr(NT::InvokeRtlDeregisterWaitEx(nullptr, nullptr), "RtlDeregisterWaitEx_fallback");
        }
    }

    // Atom table lifecycle: RtlInitializeAtomPackage / RtlLookupAtomInAtomTable / RtlQueryAtomInAtomTable / RtlPinAtomInAtomTable / RtlEmptyAtomTable
    {
        ExpectNtOk(NT::InvokeRtlInitializeAtomPackage(0U), "RtlInitializeAtomPackage_zero");
        ExpectNtOk(NT::InvokeRtlInitializeAtomPackage(0x52414949U), "RtlInitializeAtomPackage_tag");

        void* atomTbl = nullptr;
        ExpectVoidOk(
            NT::InvokeRtlCreateAtomTable(37U, std::bit_cast<NT::ULongPtr>(&atomTbl)),
            "AtomTbl_create");
        ASSERT_NE(atomTbl, nullptr);

        wchar_t aName[] = L"CbNtRaiiAtomEntry";
        std::uint16_t aId = 0U;
        ExpectVoidOk(
            NT::InvokeRtlAddAtomToAtomTable(atomTbl, aName, std::bit_cast<const wchar_t*>(&aId)),
            "AtomTbl_add");
        EXPECT_NE(aId, 0U);

        std::uint16_t foundId = 0U;
        ExpectNtOk(
            NT::InvokeRtlLookupAtomInAtomTable(
                static_cast<std::uint32_t*>(atomTbl), aName, std::bit_cast<wchar_t*>(&foundId)),
            "RtlLookupAtomInAtomTable_live");
        EXPECT_EQ(foundId, aId);

        std::uint32_t usageCnt = 0U;
        std::uint32_t atomFlags = 0U;
        std::array<wchar_t, 64> qName{};
        std::uint32_t qLen = static_cast<std::uint32_t>(qName.size() * sizeof(wchar_t));
        ExpectNtOk(
            NT::InvokeRtlQueryAtomInAtomTable(atomTbl, aId, &usageCnt, &atomFlags, qName.data(), &qLen),
            "RtlQueryAtomInAtomTable_live");
        EXPECT_GE(usageCnt, 1U);
        ExpectNtErr(
            NT::InvokeRtlQueryAtomInAtomTable(nullptr, 0U, nullptr, nullptr, nullptr, nullptr),
            "RtlQueryAtomInAtomTable_null");

        ExpectNtOk(NT::InvokeRtlPinAtomInAtomTable(atomTbl, aId), "RtlPinAtomInAtomTable_live");
        ExpectNtOk(NT::InvokeRtlEmptyAtomTable(atomTbl, std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), "RtlEmptyAtomTable_all");
        ExpectNtErr(NT::InvokeRtlEmptyAtomTable(nullptr, nullptr), "RtlEmptyAtomTable_null");
        ExpectNtOk(NT::InvokeRtlDestroyAtomTable(static_cast<std::uint32_t*>(atomTbl)), "AtomTbl_destroy");
    }

    // Version, Perf, Error, CorrelationVector, Exports, Resources, SystemData, Placeholders
    {
        RTL_OSVERSIONINFOEXW ver{};
        ver.dwOSVersionInfoSize = sizeof(ver);
        ExpectNtOk(NT::InvokeRtlGetVersion(&ver), "RtlGetVersion_live");
        EXPECT_GE(ver.dwMajorVersion, 10U);

        const auto condMaskRes = NT::InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL);
        ASSERT_TRUE(condMaskRes.has_value());
        EXPECT_NE(*condMaskRes, 0ULL);
        ExpectNtOk(NT::InvokeRtlVerifyVersionInfo(&ver, VER_MAJORVERSION, *condMaskRes), "RtlVerifyVersionInfo_live");

        // RtlSwitchedVVI: manifest-aware VVI (>= 6 matches both unmanifested 6.2 and manifested 10.0+) + negative null
        RTL_OSVERSIONINFOEXW ver6{};
        ver6.dwOSVersionInfoSize = sizeof(ver6);
        ver6.dwMajorVersion = 6U;
        ExpectValEq(NT::InvokeRtlSwitchedVVI(&ver6, VER_MAJORVERSION, *condMaskRes), 0ULL, "RtlSwitchedVVI_match");
        ExpectValEq(NT::InvokeRtlSwitchedVVI(nullptr, 0U, 0ULL), 0xC000000DULL, "RtlSwitchedVVI_null");

        LARGE_INTEGER perfCnt{};
        LARGE_INTEGER perfFreq{};
        ExpectBoolTrue(NT::InvokeRtlQueryPerformanceCounter(&perfCnt), "RtlQueryPerformanceCounter_live");
        ExpectBoolTrue(NT::InvokeRtlQueryPerformanceFrequency(&perfFreq), "RtlQueryPerformanceFrequency_live");
        EXPECT_GT(perfFreq.QuadPart, 0LL);

        std::uint64_t outPerf = 0ULL;
        ExpectNtErr(NT::InvokeRtlConvertHostPerfCounterToPerfCounter(0ULL, 0ULL, &outPerf), "RtlConvertHostPerfCounter_zero");
        ExpectNtErr(NT::InvokeRtlConvertHostPerfCounterToPerfCounter(100ULL, 1ULL, &outPerf), "RtlConvertHostPerfCounter_nonzero");

        ExpectVoidOk(NT::InvokeRtlGetLastNtStatus(), "RtlGetLastNtStatus_live");
        ::SetLastError(ERROR_INVALID_DATA);
        ExpectValEq(NT::InvokeRtlGetLastWin32Error(), static_cast<std::uint64_t>(ERROR_INVALID_DATA), "RtlGetLastWin32Error_live");
        ExpectValEq(NT::InvokeRtlNtStatusToDosError(0), 0ULL, "RtlNtStatusToDosError_success");
        ExpectValEq(NT::InvokeRtlNtStatusToDosErrorNoTeb(0), 0ULL, "RtlNtStatusToDosErrorNoTeb_success");

        // RtlIncrementCorrelationVector: valid correlation vector "AAAAAAAAAAAAAAAA.0" -> "AAAAAAAAAAAAAAAA.1"
        struct LocalCorrVec
        {
            std::uint8_t Version;
            char Vector[129];
        };
        LocalCorrVec cv{};
        cv.Version = 1U;
        std::memcpy(cv.Vector, "AAAAAAAAAAAAAAAA.0", 19U);
        ExpectValEq(NT::InvokeRtlIncrementCorrelationVector(&cv), 0ULL, "RtlIncrementCorrelationVector_v1");
        EXPECT_STREQ(cv.Vector, "AAAAAAAAAAAAAAAA.1");

        void* const hNtdll = static_cast<void*>(::GetModuleHandleW(L"ntdll.dll"));
        ASSERT_NE(hNtdll, nullptr);
        ExpectPtrNonNull(NT::InvokeRtlFindExportedRoutineByName(hNtdll, "NtClose"), "RtlFindExportedRoutineByName_NtClose");

        // RtlCmEncodeMemIoResource / RtlIoEncodeMemIoResource / RtlQueryResourcePolicy
        std::array<std::uint8_t, 64> resDesc{};
        ExpectNtOk(NT::InvokeRtlCmEncodeMemIoResource(resDesc.data(), 3U /*CmResourceTypeMemory*/, 4096ULL, 0x100000ULL), "RtlCmEncodeMemIoResource_mem");
        ExpectNtErr(NT::InvokeRtlCmEncodeMemIoResource(resDesc.data(), 0U, 0ULL, 0ULL), "RtlCmEncodeMemIoResource_bad_type");

        ExpectNtOk(NT::InvokeRtlIoEncodeMemIoResource(resDesc.data(), 3U, 4096U, 4096U, 0x100000U, 0x10FFFFU, 0U, 0U, 0U, 0U), "RtlIoEncodeMemIoResource_mem");
        ExpectNtErr(NT::InvokeRtlIoEncodeMemIoResource(resDesc.data(), 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "RtlIoEncodeMemIoResource_bad_type");

        std::array<std::uint8_t, 32> polOut{};
        ExpectNtErr(NT::InvokeRtlQueryResourcePolicy(0U, 0U, polOut.data(), polOut.size()), "RtlQueryResourcePolicy_cls0");
        ExpectNtErr(NT::InvokeRtlQueryResourcePolicy(1U, 1U, polOut.data(), polOut.size()), "RtlQueryResourcePolicy_cls1");

        // RtlComputeImportTableHash / RtlLockModuleSection / RtlQueryModuleInformation / RtlFindMessage / RtlQueryInterfaceMemoryStream
        std::array<std::uint8_t, 32> impHash{};
        ExpectNtErr(NT::InvokeRtlComputeImportTableHash(nullptr, 0U, impHash.data()), "RtlComputeImportTableHash_null");
        ExpectNtErr(NT::InvokeRtlComputeImportTableHash(BogusNtHandle(), 1U, impHash.data()), "RtlComputeImportTableHash_bad_handle");

        ExpectNtErr(NT::InvokeRtlLockModuleSection(0U), "RtlLockModuleSection_zero");

        std::uint32_t modInfoLen = 0U;
        ExpectNtErr(NT::InvokeRtlQueryModuleInformation(&modInfoLen, 0U, nullptr), "RtlQueryModuleInformation_zero_elem");
        ExpectNtErr(NT::InvokeRtlQueryModuleInformation(&modInfoLen, 0xFFFFU, nullptr), "RtlQueryModuleInformation_bad_elem");

        void* msgEntry = nullptr;
        ExpectNtErr(NT::InvokeRtlFindMessage(hNtdll, 11U /*RT_MESSAGETABLE*/, 0x0409U, 0xDEADBEEFU, &msgEntry), "RtlFindMessage_missing_id");
        ExpectNtErr(NT::InvokeRtlFindMessage(hNtdll, 11U, 0U, 0xCAFEBABEU, &msgEntry), "RtlFindMessage_missing_neutral");

        GUID iid{ 0x11112222U, 0x3333U, 0x4444U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        void* ifaceOut = nullptr;
        ExpectNtErr(NT::InvokeRtlQueryInterfaceMemoryStream(nullptr, &iid, &ifaceOut), "RtlQueryInterfaceMemoryStream_null");
        ExpectNtErr(NT::InvokeRtlQueryInterfaceMemoryStream(resDesc.data(), &iid, &ifaceOut), "RtlQueryInterfaceMemoryStream_notimpl");

        // RtlQueryPropertyStore / RtlQueryProtectedPolicy / RtlQueryValidationRunlevel / RtlGetSessionProperties / RtlGetSystemGlobalData
        GUID iid2{ 0x55556666U, 0x7777U, 0x8888U, { 8U, 7U, 6U, 5U, 4U, 3U, 2U, 1U } };
        std::uint64_t psVal = 0ULL;
        ExpectNtErr(NT::InvokeRtlQueryPropertyStore(&iid, &psVal), "RtlQueryPropertyStore_missing_key1");
        ExpectNtErr(NT::InvokeRtlQueryPropertyStore(&iid2, &psVal), "RtlQueryPropertyStore_missing_key2");

        NT::ULongPtr protVal = 0U;
        ExpectNtErr(NT::InvokeRtlQueryProtectedPolicy(&iid, &protVal), "RtlQueryProtectedPolicy_missing");
        ExpectNtErr(NT::InvokeRtlQueryProtectedPolicy(&iid2, &protVal), "RtlQueryProtectedPolicy_missing2");

        wchar_t valRunName[] = L"CbNtRaiiValidation";
        NT::UnicodeString valRunUs = NT::MakeUnicodeString(valRunName);
        NT::UnicodeString emptyRunUs{};
        ExpectNtOk(NT::InvokeRtlQueryValidationRunlevel(&valRunUs), "RtlQueryValidationRunlevel_named");
        ExpectNtOk(NT::InvokeRtlQueryValidationRunlevel(&emptyRunUs), "RtlQueryValidationRunlevel_empty");

        std::array<std::uint64_t, 4> sessProps{};
        ExpectNtOk(NT::InvokeRtlGetSessionProperties(0U, sessProps.data()), "RtlGetSessionProperties_zero");
        ExpectNtOk(NT::InvokeRtlGetSessionProperties(1U, sessProps.data()), "RtlGetSessionProperties_one");

        std::array<std::uint8_t, 64> gDataBuf{};
        ExpectNtErr(NT::InvokeRtlGetSystemGlobalData(0U, gDataBuf.data(), static_cast<std::uint32_t>(gDataBuf.size())), "RtlGetSystemGlobalData_id0");
        ExpectNtErr(NT::InvokeRtlGetSystemGlobalData(0xFFFFU, gDataBuf.data(), 0U), "RtlGetSystemGlobalData_invalid_id");

        // RtlGetNativeSystemInformation / RtlGetPersistedStateLocation / RtlInitializeNtUserPfn
        ExpectNtErr(NT::InvokeRtlGetNativeSystemInformation(NT::SystemInformationClass::BasicInformation, 0U, 0U, 0U), "RtlGetNativeSystemInformation_zero");
        ExpectNtErr(NT::InvokeRtlGetNativeSystemInformation(NT::SystemInformationClass::ProcessorInformation, 1U, 1U, 1U), "RtlGetNativeSystemInformation_misaligned");

        std::array<wchar_t, 128> persBuf{};
        std::uint32_t persReq = 0U;
        ExpectNtErr(
            NT::InvokeRtlGetPersistedStateLocation(
                L"CbNtNonExistentStateId", L"CbNtMissingSubkey", nullptr, 0U, nullptr, nullptr, &persReq),
            "RtlGetPersistedStateLocation_missing_size");
        ExpectNtErr(
            NT::InvokeRtlGetPersistedStateLocation(
                L"CbNtNonExistentStateId", L"CbNtMissingSubkey", nullptr, 0U, persBuf.data(),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(persBuf.size() * sizeof(wchar_t))), &persReq),
            "RtlGetPersistedStateLocation_missing_buf");

        ExpectNtErr(NT::InvokeRtlInitializeNtUserPfn(nullptr, 0U, nullptr, 0U, nullptr, 0U), "RtlInitializeNtUserPfn_null");
        ExpectNtErr(NT::InvokeRtlInitializeNtUserPfn(gDataBuf.data(), 4U, gDataBuf.data(), 4U, gDataBuf.data(), 4U), "RtlInitializeNtUserPfn_small");

        // Placeholders & Enterprise Feature & EC Code
        ExpectLowByteFalse(NT::InvokeRtlIsCloudFilesPlaceholder(0U, 0U), "RtlIsCloudFilesPlaceholder_plain");
        ExpectLowByteTrue(NT::InvokeRtlIsCloudFilesPlaceholder(FILE_ATTRIBUTE_REPARSE_POINT, 0x9000001AU), "RtlIsCloudFilesPlaceholder_cloud");

        ExpectLowByteFalse(NT::InvokeRtlIsNonEmptyDirectoryReparsePointAllowed(0U), "RtlIsNonEmptyDirReparse_zero");
        ExpectLowByteTrue(NT::InvokeRtlIsNonEmptyDirectoryReparsePointAllowed(0x7FFFFFFFU), "RtlIsNonEmptyDirReparse_allowed");

        ExpectLowByteFalse(NT::InvokeRtlIsPartialPlaceholder(0U, 0U), "RtlIsPartialPlaceholder_plain");
        ExpectLowByteTrue(NT::InvokeRtlIsPartialPlaceholder(0x7FFFFFFFU, 0x7FFFFFFFU), "RtlIsPartialPlaceholder_partial");

        std::array<std::uint32_t, 8> fiBuf{};
        NT::NtBoolean isPart = 0U;
        ExpectValEq(NT::InvokeRtlIsPartialPlaceholderFileInfo(fiBuf.data(), 0U, &isPart), 0xBBULL, "RtlIsPartialPlaceholderFileInfo_unsupported");
        ExpectValEq(NT::InvokeRtlIsPartialPlaceholderFileInfo(fiBuf.data(), 256U, &isPart), 0x03ULL, "RtlIsPartialPlaceholderFileInfo_invalid_cls");

        ExpectValEq(NT::InvokeRtlIsFeatureEnabledForEnterprise(0U), 0x01ULL, "RtlIsFeatureEnabledForEnterprise_zero");
        ExpectValEq(NT::InvokeRtlIsFeatureEnabledForEnterprise(1U), 0x01ULL, "RtlIsFeatureEnabledForEnterprise_one");

        Fix::ScopedSyncEvent trustEv(true, false);
        ASSERT_TRUE(trustEv.Valid());
        NT::NtBoolean untrusted = 0U;
        ExpectValEq(NT::InvokeRtlIsUntrustedObject(trustEv.Get(), 0U, &untrusted), 0ULL, "RtlIsUntrustedObject_live_event");
        ExpectValEq(NT::InvokeRtlIsUntrustedObject(BogusNtHandle(), 1U, &untrusted), 0x0DULL, "RtlIsUntrustedObject_bad_handle");

        // x64-only: RtlIsEcCode / RtlFlushNonVolatileMemory* / RtlWriteNonVolatileMemory / RtlLookupFunctionEntry / RtlVirtualUnwind2
        const auto rEc1 = NT::InvokeRtlIsEcCode(0ULL);
        if (rEc1.has_value())
        {
            EXPECT_EQ(static_cast<std::uint32_t>(*rEc1) & 0xFFU, 0U);
        }
        else
        {
            EXPECT_EQ(rEc1.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        const auto rEc2 = NT::InvokeRtlIsEcCode(std::bit_cast<std::uintptr_t>(hNtdll));
        if (rEc2.has_value())
        {
            EXPECT_EQ(static_cast<std::uint32_t>(*rEc2) & 0xFFU, 0U);
        }
        else
        {
            EXPECT_EQ(rEc2.error().code, NT::NativeErrorCode::ExportNotFound);
        }

        CheckNtErrOrMissing(NT::InvokeRtlFlushNonVolatileMemory(nullptr, nullptr, 0U, 0U), "RtlFlushNonVolatileMemory_null");
        CheckNtErrOrMissing(NT::InvokeRtlFlushNonVolatileMemory(nullptr, nullptr, 1U, 1U), "RtlFlushNonVolatileMemory_bad_flags");

        CheckNtErrOrMissing(NT::InvokeRtlFlushNonVolatileMemoryRanges(nullptr, nullptr, 0U, 0U), "RtlFlushNonVolatileMemoryRanges_null");
        CheckNtErrOrMissing(NT::InvokeRtlFlushNonVolatileMemoryRanges(nullptr, nullptr, 1U, 1U), "RtlFlushNonVolatileMemoryRanges_bad_flags");

        CheckNtErrOrMissing(NT::InvokeRtlWriteNonVolatileMemory(nullptr, nullptr, nullptr, 0U, 0U), "RtlWriteNonVolatileMemory_null");
        CheckNtErrOrMissing(NT::InvokeRtlWriteNonVolatileMemory(nullptr, nullptr, nullptr, 1U, 1U), "RtlWriteNonVolatileMemory_bad_flags");

        std::uint64_t imgBaseOut = 0ULL;
        const auto rLfe1 = NT::InvokeRtlLookupFunctionEntry(0ULL, &imgBaseOut, nullptr);
        if (rLfe1.has_value())
        {
            EXPECT_EQ(*rLfe1, nullptr);
        }
        else
        {
            EXPECT_EQ(rLfe1.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        const auto rLfe2 = NT::InvokeRtlLookupFunctionEntry(1ULL, &imgBaseOut, nullptr);
        if (rLfe2.has_value())
        {
            EXPECT_EQ(*rLfe2, nullptr);
        }
        else
        {
            EXPECT_EQ(rLfe2.error().code, NT::NativeErrorCode::ExportNotFound);
        }

        NT::NtBoolean machUnw = 0U;
        std::uint64_t estFrame = 0ULL;
        std::uint64_t loLim = 0ULL;
        std::uint64_t hiLim = 0ULL;
        alignas(16) CONTEXT dummyCtx{};
        std::array<std::uint8_t, 256> ctxPtrs{};
        CheckNtErrOrMissing(
            NT::InvokeRtlVirtualUnwind2(1U, 1ULL, 1ULL, nullptr, &dummyCtx, &machUnw, nullptr, &estFrame, ctxPtrs.data(), &loLim, &hiLim, nullptr, 1U),
            "RtlVirtualUnwind2_flag1");
        CheckNtErrOrMissing(
            NT::InvokeRtlVirtualUnwind2(0xFFU, 0xFFULL, 0xFFULL, nullptr, &dummyCtx, &machUnw, nullptr, &estFrame, ctxPtrs.data(), &loLim, &hiLim, nullptr, 0xFFU),
            "RtlVirtualUnwind2_invalid_flags");

        // RtlQueryRegistryValues / RtlQueryRegistryValuesEx / RtlAddActionToRXact / RtlAddAttributeActionToRXact
        {
            ExpectNtErr(RestrictedCallGuard().End(NT::InvokeRtlQueryRegistryValues(0U, L"CbNtRaiiNone", nullptr, nullptr, nullptr)), "RtlQueryRegistryValues_missing");
            ExpectVoidOk(RestrictedCallGuard().End(NT::InvokeRtlQueryRegistryValuesEx(nullptr, L"CbNtRaiiNone", nullptr, nullptr, nullptr)), "RtlQueryRegistryValuesEx_missing");
        }
        ExpectNtErr(NT::InvokeRtlAddActionToRXact(nullptr, 0U, nullptr, 0U, nullptr, 0U), "RtlAddActionToRXact_null");
        ExpectNtErr(NT::InvokeRtlAddAttributeActionToRXact(nullptr, 0U, nullptr, 0U, nullptr, 0U, nullptr, 0U), "RtlAddAttributeActionToRXact_null");
    }
}

// ============================================================================
// 3. Process, ActivationContext, FLS, ExtendedContext, Features, Wow64, and Tp*
// ============================================================================

TEST(Func_Raii_NtDll_RtlSecurityMemProc, ActCtxProcessFlsFeaturesWow64AndThreadPool)
{
    // ActivationContext APIs
    {
        void* actCtx = nullptr;
        ExpectNtErr(NT::InvokeRtlCreateActivationContext(0U, nullptr, 0U, 0U, 0U, &actCtx), "RtlCreateActivationContext_null");
        NT::ULongPtr cookie = 0U;
        ExpectNtOk(NT::InvokeRtlActivateActivationContext(0U, nullptr, &cookie), "RtlActivateActivationContext_null_ctx");
        ExpectVoidOk(NT::InvokeRtlDeactivateActivationContext(0U, std::bit_cast<void*>(cookie)), "RtlActivateActCtx_cleanup");
        ExpectNtErr(NT::InvokeRtlActivateActivationContextEx(0U, nullptr, nullptr, &cookie), "RtlActivateActivationContextEx_null");
        ExpectNtErr(NT::InvokeRtlZombifyActivationContext(0U), "RtlZombifyActivationContext_zero");

        GUID secGuid{ 0x22223333U, 0x4444U, 0x5555U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        std::array<std::uint8_t, 128> secData{};
        ExpectNtErr(NT::InvokeRtlFindActivationContextSectionGuid(0U, 0U, 0U, &secGuid, secData.data()), "RtlFindActCtxSectionGuid_missing");
        ExpectNtErr(NT::InvokeRtlFindActivationContextSectionGuid(1U, 0U, 1U, &secGuid, secData.data()), "RtlFindActCtxSectionGuid_flag1");

        wchar_t secStr[] = L"CbNtNoSuchActCtxSection";
        NT::UnicodeString secUs = NT::MakeUnicodeString(secStr);
        ExpectNtErr(NT::InvokeRtlFindActivationContextSectionString(0U, nullptr, 0U, &secUs, secData.data()), "RtlFindActCtxSectionString_missing");
        ExpectNtErr(NT::InvokeRtlFindActivationContextSectionString(1U, nullptr, 1U, &secUs, secData.data()), "RtlFindActCtxSectionString_flag1");

        std::array<wchar_t, 64> appSetBuf{};
        NT::SizeT appSetReq = 0U;
        ExpectNtErr(
            NT::InvokeRtlQueryActivationContextApplicationSettings(
                0U, 0U, 0U, L"CbNtMissingSetting", appSetBuf.data(),
                std::bit_cast<const void*>(static_cast<std::uintptr_t>(appSetBuf.size())), &appSetReq),
            "RtlQueryActCtxAppSettings_missing");
        ExpectNtErr(
            NT::InvokeRtlQueryActivationContextApplicationSettings(0U, 0U, 0U, nullptr, nullptr, nullptr, &appSetReq),
            "RtlQueryActCtxAppSettings_null");

        NT::SizeT actInfoLen = 0U;
        ExpectNtErr(
            NT::InvokeRtlQueryInformationActivationContext(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)), nullptr, nullptr, 0U,
                secData.data(), std::bit_cast<void*>(secData.size()), &actInfoLen),
            "RtlQueryInformationActivationContext_bad_flags");
        ExpectNtErr(
            NT::InvokeRtlQueryInformationActivationContext(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)), nullptr, nullptr, 1U,
                secData.data(), std::bit_cast<void*>(secData.size()), &actInfoLen),
            "RtlQueryInformationActivationContext_bad_flags_cls1");

        // RtlQueryInformationActiveActivationContext (void wrapper)
        ExpectVoidOk(
            NT::InvokeRtlQueryInformationActiveActivationContext(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), secData.data(),
                std::bit_cast<void*>(secData.size()), std::bit_cast<NT::ULongPtr>(&actInfoLen)),
            "RtlQueryInformationActiveActivationContext_basic");
        ExpectVoidOk(
            NT::InvokeRtlQueryInformationActiveActivationContext(nullptr, nullptr, nullptr, 0U),
            "RtlQueryInformationActiveActivationContext_zero_probe");
    }

    // ProcessParameters, ProcessReflection, FLS, ExtendedContext, WorkOnBehalf, ThreadProfiling
    {
        wchar_t imgPath[] = L"C:\\Windows\\System32\\ntdll.dll";
        NT::UnicodeString imgUs = NT::MakeUnicodeString(imgPath);
        void* procParams = nullptr;
        ExpectNtOk(
            NT::InvokeRtlCreateProcessParameters(&procParams, &imgUs, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U),
            "RtlCreateProcessParameters_live");
        ASSERT_NE(procParams, nullptr);
        ExpectNtOk(NT::InvokeRtlDestroyProcessParameters(procParams), "RtlCreateProcessParameters_destroy");

        NT::NtHandle reflH = nullptr;
        ExpectNtErr(NT::InvokeRtlCreateProcessReflection(nullptr, 0U, 0U, 0U, nullptr, &reflH), "RtlCreateProcessReflection_null");

        // FLS: RtlFlsAllocEx + RtlFlsSetValue + RtlFlsGetValue + RtlFlsFree
        std::uint32_t flsIdx = 0U;
        std::uint32_t flsFlags = 0U;
        ExpectNtOk(
            NT::InvokeRtlFlsAllocEx(
                std::bit_cast<void*>(&RtlProcCallbacks::FlsDtor),
                std::bit_cast<NT::ULongPtr>(&flsFlags),
                std::bit_cast<NT::ULongPtr>(&flsIdx)),
            "RtlFlsAllocEx_live");
        void* flsValOut = nullptr;
        ExpectNtOk(NT::InvokeRtlFlsSetValue(flsIdx, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1357U))), "Fls_set_val");
        ExpectNtOk(NT::InvokeRtlFlsGetValue(flsIdx, &flsValOut), "RtlFlsGetValue_live");
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(flsValOut), 0x1357U);
        ExpectNtErr(NT::InvokeRtlFlsGetValue(0xFFFFFFFEU, &flsValOut), "RtlFlsGetValue_invalid_idx");
        ExpectVoidOk(NT::InvokeRtlFlsFree(flsIdx), "Fls_free");

        // ExtendedContext: RtlGetEnabledExtendedFeatures / RtlGetExtendedContextLength2 / RtlInitializeExtendedContext2
        const auto extFeats = NT::InvokeRtlGetEnabledExtendedFeatures(~0ULL);
        ASSERT_TRUE(extFeats.has_value());
        EXPECT_NE(*extFeats, 0ULL);

        std::uint32_t ctxLen = 0U;
        ExpectNtOk(NT::InvokeRtlGetExtendedContextLength2(CONTEXT_CONTROL, &ctxLen, 0ULL), "RtlGetExtendedContextLength2_live");
        EXPECT_GT(ctxLen, 0U);
        std::vector<std::uint8_t> rawCtxBuf(static_cast<std::size_t>(ctxLen) + 64U, 0U);
        const std::uintptr_t rawAddr = std::bit_cast<std::uintptr_t>(rawCtxBuf.data());
        void* const alignedCtx = std::bit_cast<void*>((rawAddr + 63U) & ~std::uintptr_t{ 63U });
        void* ctxExOut = nullptr;
        ExpectNtOk(
            NT::InvokeRtlInitializeExtendedContext2(
                alignedCtx, std::bit_cast<void*>(static_cast<std::uintptr_t>(CONTEXT_CONTROL)), &ctxExOut, 0ULL),
            "RtlInitializeExtendedContext2_live");

        // RtlGetThreadWorkOnBehalfTicket & RtlQueryThreadProfiling (void wrapper)
        std::uint64_t wobTicket = 0ULL;
        ExpectNtOk(NT::InvokeRtlGetThreadWorkOnBehalfTicket(&wobTicket, 0U), "RtlGetThreadWorkOnBehalfTicket_live");
        ExpectNtErr(NT::InvokeRtlGetThreadWorkOnBehalfTicket(&wobTicket, 0x7FFFFFFFU), "RtlGetThreadWorkOnBehalfTicket_bad_flags");

        NT::NtBoolean profEnabled = 0U;
        ExpectVoidOk(
            NT::InvokeRtlQueryThreadProfiling(std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(-2)), &profEnabled),
            "RtlQueryThreadProfiling_current_thread");
        ExpectVoidOk(
            NT::InvokeRtlQueryThreadProfiling(BogusNtHandle(), &profEnabled),
            "RtlQueryThreadProfiling_bad_handle");
    }

    // FeatureConfig, Wow64, and ThreadPool (TpQueryPoolStackInformation, TpCallbackMayRunLong, TpCallbackIndependent)
    {
        std::array<std::uint8_t, 64> featBuf{};
        ExpectValEq(NT::InvokeRtlGetFeatureToggleConfiguration(0U, 0ULL, featBuf.data()), 0ULL, "RtlGetFeatureToggleConfig_zero");
        ExpectValEq(NT::InvokeRtlGetFeatureToggleConfiguration(1U, 1ULL, featBuf.data()), 1ULL, "RtlGetFeatureToggleConfig_one");

        std::uint64_t featStamp = 0ULL;
        ExpectNtErr(NT::InvokeRtlQueryFeatureConfiguration(0U, 0U, &featStamp, featBuf.data()), "RtlQueryFeatureConfiguration_id0");
        ExpectNtErr(NT::InvokeRtlQueryFeatureConfiguration(0xFFFFFFFEU, 1U, &featStamp, featBuf.data()), "RtlQueryFeatureConfiguration_missing");

        NT::SizeT featCnt = 0U;
        ExpectNtErr(
            NT::InvokeRtlQueryAllFeatureConfigurations(0U, &featStamp, std::bit_cast<NT::ULongPtr>(featBuf.data()), std::bit_cast<NT::ULongPtr>(&featCnt)),
            "RtlQueryAllFeatureConfigurations_zero_cap");
        featCnt = 0U;
        ExpectNtErr(
            NT::InvokeRtlQueryAllInternalFeatureConfigurations(0U, &featStamp, std::bit_cast<NT::ULongPtr>(featBuf.data()), std::bit_cast<NT::ULongPtr>(&featCnt)),
            "RtlQueryAllInternalFeatureConfigurations_zero_cap");
        ExpectNtErr(
            NT::InvokeRtlQueryInternalFeatureConfiguration(0U, nullptr, &featStamp, featBuf.data()),
            "RtlQueryInternalFeatureConfiguration_id0");

        // Wow64 boundaries (RtlWow64GetCpuAreaInfo & RtlWow64GetThreadSelectorEntry are x64-only)
        ExpectNtErr(NT::InvokeRtlWow64CallFunction64(0U, 0U, 0U, 0U, 0U, 0U, 0U), "RtlWow64CallFunction64_zero");
        ExpectNtErr(NT::InvokeRtlWow64CallFunction64(1U, 1U, 0U, 0U, 0U, 0U, 0U), "RtlWow64CallFunction64_flag1");

        std::array<std::uint8_t, 64> cpuAreaOut{};
        CheckNtErrOrMissing(NT::InvokeRtlWow64GetCpuAreaInfo(cpuAreaOut.data(), 1U, cpuAreaOut.data()), "RtlWow64GetCpuAreaInfo_cls1");
        CheckNtErrOrMissing(NT::InvokeRtlWow64GetCpuAreaInfo(cpuAreaOut.data(), 0xFFU, cpuAreaOut.data()), "RtlWow64GetCpuAreaInfo_bad_cls");

        std::uint32_t selRet = 0U;
        CheckNtErrOrMissing(NT::InvokeRtlWow64GetThreadSelectorEntry(BogusNtHandle(), nullptr, 0U, nullptr), "RtlWow64GetThreadSelectorEntry_zero_len");
        CheckNtErrOrMissing(NT::InvokeRtlWow64GetThreadSelectorEntry(BogusNtHandle(), cpuAreaOut.data(), 0U, &selRet), "RtlWow64GetThreadSelectorEntry_bad_handle");

        // ThreadPool: real PTP_POOL -> TpQueryPoolStackInformation + separate live TpCallbackMayRunLong & TpCallbackIndependent + negative invalid
        // Note: ntdll!TpCallbackMayRunLong sets [pci+0x48]=1 and ntdll!TpCallbackIndependent requires [pci+0x48]==0 (else TppRaiseInvalidParameter 0xC000000D).
        PTP_POOL pool = ::CreateThreadpool(nullptr);
        ASSERT_NE(pool, nullptr);
        TP_POOL_STACK_INFORMATION stackInfo{};
        ExpectNtOk(NT::InvokeTpQueryPoolStackInformation(pool, &stackInfo), "TpQueryPoolStackInformation_live");
        ExpectNtErr(NT::InvokeTpQueryPoolStackInformation(nullptr, nullptr), "TpQueryPoolStackInformation_null");

        TP_CALLBACK_ENVIRON env{};
        ::InitializeThreadpoolEnvironment(&env);
        ::SetThreadpoolCallbackPool(&env, pool);

        std::atomic<std::int32_t> longOk{ 0 };
        PTP_WORK workLong = ::CreateThreadpoolWork(&RtlProcCallbacks::TpWorkMayRunLongCb, &longOk, &env);
        EXPECT_NE(workLong, nullptr);
        if (workLong != nullptr)
        {
            ::SubmitThreadpoolWork(workLong);
            ::WaitForThreadpoolWorkCallbacks(workLong, FALSE);
            ::CloseThreadpoolWork(workLong);
        }
        EXPECT_EQ(longOk.load(std::memory_order_acquire), 1);

        std::atomic<std::int32_t> indOk{ 0 };
        PTP_WORK workInd = ::CreateThreadpoolWork(&RtlProcCallbacks::TpWorkIndependentCb, &indOk, &env);
        EXPECT_NE(workInd, nullptr);
        if (workInd != nullptr)
        {
            ::SubmitThreadpoolWork(workInd);
            ::WaitForThreadpoolWorkCallbacks(workInd, FALSE);
            ::CloseThreadpoolWork(workInd);
        }
        EXPECT_EQ(indOk.load(std::memory_order_acquire), 1);

        ::DestroyThreadpoolEnvironment(&env);
        ::CloseThreadpool(pool);

        std::array<std::uint64_t, 64> bogusPci{};
        ExpectNtErr(NT::InvokeTpCallbackMayRunLong(bogusPci.data()), "TpCallbackMayRunLong_invalid");
        ExpectNtErr(NT::InvokeTpCallbackIndependent(bogusPci.data()), "TpCallbackIndependent_invalid");
    }
}

} // namespace
} // namespace CbNt::Native::Tests
