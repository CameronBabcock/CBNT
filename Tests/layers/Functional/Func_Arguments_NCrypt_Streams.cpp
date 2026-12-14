/// @file Func_Arguments_NCrypt_Streams.cpp
/// @brief Protect only synthetic process-local bytes and verify callback order and exact recovery.
#include <gtest/gtest.h>
#include <type_traits>
#include "Layers/NCryptExports.h"
#include <ncryptprotect.h>
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string_view>

namespace
{
namespace NC = CbNt::Layers::NCrypt;

static_assert(std::is_same_v<NC::TFnNCryptCreateProtectionDescriptor, decltype(&::NCryptCreateProtectionDescriptor)>);
static_assert(std::is_same_v<NC::TFnNCryptCloseProtectionDescriptor, decltype(&::NCryptCloseProtectionDescriptor)>);
static_assert(std::is_same_v<NC::TFnNCryptGetProtectionDescriptorInfo, decltype(&::NCryptGetProtectionDescriptorInfo)>);
static_assert(std::is_same_v<NC::TFnNCryptProtectSecret, decltype(&::NCryptProtectSecret)>);
static_assert(std::is_same_v<NC::TFnNCryptUnprotectSecret, decltype(&::NCryptUnprotectSecret)>);
static_assert(std::is_same_v<NC::TFnNCryptStreamOpenToProtect, decltype(&::NCryptStreamOpenToProtect)>);
static_assert(std::is_same_v<NC::TFnNCryptStreamOpenToUnprotect, decltype(&::NCryptStreamOpenToUnprotect)>);
static_assert(std::is_same_v<NC::TFnNCryptStreamOpenToUnprotectEx, decltype(&::NCryptStreamOpenToUnprotectEx)>);
static_assert(std::is_same_v<NC::TFnNCryptStreamClose, decltype(&::NCryptStreamClose)>);
static_assert(std::is_same_v<NC::TFnNCryptStreamUpdate, decltype(&::NCryptStreamUpdate)>);

struct Descriptor
{
    NCRYPT_DESCRIPTOR_HANDLE handle{};
    Descriptor() = default;
    Descriptor(const Descriptor&) = delete;
    Descriptor& operator=(const Descriptor&) = delete;
    ~Descriptor() noexcept
    {
        if (handle != nullptr)
        {
            EXPECT_EQ(NC::InvokeNCryptCloseProtectionDescriptor(handle).value_or(-1), ERROR_SUCCESS);
        }
    }
};

struct LocalDeleter
{
    void operator()(void* allocation) const noexcept
    {
        EXPECT_EQ(::LocalFree(static_cast<HLOCAL>(allocation)), nullptr);
    }
};
using LocalAllocation = std::unique_ptr<void, LocalDeleter>;

TEST(Func_Arguments_NCryptStreams, OwnedDescriptorAndSecretBuffers)
{
    constexpr std::array<BYTE, 12> message{ 0x32, 0, 0xFF, 0x80, 0xAB, 0, 1, 2, 3, 4, 5, 6 };
    constexpr wchar_t rule[] = L"LOCAL=machine";
    for (const bool optionalDescriptor : { false, true })
    {
        const DWORD flags = optionalDescriptor ? NCRYPT_SILENT_FLAG : 0U;
        Descriptor descriptor;
        ASSERT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(rule, 0U, &descriptor.handle).value(), ERROR_SUCCESS);
        ASSERT_NE(descriptor.handle, nullptr);
        void* text{};
        const auto info = NC::InvokeNCryptGetProtectionDescriptorInfo(descriptor.handle, nullptr,
            NCRYPT_PROTECTION_INFO_TYPE_DESCRIPTOR_STRING, &text).value();
        const LocalAllocation textOwner{ text };
        ASSERT_EQ(info, ERROR_SUCCESS);
        ASSERT_NE(text, nullptr);
        EXPECT_EQ(std::wstring_view(static_cast<const wchar_t*>(text)), rule);
        BYTE* encrypted{};
        ULONG bytes{};
        const auto protect = NC::InvokeNCryptProtectSecret(descriptor.handle, flags, message.data(),
            static_cast<ULONG>(message.size()), nullptr, nullptr, &encrypted, &bytes).value();
        const LocalAllocation ciphertext{ encrypted };
        ASSERT_EQ(protect, ERROR_SUCCESS);
        ASSERT_NE(encrypted, nullptr);
        ASSERT_GT(bytes, message.size());
        Descriptor recovered;
        BYTE* plain{};
        ULONG length{};
        const auto unprotect = NC::InvokeNCryptUnprotectSecret(optionalDescriptor ? &recovered.handle : nullptr,
            flags, encrypted, bytes, nullptr, nullptr, &plain, &length).value();
        const LocalAllocation plaintext{ plain };
        ASSERT_EQ(unprotect, ERROR_SUCCESS);
        EXPECT_EQ(recovered.handle != nullptr, optionalDescriptor);
        ASSERT_NE(plain, nullptr);
        ASSERT_EQ(length, message.size());
        EXPECT_EQ(std::memcmp(plain, message.data(), message.size()), 0);
    }
}

TEST(Func_Arguments_NCryptStreams, DescriptorAndSecretFailures)
{
    Descriptor descriptor;
    EXPECT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(nullptr, 0U, &descriptor.handle).value(), NTE_INVALID_PARAMETER);
    ASSERT_EQ(descriptor.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(L"not-a-rule", 0U, &descriptor.handle).value(), NTE_BAD_DATA);
    ASSERT_EQ(descriptor.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptCloseProtectionDescriptor(nullptr).value(), NTE_INVALID_HANDLE);
    void* info{};
    EXPECT_EQ(NC::InvokeNCryptGetProtectionDescriptorInfo(nullptr, nullptr, 1U, &info).value(), NTE_INVALID_HANDLE);
    ASSERT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(L"LOCAL=machine", 0U, &descriptor.handle).value(), ERROR_SUCCESS);
    EXPECT_EQ(NC::InvokeNCryptGetProtectionDescriptorInfo(descriptor.handle, nullptr, 1U, nullptr).value(), NTE_INVALID_PARAMETER);
    EXPECT_EQ(NC::InvokeNCryptGetProtectionDescriptorInfo(descriptor.handle, nullptr, 0xFFFFFFFFU, &info).value(), NTE_NOT_SUPPORTED);
    BYTE* output{};
    ULONG length{};
    const BYTE byte = 0x5A;
    EXPECT_EQ(NC::InvokeNCryptProtectSecret(nullptr, 0U, &byte, 1U, nullptr, nullptr, &output, &length).value(), NTE_INVALID_HANDLE);
    EXPECT_EQ(NC::InvokeNCryptProtectSecret(descriptor.handle, 0U, &byte, 0U, nullptr, nullptr, &output, &length).value(), NTE_INVALID_PARAMETER);
    EXPECT_EQ(NC::InvokeNCryptProtectSecret(descriptor.handle, 2U, &byte, 1U, nullptr, nullptr, &output, &length).value(), NTE_BAD_FLAGS);
    EXPECT_EQ(NC::InvokeNCryptUnprotectSecret(nullptr, 0U, nullptr, 0U, nullptr, nullptr, &output, &length).value(), NTE_INVALID_PARAMETER);
    EXPECT_EQ(NC::InvokeNCryptUnprotectSecret(nullptr, 2U, &byte, 1U, nullptr, nullptr, &output, &length).value(), NTE_BAD_FLAGS);
    EXPECT_EQ(output, nullptr);
    EXPECT_EQ(length, 0U);
}

struct Stream
{
    NCRYPT_STREAM_HANDLE handle{};
    Stream() = default;
    Stream(const Stream&) = delete;
    Stream& operator=(const Stream&) = delete;
    ~Stream() noexcept
    {
        if (handle != nullptr)
        {
            EXPECT_EQ(NC::InvokeNCryptStreamClose(handle).value_or(-1), ERROR_SUCCESS);
        }
    }
    void Close()
    {
        ASSERT_NE(handle, nullptr);
        ASSERT_EQ(NC::InvokeNCryptStreamClose(handle).value(), ERROR_SUCCESS);
        handle = nullptr;
    }
};

struct Collected
{
    std::array<BYTE, 32768> data{};
    std::size_t used{};
    unsigned callbacks{};
    unsigned descriptors{};
    unsigned descriptorFinal{};
    unsigned final{};
    SECURITY_STATUS Append(const BYTE* block, SIZE_T size, BOOL last) noexcept
    {
        if (final != 0U || size > data.size() - used || (size != 0U && block == nullptr))
            return NTE_INVALID_PARAMETER;
        if (size != 0U) std::memcpy(data.data() + used, block, size);
        used += size;
        ++callbacks;
        if (last != FALSE) ++final;
        return ERROR_SUCCESS;
    }
};

SECURITY_STATUS WINAPI Collect(void* context, const BYTE* block, SIZE_T size, BOOL last) noexcept
{
    return static_cast<Collected*>(context)->Append(block, size, last);
}
SECURITY_STATUS WINAPI CollectWithDescriptor(void* context, const BYTE* block, SIZE_T size,
    NCRYPT_DESCRIPTOR_HANDLE descriptor, BOOL last) noexcept
{
    auto& target = *static_cast<Collected*>(context);
    // A descriptor-only notification carries the update's final flag even
    // when a later notification delivers the plaintext of that update.
    if (descriptor != nullptr && block == nullptr && size == 0U)
    {
        ++target.descriptors;
        if (last != FALSE) ++target.descriptorFinal;
        return ERROR_SUCCESS;
    }
    return target.Append(block, size, last);
}

TEST(Func_Arguments_NCryptStreams, RejectInvalidInputs)
{
    const std::array<BYTE, 4> message{ 0, 0xAB, 0xCD, 0xFF };
    EXPECT_EQ(NC::InvokeNCryptStreamClose(nullptr).value(), NTE_INVALID_HANDLE);
    EXPECT_EQ(NC::InvokeNCryptStreamUpdate(nullptr, message.data(), message.size(), TRUE).value(), NTE_INVALID_HANDLE);
    EXPECT_EQ(NC::InvokeNCryptStreamUpdate(nullptr, nullptr, 0U, FALSE).value(), NTE_INVALID_HANDLE);
    Descriptor descriptor;
    ASSERT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(L"LOCAL=user", 0U, &descriptor.handle).value(), ERROR_SUCCESS);
    ASSERT_NE(descriptor.handle, nullptr);
    Collected data;
    NCRYPT_PROTECT_STREAM_INFO info{ &Collect, &data };
    NCRYPT_PROTECT_STREAM_INFO_EX extended{ &CollectWithDescriptor, &data };
    Stream target;
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToProtect(descriptor.handle, 0U, nullptr, nullptr, &target.handle).value(), NTE_INVALID_PARAMETER);
    ASSERT_EQ(target.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToProtect(nullptr, 0U, nullptr, &info, &target.handle).value(), NTE_INVALID_HANDLE);
    ASSERT_EQ(target.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToProtect(descriptor.handle, 1U, nullptr, &info, &target.handle).value(), NTE_BAD_FLAGS);
    ASSERT_EQ(target.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToUnprotect(nullptr, 0U, nullptr, &target.handle).value(), NTE_INVALID_PARAMETER);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToUnprotectEx(nullptr, 0U, nullptr, &target.handle).value(), NTE_INVALID_PARAMETER);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToUnprotect(&info, 1U, nullptr, &target.handle).value(), NTE_BAD_FLAGS);
    ASSERT_EQ(target.handle, nullptr);
    EXPECT_EQ(NC::InvokeNCryptStreamOpenToUnprotectEx(&extended, 2U, nullptr, &target.handle).value(), NTE_BAD_FLAGS);
    EXPECT_EQ(target.handle, nullptr);
    EXPECT_EQ(data.callbacks, 0U);
    // This bit is accepted by the extended entry but rejected by the basic one.
    ASSERT_EQ(NC::InvokeNCryptStreamOpenToUnprotectEx(&extended, NCRYPT_UNPROTECT_NO_DECRYPT, nullptr, &target.handle).value(), ERROR_SUCCESS);
    ASSERT_NO_FATAL_FAILURE(target.Close());
}

TEST(Func_Arguments_NCryptStreams, RoundTripAcrossChunkBoundaries)
{
    for (const bool silent : { false, true })
    {
        SCOPED_TRACE(silent ? "no user interface" : "default options");
        const DWORD flags = silent ? NCRYPT_SILENT_FLAG : 0U;
        Descriptor descriptor;
        ASSERT_EQ(NC::InvokeNCryptCreateProtectionDescriptor(L"LOCAL=machine", 0U, &descriptor.handle).value(), ERROR_SUCCESS);
        ASSERT_NE(descriptor.handle, nullptr);
        std::array<BYTE, 511> message{};
        for (std::size_t i = 0; i < message.size(); ++i)
            message[i] = static_cast<BYTE>((i * 19U + (silent ? 7U : 0U)) & 0xFFU);
        Collected encrypted;
        NCRYPT_PROTECT_STREAM_INFO info{ &Collect, &encrypted };
        Stream stream;
        ASSERT_EQ(NC::InvokeNCryptStreamOpenToProtect(descriptor.handle, flags, nullptr, &info, &stream.handle).value(), ERROR_SUCCESS);
        ASSERT_NE(stream.handle, nullptr);
        ASSERT_GT(encrypted.used, 0U);
        EXPECT_EQ(encrypted.final, 0U);
        const std::size_t split = silent ? 256U : 15U;
        ASSERT_EQ(NC::InvokeNCryptStreamUpdate(stream.handle, message.data(), split, FALSE).value(), ERROR_SUCCESS);
        EXPECT_EQ(encrypted.final, 0U);
        ASSERT_EQ(NC::InvokeNCryptStreamUpdate(stream.handle, message.data() + split, message.size() - split, TRUE).value(), ERROR_SUCCESS);
        EXPECT_EQ(encrypted.final, 1U);
        ASSERT_NO_FATAL_FAILURE(stream.Close());
        ASSERT_GT(encrypted.used, message.size());
        for (const bool extended : { false, true })
        {
            SCOPED_TRACE(extended ? "descriptor callback" : "ordinary callback");
            Collected recovered;
            NCRYPT_PROTECT_STREAM_INFO plainInfo{ &Collect, &recovered };
            NCRYPT_PROTECT_STREAM_INFO_EX extendedInfo{ &CollectWithDescriptor, &recovered };
            Stream plain;
            const auto status = extended ?
                NC::InvokeNCryptStreamOpenToUnprotectEx(&extendedInfo, flags, nullptr, &plain.handle).value() :
                NC::InvokeNCryptStreamOpenToUnprotect(&plainInfo, flags, nullptr, &plain.handle).value();
            ASSERT_EQ(status, ERROR_SUCCESS);
            ASSERT_NE(plain.handle, nullptr);
            ASSERT_EQ(NC::InvokeNCryptStreamUpdate(plain.handle, encrypted.data.data(), encrypted.used, TRUE).value(), ERROR_SUCCESS);
            ASSERT_NO_FATAL_FAILURE(plain.Close());
            EXPECT_EQ(recovered.final, 1U);
            EXPECT_EQ(recovered.descriptors, extended ? 1U : 0U);
            EXPECT_EQ(recovered.descriptorFinal, extended ? 1U : 0U);
            EXPECT_EQ(recovered.used, message.size());
            EXPECT_TRUE(std::equal(message.begin(), message.end(), recovered.data.begin()));
        }
        Collected metadata;
        NCRYPT_PROTECT_STREAM_INFO_EX metadataInfo{ &CollectWithDescriptor, &metadata };
        Stream metadataOnly;
        ASSERT_EQ(NC::InvokeNCryptStreamOpenToUnprotectEx(&metadataInfo, flags | NCRYPT_UNPROTECT_NO_DECRYPT,
            nullptr, &metadataOnly.handle).value(), ERROR_SUCCESS);
        ASSERT_NE(metadataOnly.handle, nullptr);
        ASSERT_EQ(NC::InvokeNCryptStreamUpdate(metadataOnly.handle, encrypted.data.data(), encrypted.used, TRUE).value(), ERROR_SUCCESS);
        ASSERT_NO_FATAL_FAILURE(metadataOnly.Close());
        EXPECT_EQ(metadata.descriptors, 1U);
        EXPECT_EQ(metadata.descriptorFinal, 1U);
        EXPECT_EQ(metadata.callbacks, 0U);
        EXPECT_EQ(metadata.used, 0U);
    }
}
} // namespace
