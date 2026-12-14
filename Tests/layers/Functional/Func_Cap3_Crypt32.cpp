/// @file Func_Cap3_Crypt32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `crypt32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Crypt32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Crypt32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Crypt32, Group_01)
{
    RaiiBank bank;
    // crypt32!Ordinal_1001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(bank.LiveModule<HINSTANCE>()), 0x1ULL, false, 0x0U, "Ordinal_1001[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(InvalidHandle<HINSTANCE>()), 0x1ULL, false, 0x0U, "Ordinal_1001[invalid_handle_scratch]");
    // crypt32!Ordinal_1002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1002(), 0x0ULL, false, 0x0U, "Ordinal_1002[zero_arg_idempotent]");
    // crypt32!Ordinal_1003
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1003(bank.Scratch<void*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1003[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1003(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const std::uint16_t*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1003[calib_typed_sized32]");
    // crypt32!Ordinal_1004
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1004(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 64U), bank.SizedStruct<HKEY*>(7U, 64U), bank.SizedStruct<std::uint32_t*>(8U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_1004[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1004(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 32U), bank.SizedStruct<HKEY*>(7U, 32U), bank.SizedStruct<std::uint32_t*>(8U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1004[calib_inv_h_sized32]");
    // crypt32!Ordinal_1005
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1005(bank.Scratch<void*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1005[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1005(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const std::uint16_t*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1005[calib_typed_sized32]");
    // crypt32!Ordinal_1006
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1006(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_1006[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1006(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1006[calib_inv_h_sized32]");
    // crypt32!Ordinal_1007
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1007(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1007[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1007(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1007[calib_typed_scratch]");
    // crypt32!Ordinal_1008
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1008(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 64U), bank.SizedStruct<HKEY*>(7U, 64U), bank.SizedStruct<std::uint32_t*>(8U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_1008[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1008(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 32U), bank.SizedStruct<HKEY*>(7U, 32U), bank.SizedStruct<std::uint32_t*>(8U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1008[calib_inv_h_sized32]");
    // crypt32!Ordinal_1009
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1009(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1009[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1009(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi), bank.Scratch<void**>(2U)), 0x6ULL, false, 0x0U, "Ordinal_1009[calib_typed_scratch]");
    // crypt32!Ordinal_1010
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1010(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_1010[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1010(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_1010[calib_inv_h_sized32]");
    // crypt32!Ordinal_1011
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1011(FromBits<HKEY>(0ULL)), 0x6ULL, false, 0x0U, "Ordinal_1011[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1011(FromBits<HKEY>(0ULL)), 0x6ULL, false, 0x0U, "Ordinal_1011[calib_inv_h_zero]");
    // crypt32!Ordinal_2000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2000(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, true, 0x80092002U, "Ordinal_2000[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2000(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void**>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U)), 0x0ULL, true, 0x80092002U, "Ordinal_2000[calib_typed_sized32]");
    // crypt32!CertAddCRLContextToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCRLContextToStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "CertAddCRLContextToStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCRLContextToStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, true, 0x2U, "CertAddCRLContextToStore[calib_typed_sized32]");
    // crypt32!CertAddCRLLinkToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCRLLinkToStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "CertAddCRLLinkToStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCRLLinkToStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, true, 0x80070057U, "CertAddCRLLinkToStore[calib_typed_sized32]");
    // crypt32!CertAddCTLContextToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCTLContextToStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "CertAddCTLContextToStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCTLContextToStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, true, 0x2U, "CertAddCTLContextToStore[calib_typed_sized32]");
    // crypt32!CertAddCTLLinkToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCTLLinkToStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "CertAddCTLLinkToStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCTLLinkToStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, true, 0x80070057U, "CertAddCTLLinkToStore[calib_typed_sized32]");
    // crypt32!CertAddCertificateLinkToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCertificateLinkToStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "CertAddCertificateLinkToStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddCertificateLinkToStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, true, 0x80070057U, "CertAddCertificateLinkToStore[calib_typed_sized32]");
    // crypt32!CertAddEncodedCRLToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCRLToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<const std::uint8_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0x2U, "CertAddEncodedCRLToStore[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCRLToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<const std::uint8_t*>(2U, 0ULL), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0x2U, "CertAddEncodedCRLToStore[calib_typed_scratch]");
    // crypt32!CertAddEncodedCTLToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCTLToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<const std::uint8_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0xDU, "CertAddEncodedCTLToStore[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCTLToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<const std::uint8_t*>(2U, 0ULL), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0xDU, "CertAddEncodedCTLToStore[calib_typed_scratch]");
    // crypt32!CertAddEncodedCertificateToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0x2U, "CertAddEncodedCertificateToStore[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, true, 0x2U, "CertAddEncodedCertificateToStore[calib_typed_scratch]");
    // crypt32!CertAddEncodedCertificateToSystemStoreA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToSystemStoreA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, true, 0x8009310BU, "CertAddEncodedCertificateToSystemStoreA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToSystemStoreA(FromPtr<const char*>(kSampleAnsi), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, true, 0x8009310BU, "CertAddEncodedCertificateToSystemStoreA[calib_typed_sized32]");
    // crypt32!CertAddEncodedCertificateToSystemStoreW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToSystemStoreW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, true, 0x8009310BU, "CertAddEncodedCertificateToSystemStoreW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEncodedCertificateToSystemStoreW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, true, 0x8009310BU, "CertAddEncodedCertificateToSystemStoreW[calib_typed_scratch]");
    // crypt32!CertAddEnhancedKeyUsageIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddEnhancedKeyUsageIdentifier(FromBits<const void*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, true, 0x57U, "CertAddEnhancedKeyUsageIdentifier[size_query_zero_buf]");
    // crypt32!CertAddRefServerOcspResponse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddRefServerOcspResponse(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "CertAddRefServerOcspResponse[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddRefServerOcspResponse(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "CertAddRefServerOcspResponse[calib_typed_sized32]");
    // crypt32!CertAddRefServerOcspResponseContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddRefServerOcspResponseContext(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "CertAddRefServerOcspResponseContext[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddRefServerOcspResponseContext(bank.SizedStruct<const void*>(0U, 32U)), 0x0ULL, false, 0x0U, "CertAddRefServerOcspResponseContext[calib_typed_sized32]");
}

TEST(Func_Cap3_Crypt32, Group_02)
{
    RaiiBank bank;
    // crypt32!CertAddSerializedElementToStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddSerializedElementToStore(bank.Scratch<void*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void**>(7U)), 0x0ULL, true, 0x80092004U, "CertAddSerializedElementToStore[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertAddSerializedElementToStore(bank.Scratch<void*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void**>(7U)), 0x0ULL, true, 0x80092004U, "CertAddSerializedElementToStore[calib_typed_scratch]");
    // crypt32!CertCloseServerOcspResponse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCloseServerOcspResponse(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CertCloseServerOcspResponse[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCloseServerOcspResponse(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CertCloseServerOcspResponse[null_ptr_flag1]");
    // crypt32!CertCompareCertificate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCompareCertificate(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertCompareCertificate[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCompareCertificate(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertCompareCertificate[calib_typed_scratch]");
    // crypt32!CertCompareCertificateName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCompareCertificateName(FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertCompareCertificateName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCompareCertificateName(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertCompareCertificateName[calib_NullOrEmpty]");
    // crypt32!CertCompareIntegerBlob
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCompareIntegerBlob(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U)), 0x1ULL, false, 0x0U, "CertCompareIntegerBlob[calib_NullOrEmpty]");
    // crypt32!CertComparePublicKeyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertComparePublicKeyInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertComparePublicKeyInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertComparePublicKeyInfo(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "CertComparePublicKeyInfo[calib_typed_scratch]");
    // crypt32!CertControlStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertControlStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(3U)), 0x0ULL, true, 0x78U, "CertControlStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertControlStore(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 32U)), 0x0ULL, true, 0x78U, "CertControlStore[calib_typed_sized32]");
    // crypt32!CertCreateCRLContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCRLContext(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, true, 0x80070057U, "CertCreateCRLContext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCRLContext(FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertCreateCRLContext[invalid_handle_scratch]");
    // crypt32!CertCreateCertificateChainEngine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCertificateChainEngine(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x80070057U, "CertCreateCertificateChainEngine[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCertificateChainEngine(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x80070057U, "CertCreateCertificateChainEngine[invalid_handle_scratch]");
    // crypt32!CertCreateCertificateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCertificateContext(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, true, 0x80070057U, "CertCreateCertificateContext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateCertificateContext(FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertCreateCertificateContext[invalid_handle_scratch]");
    // crypt32!CertCreateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateContext(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(5U, 256U)), 0x0ULL, true, 0x80070057U, "CertCreateContext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertCreateContext(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U)), 0x0ULL, true, 0x80070057U, "CertCreateContext[invalid_handle_scratch]");
    // crypt32!CertDeleteCRLFromStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDeleteCRLFromStore(FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertDeleteCRLFromStore[null_zero]");
    // crypt32!CertDeleteCTLFromStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDeleteCTLFromStore(FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertDeleteCTLFromStore[null_zero]");
    // crypt32!CertDeleteCertificateFromStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDeleteCertificateFromStore(FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertDeleteCertificateFromStore[null_zero]");
    // crypt32!CertDuplicateCRLContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDuplicateCRLContext(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CertDuplicateCRLContext[calib_null_zero]");
    // crypt32!CertDuplicateCTLContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDuplicateCTLContext(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CertDuplicateCTLContext[calib_null_zero]");
    // crypt32!CertDuplicateCertificateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertDuplicateCertificateContext(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CertDuplicateCertificateContext[calib_null_zero]");
    // crypt32!CertEnumCRLsInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumCRLsInStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, true, 0x80070057U, "CertEnumCRLsInStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumCRLsInStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U)), 0x0ULL, true, 0x80070057U, "CertEnumCRLsInStore[calib_typed_sized32]");
    // crypt32!CertEnumCTLsInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumCTLsInStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, true, 0x80070057U, "CertEnumCTLsInStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumCTLsInStore(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U)), 0x0ULL, true, 0x80070057U, "CertEnumCTLsInStore[calib_typed_sized32]");
    // crypt32!CertEnumSubjectInSortedCTL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumSubjectInSortedCTL(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void**>(1U), bank.SizedStruct<const void*>(2U, 256U), bank.SizedStruct<const void*>(3U, 256U)), 0x0ULL, false, 0x0U, "CertEnumSubjectInSortedCTL[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertEnumSubjectInSortedCTL(bank.Scratch<const void*>(0U), bank.Scratch<void**>(1U), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x0U, "CertEnumSubjectInSortedCTL[invalid_handle_scratch]");
    // crypt32!CertFindAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindAttribute(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "CertFindAttribute[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindAttribute(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CertFindAttribute[calib_null_zero]");
    // crypt32!CertFindCRLInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCRLInStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<const void*>(5U)), 0x0ULL, true, 0x80070057U, "CertFindCRLInStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCRLInStore(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 32U), bank.SizedStruct<const void*>(5U, 32U)), 0x0ULL, true, 0x80070057U, "CertFindCRLInStore[calib_typed_sized32]");
    // crypt32!CertFindCTLInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCTLInStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<const void*>(5U)), 0x0ULL, true, 0x80070057U, "CertFindCTLInStore[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCTLInStore(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 32U), bank.SizedStruct<const void*>(5U, 32U)), 0x0ULL, true, 0x80070057U, "CertFindCTLInStore[calib_typed_sized32]");
    // crypt32!CertFindCertificateInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCertificateInStore(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertFindCertificateInStore[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindCertificateInStore(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<const void*>(5U)), 0x0ULL, true, 0x80070057U, "CertFindCertificateInStore[calib_typed_scratch]");
    // crypt32!CertFindExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindExtension(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "CertFindExtension[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindExtension(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CertFindExtension[calib_null_zero]");
}

TEST(Func_Cap3_Crypt32, Group_03)
{
    RaiiBank bank;
    // crypt32!CertFindRDNAttr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindRDNAttr(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "CertFindRDNAttr[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindRDNAttr(FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "CertFindRDNAttr[calib_nonexistent_path]");
    // crypt32!CertFindSubjectInCTL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindSubjectInCTL(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertFindSubjectInCTL[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindSubjectInCTL(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertFindSubjectInCTL[calib_scratch_zero_len]");
    // crypt32!CertFindSubjectInSortedCTL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindSubjectInSortedCTL(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<const void*>(4U)), 0x0ULL, true, 0xC0000005U, "CertFindSubjectInSortedCTL[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFindSubjectInSortedCTL(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0xC0000005U, "CertFindSubjectInSortedCTL[calib_null_zero]");
    // crypt32!CertFreeCertificateChainEngine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFreeCertificateChainEngine(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CertFreeCertificateChainEngine[null_zero]");
    // crypt32!CertFreeCertificateChainList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFreeCertificateChainList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CertFreeCertificateChainList[calib_null_zero]");
    // crypt32!CertFreeServerOcspResponseContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertFreeServerOcspResponseContext(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CertFreeServerOcspResponseContext[calib_null_zero]");
    // crypt32!CertGetCRLFromStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetCRLFromStore(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, true, 0x80070057U, "CertGetCRLFromStore[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetCRLFromStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, true, 0x80070057U, "CertGetCRLFromStore[calib_typed_scratch]");
    // crypt32!CertGetEnhancedKeyUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetEnhancedKeyUsage(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, true, 0x57U, "CertGetEnhancedKeyUsage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetEnhancedKeyUsage(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, true, 0x57U, "CertGetEnhancedKeyUsage[alt_flags_1]");
    // crypt32!CertGetIntendedKeyUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetIntendedKeyUsage(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "CertGetIntendedKeyUsage[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetIntendedKeyUsage(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CertGetIntendedKeyUsage[calib_scratch_zero_len]");
    // crypt32!CertGetNameStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetNameStringA(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x80070057U, "CertGetNameStringA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetNameStringA(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x80070057U, "CertGetNameStringA[calib_null_zero]");
    // crypt32!CertGetNameStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetNameStringW(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x80070057U, "CertGetNameStringW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetNameStringW(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x80070057U, "CertGetNameStringW[calib_null_zero]");
    // crypt32!CertGetPublicKeyLength
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetPublicKeyLength(FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(1U)), 0x0ULL, true, 0x80093102U, "CertGetPublicKeyLength[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetPublicKeyLength(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(1U)), 0x0ULL, true, 0x2U, "CertGetPublicKeyLength[alt_flags_invalid]");
    // crypt32!CertGetServerOcspResponseContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetServerOcspResponseContext(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CertGetServerOcspResponseContext[calib_null_zero]");
    // crypt32!CertGetSubjectCertificateFromStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetSubjectCertificateFromStore(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertGetSubjectCertificateFromStore[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetSubjectCertificateFromStore(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertGetSubjectCertificateFromStore[calib_null_zero]");
    // crypt32!CertGetValidUsages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetValidUsages(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x1ULL, false, 0x0U, "CertGetValidUsages[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertGetValidUsages(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "CertGetValidUsages[calib_scratch_zero_len]");
    // crypt32!CertIsRDNAttrsInCertificateName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertIsRDNAttrsInCertificateName(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, true, 0x2U, "CertIsRDNAttrsInCertificateName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertIsRDNAttrsInCertificateName(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, true, 0x2U, "CertIsRDNAttrsInCertificateName[calib_typed_scratch]");
    // crypt32!CertIsStrongHashToSign
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertIsStrongHashToSign(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(2U)), 0x0ULL, true, 0x80070057U, "CertIsStrongHashToSign[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertIsStrongHashToSign(FromBits<const void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertIsStrongHashToSign[calib_null_zero]");
    // crypt32!CertNameToStrA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertNameToStrA(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x2U, "CertNameToStrA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertNameToStrA(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x2U, "CertNameToStrA[calib_typed_scratch]");
    // crypt32!CertOpenServerOcspResponse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertOpenServerOcspResponse(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x57U, "CertOpenServerOcspResponse[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertOpenServerOcspResponse(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U)), 0x0ULL, true, 0x57U, "CertOpenServerOcspResponse[calib_typed_scratch]");
    // crypt32!CertOpenSystemStoreA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertOpenSystemStoreA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kNonexistentAnsi)), 0x0ULL, true, 0x80070057U, "CertOpenSystemStoreA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertOpenSystemStoreA(InvalidHandle<std::uintptr_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, true, 0x80070057U, "CertOpenSystemStoreA[invalid_handle_scratch]");
    // crypt32!CertRDNValueToStrA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRDNValueToStrA(FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "CertRDNValueToStrA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRDNValueToStrA(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "CertRDNValueToStrA[calib_scratch_zero_len]");
    // crypt32!CertRDNValueToStrW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRDNValueToStrW(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x101ULL, false, 0x0U, "CertRDNValueToStrW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRDNValueToStrW(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "CertRDNValueToStrW[calib_scratch_zero_len]");
    // crypt32!CertRegisterPhysicalStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRegisterPhysicalStore(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x2U, "CertRegisterPhysicalStore[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRegisterPhysicalStore(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x2U, "CertRegisterPhysicalStore[calib_typed_alpha_cap256]");
    // crypt32!CertRegisterSystemStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRegisterSystemStore(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x2U, "CertRegisterSystemStore[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRegisterSystemStore(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x2U, "CertRegisterSystemStore[calib_typed_scratch]");
    // crypt32!CertRemoveEnhancedKeyUsageIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRemoveEnhancedKeyUsageIdentifier(FromBits<const void*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, true, 0x57U, "CertRemoveEnhancedKeyUsageIdentifier[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertRemoveEnhancedKeyUsageIdentifier(FromBits<const void*>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, true, 0x57U, "CertRemoveEnhancedKeyUsageIdentifier[null_first_out_scratch]");
}

TEST(Func_Cap3_Crypt32, Group_04)
{
    RaiiBank bank;
    // crypt32!CertResyncCertificateChainEngine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertResyncCertificateChainEngine(FromBits<void*>(0ULL)), 0x1ULL, false, 0x80092004U, "CertResyncCertificateChainEngine[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertResyncCertificateChainEngine(FromBits<void*>(1ULL)), 0x1ULL, false, 0x80092004U, "CertResyncCertificateChainEngine[arg0_one]");
    // crypt32!CertSelectCertificateChains
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSelectCertificateChains(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void**>(7U)), 0x0ULL, true, 0x80070057U, "CertSelectCertificateChains[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSelectCertificateChains(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void**>(7U)), 0x0ULL, true, 0x80070057U, "CertSelectCertificateChains[invalid_handle_scratch]");
    // crypt32!CertSetCRLContextProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetCRLContextProperty(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertSetCRLContextProperty[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetCRLContextProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U)), 0x0ULL, true, 0x80070057U, "CertSetCRLContextProperty[calib_typed_scratch]");
    // crypt32!CertSetCertificateContextPropertiesFromCTLEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetCertificateContextPropertiesFromCTLEntry(bank.Scratch<const void*>(0U), bank.OutLen<const void*>(1U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertSetCertificateContextPropertiesFromCTLEntry[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetCertificateContextPropertiesFromCTLEntry(bank.Scratch<const void*>(0U), bank.OutLen<const void*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CertSetCertificateContextPropertiesFromCTLEntry[calib_typed_scratch]");
    // crypt32!CertSetEnhancedKeyUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetEnhancedKeyUsage(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, true, 0xC0000005U, "CertSetEnhancedKeyUsage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertSetEnhancedKeyUsage(bank.SizedStruct<const void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U)), 0x0ULL, true, 0xC0000005U, "CertSetEnhancedKeyUsage[calib_typed_sized32]");
    // crypt32!CertUnregisterPhysicalStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertUnregisterPhysicalStore(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, true, 0x2U, "CertUnregisterPhysicalStore[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertUnregisterPhysicalStore(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, true, 0x2U, "CertUnregisterPhysicalStore[calib_typed_alpha_cap256]");
    // crypt32!CertUnregisterSystemStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertUnregisterSystemStore(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x2U, "CertUnregisterSystemStore[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertUnregisterSystemStore(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x2U, "CertUnregisterSystemStore[calib_typed_scratch]");
    // crypt32!CertVerifyCRLRevocation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCRLRevocation(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x1ULL, false, 0x0U, "CertVerifyCRLRevocation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCRLRevocation(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x1ULL, false, 0x0U, "CertVerifyCRLRevocation[calib_NullOrEmpty]");
    // crypt32!CertVerifyCRLTimeValidity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCRLTimeValidity(bank.Scratch<FILETIME*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "CertVerifyCRLTimeValidity[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCRLTimeValidity(bank.Scratch<FILETIME*>(0U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "CertVerifyCRLTimeValidity[calib_typed_scratch]");
    // crypt32!CertVerifyCTLUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCTLUsage(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertVerifyCTLUsage[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCTLUsage(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CertVerifyCTLUsage[calib_null_zero]");
    // crypt32!CertVerifyCertificateChainPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCertificateChainPolicy(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, true, 0x2U, "CertVerifyCertificateChainPolicy[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyCertificateChainPolicy(FromPtr<const char*>(kSampleAnsi), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, true, 0x2U, "CertVerifyCertificateChainPolicy[calib_sample_str]");
    // crypt32!CertVerifyRevocation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyRevocation(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(3U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(5U, 256U), bank.SizedStruct<const void*>(6U, 256U)), 0x1ULL, false, 0x0U, "CertVerifyRevocation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyRevocation(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(5U), bank.Scratch<const void*>(6U)), 0x0ULL, true, 0x80070057U, "CertVerifyRevocation[alt_flags_1]");
    // crypt32!CertVerifySubjectCertificateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifySubjectCertificateContext(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<std::uint32_t*>(2U)), 0x1ULL, false, 0x0U, "CertVerifySubjectCertificateContext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifySubjectCertificateContext(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x1ULL, false, 0x0U, "CertVerifySubjectCertificateContext[calib_NullOrEmpty]");
    // crypt32!CertVerifyTimeValidity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyTimeValidity(bank.Scratch<FILETIME*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "CertVerifyTimeValidity[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyTimeValidity(bank.Scratch<FILETIME*>(0U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "CertVerifyTimeValidity[calib_typed_scratch]");
    // crypt32!CertVerifyValidityNesting
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyValidityNesting(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U)), 0x1ULL, false, 0x0U, "CertVerifyValidityNesting[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCertVerifyValidityNesting(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U)), 0x1ULL, false, 0x0U, "CertVerifyValidityNesting[calib_typed_scratch]");
    // crypt32!CryptAcquireCertificatePrivateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptAcquireCertificatePrivateKey(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U), bank.Scratch<std::uintptr_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::int32_t*>(5U)), 0x0ULL, true, 0x57U, "CryptAcquireCertificatePrivateKey[alt_flags_invalid]");
    // crypt32!CryptCreateAsyncHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptCreateAsyncHandle(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x78U, "CryptCreateAsyncHandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptCreateAsyncHandle(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x78U, "CryptCreateAsyncHandle[alt_flags_invalid]");
    // crypt32!CryptCreateKeyIdentifierFromCSP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptCreateKeyIdentifierFromCSP(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<std::uint8_t*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x0ULL, true, 0x2U, "CryptCreateKeyIdentifierFromCSP[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptCreateKeyIdentifierFromCSP(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kSampleAnsi), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<std::uint8_t*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x0ULL, true, 0x2U, "CryptCreateKeyIdentifierFromCSP[calib_typed_scratch]");
    // crypt32!CryptDecodeMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeMessage(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(4U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<std::uint8_t*>(9U), bank.Scratch<std::uint32_t*>(10U), bank.Scratch<void*>(11U), bank.Scratch<void*>(12U)), 0x0ULL, true, 0x80070057U, "CryptDecodeMessage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeMessage(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<std::uint8_t*>(9U), bank.Scratch<std::uint32_t*>(10U), bank.Scratch<void*>(11U), bank.Scratch<void*>(12U)), 0x0ULL, true, 0x80070057U, "CryptDecodeMessage[invalid_handle_scratch]");
    // crypt32!CryptDecodeObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeObject(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x2U, "CryptDecodeObject[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeObject(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x2U, "CryptDecodeObject[calib_typed_alpha_cap256]");
    // crypt32!CryptDecodeObjectEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeObjectEx(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.Scratch<void*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x0ULL, true, 0x2U, "CryptDecodeObjectEx[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecodeObjectEx(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.SizedStruct<void*>(6U, 256U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x0ULL, true, 0x2U, "CryptDecodeObjectEx[calib_typed_alpha_cap256]");
    // crypt32!CryptEnumKeyIdentifierProperties
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCryptEnumKeyIdentifierProperties(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), { 0x0ULL, 0x1ULL }, "CryptEnumKeyIdentifierProperties[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCryptEnumKeyIdentifierProperties(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), { 0x0ULL, 0x1ULL }, "CryptEnumKeyIdentifierProperties[alt_flags_1]");
    // crypt32!CryptEnumOIDInfo
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCryptEnumOIDInfo(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), { 0x0ULL, 0x1ULL }, "CryptEnumOIDInfo[alt_flags_invalid]");
    // crypt32!CryptExportPKCS8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptExportPKCS8(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x65EU, "CryptExportPKCS8[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptExportPKCS8(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x65EU, "CryptExportPKCS8[calib_typed_scratch]");
    // crypt32!CryptExportPublicKeyInfoFromBCryptKeyHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0xC0000008U, "CryptExportPublicKeyInfoFromBCryptKeyHandle[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), bank.SizedStruct<const void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x32U, "CryptExportPublicKeyInfoFromBCryptKeyHandle[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_Crypt32, Group_05)
{
    RaiiBank bank;
    // crypt32!CryptFindLocalizedName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFindLocalizedName(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "CryptFindLocalizedName[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFindLocalizedName(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "CryptFindLocalizedName[calib_null_zero]");
    // crypt32!CryptFindOIDInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFindOIDInfo(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptFindOIDInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFindOIDInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptFindOIDInfo[calib_typed_scratch]");
    // crypt32!CryptFormatObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFormatObject(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::uint8_t*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL)), 0x0ULL, true, 0x2U, "CryptFormatObject[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFormatObject(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::uint8_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL)), 0x0ULL, true, 0x2U, "CryptFormatObject[calib_empty_str]");
    // crypt32!CryptFreeOIDFunctionAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFreeOIDFunctionAddress(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "CryptFreeOIDFunctionAddress[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptFreeOIDFunctionAddress(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "CryptFreeOIDFunctionAddress[null_ptr_flag1]");
    // crypt32!CryptGetKeyIdentifierProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetKeyIdentifierProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptGetKeyIdentifierProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetKeyIdentifierProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptGetKeyIdentifierProperty[calib_empty_str]");
    // crypt32!CryptGetMessageCertificates
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetMessageCertificates(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80093102U, "CryptGetMessageCertificates[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetMessageCertificates(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80093102U, "CryptGetMessageCertificates[invalid_handle_scratch]");
    // crypt32!CryptGetMessageSignerCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetMessageSignerCount(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0xFFFFFFFFULL, true, 0x80070057U, "CryptGetMessageSignerCount[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetMessageSignerCount(FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, true, 0x80070057U, "CryptGetMessageSignerCount[invalid_handle_scratch]");
    // crypt32!CryptGetOIDFunctionValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetOIDFunctionValue(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x2U, "CryptGetOIDFunctionValue[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGetOIDFunctionValue(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x2U, "CryptGetOIDFunctionValue[nonexistent_oid]");
    // crypt32!CryptHashCertificate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashCertificate(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x57U, "CryptHashCertificate[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashCertificate(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x57U, "CryptHashCertificate[calib_typed_scratch]");
    // crypt32!CryptHashCertificate2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashCertificate2(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0xC0000225U, "CryptHashCertificate2[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashCertificate2(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0xC0000225U, "CryptHashCertificate2[calib_typed_scratch]");
    // crypt32!CryptHashPublicKeyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashPublicKeyInfo(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x2U, "CryptHashPublicKeyInfo[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptHashPublicKeyInfo(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x2U, "CryptHashPublicKeyInfo[calib_typed_scratch]");
    // crypt32!CryptImportPublicKeyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfo(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), bank.Scratch<std::uintptr_t*>(3U)), 0x0ULL, true, 0x80093102U, "CryptImportPublicKeyInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfo(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(2U), bank.Scratch<std::uintptr_t*>(3U)), 0x0ULL, true, 0x2U, "CryptImportPublicKeyInfo[alt_flags_invalid]");
    // crypt32!CryptImportPublicKeyInfoEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfoEx(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(5U), bank.Scratch<std::uintptr_t*>(6U)), 0x0ULL, true, 0x80093102U, "CryptImportPublicKeyInfoEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfoEx(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(2U), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(5U), bank.Scratch<std::uintptr_t*>(6U)), 0x0ULL, true, 0x2U, "CryptImportPublicKeyInfoEx[alt_flags_invalid]");
    // crypt32!CryptImportPublicKeyInfoEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfoEx2(FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x80091002U, "CryptImportPublicKeyInfoEx2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportPublicKeyInfoEx2(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x80091002U, "CryptImportPublicKeyInfoEx2[alt_flags_invalid]");
    // crypt32!CryptInstallDefaultContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptInstallDefaultContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "CryptInstallDefaultContext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptInstallDefaultContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "CryptInstallDefaultContext[alt_flags_1]");
    // crypt32!CryptInstallOIDFunctionAddress
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCryptInstallOIDFunctionAddress(FromBits<HMODULE>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x1ULL }, "CryptInstallOIDFunctionAddress[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCryptInstallOIDFunctionAddress(FromBits<HMODULE>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x1ULL }, "CryptInstallOIDFunctionAddress[sized_scratch_buf]");
    // crypt32!CryptLoadSip
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptLoadSip(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptLoadSip[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptLoadSip(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, true, 0x800B0003U, "CryptLoadSip[calib_typed_scratch]");
    // crypt32!CryptMsgCalculateEncodedLength
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgCalculateEncodedLength(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptMsgCalculateEncodedLength[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgCalculateEncodedLength(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, true, 0x80070057U, "CryptMsgCalculateEncodedLength[calib_typed_scratch]");
    // crypt32!CryptMsgCountersignEncoded
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgCountersignEncoded(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(1U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<const void*>(4U, kScratchBytes), bank.OutLen<std::uint8_t*>(5U, kScratchBytes), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptMsgCountersignEncoded[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgCountersignEncoded(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(1U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(16ULL), bank.OutLen<const void*>(4U, 0ULL), bank.OutLen<std::uint8_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptMsgCountersignEncoded[calib_typed_scratch]");
    // crypt32!CryptMsgDuplicate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgDuplicate(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CryptMsgDuplicate[null_zero]");
    // crypt32!CryptMsgSignCTL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgSignCTL(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptMsgSignCTL[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgSignCTL(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptMsgSignCTL[calib_typed_scratch]");
    // crypt32!CryptMsgVerifyCountersignatureEncoded
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgVerifyCountersignatureEncoded(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(2U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint8_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<const void*>(6U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptMsgVerifyCountersignatureEncoded[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgVerifyCountersignatureEncoded(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(2U, 256U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint8_t*>(4U, 0ULL), FromBits<std::uint32_t>(16ULL), bank.OutLen<const void*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptMsgVerifyCountersignatureEncoded[calib_typed_scratch]");
    // crypt32!CryptMsgVerifyCountersignatureEncodedEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgVerifyCountersignatureEncodedEx(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(2U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint8_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(9U)), 0x0ULL, true, 0x80070057U, "CryptMsgVerifyCountersignatureEncodedEx[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptMsgVerifyCountersignatureEncodedEx(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::uint8_t*>(2U, 256U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint8_t*>(4U, 0ULL), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(9U)), 0x0ULL, true, 0x80070057U, "CryptMsgVerifyCountersignatureEncodedEx[calib_typed_scratch]");
    // crypt32!CryptObjectLocatorFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorFree(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CryptObjectLocatorFree[null_zero]");
    // crypt32!CryptObjectLocatorGet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorGet(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorGet[calib_null_zero]");
}

TEST(Func_Cap3_Crypt32, Group_06)
{
    RaiiBank bank;
    // crypt32!CryptObjectLocatorGetContent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorGetContent(FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorGetContent[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorGetContent(bank.Scratch<void*>(0U)), 0x0ULL, true, 0x80090005U, "CryptObjectLocatorGetContent[calib_typed_scratch]");
    // crypt32!CryptObjectLocatorGetUpdated
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorGetUpdated(FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorGetUpdated[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorGetUpdated(bank.Scratch<void*>(0U)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorGetUpdated[calib_typed_scratch]");
    // crypt32!CryptObjectLocatorInitialize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorInitialize(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorInitialize[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorInitialize(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x80070057U, "CryptObjectLocatorInitialize[calib_typed_alpha_cap256]");
    // crypt32!CryptObjectLocatorIsChanged
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorIsChanged(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CryptObjectLocatorIsChanged[calib_null_zero]");
    // crypt32!CryptObjectLocatorRelease
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorRelease(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CryptObjectLocatorRelease[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptObjectLocatorRelease(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CryptObjectLocatorRelease[null_ptr_flag1]");
    // crypt32!CryptQueryObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptQueryObject(FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptQueryObject[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptQueryObject(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<std::uint32_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void**>(10U)), 0x0ULL, true, 0x80070057U, "CryptQueryObject[calib_scratch_zero_len]");
    // crypt32!CryptRegisterDefaultOIDFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRegisterDefaultOIDFunction(FromBits<std::uint32_t>(1ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, true, 0x80070057U, "CryptRegisterDefaultOIDFunction[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRegisterDefaultOIDFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, true, 0x80070057U, "CryptRegisterDefaultOIDFunction[invalid_handle_scratch]");
    // crypt32!CryptRegisterOIDInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRegisterOIDInfo(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptRegisterOIDInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRegisterOIDInfo(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptRegisterOIDInfo[calib_typed_scratch]");
    // crypt32!CryptRetrieveTimeStamp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRetrieveTimeStamp(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptRetrieveTimeStamp[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptRetrieveTimeStamp(FromPtr<const wchar_t*>(kUrlWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const void*>(4U), bank.SizedStruct<const std::uint8_t*>(5U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), InvalidHandle<void*>()), 0x0ULL, true, 0x80090008U, "CryptRetrieveTimeStamp[calib_typed_alpha_cap256]");
    // crypt32!CryptSIPAddProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPAddProvider(FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPAddProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPAddProvider(bank.Scratch<void*>(0U)), 0x0ULL, true, 0x57U, "CryptSIPAddProvider[calib_typed_scratch]");
    // crypt32!CryptSIPCreateIndirectData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPCreateIndirectData(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPCreateIndirectData[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPCreateIndirectData(bank.SizedStruct<void*>(0U, 256U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.SizedStruct<void*>(2U, 256U)), 0x0ULL, true, 0x57U, "CryptSIPCreateIndirectData[calib_typed_alpha_cap256]");
    // crypt32!CryptSIPGetSealedDigest
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPGetSealedDigest(FromBits<void*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPGetSealedDigest[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPGetSealedDigest(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, true, 0x57U, "CryptSIPGetSealedDigest[calib_typed_alpha_cap256]");
    // crypt32!CryptSIPGetSignedDataMsg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPGetSignedDataMsg(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPGetSignedDataMsg[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPGetSignedDataMsg(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint8_t*>(4U, 256U)), 0x0ULL, true, 0x57U, "CryptSIPGetSignedDataMsg[calib_typed_alpha_cap256]");
    // crypt32!CryptSIPLoad
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPLoad(FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPLoad[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPLoad(bank.Scratch<const GUID*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, true, 0x800B0003U, "CryptSIPLoad[calib_typed_scratch]");
    // crypt32!CryptSIPPutSignedDataMsg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPPutSignedDataMsg(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPPutSignedDataMsg[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPPutSignedDataMsg(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<std::uint8_t*>(4U, 256U)), 0x0ULL, true, 0x57U, "CryptSIPPutSignedDataMsg[calib_typed_alpha_cap256]");
    // crypt32!CryptSIPRemoveProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRemoveProvider(FromBits<GUID*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPRemoveProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRemoveProvider(bank.Scratch<GUID*>(0U)), 0x0ULL, true, 0x2U, "CryptSIPRemoveProvider[calib_typed_scratch]");
    // crypt32!CryptSIPRemoveSignedDataMsg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRemoveSignedDataMsg(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPRemoveSignedDataMsg[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRemoveSignedDataMsg(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPRemoveSignedDataMsg[calib_typed_scratch]");
    // crypt32!CryptSIPRetrieveSubjectGuid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRetrieveSubjectGuid(FromBits<const wchar_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<GUID*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPRetrieveSubjectGuid[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRetrieveSubjectGuid(FromPtr<const wchar_t*>(kNonexistentWide), InvalidHandle<HANDLE>(), bank.Scratch<GUID*>(2U)), 0x0ULL, true, 0x57U, "CryptSIPRetrieveSubjectGuid[calib_typed_scratch]");
    // crypt32!CryptSIPRetrieveSubjectGuidForCatalogFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(FromBits<const wchar_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<GUID*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPRetrieveSubjectGuidForCatalogFile[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(FromPtr<const wchar_t*>(kNonexistentWide), InvalidHandle<HANDLE>(), bank.Scratch<GUID*>(2U)), 0x0ULL, true, 0x57U, "CryptSIPRetrieveSubjectGuidForCatalogFile[calib_typed_scratch]");
    // crypt32!CryptSIPVerifyIndirectData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPVerifyIndirectData(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptSIPVerifyIndirectData[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSIPVerifyIndirectData(bank.SizedStruct<void*>(0U, 256U), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, true, 0x57U, "CryptSIPVerifyIndirectData[calib_typed_scratch]");
    // crypt32!CryptSetKeyIdentifierProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetKeyIdentifierProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.SizedStruct<const void*>(5U, 256U)), 0x0ULL, true, 0x80070057U, "CryptSetKeyIdentifierProperty[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetKeyIdentifierProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(4U), bank.SizedStruct<const void*>(5U, 256U)), 0x0ULL, true, 0x80070057U, "CryptSetKeyIdentifierProperty[calib_typed_scratch]");
    // crypt32!CryptSignCertificate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSignCertificate(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.Scratch<const void*>(6U), bank.Scratch<std::uint8_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL)), 0x0ULL, true, 0x80090008U, "CryptSignCertificate[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSignCertificate(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.Scratch<const void*>(6U), bank.Scratch<std::uint8_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL)), 0x0ULL, true, 0x80090008U, "CryptSignCertificate[invalid_handle_scratch]");
    // crypt32!CryptSignMessageWithKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSignMessageWithKey(bank.Scratch<const void*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptSignMessageWithKey[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSignMessageWithKey(bank.Scratch<const void*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptSignMessageWithKey[calib_typed_scratch]");
    // crypt32!CryptStringToBinaryA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptStringToBinaryA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0xDU, "CryptStringToBinaryA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptStringToBinaryA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x0ULL, true, 0xDU, "CryptStringToBinaryA[calib_empty_str]");
    // crypt32!CryptUninstallDefaultContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUninstallDefaultContext(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "CryptUninstallDefaultContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUninstallDefaultContext(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "CryptUninstallDefaultContext[null_ptr_flag1]");
}

TEST(Func_Cap3_Crypt32, Group_07)
{
    RaiiBank bank;
    // crypt32!CryptUnprotectData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnprotectData(bank.Scratch<void*>(0U), bank.Scratch<wchar_t**>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(6U)), 0x0ULL, true, 0x57U, "CryptUnprotectData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnprotectData(bank.Scratch<void*>(0U), bank.Scratch<wchar_t**>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x0ULL, true, 0x57U, "CryptUnprotectData[invalid_handle_scratch]");
    // crypt32!CryptUnregisterDefaultOIDFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterDefaultOIDFunction(FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptUnregisterDefaultOIDFunction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterDefaultOIDFunction(FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptUnregisterDefaultOIDFunction[null_ptr_flag1]");
    // crypt32!CryptUnregisterOIDFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterOIDFunction(FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptUnregisterOIDFunction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterOIDFunction(FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptUnregisterOIDFunction[null_ptr_flag1]");
    // crypt32!CryptUnregisterOIDInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterOIDInfo(FromBits<const void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptUnregisterOIDInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUnregisterOIDInfo(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, true, 0x80070057U, "CryptUnregisterOIDInfo[calib_typed_scratch]");
    // crypt32!CryptUpdateProtectedState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUpdateProtectedState(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0x57U, "CryptUpdateProtectedState[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptUpdateProtectedState(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, true, 0x57U, "CryptUpdateProtectedState[calib_typed_alpha_cap256]");
    // crypt32!CryptVerifyCertificateSignature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyCertificateSignature(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, true, 0x2U, "CryptVerifyCertificateSignature[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyCertificateSignature(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<const void*>(4U)), 0x0ULL, true, 0x2U, "CryptVerifyCertificateSignature[calib_scratch_cap_256]");
    // crypt32!CryptVerifyCertificateSignatureEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyCertificateSignatureEx(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptVerifyCertificateSignatureEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyCertificateSignatureEx(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x0ULL, true, 0x80070057U, "CryptVerifyCertificateSignatureEx[calib_scratch_zero_len]");
    // crypt32!CryptVerifyDetachedMessageHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyDetachedMessageHash(bank.Scratch<const void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.OutLen<void*>(5U, kScratchBytes), bank.Scratch<std::uint8_t*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptVerifyDetachedMessageHash[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyDetachedMessageHash(bank.Scratch<const void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.OutLen<void*>(5U, 0ULL), bank.Scratch<std::uint8_t*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptVerifyDetachedMessageHash[calib_scratch_zero_len]");
    // crypt32!CryptVerifyDetachedMessageSignature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyDetachedMessageSignature(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x80070057U, "CryptVerifyDetachedMessageSignature[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyDetachedMessageSignature(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.Scratch<void*>(7U)), 0x0ULL, true, 0x80070057U, "CryptVerifyDetachedMessageSignature[calib_scratch_cap_256]");
    // crypt32!CryptVerifyMessageHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyMessageHash(bank.Scratch<const void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptVerifyMessageHash[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyMessageHash(bank.Scratch<const void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptVerifyMessageHash[calib_scratch_zero_len]");
    // crypt32!CryptVerifyMessageSignatureWithKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyMessageSignatureWithKey(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x0ULL, true, 0x80070057U, "CryptVerifyMessageSignatureWithKey[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyMessageSignatureWithKey(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, true, 0x80070057U, "CryptVerifyMessageSignatureWithKey[calib_scratch_zero_len]");
    // crypt32!CryptVerifyTimeStampSignature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyTimeStampSignature(FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "CryptVerifyTimeStampSignature[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptVerifyTimeStampSignature(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x0ULL, true, 0x57U, "CryptVerifyTimeStampSignature[calib_scratch_zero_len]");
    // crypt32!I_CertDiagControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertDiagControl(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int64_t*>(0ULL)), 0x0ULL, false, 0x0U, "I_CertDiagControl[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertDiagControl(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::int64_t*>(0ULL)), 0x0ULL, false, 0x0U, "I_CertDiagControl[invalid_ctrl_null_ptr]");
    // crypt32!I_CertFinishSslHandshake
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertFinishSslHandshake(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x57U, "I_CertFinishSslHandshake[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertFinishSslHandshake(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x57U, "I_CertFinishSslHandshake[invalid_handle_scratch]");
    // crypt32!I_CertProtectFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertProtectFunction(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<HLOCAL>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0x80070057U, "I_CertProtectFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertProtectFunction(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HLOCAL>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x0ULL, true, 0x80070057U, "I_CertProtectFunction[invalid_handle_scratch]");
    // crypt32!I_CertSrvProtectFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertSrvProtectFunction(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint8_t**>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x80070057U, "I_CertSrvProtectFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertSrvProtectFunction(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::uint8_t*>(4U), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint8_t**>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x80070057ULL, false, 0x80070057U, "I_CertSrvProtectFunction[invalid_handle_scratch]");
    // crypt32!I_CertSyncStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertSyncStore(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x80070057U, "I_CertSyncStore[invalid_handle_scratch]");
    // crypt32!I_CertUpdateStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertUpdateStore(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "I_CertUpdateStore[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertUpdateStore(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "I_CertUpdateStore[alt_flags_invalid]");
    // crypt32!I_CertWnfEnableFlushCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CertWnfEnableFlushCache(), 0x1ULL, false, 0x0U, "I_CertWnfEnableFlushCache[zero_arg_idempotent]");
    // crypt32!I_CryptDetachTls
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptDetachTls(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_CryptDetachTls[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptDetachTls(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "I_CryptDetachTls[alt_flags_invalid]");
    // crypt32!I_CryptFindSmartCardCertInStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptFindSmartCardCertInStore(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "I_CryptFindSmartCardCertInStore[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptFindSmartCardCertInStore(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x80070057U, "I_CryptFindSmartCardCertInStore[invalid_handle_scratch]");
    // crypt32!I_CryptGetAsn1Decoder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetAsn1Decoder(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_CryptGetAsn1Decoder[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetAsn1Decoder(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetAsn1Decoder[alt_flags_invalid]");
    // crypt32!I_CryptGetAsn1Encoder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetAsn1Encoder(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_CryptGetAsn1Encoder[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetAsn1Encoder(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetAsn1Encoder[alt_flags_invalid]");
    // crypt32!I_CryptGetDefaultCryptProv
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetDefaultCryptProv(FromBits<std::int32_t>(1ULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetDefaultCryptProv[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetDefaultCryptProv(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetDefaultCryptProv[alt_flags_invalid]");
    // crypt32!I_CryptGetFileVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetFileVersion(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, true, 0x2U, "I_CryptGetFileVersion[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetFileVersion(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, true, 0x714U, "I_CryptGetFileVersion[invalid_handle_scratch]");
}

TEST(Func_Cap3_Crypt32, Group_08)
{
    RaiiBank bank;
    // crypt32!I_CryptGetLruEntryIdentifier
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeI_CryptGetLruEntryIdentifier(FromBits<std::uintptr_t>(1ULL)), { 0x11ULL, 0x9ULL }, "I_CryptGetLruEntryIdentifier[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeI_CryptGetLruEntryIdentifier(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xFULL, 0x7ULL }, "I_CryptGetLruEntryIdentifier[alt_flags_invalid]");
    // crypt32!I_CryptGetOssGlobal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetOssGlobal(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, true, 0x1U, "I_CryptGetOssGlobal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetOssGlobal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x1U, "I_CryptGetOssGlobal[alt_flags_invalid]");
    // crypt32!I_CryptGetTls
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetTls(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetTls[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptGetTls(FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x80070057U, "I_CryptGetTls[null_zero]");
    // crypt32!I_CryptInstallOssGlobal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptInstallOssGlobal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, true, 0x1U, "I_CryptInstallOssGlobal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptInstallOssGlobal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x1U, "I_CryptInstallOssGlobal[alt_flags_invalid]");
    // crypt32!I_CryptReadTrustedPublisherDWORDValueFromRegistry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, true, 0x2U, "I_CryptReadTrustedPublisherDWORDValueFromRegistry[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, true, 0x2U, "I_CryptReadTrustedPublisherDWORDValueFromRegistry[invalid_handle_scratch]");
    // crypt32!I_CryptRegisterSmartCardStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptRegisterSmartCardStore(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, true, 0x78U, "I_CryptRegisterSmartCardStore[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptRegisterSmartCardStore(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x78U, "I_CryptRegisterSmartCardStore[alt_flags_invalid]");
    // crypt32!I_CryptUninstallOssGlobal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptUninstallOssGlobal(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, true, 0x1U, "I_CryptUninstallOssGlobal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptUninstallOssGlobal(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, true, 0x1U, "I_CryptUninstallOssGlobal[null_ptr_flag1]");
    // crypt32!I_CryptUnregisterSmartCardStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptUnregisterSmartCardStore(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, true, 0x78U, "I_CryptUnregisterSmartCardStore[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_CryptUnregisterSmartCardStore(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, true, 0x78U, "I_CryptUnregisterSmartCardStore[null_ptr_flag1]");
    // crypt32!I_PFXDecrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXDecrypt(FromPtr<const char*>(kSampleAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x2U, "I_PFXDecrypt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXDecrypt(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint8_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x2U, "I_PFXDecrypt[invalid_handle_scratch]");
    // crypt32!I_PFXHMAC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXHMAC(FromPtr<const char*>(kSampleAnsi), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::size_t*>(9U, 0ULL)), 0x0ULL, true, 0x2U, "I_PFXHMAC[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXHMAC(FromPtr<const char*>(kEmptyAnsi), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U), FromBits<std::size_t>(0ULL), bank.Scratch<void**>(8U), bank.OutLen<std::size_t*>(9U, 0ULL)), 0x0ULL, true, 0x2U, "I_PFXHMAC[invalid_handle_scratch]");
    // crypt32!I_PFXImportCertStoreEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXImportCertStoreEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x57U, "I_PFXImportCertStoreEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_PFXImportCertStoreEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<const std::uint16_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, true, 0x57U, "I_PFXImportCertStoreEx[invalid_handle_scratch]");
    // crypt32!PFXExportCertStore2
    bank.ResetError();
    ExpectExactOutcome(API::InvokePFXExportCertStore2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x57U, "PFXExportCertStore2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePFXExportCertStore2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x57U, "PFXExportCertStore2[invalid_handle_scratch]");
    // crypt32!PFXImportCertStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokePFXImportCertStore(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x57U, "PFXImportCertStore[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePFXImportCertStore(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, true, 0x80092002U, "PFXImportCertStore[invalid_handle_scratch]");
    // crypt32!PFXIsPFXBlob
    bank.ResetError();
    ExpectExactOutcome(API::InvokePFXIsPFXBlob(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "PFXIsPFXBlob[invalid_handle_scratch]");
}
