/// @file Func_Arguments_PackageIdentity.cpp
/// @brief Round trips for synthetic package identities, independent of the installed applications.

#include <gtest/gtest.h>
#include "Layers/KernelBaseExports.h"
#include "Layers/Kernel32Exports.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <source_location>
#include <string>
#include <string_view>
#include <type_traits>

namespace
{
namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;

template <typename Ch>
std::basic_string<Ch> Text(std::string_view value)
{
    return { value.begin(), value.end() };
}

template <typename Result>
void CheckStatus(const Result& result, std::int32_t expected,
    const std::source_location& call = std::source_location::current())
{
    SCOPED_TRACE(call.line());
    ASSERT_TRUE(result && *result == expected)
        << "resolved=" << static_cast<bool>(result) << " status=" << result.value_or(-1)
        << " expected=" << expected;
}

template <typename Ch, typename Write>
void CheckSingle(const std::basic_string<Ch>& expected, Write&& write)
{
    std::uint32_t count{};
    const auto need = static_cast<std::uint32_t>(expected.size() + 1U);
    ASSERT_NO_FATAL_FAILURE(CheckStatus(write(&count, nullptr), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(count, need);
    std::basic_string<Ch> output(need + 1U, static_cast<Ch>('#'));
    --count;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(write(&count, output.data()), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(count, need);
    EXPECT_EQ(output[need - 1U], static_cast<Ch>('#'));
    ASSERT_NO_FATAL_FAILURE(CheckStatus(write(&count, output.data()), ERROR_SUCCESS));
    ASSERT_EQ(count, need);
    EXPECT_EQ(output.substr(0, expected.size()), expected);
    EXPECT_EQ(output[need - 1U], Ch{});
    EXPECT_EQ(output[need], static_cast<Ch>('#'));
}

template <typename Ch, typename Write>
void CheckSplit(const std::basic_string<Ch>& left, const std::basic_string<Ch>& right, Write&& split)
{
    std::uint32_t l{}, r{};
    const auto nl = static_cast<std::uint32_t>(left.size() + 1U);
    const auto nr = static_cast<std::uint32_t>(right.size() + 1U);
    ASSERT_NO_FATAL_FAILURE(CheckStatus(split(&l, nullptr, &r, nullptr), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(l, nl);
    ASSERT_EQ(r, nr);
    std::basic_string<Ch> a(l + 1U, static_cast<Ch>('#'));
    std::basic_string<Ch> b(r + 1U, static_cast<Ch>('#'));
    l = 0;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(split(&l, nullptr, &r, b.data()), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(l, nl);
    ASSERT_EQ(r, nr);
    r = 0;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(split(&l, a.data(), &r, nullptr), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(l, nl);
    ASSERT_EQ(r, nr);
    for (bool leftShort : { true, false })
    {
        l = leftShort ? nl - 1U : nl;
        r = leftShort ? nr : nr - 1U;
        ASSERT_NO_FATAL_FAILURE(CheckStatus(split(&l, a.data(), &r, b.data()), ERROR_INSUFFICIENT_BUFFER));
        ASSERT_EQ(l, nl);
        ASSERT_EQ(r, nr);
        EXPECT_EQ(a[nl], static_cast<Ch>('#'));
        EXPECT_EQ(b[nr], static_cast<Ch>('#'));
    }
    ASSERT_NO_FATAL_FAILURE(CheckStatus(split(&l, a.data(), &r, b.data()), ERROR_SUCCESS));
    EXPECT_EQ(l, nl);
    EXPECT_EQ(r, nr);
    EXPECT_EQ(a.substr(0, left.size()), left);
    EXPECT_EQ(b.substr(0, right.size()), right);
    EXPECT_EQ(a[nl - 1U], Ch{});
    EXPECT_EQ(b[nr - 1U], Ch{});
    EXPECT_EQ(a[nl], static_cast<Ch>('#'));
    EXPECT_EQ(b[nr], static_cast<Ch>('#'));
}

template <typename Ch, typename Id, typename Convert>
void ParseBytes(Convert convert, const std::basic_string<Ch>& full, const std::basic_string<Ch>& name,
    const std::basic_string<Ch>& resource, const std::basic_string<Ch>& publisher, const Id& input)
{
    std::uint32_t count{};
    constexpr auto basic = static_cast<std::uint32_t>(PACKAGE_INFORMATION_BASIC);
    constexpr auto complete = static_cast<std::uint32_t>(PACKAGE_INFORMATION_FULL);
    const auto need = static_cast<std::uint32_t>(sizeof(Id) +
        sizeof(Ch) * (name.size() + resource.size() + publisher.size() + 3U));
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), basic, &count, nullptr), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(count, need);
    alignas(Id) std::array<std::uint8_t, 512> bytes;
    bytes.fill(0xE5);
    ASSERT_LT(need, bytes.size());
    --count;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), basic, &count, bytes.data()), ERROR_INSUFFICIENT_BUFFER));
    ASSERT_EQ(count, need);
    EXPECT_EQ(bytes[need - 1U], 0xE5U);
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), basic, &count, bytes.data()), ERROR_SUCCESS));
    ASSERT_EQ(count, need);
    EXPECT_EQ(bytes[need], 0xE5U);
    Id id{};
    static_assert(std::is_trivially_copyable_v<Id>);
    std::memcpy(&id, bytes.data(), sizeof(id));
    EXPECT_EQ(id.reserved, 0U);
    EXPECT_EQ(id.processorArchitecture, input.processorArchitecture);
    EXPECT_EQ(id.version.Version, input.version.Version);
    EXPECT_EQ(id.publisher, nullptr);
    // Compare every string and the address it occupies in the returned allocation.
    std::size_t offset = sizeof(Id);
    const auto check = [&](const Ch* p, const std::basic_string<Ch>& expected) {
        const auto extent = (expected.size() + 1U) * sizeof(Ch);
        ASSERT_LE(offset + extent, need);
        ASSERT_EQ(static_cast<const void*>(p), static_cast<const void*>(bytes.data() + offset));
        EXPECT_EQ(std::memcmp(bytes.data() + offset, expected.c_str(), extent), 0);
        offset += extent;
    };
    ASSERT_NO_FATAL_FAILURE(check(id.name, name));
    ASSERT_NO_FATAL_FAILURE(check(id.resourceId, resource));
    ASSERT_NO_FATAL_FAILURE(check(id.publisherId, publisher));
    EXPECT_EQ(offset, need);
    count = 0;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), 0x80000000U, &count, nullptr), ERROR_INSUFFICIENT_BUFFER));
    EXPECT_EQ(count, need);
    count = 0;
    constexpr auto missing = std::is_same_v<Ch, char> ? ERROR_NOT_SUPPORTED : ERROR_NOT_FOUND;
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), complete, &count, nullptr), missing));
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(name.c_str(), basic, &count, nullptr), ERROR_INVALID_PARAMETER));
    ASSERT_NO_FATAL_FAILURE(CheckStatus(convert(full.c_str(), basic, nullptr, nullptr), ERROR_INVALID_PARAMETER));
}

template <typename Ch, typename Id>
struct Sample final
{
    std::basic_string<Ch> name;
    std::basic_string<Ch> publisher{ Text<Ch>("1234567890abc") };
    std::basic_string<Ch> resource;
    std::basic_string<Ch> relative;
    std::basic_string<Ch> family;
    std::basic_string<Ch> full;
    std::basic_string<Ch> app;
    Id id{};

    explicit Sample(bool second)
        : name(Text<Ch>(second ? "Cbnt.TestResource52" : "Cbnt.SampleA7391")),
          resource(Text<Ch>(second ? "fr" : "")), relative(Text<Ch>(second ? "Editor.Main" : "App")),
          family(name + Text<Ch>("_") + publisher),
          full(name + Text<Ch>(second ? "_10.20.30.40_x86_" : "_1.2.3.4_x64_") + resource + Text<Ch>("_") + publisher),
          app(family + Text<Ch>("!") + relative)
    {
        id.processorArchitecture = second ? PROCESSOR_ARCHITECTURE_INTEL : PROCESSOR_ARCHITECTURE_AMD64;
        id.version.Version = second ? 0x000A0014001E0028ULL : 0x0001000200030004ULL;
        id.name = name.data();
        id.publisherId = publisher.data();
        id.resourceId = second ? resource.data() : nullptr;
    }

    Sample(const Sample&) = delete;
    Sample& operator=(const Sample&) = delete;
};

template <typename Ch, typename Id>
void Convert(const Sample<Ch, Id>& s, auto format, auto parse, auto familyFromFull, auto familyFromId,
    auto fullFromId, auto idFromFull, auto split)
{
    ASSERT_NO_FATAL_FAILURE(CheckSingle(s.app, [&](auto count, auto text) {
        return format(s.family.c_str(), s.relative.c_str(), count, text);
    }));
    ASSERT_NO_FATAL_FAILURE(CheckSingle(s.family, [&](auto count, auto text) {
        return familyFromFull(s.full.c_str(), count, text);
    }));
    ASSERT_NO_FATAL_FAILURE(CheckSingle(s.family, [&](auto count, auto text) {
        return familyFromId(&s.id, count, text);
    }));
    ASSERT_NO_FATAL_FAILURE(CheckSingle(s.full, [&](auto count, auto text) {
        return fullFromId(&s.id, count, text);
    }));
    ASSERT_NO_FATAL_FAILURE(CheckSplit(s.family, s.relative, [&](auto l, auto a, auto r, auto b) {
        return parse(s.app.c_str(), l, a, r, b);
    }));
    ASSERT_NO_FATAL_FAILURE(CheckSplit(s.name, s.publisher, [&](auto l, auto a, auto r, auto b) {
        return split(s.family.c_str(), l, a, r, b);
    }));
    ASSERT_NO_FATAL_FAILURE(ParseBytes(idFromFull, s.full, s.name, s.resource, s.publisher, s.id));
    std::uint32_t count{}, count2{};
    const auto bad = Text<Ch>("!");
    CheckStatus(format(nullptr, s.relative.c_str(), &count, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(format(s.family.c_str(), bad.c_str(), &count, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(familyFromFull(bad.c_str(), &count, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(familyFromId(nullptr, &count, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(fullFromId(nullptr, &count, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(parse(s.family.c_str(), &count, nullptr, &count2, nullptr), ERROR_INVALID_PARAMETER);
    CheckStatus(split(s.name.c_str(), &count, nullptr, &count2, nullptr), ERROR_INVALID_PARAMETER);
}

template <typename Ch, typename Id>
void Validate(const Sample<Ch, Id>& s, auto family, auto full, auto id, auto name, auto relative, auto app)
{
    const auto invalid = Text<Ch>("!");
    const auto check = [&](auto verify, const auto& valid) {
        SCOPED_TRACE(::testing::PrintToString(valid));
        CheckStatus(verify(valid.c_str()), ERROR_SUCCESS);
        CheckStatus(verify(nullptr), ERROR_INVALID_PARAMETER);
        CheckStatus(verify(invalid.c_str()), ERROR_INVALID_PARAMETER);
    };
    check(family, s.family);
    check(full, s.full);
    {
        SCOPED_TRACE("package name component");
        // In both inspected builds this component helper rejects characters
        // accepted by the full-name parser. Exercise its own length limits.
        CheckStatus(name(s.name.c_str()), ERROR_INVALID_PARAMETER);
        CheckStatus(name(Text<Ch>("abc").c_str()), ERROR_INVALID_PARAMETER);
        CheckStatus(name(nullptr), ERROR_INVALID_PARAMETER);
        CheckStatus(name(Text<Ch>("!!").c_str()), ERROR_INVALID_PARAMETER);
        CheckStatus(name(Text<Ch>("!!!").c_str()), ERROR_SUCCESS);
        const std::basic_string<Ch> maximum(50, static_cast<Ch>('!'));
        const std::basic_string<Ch> over(51, static_cast<Ch>('!'));
        CheckStatus(name(maximum.c_str()), ERROR_SUCCESS);
        CheckStatus(name(over.c_str()), ERROR_INVALID_PARAMETER);
    }
    check(relative, s.relative);
    check(app, s.app);
    CheckStatus(id(&s.id), ERROR_SUCCESS);
    CheckStatus(id(nullptr), ERROR_INVALID_PARAMETER);
    Id withoutName = s.id;
    withoutName.name = nullptr;
    CheckStatus(id(&withoutName), ERROR_INVALID_PARAMETER);
}
} // namespace

TEST(Func_Arguments_PackageIdentity, EncodingsAndFields)
{
    for (bool second : { false, true })
    {
        SCOPED_TRACE(second);
        const Sample<char, KB::PACKAGE_IDA> narrow(second);
        const Sample<wchar_t, PACKAGE_ID> wide(second);
        {
            SCOPED_TRACE("KB narrow Convert");
            ASSERT_NO_FATAL_FAILURE(Convert(narrow,
                KB::InvokeFormatApplicationUserModelIdA,
                KB::InvokeParseApplicationUserModelIdA,
                KB::InvokePackageFamilyNameFromFullNameA,
                KB::InvokePackageFamilyNameFromIdA,
                KB::InvokePackageFullNameFromIdA,
                KB::InvokePackageIdFromFullNameA,
                KB::InvokePackageNameAndPublisherIdFromFamilyNameA));
        }
        {
            SCOPED_TRACE("KB narrow Validate");
            ASSERT_NO_FATAL_FAILURE(Validate(narrow,
                KB::InvokeVerifyPackageFamilyNameA,
                KB::InvokeVerifyPackageFullNameA,
                KB::InvokeVerifyPackageIdA,
                KB::InvokeVerifyPackageNameA,
                KB::InvokeVerifyPackageRelativeApplicationIdA,
                KB::InvokeVerifyApplicationUserModelIdA));
        }
        {
            SCOPED_TRACE("KB wide Convert");
            ASSERT_NO_FATAL_FAILURE(Convert(wide,
                KB::InvokeFormatApplicationUserModelId,
                KB::InvokeParseApplicationUserModelId,
                KB::InvokePackageFamilyNameFromFullName,
                KB::InvokePackageFamilyNameFromId,
                KB::InvokePackageFullNameFromId,
                KB::InvokePackageIdFromFullName,
                KB::InvokePackageNameAndPublisherIdFromFamilyName));
        }
        {
            SCOPED_TRACE("KB wide Validate");
            ASSERT_NO_FATAL_FAILURE(Validate(wide,
                KB::InvokeVerifyPackageFamilyName,
                KB::InvokeVerifyPackageFullName,
                KB::InvokeVerifyPackageId,
                KB::InvokeVerifyPackageName,
                KB::InvokeVerifyPackageRelativeApplicationId,
                KB::InvokeVerifyApplicationUserModelId));
        }
        {
            SCOPED_TRACE("K32 wide Convert");
            ASSERT_NO_FATAL_FAILURE(Convert(wide,
                K32::InvokeFormatApplicationUserModelId,
                K32::InvokeParseApplicationUserModelId,
                K32::InvokePackageFamilyNameFromFullName,
                K32::InvokePackageFamilyNameFromId,
                K32::InvokePackageFullNameFromId,
                K32::InvokePackageIdFromFullName,
                K32::InvokePackageNameAndPublisherIdFromFamilyName));
        }
    }
}
