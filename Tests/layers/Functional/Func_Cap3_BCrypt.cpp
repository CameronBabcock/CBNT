/// @file Func_Cap3_BCrypt.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `bcrypt.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/BCryptExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::BCrypt;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_BCrypt, Group_01)
{
    RaiiBank bank;
    // bcrypt!BCryptAddContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[invalid_handle_scratch]");
    // bcrypt!BCryptAddContextFunctionProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptAddContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_sized32]");
    // bcrypt!BCryptConfigureContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_scratch]");
    // bcrypt!BCryptConfigureContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptConfigureContextFunction(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[invalid_handle_scratch]");
    // bcrypt!BCryptCreateContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateContext(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_scratch]");
    // bcrypt!BCryptCreateMultiHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateMultiHash(bank.Scratch<void*>(0U), InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptCreateMultiHash(bank.Scratch<void*>(0U), InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(5U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_scratch]");
    // bcrypt!BCryptDeleteContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeleteContext(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDeleteContext(FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_ptr_flag1]");
    // bcrypt!BCryptDuplicateHash
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateHash(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateHash(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[invalid_handle_scratch]");
    // bcrypt!BCryptDuplicateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptDuplicateKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[invalid_handle_scratch]");
    // bcrypt!BCryptEnumAlgorithms
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumAlgorithms(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumAlgorithms(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_scratch]");
    // bcrypt!BCryptEnumContextFunctionProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctionProviders(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctionProviders(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[invalid_handle_scratch]");
    // bcrypt!BCryptEnumContextFunctions
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctions(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContextFunctions(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_scratch]");
    // bcrypt!BCryptEnumContexts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContexts(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumContexts(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_scratch]");
    // bcrypt!BCryptEnumProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumProviders(FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumProviders(FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[invalid_handle_scratch]");
    // bcrypt!BCryptEnumRegisteredProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumRegisteredProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptEnumRegisteredProviders(bank.OutLen<std::uint32_t*>(0U, 0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[invalid_handle_scratch]");
    // bcrypt!BCryptGetFipsAlgorithmMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetFipsAlgorithmMode(bank.Scratch<std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptGetFipsAlgorithmMode(FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_null_zero]");
    // bcrypt!BCryptImportKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptImportKey(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<void*>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(16ULL), bank.Scratch<std::uint8_t*>(6U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_scratch]");
    // bcrypt!BCryptProcessMultiOperations
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptProcessMultiOperations(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptProcessMultiOperations(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_scratch]");
    // bcrypt!BCryptQueryContextConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextConfiguration(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryContextConfiguration(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_null_zero]");
    // bcrypt!BCryptQueryProviderRegistration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryProviderRegistration(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptQueryProviderRegistration(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_null_zero]");
    // bcrypt!BCryptRegisterProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRegisterProvider(FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRegisterProvider(bank.Scratch<const std::uint16_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_typed_scratch]");
    // bcrypt!BCryptRemoveContextFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunction(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunction(FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_ptr_flag1]");
    // bcrypt!BCryptRemoveContextFunctionProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptRemoveContextFunctionProvider(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::uint16_t*>(4U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_sized32]");
    // bcrypt!BCryptResolveProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptResolveProviders(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptResolveProviders(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_null_zero]");
    // bcrypt!BCryptSetAuditingInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetAuditingInterface(bank.SizedStruct<const void*>(0U, 256U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetAuditingInterface(bank.Scratch<const void*>(0U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[invalid_handle_scratch]");
}

TEST(Func_Cap3_BCrypt, Group_02)
{
    RaiiBank bank;
    // bcrypt!BCryptSetContextFunctionProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptSetContextFunctionProperty(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[invalid_handle_scratch]");
    // bcrypt!BCryptUnregisterProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterProvider(FromBits<const std::uint16_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBCryptUnregisterProvider(bank.Scratch<const std::uint16_t*>(0U)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_typed_scratch]");
}
