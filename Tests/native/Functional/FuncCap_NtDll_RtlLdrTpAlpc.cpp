/// @file FuncCap_NtDll_RtlLdrTpAlpc.cpp
/// @brief Comprehensive multi-flow capability tests for remaining user-mode ntdll.dll exports:
///        all 9 ntdll data exports, Rtl*BitMap/InterlockedBitRun, CorrelationVector, Security
///        (CurrentUser/ACL/ACE/SD/SID), UTF8/OEM/GUID/IPv4/IPv6/Compress/Time/Context/Stack/Path/
///        PointerEncoding/Error/Env/Perf/Version/Heap/WNF/MemoryStream, Csr/ApiSet/Ldr/ETW/ALPC/
///        DbgPrint, and child-isolated RtlAddVectoredExceptionHandler/ContinueHandler.

#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/TestFixtures.h"
#include "Native/WindowsNative.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

struct LocalRtlBitMap
{
    std::uint32_t sizeOfBitMap;
    std::uint32_t* buffer;
};

struct LocalCorrelationVector
{
    char version;
    char vector[129];
};

void NTAPI LdrEnumCounter(void* /*entry*/, void* ctx, NtBoolean* stop)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        if (*cnt >= 4U && stop != nullptr) *stop = 1;
    }
}

LONG WINAPI ChildNtVeh(PEXCEPTION_POINTERS /*ep*/)
{
    return EXCEPTION_CONTINUE_SEARCH;
}

int ChildNtVectoredHandlers()
{
    const auto veh = InvokeRtlAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&ChildNtVeh));
    if (!veh.has_value() || *veh == nullptr)
    {
        return 1;
    }
    const auto vch = InvokeRtlAddVectoredContinueHandler(0U, std::bit_cast<void*>(&ChildNtVeh));
    if (!vch.has_value() || *vch == nullptr)
    {
        return 2;
    }
    const auto remVeh = InvokeRtlRemoveVectoredExceptionHandler(*veh);
    if (!remVeh.has_value() || *remVeh == 0U)
    {
        return 3;
    }
    const auto remVch = InvokeRtlRemoveVectoredContinueHandler(*vch);
    if (!remVch.has_value() || *remVch == 0U)
    {
        return 4;
    }
    return 92;
}

const ChildSpecRegistrar g_regNtVeh("cap_nt_veh_vch", &ChildNtVectoredHandlers);

} // namespace

// ============================================================================
// 1. All 9 ntdll Data Exports, BitMap, CorrelationVector, Security & Rtl* Utils
// ============================================================================
TEST(Func_CapNtDll, DataExportsBitMapCorrelationVectorSecurityAndStrings)
{
    // A. All 9 ntdll.dll data exports resolved and verified live
    const auto dCp = ResolveNlsAnsiCodePage();
    ASSERT_TRUE(dCp.has_value());
    ASSERT_NE(*dCp, nullptr);
    EXPECT_GT(**dCp, 0U);

    const auto dMb = ResolveNlsMbCodePageTag();
    ASSERT_TRUE(dMb.has_value());
    EXPECT_NE(*dMb, nullptr);

    const auto dOem = ResolveNlsMbOemCodePageTag();
    ASSERT_TRUE(dOem.has_value());
    EXPECT_NE(*dOem, nullptr);

    const auto dNtdll = ResolveRtlNtdllName();
    ASSERT_TRUE(dNtdll.has_value());
    EXPECT_NE(*dNtdll, nullptr);

    const auto dInit = ResolveLdrSystemDllInitBlock();
    ASSERT_TRUE(dInit.has_value());
    EXPECT_NE(*dInit, nullptr);

    const auto dInv = ResolveKiUserInvertedFunctionTable();
    EXPECT_TRUE(dInv.has_value());

    const auto dBias = ResolveRtlpFreezeTimeBias();
    EXPECT_TRUE(dBias.has_value());

    const auto dCfg = ResolveRtlpScpCfgNtdllExports();
    EXPECT_TRUE(dCfg.has_value());

    const auto dFlt = Resolve_fltused();
    ASSERT_TRUE(dFlt.has_value());
    EXPECT_NE(*dFlt, nullptr);

    // B. Rtl*BitMap + InterlockedBitRun + MSB/LSB
    std::array<std::uint32_t, 4> bmWords{};
    LocalRtlBitMap bm{ 128U, bmWords.data() };
    EXPECT_TRUE(InvokeRtlSetBit(&bm, 5U).has_value());
    EXPECT_EQ(bmWords[0] & (1U << 5U), (1U << 5U));
    EXPECT_TRUE(InvokeRtlClearBit(&bm, 5U).has_value());
    EXPECT_EQ(bmWords[0] & (1U << 5U), 0U);
    EXPECT_TRUE(InvokeRtlTestBit(std::bit_cast<ULongPtr>(&bm), 5U).has_value());

    EXPECT_TRUE(InvokeRtlInterlockedSetBitRun(&bm, 8U, 4U).has_value());
    EXPECT_EQ(bmWords[0] & 0x0F00U, 0x0F00U);
    EXPECT_TRUE(InvokeRtlInterlockedClearBitRun(&bm, std::bit_cast<const void*>(static_cast<std::uintptr_t>(8U)), 2U).has_value());
    EXPECT_EQ(bmWords[0] & 0x0F00U, 0x0C00U);
    CbNt::Testing::ExpectValEq(InvokeRtlInterlockedClearBitRunEx(&bm, 10U, 2U), 0xFFFFF3FFU, "InvokeRtlInterlockedClearBitRunEx");
    EXPECT_EQ(bmWords[0] & 0x0F00U, 0U);

    EXPECT_EQ(InvokeRtlFindClearBits(&bm, 4U, 0U).value_or(0xFFFFFFFFU), 0U);
    std::uint32_t startIdx = 0U;
    EXPECT_EQ(InvokeRtlFindLongestRunClear(&bm, &startIdx).value_or(0), 128);
    EXPECT_EQ(InvokeRtlFindMostSignificantBit(0x00000100ULL).value_or(-1), 8);
    EXPECT_EQ(InvokeRtlFindLeastSignificantBit(0x00000100ULL).value_or(-1), 8);

    // C. Rtl*CorrelationVector
    LocalCorrelationVector cv{};
    GUID cvGuid{ 0x10203040U, 0x5060U, 0x7080U, { 1, 2, 3, 4, 5, 6, 7, 8 } };
    EXPECT_EQ(InvokeRtlInitializeCorrelationVector(&cv, 2, &cvGuid).value_or(1U), 0U);
    EXPECT_EQ(InvokeRtlValidateCorrelationVector(&cv).value_or(1U), 0U);
    EXPECT_EQ(InvokeRtlIncrementCorrelationVector(&cv).value_or(1U), 0U);
    EXPECT_EQ(InvokeRtlExtendCorrelationVector(&cv).value_or(1U), 0U);

    // D. RtlOpenCurrentUser, RtlFormatCurrentUserKeyPath, ACL/ACE/SD/SID
    NtHandle hCu = nullptr;
    if (InvokeRtlOpenCurrentUser(KEY_READ, &hCu).value_or(-1) == 0 && hCu != nullptr)
    {
        ::CloseHandle(hCu);
    }
    UnicodeString cuPath{};
    if (InvokeRtlFormatCurrentUserKeyPath(std::bit_cast<AnsiString*>(&cuPath)).value_or(-1) == 0 && cuPath.buffer != nullptr)
    {
        EXPECT_GT(cuPath.length, 0U);
        ExpectVoidOk(InvokeRtlFreeUnicodeString(&cuPath), "RtlFreeUnicodeString[cuPath]");
    }

    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    void* worldSid = nullptr;
    CbNt::Testing::ExpectNtOk(InvokeRtlAllocateAndInitializeSid(&worldAuth, 1U, SECURITY_WORLD_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &worldSid), "InvokeRtlAllocateAndInitializeSid");
    ASSERT_NE(worldSid, nullptr);
    EXPECT_NE(InvokeRtlEqualPrefixSid(worldSid, worldSid).value_or(0), 0);
    EXPECT_EQ(static_cast<const void*>(InvokeRtlSubAuthorityCountSid(worldSid).value()), ::GetSidSubAuthorityCount(worldSid));
    EXPECT_EQ(static_cast<const void*>(InvokeRtlSubAuthoritySid(worldSid, 0U).value()), ::GetSidSubAuthority(worldSid, 0U));
    EXPECT_EQ(static_cast<const void*>(InvokeRtlIdentifierAuthoritySid(worldSid).value()), ::GetSidIdentifierAuthority(worldSid));

    std::array<std::uint8_t, 256> aclBuf{};
    ASSERT_NE(::InitializeAcl(std::bit_cast<PACL>(aclBuf.data()), static_cast<DWORD>(aclBuf.size()), ACL_REVISION), 0);
    EXPECT_EQ(InvokeRtlAddAccessAllowedAceEx(aclBuf.data(), ACL_REVISION, 0U, GENERIC_READ, worldSid).value_or(-1), 0);
    EXPECT_TRUE(InvokeRtlAddAccessDeniedAce(aclBuf.data(), ACL_REVISION, GENERIC_WRITE, worldSid).has_value());
    EXPECT_NE(InvokeRtlValidAcl(aclBuf.data()).value_or(0), 0);
    ACL_SIZE_INFORMATION asi{};
    EXPECT_EQ(InvokeRtlQueryInformationAcl(aclBuf.data(), &asi, sizeof(asi), 2U /*AclSizeInformation*/).value_or(-1), 0);
    EXPECT_EQ(asi.AceCount, 2U);
    void* acePtr = nullptr;
    EXPECT_EQ(InvokeRtlGetAce(aclBuf.data(), 0U, &acePtr).value_or(-1), 0);
    EXPECT_NE(acePtr, nullptr);
    void* freeAce = nullptr;
    EXPECT_NE(InvokeRtlFirstFreeAce(aclBuf.data(), &freeAce).value_or(0), 0);
    EXPECT_EQ(InvokeRtlDeleteAce(aclBuf.data(), 1U).value_or(-1), 0);

    std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH + 32U> sdBuf{};
    ASSERT_NE(::InitializeSecurityDescriptor(sdBuf.data(), SECURITY_DESCRIPTOR_REVISION), 0);
    EXPECT_EQ(InvokeRtlSetOwnerSecurityDescriptor(sdBuf.data(), worldSid, 0).value_or(-1), 0);
    void* gotOwner = nullptr;
    NtBoolean ownerDef = 1;
    EXPECT_EQ(InvokeRtlGetOwnerSecurityDescriptor(sdBuf.data(), &gotOwner, &ownerDef).value_or(-1), 0);
    EXPECT_EQ(gotOwner, worldSid);
    EXPECT_EQ(InvokeRtlSetGroupSecurityDescriptor(sdBuf.data(), worldSid, 0).value_or(-1), 0);
    void* gotGroup = nullptr;
    NtBoolean groupDef = 1;
    EXPECT_EQ(InvokeRtlGetGroupSecurityDescriptor(sdBuf.data(), &gotGroup, &groupDef).value_or(-1), 0);
    EXPECT_EQ(gotGroup, worldSid);
    ASSERT_NE(::SetSecurityDescriptorDacl(sdBuf.data(), TRUE, std::bit_cast<PACL>(aclBuf.data()), FALSE), 0);
    NtBoolean daclPres = 0, daclDef = 0;
    void* gotDacl = nullptr;
    EXPECT_EQ(InvokeRtlGetDaclSecurityDescriptor(sdBuf.data(), &daclPres, &gotDacl, &daclDef).value_or(-1), 0);
    EXPECT_NE(daclPres, 0U);
    EXPECT_EQ(InvokeRtlSetControlSecurityDescriptor(sdBuf.data(), SE_DACL_PROTECTED, SE_DACL_PROTECTED).value_or(-1), 0);
    std::uint16_t sdCtrl = 0U;
    std::uint32_t sdRev = 0U;
    EXPECT_EQ(InvokeRtlGetControlSecurityDescriptor(sdBuf.data(), &sdCtrl, &sdRev).value_or(-1), 0);
    EXPECT_NE(sdCtrl & SE_DACL_PROTECTED, 0U);

    std::array<std::uint8_t, 512> srSd{};
    std::uint32_t srLen = static_cast<std::uint32_t>(srSd.size());
    EXPECT_EQ(InvokeRtlMakeSelfRelativeSD(sdBuf.data(), std::bit_cast<std::uint32_t*>(srSd.data()), &srLen).value_or(-1), 0);
    CbNt::Testing::ExpectPtrNull(InvokeRtlFreeSid(worldSid), "RtlFreeSid");

    // E. UTF-8 / OEM / DuplicateUnicodeString / StringFromGUIDEx / IPv4Ex / IPv6Ex / Time / Context / Stack / Path / Pointer / Perf / Version / Heap / WNF
    AnsiString u8{};
    EXPECT_TRUE(InvokeRtlInitUTF8String(&u8, "HelloUTF8").has_value());
    EXPECT_EQ(u8.length, 9U);
    EXPECT_TRUE(InvokeRtlInitUTF8StringEx(&u8, "HiUTF8").has_value());
    EXPECT_EQ(u8.length, 6U);

    UnicodeString uFrom8{};
    ASSERT_EQ(InvokeRtlUTF8StringToUnicodeString(&uFrom8, &u8, 1U).value_or(-1), 0);
    AnsiString u8Back{};
    ASSERT_EQ(InvokeRtlUnicodeStringToUTF8String(&u8Back, &uFrom8, 1U).value_or(-1), 0);
    EXPECT_EQ(u8Back.length, 6U);
    EXPECT_TRUE(InvokeRtlFreeUTF8String(&u8Back).has_value());

    AnsiString oemStr{};
    ASSERT_EQ(InvokeRtlUnicodeStringToOemString(&oemStr, &uFrom8, 1).value_or(-1), 0);
    UnicodeString uFromOem{};
    ASSERT_EQ(InvokeRtlOemStringToUnicodeString(&uFromOem, &oemStr, 1U).value_or(-1), 0);
    EXPECT_TRUE(InvokeRtlFreeOemString(&oemStr).has_value());
    ExpectVoidOk(InvokeRtlFreeUnicodeString(&uFromOem), "RtlFreeUnicodeString[uFromOem]");

    UnicodeString dupUs{};
    ASSERT_EQ(InvokeRtlDuplicateUnicodeString(std::bit_cast<UnicodeString*>(static_cast<std::uintptr_t>(1U)), &uFrom8, &dupUs).value_or(-1), 0);
    ExpectVoidOk(InvokeRtlFreeUnicodeString(&dupUs), "RtlFreeUnicodeString[dupUs]");
    ExpectVoidOk(InvokeRtlFreeUnicodeString(&uFrom8), "RtlFreeUnicodeString[uFrom8]");

    UnicodeString guidUs{};
    ASSERT_EQ(InvokeRtlStringFromGUIDEx(&cvGuid, &guidUs, 1).value_or(-1), 0);
    EXPECT_GT(guidUs.length, 0U);
    ExpectVoidOk(InvokeRtlFreeUnicodeString(&guidUs), "RtlFreeUnicodeString[guidUs]");

    std::array<std::uint8_t, 4> ip4 = { 127, 0, 0, 1 };
    std::array<wchar_t, 64> ip4Str{};
    std::uint32_t ip4Len = 64U;
    EXPECT_EQ(InvokeRtlIpv4AddressToStringExW(ip4.data(), std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(0x5000U)), ip4Str.data(), &ip4Len).value_or(-1), 0);
    std::array<std::uint8_t, 4> ip4Parsed{};
    std::uint16_t ip4Port = 0U;
    EXPECT_EQ(InvokeRtlIpv4StringToAddressExW(ip4Str.data(), 0, ip4Parsed.data(), &ip4Port).value_or(-1), 0);
    EXPECT_EQ(ip4Parsed, ip4);

    std::array<std::uint8_t, 16> ip6{};
    ip6[15] = 1U;
    std::array<wchar_t, 96> ip6Str{};
    std::uint32_t ip6Len = 96U;
    EXPECT_EQ(InvokeRtlIpv6AddressToStringExW(ip6.data(), nullptr, nullptr, ip6Str.data(), &ip6Len).value_or(-1), 0);
    std::array<std::uint8_t, 16> ip6Parsed{};
    std::uint32_t ip6Scope = 0U;
    std::uint16_t ip6Port = 0U;
    EXPECT_EQ(InvokeRtlIpv6StringToAddressExW(ip6Str.data(), ip6Parsed.data(), &ip6Scope, &ip6Port).value_or(-1), 0);
    EXPECT_EQ(ip6Parsed, ip6);

    std::uint32_t rndSeed = 0x12345678U;
    CbNt::Testing::ExpectValNe(InvokeRtlRandom(&rndSeed), 0ULL, "InvokeRtlRandom");

    LARGE_INTEGER sysT{}, locT{}, backT{};
    ::GetSystemTimeAsFileTime(std::bit_cast<FILETIME*>(&sysT));
    EXPECT_EQ(InvokeRtlSystemTimeToLocalTime(&sysT, &locT).value_or(-1), 0);
    EXPECT_EQ(InvokeRtlLocalTimeToSystemTime(&locT, &backT).value_or(-1), 0);
    EXPECT_EQ(backT.QuadPart, sysT.QuadPart);

    CONTEXT capCtx{};
    EXPECT_TRUE(InvokeRtlCaptureContext(&capCtx).has_value());
    std::array<void*, 8> bt{};
    std::uint32_t btHash = 0U;
    EXPECT_GT(InvokeRtlCaptureStackBackTrace(0U, 8U, bt.data(), &btHash).value_or(0U), 0U);
    EXPECT_GT(InvokeRtlWalkFrameChain(bt.data(), 8U, 0U).value_or(0), 0);

    UnicodeString ntPath{};
    if (InvokeRtlDosPathNameToNtPathName_U_WithStatus(L"C:\\Windows\\System32", &ntPath, nullptr, nullptr).value_or(-1) == 0)
    {
        EXPECT_GT(ntPath.length, 0U);
        ExpectVoidOk(InvokeRtlFreeUnicodeString(&ntPath), "RtlFreeUnicodeString[ntPath]");
    }
    std::array<wchar_t, MAX_PATH> fullP{};
    EXPECT_GT(InvokeRtlGetFullPathName_U(L"C:\\Windows\\..\\Windows\\System32", static_cast<std::uint32_t>(fullP.size() * sizeof(wchar_t)), fullP.data(), nullptr).value_or(0), 0);
    EXPECT_NE(InvokeRtlIsDosDeviceName_U(L"NUL").value_or(0), 0);
    EXPECT_EQ(InvokeRtlIsDosDeviceName_U(L"regular.txt").value_or(1), 0);

    int ptrObj = 42;
    EXPECT_EQ(InvokeRtlDecodePointer(InvokeRtlEncodePointer(&ptrObj).value_or(nullptr)).value_or(nullptr), &ptrObj);
    EXPECT_EQ(InvokeRtlDecodeSystemPointer(InvokeRtlEncodeSystemPointer(&ptrObj).value_or(nullptr)).value_or(nullptr), &ptrObj);
    EXPECT_TRUE(InvokeRtlSetLastWin32Error(1234U).has_value());
    EXPECT_EQ(InvokeRtlGetLastWin32Error().value_or(0U), 1234U);
    EXPECT_TRUE(InvokeRtlGetLastNtStatus().has_value());

    std::wstring envKey = L"SystemRoot";
    UnicodeString envKeyUs{ static_cast<std::uint16_t>(envKey.size() * 2U), static_cast<std::uint16_t>((envKey.size() + 1U) * 2U), envKey.data() };
    std::array<wchar_t, 256> envValBuf{};
    UnicodeString envValUs{ 0U, static_cast<std::uint16_t>(envValBuf.size() * 2U), envValBuf.data() };
    EXPECT_EQ(InvokeRtlQueryEnvironmentVariable_U(nullptr, &envKeyUs, &envValUs).value_or(-1), 0);
    EXPECT_GT(envValUs.length, 0U);

    LARGE_INTEGER qpc{}, qpf{};
    EXPECT_NE(InvokeRtlQueryPerformanceCounter(&qpc).value_or(0U), 0U);
    EXPECT_NE(InvokeRtlQueryPerformanceFrequency(&qpf).value_or(0U), 0U);
    std::uint32_t vMaj = 0U, vMin = 0U, vBld = 0U;
    EXPECT_TRUE(InvokeRtlGetNtVersionNumbers(&vMaj, &vMin, &vBld).has_value());
    EXPECT_GE(vMaj, 10U);
    OSVERSIONINFOEXW ovi{};
    ovi.dwOSVersionInfoSize = sizeof(ovi);
    ovi.dwMajorVersion = 10U;
    const std::uint64_t cond = ::VerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL);
    EXPECT_EQ(InvokeRtlVerifyVersionInfo(&ovi, VER_MAJORVERSION, cond).value_or(-1), 0);

    HANDLE privH = ::HeapCreate(0U, 4096U, 0U);
    ASSERT_NE(privH, nullptr);
    EXPECT_EQ(InvokeRtlZeroHeap(privH, 0U).value_or(-1), 0);
    ::HeapDestroy(privH);
    CbNt::Testing::ExpectBoolTrue(InvokeRtlAllocateWnfSerializationGroup(), "InvokeRtlAllocateWnfSerializationGroup");
    std::array<std::uint8_t, 128> memStreamBuf{};
    EXPECT_TRUE(InvokeRtlInitMemoryStream(memStreamBuf.data()).has_value());
}

// ============================================================================
// 2. Csr, ApiSet, Ldr, ETW, ALPC Helpers, DbgPrint & Child Vectored Handlers
// ============================================================================
TEST(Func_CapNtDll, LdrEtwAlpcCsrApiSetDbgAndChildVectoredHandlers)
{
    // A. CsrGetProcessId & ApiSetQueryApiSetPresence / Ex
    EXPECT_GT(InvokeCsrGetProcessId().value_or(0), 0);
    std::wstring apiSet = L"api-ms-win-core-file-l1-1-0";
    UnicodeString apiUs{ static_cast<std::uint16_t>(apiSet.size() * 2U), static_cast<std::uint16_t>((apiSet.size() + 1U) * 2U), apiSet.data() };
    NtBoolean present = 0;
    EXPECT_EQ(InvokeApiSetQueryApiSetPresence(&apiUs, &present).value_or(-1), 0);
    EXPECT_NE(present, 0U);
    NtBoolean hosted = 0;
    EXPECT_TRUE(InvokeApiSetQueryApiSetPresenceEx(&apiUs, &present, std::bit_cast<ULongPtr>(&hosted)).has_value());

    // B. Ldr* read-only module queries
    std::wstring k32Name = L"kernel32.dll";
    UnicodeString k32Us{ static_cast<std::uint16_t>(k32Name.size() * 2U), static_cast<std::uint16_t>((k32Name.size() + 1U) * 2U), k32Name.data() };
    void* k32Base = nullptr;
    EXPECT_EQ(InvokeLdrGetDllHandleEx(1U /*UNCHANGED_REFCOUNT*/, nullptr, 0U, &k32Us, &k32Base).value_or(-1), 0);
    ASSERT_NE(k32Base, nullptr);
    std::string procStr = "GetCurrentProcessId";
    AnsiString procAs{ static_cast<std::uint16_t>(procStr.size()), static_cast<std::uint16_t>(procStr.size() + 1U), procStr.data() };
    void* procAddr = nullptr;
    EXPECT_EQ(InvokeLdrGetProcedureAddressEx(k32Base, &procAs, 0U, &procAddr, 0U).value_or(-1), 0);
    EXPECT_NE(procAddr, nullptr);

    void* ldrEntry = nullptr;
    EXPECT_EQ(InvokeLdrFindEntryForAddress(k32Base, &ldrEntry).value_or(-1), 0);
    EXPECT_NE(ldrEntry, nullptr);
    std::uint32_t ldrCnt = 0U;
    EXPECT_EQ(InvokeLdrEnumerateLoadedModules(nullptr, std::bit_cast<void*>(&LdrEnumCounter), &ldrCnt).value_or(-1), 0);
    EXPECT_GE(ldrCnt, 1U);
    std::uint32_t modNeeded = 0U;
    CbNt::Testing::ExpectNtErr(InvokeLdrQueryProcessModuleInformation(nullptr, 0U, &modNeeded), "InvokeLdrQueryProcessModuleInformation");
    EXPECT_GT(modNeeded, 0U);

    // C. EtwEvent* full provider lifecycle
    GUID prov{ 0x22334455U, 0x6677U, 0x8899U, { 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x10, 0x20 } };
    std::uint64_t regH = 0ULL;
    ASSERT_EQ(InvokeEtwEventRegister(&prov, nullptr, nullptr, &regH).value_or(-1), 0);
    struct LocalEtwDesc { std::uint16_t id; std::uint8_t ver; std::uint8_t ch; std::uint8_t lvl; std::uint8_t op; std::uint16_t task; std::uint64_t kw; };
    LocalEtwDesc ed{ 1U, 0U, 0U, 4U, 0U, 0U, 0ULL };
    CbNt::Testing::ExpectWin32Ok(InvokeEtwEventEnabled(regH, &ed), "InvokeEtwEventEnabled");
    CbNt::Testing::ExpectWin32Ok(InvokeEtwEventProviderEnabled(regH, 4U, 0ULL), "InvokeEtwEventProviderEnabled");
    EXPECT_EQ(InvokeEtwEventWrite(regH, &ed, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeEtwEventWriteEx(regH, &ed, 0ULL, 0U, nullptr, nullptr, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeEtwEventWriteString(regH, 4U, 0ULL, L"cbnt_nt_etw").value_or(1U), 0U);
    EXPECT_EQ(InvokeEtwEventWriteTransfer(regH, &ed, nullptr, nullptr, 0U, nullptr).value_or(1U), 0U);
    std::uint32_t etwOutSz = 0U;
    CbNt::Testing::ExpectWin32Err(InvokeEtwEnumerateProcessRegGuids(nullptr, 0U, &etwOutSz), "InvokeEtwEnumerateProcessRegGuids");
    EXPECT_EQ(InvokeEtwEventUnregister(regH).value_or(1U), 0U);

    // D. ALPC message attribute helpers & DbgPrint
    EXPECT_GT(InvokeAlpcMaxAllowedMessageLength().value_or(0U), 0U);
    const std::uint32_t hdrSz = InvokeAlpcGetHeaderSize(0x80000000U /*ALPC_MESSAGE_SECURITY_ATTRIBUTE*/).value_or(0U);
    EXPECT_GT(hdrSz, 0U);
    std::vector<std::uint8_t> attrBuf(hdrSz + 64U);
    std::size_t reqAttrSz = 0U;
    EXPECT_EQ(InvokeAlpcInitializeMessageAttribute(0x80000000U, std::bit_cast<std::uint32_t*>(attrBuf.data()), attrBuf.size(), &reqAttrSz).value_or(-1), 0);
    EXPECT_NE(InvokeAlpcGetMessageAttribute(std::bit_cast<ULongPtr>(attrBuf.data()), 0x80000000U).value_or(nullptr), nullptr);
    CbNt::Testing::ExpectValEq(InvokeDbgPrint(""), 0ULL, "InvokeDbgPrint");

    // E. Child-isolated Vectored Exception & Continue Handlers
    const auto rVeh = RunSelfChildProbe("cap_nt_veh_vch", 15000U);
    ASSERT_TRUE(rVeh.launched);
    EXPECT_EQ(rVeh.exitCode, 92U);
}

// ============================================================================
// 3. Pure Local ntdll CRT, Wide String, Path Split/Make, Math & PrefixTable
// ============================================================================
TEST(Func_CapNtDll, CrtWideStringMathPathAndPrefixTable)
{
    // A. VerSetConditionMask & Pfx* Prefix Table
    EXPECT_NE(InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL).value_or(0ULL), 0ULL);

    struct LocalPrefixTable { std::int16_t nodeTypeCode; std::int16_t nameLength; void* nextPrefixTree; };
    struct LocalPrefixEntry { std::int16_t nodeTypeCode; std::int16_t nameLength; void* nextPrefixTree; void* links[3]; AnsiString* prefix; };
    LocalPrefixTable pfxTbl{};
    EXPECT_TRUE(InvokePfxInitialize(std::bit_cast<ULongPtr>(&pfxTbl)).has_value());
    char pfxText[8] = "\\Device";
    AnsiString pfxName{ 7U, 8U, pfxText };
    LocalPrefixEntry pfxEnt{};
    EXPECT_NE(InvokePfxInsertPrefix(&pfxTbl, &pfxName, &pfxEnt).value_or(0U), 0U);
    char qText[16] = "\\Device\\Null";
    AnsiString qName{ 12U, 13U, qText };
    EXPECT_EQ(InvokePfxFindPrefix(&pfxTbl, &qName).value_or(0U), std::bit_cast<ULongPtr>(&pfxEnt));
    EXPECT_TRUE(InvokePfxRemovePrefix(std::bit_cast<ULongPtr>(&pfxTbl), &pfxEnt).has_value());

    // B. Numeric, Math, Char Case, Narrow & Wide String CRT exports in ntdll
    EXPECT_EQ(Invokeatoi("1234").value_or(0), 1234);
    EXPECT_EQ(Invokeatol("-567").value_or(0), -567);
    EXPECT_NEAR(Invoketan(0.0).value_or(1.0), 0.0, 1e-12);
    EXPECT_EQ(Invoketolower('Z').value_or(0), 'z');
    EXPECT_EQ(Invoketoupper('a').value_or(0), 'A');
    EXPECT_EQ(Invoketowlower(static_cast<std::uint16_t>(L'Q')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'q'));
    EXPECT_EQ(Invoketowupper(static_cast<std::uint16_t>(L'm')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'M'));
    EXPECT_NE(Invoke_errno().value_or(nullptr), nullptr);

    std::array<char, 32> nBuf{};
    const char* ntSuffix = "_NT";
    const char* xyzSuffix = "_XYZ";
    EXPECT_EQ(Invokestrcpy(nBuf.data(), "Hello").value_or(nullptr), nBuf.data());
    EXPECT_EQ(Invokestrcat(nBuf.data(), ntSuffix).value_or(nullptr), nBuf.data());
    EXPECT_EQ(std::string(nBuf.data()), "Hello_NT");
    std::array<char, 32> nBuf2{};
    EXPECT_EQ(Invokestrncpy(nBuf2.data(), nBuf.data(), 5U).value_or(nullptr), nBuf2.data());
    nBuf2[5] = '\0';
    EXPECT_EQ(Invokestrncat(nBuf2.data(), xyzSuffix, 2U).value_or(nullptr), nBuf2.data());
    EXPECT_EQ(std::string(nBuf2.data()), "Hello_X");

    std::array<wchar_t, 64> wBuf{};
    EXPECT_EQ(Invokewcscpy(wBuf.data(), L"Alpha").value_or(nullptr), wBuf.data());
    EXPECT_EQ(Invokewcscat(wBuf.data(), L"Beta").value_or(nullptr), wBuf.data());
    EXPECT_EQ(Invokewcslen(wBuf.data()).value_or(0U), 9U);
    EXPECT_EQ(Invokewcsnlen(wBuf.data(), 4U).value_or(0U), 4U);
    EXPECT_EQ(Invokewcscmp(wBuf.data(), L"AlphaBeta").value_or(1), 0);
    EXPECT_EQ(Invokewcsncmp(wBuf.data(), L"AlphaZZZ", 5U).value_or(1), 0);
    EXPECT_NE(Invokewcschr(wBuf.data(), L'B').value_or(nullptr), nullptr);
    EXPECT_NE(Invokewcsrchr(wBuf.data(), L'a').value_or(nullptr), nullptr);
    wchar_t subB[8] = L"Beta";
    EXPECT_NE(Invokewcsstr(wBuf.data(), subB).value_or(nullptr), nullptr);
    wchar_t ctrlA[8] = L"Al";
    EXPECT_EQ(Invokewcsspn(wBuf.data(), ctrlA).value_or(0U), 2U);
    wchar_t ctrlB[8] = L"B";
    EXPECT_EQ(Invokewcscspn(wBuf.data(), ctrlB).value_or(0U), 5U);
    EXPECT_NE(Invokewcspbrk(wBuf.data(), ctrlB).value_or(nullptr), nullptr);

    std::array<wchar_t, 64> wsBuf{};
    EXPECT_EQ(Invokewcscpy_s(wsBuf.data(), wsBuf.size(), L"One").value_or(-1), 0);
    EXPECT_EQ(Invokewcscat_s(wsBuf.data(), wsBuf.size(), L",Two").value_or(-1), 0);
    EXPECT_EQ(Invokewcsncat_s(wsBuf.data(), wsBuf.size(), L",Three", 4U).value_or(-1), 0);
    std::array<wchar_t, 32> wnBuf{};
    EXPECT_EQ(Invokewcsncpy(wnBuf.data(), L"CBNT123", 4U).value_or(nullptr), wnBuf.data());
    wnBuf[4] = L'\0';
    EXPECT_EQ(Invokewcsncat(wnBuf.data(), L"_OK!", 3U).value_or(nullptr), wnBuf.data());
    EXPECT_EQ(Invokewcsncpy_s(wnBuf.data(), wnBuf.size(), L"SAFE", 4U).value_or(-1), 0);

    wchar_t tokStr[32] = L"aa,bb";
    wchar_t tokDelim[4] = L",";
    wchar_t* tokCtx = nullptr;
    EXPECT_NE(Invokewcstok_s(tokStr, tokDelim, &tokCtx).value_or(nullptr), nullptr);
    wchar_t* endP = nullptr;
    EXPECT_EQ(Invokewcstol(L"-42", &endP, 10).value_or(0), -42);
    EXPECT_EQ(Invokewcstoul(L"255", &endP, 10).value_or(0U), 255U);

    std::array<wchar_t, 32> mbOut{};
    EXPECT_EQ(Invokembstowcs(mbOut.data(), "Test", 32U).value_or(SizeT{ 0U }), SizeT{ 4U });
    std::array<char, 32> wcOut{};
    EXPECT_EQ(Invokewcstombs(wcOut.data(), L"Test", 32U).value_or(SizeT{ 0U }), SizeT{ 4U });

    // C. Narrow & Wide _splitpath / _makepath
    std::array<char, 8> drv{};
    std::array<char, 64> dir{};
    std::array<char, 32> fn{};
    std::array<char, 16> ext{};
    EXPECT_TRUE(Invoke_splitpath("C:\\dir\\file.txt", drv.data(), dir.data(), fn.data(), ext.data()).has_value());
    EXPECT_EQ(std::string(fn.data()), "file");
    char splitSrcA[32] = "C:\\dir\\file.txt";
    EXPECT_EQ(Invoke_splitpath_s(splitSrcA, drv.data(), drv.size(), dir.data(), dir.size(), fn.data(), fn.size(), ext.data(), ext.size()).value_or(-1), 0);
    std::array<char, 128> mkA{};
    EXPECT_EQ(Invoke_makepath_s(mkA.data(), mkA.size(), drv.data(), dir.data(), fn.data(), ext.data()).value_or(-1), 0);

    std::array<wchar_t, 8> drvW{};
    std::array<wchar_t, 64> dirW{};
    std::array<wchar_t, 32> fnW{};
    std::array<wchar_t, 16> extW{};
    wchar_t splitSrcW[32] = L"C:\\dir\\file.txt";
    EXPECT_EQ(Invoke_wsplitpath_s(splitSrcW, drvW.data(), drvW.size(), dirW.data(), dirW.size(), fnW.data(), fnW.size(), extW.data(), extW.size()).value_or(-1), 0);
    std::array<wchar_t, 128> mkW{};
    EXPECT_EQ(Invoke_wmakepath_s(mkW.data(), mkW.size(), drvW.data(), dirW.data(), fnW.data(), extW.data()).value_or(-1), 0);
}

} // namespace CbNt::Native::Tests
