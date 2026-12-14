#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <gtest/gtest.h>

#include <Layers/BCryptExports.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{
namespace RetiredCrypto = CbNt::Layers::BCrypt;

struct ImageDigest final
{
    std::array<std::uint8_t, 32> bytes;
};

struct HashProvider final
{
    void* handle = nullptr;
    HashProvider() = default;
    HashProvider(const HashProvider&) = delete;
    HashProvider& operator=(const HashProvider&) = delete;
    ~HashProvider() noexcept
    {
        if (handle != nullptr)
        {
            EXPECT_EQ(RetiredCrypto::InvokeBCryptCloseAlgorithmProvider(handle, 0U).value(), 0);
        }
    }
};

// Do not run a retired ABI against an older, still functional DLL. Hash the
// image mapped by the resolver, including the WoW64 file redirection case.
inline void IdentifyRetiredImage(const wchar_t* module, const ImageDigest& expected, bool& matching)
{
    matching = false;
    const auto image = ::GetModuleHandleW(module);
    ASSERT_NE(image, nullptr);
    std::array<wchar_t, 1024> filename{};
    const auto used = ::GetModuleFileNameW(image, filename.data(), static_cast<DWORD>(filename.size()));
    ASSERT_GT(used, 0U);
    ASSERT_LT(used, filename.size());
    CbNt::Testing::ScopedWinHandle file(::CreateFileW(filename.data(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    ASSERT_NE(file.Get(), INVALID_HANDLE_VALUE);
    ASSERT_NE(file.Get(), nullptr);
    LARGE_INTEGER size{};
    ASSERT_NE(::GetFileSizeEx(file.Get(), &size), FALSE);
    ASSERT_GT(size.QuadPart, 0);
    ASSERT_LE(size.QuadPart, 64LL * 1024LL * 1024LL);
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size.QuadPart));
    DWORD read{};
    ASSERT_NE(::ReadFile(file.Get(), bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr), FALSE);
    ASSERT_EQ(read, bytes.size());
    HashProvider provider;
    ASSERT_EQ(RetiredCrypto::InvokeBCryptOpenAlgorithmProvider(&provider.handle, L"SHA256", nullptr, 0U).value(), 0);
    ASSERT_NE(provider.handle, nullptr);
    ImageDigest digest{};
    ASSERT_EQ(RetiredCrypto::InvokeBCryptHash(provider.handle, nullptr, 0U, bytes.data(), read,
        digest.bytes.data(), static_cast<std::uint32_t>(digest.bytes.size())).value(), 0);
    matching = digest.bytes == expected.bytes;
    if (CbNt::Testing::GetVerifiedWindowsBuildNumber() == 26340U)
    {
        ASSERT_TRUE(matching) << "Unreviewed binary revision on the compatibility build";
    }
}

struct alignas(16) RetiredArguments final
{
    using Buffer = std::array<std::uint64_t, 16>;
    std::array<Buffer, 12> storage{};
    std::array<char, 16> narrow{ 'C', 'B', 'N', 'T' };
    std::array<wchar_t, 16> wide{ L'C', L'B', L'N', L'T' };
    explicit RetiredArguments()
    {
        for (std::size_t i = 0; i < storage.size(); ++i)
        {
            storage[i].fill(0xB6A5293D7112AE19ULL + i);
        }
    }
    bool operator==(const RetiredArguments&) const = default;
    std::uintptr_t slot(std::size_t ordinal) noexcept
    {
        return std::bit_cast<std::uintptr_t>(storage.at(ordinal - 1U).data());
    }
};
} // namespace
