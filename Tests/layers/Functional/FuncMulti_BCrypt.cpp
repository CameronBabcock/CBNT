/// @file FuncMulti_BCrypt.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `bcrypt.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::BCrypt::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/BCryptExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"


#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::BCrypt;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_BCrypt, Group_01)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptAddContextFunction(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptAddContextFunction(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunction[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptAddContextFunctionProvider(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const std::uint16_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::uint16_t*>(3U, 2U), arena.LayerArg<std::uint16_t*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptAddContextFunctionProvider(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const std::uint16_t*>(1U, 35U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::uint16_t*>(3U, 2U), arena.LayerArg<std::uint16_t*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptAddContextFunctionProvider[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptConfigureContext(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<const void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptConfigureContext(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContext[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptConfigureContextFunction(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<const void*>(4U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptConfigureContextFunction(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<const void*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptConfigureContextFunction[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptCreateContext(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<const void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptCreateContext(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptCreateContext[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptCreateMultiHash(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 1U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint8_t*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<std::uint8_t*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 27U), arena.LayerArg<std::uint32_t>(7U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptCreateMultiHash(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 1U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint8_t*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 40U), arena.LayerArg<std::uint8_t*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 40U), arena.LayerArg<std::uint32_t>(7U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptCreateMultiHash[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDeleteContext(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDeleteContext(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<const wchar_t*>(1U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptDeleteContext[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDuplicateHash(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDuplicateHash(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateHash[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDuplicateKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptDuplicateKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptDuplicateKey[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumAlgorithms(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 28U), arena.LayerArg<void**>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumAlgorithms(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 3U), arena.LayerArg<void**>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x0ULL, false, 0x0U, "BCryptEnumAlgorithms[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContextFunctionProviders(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<void*>(5U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContextFunctionProviders(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<void*>(5U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctionProviders[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContextFunctions(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<std::uint32_t>(2U, 8U), arena.LayerArg<std::uint32_t*>(3U, 28U), arena.LayerArg<void*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContextFunctions(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t>(2U, 8U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContextFunctions[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContexts(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 28U), arena.LayerArg<void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumContexts(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 3U), arena.LayerArg<void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptEnumContexts[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumProviders(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<std::uint32_t*>(1U, 3U), arena.LayerArg<void**>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumProviders(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t*>(1U, 3U), arena.LayerArg<void**>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptEnumProviders[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumRegisteredProviders(arena.LayerArg<std::uint32_t*>(0U, 3U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptEnumRegisteredProviders(arena.LayerArg<std::uint32_t*>(0U, 3U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "BCryptEnumRegisteredProviders[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptGetFipsAlgorithmMode(arena.LayerArg<std::uint8_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptGetFipsAlgorithmMode(arena.LayerArg<std::uint8_t*>(0U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptGetFipsAlgorithmMode[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptGetProperty(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptGetProperty[calib_InvalidHandle]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptGetProperty(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptGetProperty[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptImportKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<void*>(3U, 1U), arena.LayerArg<std::uint8_t*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 27U), arena.LayerArg<std::uint8_t*>(6U, 2U), arena.LayerArg<std::uint32_t>(7U, 27U), arena.LayerArg<std::uint32_t>(8U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptImportKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<void*>(3U, 1U), arena.LayerArg<std::uint8_t*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 40U), arena.LayerArg<std::uint8_t*>(6U, 2U), arena.LayerArg<std::uint32_t>(7U, 40U), arena.LayerArg<std::uint32_t>(8U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptImportKey[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptProcessMultiOperations(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptProcessMultiOperations(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 40U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0xC0000008ULL, false, 0x0U, "BCryptProcessMultiOperations[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptQueryContextConfiguration(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptQueryContextConfiguration(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptQueryContextConfiguration[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptQueryProviderRegistration(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptQueryProviderRegistration(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptQueryProviderRegistration[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRegisterProvider(arena.LayerArg<const std::uint16_t*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRegisterProvider(arena.LayerArg<const std::uint16_t*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptRegisterProvider[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRemoveContextFunction(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRemoveContextFunction(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<const wchar_t*>(3U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunction[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRemoveContextFunctionProvider(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const std::uint16_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::uint16_t*>(3U, 2U), arena.LayerArg<std::uint16_t*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptRemoveContextFunctionProvider(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const std::uint16_t*>(1U, 35U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::uint16_t*>(3U, 2U), arena.LayerArg<std::uint16_t*>(4U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptRemoveContextFunctionProvider[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptResolveProviders(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 3U), arena.LayerArg<void*>(7U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptResolveProviders(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptResolveProviders[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptSetAuditingInterface(arena.LayerArg<const void*>(0U, 29U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptSetAuditingInterface(arena.LayerArg<const void*>(0U, 2U)), 0xC0000061ULL, false, 0x0U, "BCryptSetAuditingInterface[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptSetContextFunctionProperty(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<const wchar_t*>(4U, 7U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint8_t*>(6U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptSetContextFunctionProperty(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<const wchar_t*>(4U, 5U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint8_t*>(6U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptSetContextFunctionProperty[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptUnregisterProvider(arena.LayerArg<const std::uint16_t*>(0U, 0U)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBCryptUnregisterProvider(arena.LayerArg<const std::uint16_t*>(0U, 2U)), 0xC000000DULL, false, 0x0U, "BCryptUnregisterProvider[calib_typed_scratch]");
}

