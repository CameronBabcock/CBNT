/// @file Func_Cap3_NCrypt.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `ncrypt.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/NCryptExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::NCrypt;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_NCrypt, Group_01)
{
    RaiiBank bank;
    // ncrypt!BCryptAddContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[invalid_handle_scratch]");
    // ncrypt!BCryptAddContextFunctionProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_sized32]");
    // ncrypt!BCryptConfigureContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_scratch]");
    // ncrypt!BCryptConfigureContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[invalid_handle_scratch]");
    // ncrypt!BCryptCreateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_scratch]");
    // ncrypt!BCryptCreateMultiHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateMultiHash(bank.Scratch<void*>(0U), InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateMultiHash(bank.Scratch<void*>(0U), InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_scratch]");
    // ncrypt!BCryptDecrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDecrypt(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDecrypt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDecrypt(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDecrypt[null_zero]");
    // ncrypt!BCryptDeleteContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeleteContext(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeleteContext(FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_ptr_flag1]");
    // ncrypt!BCryptDeriveKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKey(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<void*>(2U, 256U), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDeriveKey[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKey(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void*>(2U, 256U), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDeriveKey[calib_typed_scratch]");
    // ncrypt!BCryptDeriveKeyCapi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKeyCapi(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeriveKeyCapi[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKeyCapi(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeriveKeyCapi[null_zero]");
    // ncrypt!BCryptDeriveKeyPBKDF2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKeyPBKDF2(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDeriveKeyPBKDF2[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeriveKeyPBKDF2(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDeriveKeyPBKDF2[calib_typed_scratch]");
    // ncrypt!BCryptDestroySecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDestroySecret(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDestroySecret[null_zero]");
    // ncrypt!BCryptDuplicateHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateHash(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateHash(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[invalid_handle_scratch]");
    // ncrypt!BCryptDuplicateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[invalid_handle_scratch]");
    // ncrypt!BCryptEncrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEncrypt(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptEncrypt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEncrypt(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEncrypt[null_zero]");
    // ncrypt!BCryptEnumAlgorithms
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumAlgorithms(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumAlgorithms(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_scratch]");
    // ncrypt!BCryptEnumContextFunctionProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctionProviders(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctionProviders(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[invalid_handle_scratch]");
    // ncrypt!BCryptEnumContextFunctions
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctions(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctions(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_scratch]");
    // ncrypt!BCryptEnumContexts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContexts(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContexts(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_scratch]");
    // ncrypt!BCryptEnumProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumProviders(FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumProviders(FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[invalid_handle_scratch]");
    // ncrypt!BCryptEnumRegisteredProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumRegisteredProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumRegisteredProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[invalid_handle_scratch]");
    // ncrypt!BCryptGetFipsAlgorithmMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetFipsAlgorithmMode(FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetFipsAlgorithmMode(bank.Scratch<std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_scratch_zero_len]");
    // ncrypt!BCryptGetProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetProperty(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptGetProperty[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetProperty(InvalidHandle<void*>(), FromBits<const wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptGetProperty[calib_invalid_handle_zero]");
    // ncrypt!BCryptHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptHash(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(kScratchBytes)), 0xC0000008ULL, false, 0x0U, "BCryptHash[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptHash(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(16ULL)), 0xC0000008ULL, false, 0x0U, "BCryptHash[calib_typed_scratch]");
    // ncrypt!BCryptImportKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_scratch]");
}

TEST(Func_Cap3_NCrypt, Group_02)
{
    RaiiBank bank;
    // ncrypt!BCryptImportKeyPair
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKeyPair(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKeyPair[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKeyPair(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKeyPair[calib_typed_scratch]");
    // ncrypt!BCryptKeyDerivation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptKeyDerivation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptKeyDerivation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptKeyDerivation(InvalidHandle<void*>(), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptKeyDerivation[calib_invalid_handle_scratch]");
    // ncrypt!BCryptProcessMultiOperations
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptProcessMultiOperations(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptProcessMultiOperations(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_scratch]");
    // ncrypt!BCryptQueryContextConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextConfiguration(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextConfiguration(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_null_zero]");
    // ncrypt!BCryptQueryContextFunctionConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextFunctionConfiguration(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextFunctionConfiguration[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextFunctionConfiguration(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextFunctionConfiguration[calib_null_zero]");
    // ncrypt!BCryptQueryContextFunctionProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextFunctionProperty[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextFunctionProperty[calib_null_zero]");
    // ncrypt!BCryptQueryProviderRegistration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryProviderRegistration(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryProviderRegistration(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_null_zero]");
    // ncrypt!BCryptRegisterConfigChangeNotify
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRegisterConfigChangeNotify(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRegisterConfigChangeNotify[calib_null_zero]");
    // ncrypt!BCryptRegisterProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRegisterProvider(FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRegisterProvider(bank.Scratch<const std::uint16_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_typed_scratch]");
    // ncrypt!BCryptRemoveContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunction(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunction(FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_ptr_flag1]");
    // ncrypt!BCryptRemoveContextFunctionProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_sized32]");
    // ncrypt!BCryptResolveProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptResolveProviders(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptResolveProviders(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_null_zero]");
    // ncrypt!BCryptSecretAgreement
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSecretAgreement(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptSecretAgreement[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSecretAgreement(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptSecretAgreement[calib_typed_scratch]");
    // ncrypt!BCryptSetAuditingInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetAuditingInterface(bank.SizedStruct<const void*>(0U, 256U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetAuditingInterface(bank.Scratch<const void*>(0U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[invalid_handle_scratch]");
    // ncrypt!BCryptSetContextFunctionProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[invalid_handle_scratch]");
    // ncrypt!BCryptUnregisterConfigChangeNotify
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterConfigChangeNotify(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterConfigChangeNotify[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterConfigChangeNotify(bank.Scratch<void*>(0U)), 0xC0000008ULL, false, 0x0U, "BCryptUnregisterConfigChangeNotify[calib_typed_scratch]");
    // ncrypt!BCryptUnregisterProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterProvider(FromBits<const std::uint16_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterProvider(bank.Scratch<const std::uint16_t*>(0U)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_typed_scratch]");
    // ncrypt!BCryptVerifySignature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptVerifySignature(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptVerifySignature[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptVerifySignature(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptVerifySignature[invalid_handle_scratch]");
    // ncrypt!GetIsolationServerInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIsolationServerInterface(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetIsolationServerInterface[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIsolationServerInterface(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetIsolationServerInterface[calib_scalar_neg42]");
    // ncrypt!GetKeyStorageInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyStorageInterface(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetKeyStorageInterface[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyStorageInterface(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetKeyStorageInterface[calib_scalar_neg42]");
    // ncrypt!GetSChannelInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSChannelInterface(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetSChannelInterface[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSChannelInterface(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x8007007FULL, false, 0x0U, "GetSChannelInterface[calib_scalar_neg42]");
    // ncrypt!NCryptCloseKeyProtector
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptCloseKeyProtector(FromBits<void*>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptCloseKeyProtector[calib_null_zero]");
    // ncrypt!NCryptCreateClaim
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptCreateClaim(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptCreateClaim[null_zero]");
    // ncrypt!NCryptDecrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptDecrypt(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptDecrypt[null_zero]");
    // ncrypt!NCryptDeleteKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptDeleteKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptDeleteKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptDeleteKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x80090026ULL, false, 0x0U, "NCryptDeleteKey[null_first_out_flag1]");
}

TEST(Func_Cap3_NCrypt, Group_03)
{
    RaiiBank bank;
    // ncrypt!NCryptDuplicateKeyProtectorHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptDuplicateKeyProtectorHandle(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int64_t*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptDuplicateKeyProtectorHandle[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptDuplicateKeyProtectorHandle(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int64_t*>(1U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptDuplicateKeyProtectorHandle[calib_typed_sized32]");
    // ncrypt!NCryptEnumAlgorithms
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumAlgorithms(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptEnumAlgorithms[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumAlgorithms(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptEnumAlgorithms[calib_typed_scratch]");
    // ncrypt!NCryptEnumKeys
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumKeys(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void**>(2U), bank.SizedStruct<void**>(3U, 256U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptEnumKeys[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumKeys(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void**>(2U), bank.SizedStruct<void**>(3U, 256U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptEnumKeys[calib_typed_scratch]");
    // ncrypt!NCryptEnumStorageProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumStorageProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptEnumStorageProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptEnumStorageProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), bank.Scratch<void**>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NCryptEnumStorageProviders[invalid_handle_scratch]");
    // ncrypt!NCryptGetProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptGetProperty(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptGetProperty[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptGetProperty(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptGetProperty[invalid_handle_scratch]");
    // ncrypt!NCryptIsKeyHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptIsKeyHandle(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NCryptIsKeyHandle[calib_null_zero]");
    // ncrypt!NCryptKeyDerivation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptKeyDerivation(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptKeyDerivation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptKeyDerivation(InvalidHandle<std::uintptr_t>(), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptKeyDerivation[calib_invalid_handle_scratch]");
    // ncrypt!NCryptOpenKeyProtector
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptOpenKeyProtector(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptOpenKeyProtector[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptOpenKeyProtector(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptOpenKeyProtector[invalid_handle_scratch]");
    // ncrypt!NCryptProtectKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptProtectKey(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const wchar_t**>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptProtectKey[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptProtectKey(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const wchar_t**>(1U, 32U), bank.SizedStruct<std::uint8_t*>(2U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U), InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptProtectKey[calib_typed_sized32]");
    // ncrypt!NCryptRegisterProtectionDescriptorName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptRegisterProtectionDescriptorName(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NCryptRegisterProtectionDescriptorName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptRegisterProtectionDescriptorName(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptRegisterProtectionDescriptorName[invalid_handle_scratch]");
    // ncrypt!NCryptSetAuditingInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptSetAuditingInterface(bank.SizedStruct<const void*>(0U, 256U)), 0xC0000061ULL, false, 0x0U, "NCryptSetAuditingInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptSetAuditingInterface(bank.Scratch<const void*>(0U)), 0xC0000061ULL, false, 0x0U, "NCryptSetAuditingInterface[invalid_handle_scratch]");
    // ncrypt!NCryptTranslateHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptTranslateHandle(bank.Scratch<std::uintptr_t*>(0U), bank.Scratch<std::uintptr_t*>(1U), InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x57U, "NCryptTranslateHandle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptTranslateHandle(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090027ULL, false, 0x0U, "NCryptTranslateHandle[calib_null_zero]");
    // ncrypt!NCryptUnprotectKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptUnprotectKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptUnprotectKey[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptUnprotectKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptUnprotectKey[calib_typed_sized32]");
    // ncrypt!NCryptVerifyClaim
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptVerifyClaim(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptVerifyClaim[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNCryptVerifyClaim(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "NCryptVerifyClaim[calib_scratch_zero_len]");
    // ncrypt!SslComputeSessionHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslComputeSessionHash(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslComputeSessionHash[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslComputeSessionHash(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslComputeSessionHash[calib_typed_scratch]");
    // ncrypt!SslEnumCipherSuitesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslEnumCipherSuitesEx(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uint64_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslEnumCipherSuitesEx[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslEnumCipherSuitesEx(bank.SizedStruct<std::uint32_t*>(0U, 32U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(2U, 32U), bank.SizedStruct<std::uint64_t*>(3U, 32U), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslEnumCipherSuitesEx[calib_typed_sized32]");
    // ncrypt!SslEnumEccCurves
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslEnumEccCurves(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslEnumEccCurves[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslEnumEccCurves(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslEnumEccCurves[calib_typed_scratch]");
    // ncrypt!SslExpandBinderKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandBinderKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandBinderKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandBinderKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandBinderKey[calib_typed_scratch]");
    // ncrypt!SslExpandExporterMasterKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandExporterMasterKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandExporterMasterKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandExporterMasterKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandExporterMasterKey[calib_typed_scratch]");
    // ncrypt!SslExpandNextGenTrafficKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandNextGenTrafficKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandNextGenTrafficKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandNextGenTrafficKey(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandNextGenTrafficKey[calib_typed_scratch]");
    // ncrypt!SslExpandPreSharedKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandPreSharedKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandPreSharedKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandPreSharedKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint64_t*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandPreSharedKey[calib_typed_scratch]");
    // ncrypt!SslExpandResumptionMasterKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandResumptionMasterKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandResumptionMasterKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandResumptionMasterKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandResumptionMasterKey[calib_typed_scratch]");
    // ncrypt!SslExpandTrafficKeys
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandTrafficKeys(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandTrafficKeys[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandTrafficKeys(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U), bank.Scratch<std::uint64_t*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandTrafficKeys[calib_typed_scratch]");
    // ncrypt!SslExpandWriteKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandWriteKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandWriteKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExpandWriteKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExpandWriteKey[calib_typed_scratch]");
    // ncrypt!SslExtractEarlyKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractEarlyKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractEarlyKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractEarlyKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractEarlyKey[calib_typed_scratch]");
}

TEST(Func_Cap3_NCrypt, Group_04)
{
    RaiiBank bank;
    // ncrypt!SslExtractHandshakeKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractHandshakeKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractHandshakeKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractHandshakeKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint64_t*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractHandshakeKey[calib_typed_scratch]");
    // ncrypt!SslExtractMasterKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractMasterKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractMasterKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslExtractMasterKey(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslExtractMasterKey[calib_typed_scratch]");
    // ncrypt!SslGeneratePreMasterKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslGeneratePreMasterKey(FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslGeneratePreMasterKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSslGeneratePreMasterKey(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80090026ULL, false, 0x0U, "SslGeneratePreMasterKey[calib_typed_scratch]");
}
