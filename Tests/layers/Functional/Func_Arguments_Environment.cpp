/// @file Func_Arguments_Environment.cpp
/// @brief Observe process-local environment changes without saving ambient values.
#include <gtest/gtest.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/Kernel32Exports.h>
#include <TestFixtures.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <type_traits>

namespace
{
namespace Base = CbNt::Layers::KernelBase;
namespace Kernel = CbNt::Layers::Kernel32;
namespace Fix = CbNt::Testing;
using Count = std::uint32_t;

template <typename Char>
std::basic_string<Char> Literal(std::string_view text)
{
    return { text.begin(), text.end() };
}

template <typename Char, typename Release>
class EnvironmentBlock final
{
public:
    EnvironmentBlock(Char* block, Release release) : m_block(block), m_free(release) {}
    EnvironmentBlock(const EnvironmentBlock&) = delete;
    EnvironmentBlock& operator=(const EnvironmentBlock&) = delete;
    ~EnvironmentBlock()
    {
        if (m_block != nullptr)
            EXPECT_EQ(m_free(m_block).value(), TRUE);
    }
    bool Contains(std::basic_string_view<Char> keyValue) const
    {
        if (!m_block)
            return false;
        for (auto* line = m_block; *line;)
        {
            const std::basic_string_view<Char> entry(line);
            if (entry == keyValue)
                return true;
            line += entry.size() + 1U;
        }
        return false;
    }
private:
    Char* m_block;
    Release m_free;
};

template <typename Char, typename Set, typename Get, typename Expand, typename Acquire, typename Release>
void EnvironmentCase(Set set, Get get, Expand expand, Acquire acquire, Release release)
{
    SCOPED_TRACE(sizeof(Char));
    constexpr bool narrow = std::is_same_v<Char, char>;
    const auto key = Literal<Char>("CBNT_Path_Tests_21");
    const auto fixed = Literal<Char>("token-74");
    const auto keyValue = key + Char('=') + fixed;
    const auto replacement = Literal<Char>("other");
    const auto empty = Literal<Char>("");
    const auto other = key + Char('=') + replacement;
    const auto lowercase = Literal<Char>("cbnt_path_tests_21");
    const auto expression = Literal<Char>("[%CBNT_Path_Tests_21%]/%cbnt_path_tests_21%");
    const auto target = Literal<Char>("[token-74]/token-74");
    const auto badKey = Literal<Char>("CBNT_bad=key");
    std::array<Char, 128> output{};
    ASSERT_EQ(set(key.c_str(), fixed.c_str()).value(), TRUE);

    const auto required = get(key.c_str(), nullptr, 0U).value();
    ASSERT_EQ(required, fixed.size() + 1U);
    output.fill(Char('#'));
    EXPECT_EQ(get(key.c_str(), output.data(), required - 1U).value(), required);
    EXPECT_EQ(output[required - 1U], Char('#'));
    ASSERT_EQ(get(lowercase.c_str(), output.data(), required).value(), fixed.size());
    EXPECT_TRUE(std::equal(fixed.begin(), fixed.end(), output.begin()));
    EXPECT_EQ(output[fixed.size()], Char{});
    EXPECT_EQ(output[required], Char('#'));

    const auto count = expand(expression.c_str(), nullptr, 0U).value();
    const auto populated = static_cast<Count>(target.size() + 1U);
    ASSERT_EQ(count, narrow ? populated + 1U : populated);
    output.fill(Char('#'));
    EXPECT_EQ(expand(expression.c_str(), output.data(), count - 1U).value(), count);
    EXPECT_EQ(output[count - 1U], Char('#'));
    output.fill(Char('#'));
    ASSERT_EQ(expand(expression.c_str(), output.data(), count).value(), populated);
    EXPECT_TRUE(std::equal(target.begin(), target.end(), output.begin()));
    EXPECT_EQ(output[target.size()], Char{});
    EXPECT_EQ(output[count], Char('#'));
    EXPECT_EQ(expand(empty.c_str(), output.data(), 2U).value(), 1U);
    EXPECT_EQ(output.front(), Char{});

    EnvironmentBlock before(acquire().value(), release);
    ASSERT_TRUE(before.Contains(keyValue));
    ASSERT_EQ(set(key.c_str(), replacement.c_str()).value(), TRUE);
    EnvironmentBlock after(acquire().value(), release);
    ASSERT_TRUE(after.Contains(other));
    EXPECT_FALSE(after.Contains(keyValue));
    EXPECT_TRUE(before.Contains(keyValue));
    EXPECT_FALSE(before.Contains(other));
    output.fill(Char('#'));
    ASSERT_EQ(get(key.c_str(), output.data(), 128U).value(), replacement.size());
    EXPECT_TRUE(std::equal(replacement.begin(), replacement.end(), output.begin()));
    EXPECT_EQ(output[replacement.size()], Char{});

    ASSERT_EQ(set(key.c_str(), empty.c_str()).value(), TRUE);
    output.fill(Char('#'));
    ::SetLastError(ERROR_INVALID_DATA);
    const auto present = get(key.c_str(), output.data(), 128U);
    const auto presentError = ::GetLastError();
    EXPECT_EQ(present.value(), 0U);
    EXPECT_EQ(presentError, ERROR_INVALID_DATA);
    EXPECT_EQ(output.front(), Char{});

    ASSERT_EQ(set(key.c_str(), nullptr).value(), TRUE);
    ::SetLastError(ERROR_SUCCESS);
    const auto absent = get(key.c_str(), output.data(), 128U);
    const auto error = ::GetLastError();
    EXPECT_EQ(absent.value(), 0U);
    EXPECT_EQ(error, ERROR_ENVVAR_NOT_FOUND);
    ASSERT_EQ(expand(expression.c_str(), output.data(), 128U).value(), expression.size() + 1U);
    EXPECT_TRUE(std::equal(expression.begin(), expression.end(), output.begin()));
    EXPECT_EQ(output[expression.size()], Char{});

    ::SetLastError(ERROR_SUCCESS);
    const auto invalid = set(badKey.c_str(), fixed.c_str());
    const auto badNameError = ::GetLastError();
    EXPECT_EQ(invalid.value(), FALSE);
    EXPECT_EQ(badNameError, ERROR_INVALID_PARAMETER);
}

template <typename Acquire, typename Release>
void AnsiAlias(Acquire acquire, Release release)
{
    ASSERT_EQ(::SetEnvironmentVariableA("CBNT_Path_Tests_21", "first"), TRUE);
    EnvironmentBlock first(acquire().value(), release);
    ASSERT_TRUE(first.Contains("CBNT_Path_Tests_21=first"));
    ASSERT_EQ(::SetEnvironmentVariableA("CBNT_Path_Tests_21", "second"), TRUE);
    EnvironmentBlock second(acquire().value(), release);
    EXPECT_TRUE(first.Contains("CBNT_Path_Tests_21=first"));
    EXPECT_TRUE(second.Contains("CBNT_Path_Tests_21=second"));
    EXPECT_FALSE(second.Contains("CBNT_Path_Tests_21=first"));
    EXPECT_EQ(::SetEnvironmentVariableA("CBNT_Path_Tests_21", nullptr), TRUE);
}

int VariableWorker()
{
    EnvironmentCase<char>(Base::InvokeSetEnvironmentVariableA, Base::InvokeGetEnvironmentVariableA,
        Base::InvokeExpandEnvironmentStringsA, Base::InvokeGetEnvironmentStringsA, Base::InvokeFreeEnvironmentStringsA);
    EnvironmentCase<wchar_t>(Base::InvokeSetEnvironmentVariableW, Base::InvokeGetEnvironmentVariableW,
        Base::InvokeExpandEnvironmentStringsW, Base::InvokeGetEnvironmentStringsW, Base::InvokeFreeEnvironmentStringsW);
    EnvironmentCase<char>(Kernel::InvokeSetEnvironmentVariableA, Kernel::InvokeGetEnvironmentVariableA,
        Kernel::InvokeExpandEnvironmentStringsA, Kernel::InvokeGetEnvironmentStringsA, Kernel::InvokeFreeEnvironmentStringsA);
    EnvironmentCase<wchar_t>(Kernel::InvokeSetEnvironmentVariableW, Kernel::InvokeGetEnvironmentVariableW,
        Kernel::InvokeExpandEnvironmentStringsW, Kernel::InvokeGetEnvironmentStringsW, Kernel::InvokeFreeEnvironmentStringsW);
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar Variables("EnvironmentValues", &VariableWorker);

int AliasWorker()
{
    AnsiAlias(Base::InvokeGetEnvironmentStrings, Base::InvokeFreeEnvironmentStringsA);
    AnsiAlias(Kernel::InvokeGetEnvironmentStrings, Kernel::InvokeFreeEnvironmentStringsA);
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar Aliases("EnvironmentAliases", &AliasWorker);

void RequireWorker(const char* name)
{
    const auto worker = Fix::RunSelfChildProbe(name, 20000U);
    ASSERT_TRUE(worker.launched);
    ASSERT_FALSE(worker.timedOut);
    EXPECT_EQ(worker.exitCode, 0U) << worker.output;
}

TEST(Func_Arguments_Environment, VariableState)
{
    RequireWorker("EnvironmentValues");
}

TEST(Func_Arguments_Environment, LegacySnapshot)
{
    RequireWorker("EnvironmentAliases");
}

std::string NameBytes(const std::wstring_view wide)
{
    const int chars = static_cast<int>(wide.size());
    const int bytes = ::WideCharToMultiByte(CP_ACP, 0, wide.data(), chars, nullptr, 0, nullptr, nullptr);
    EXPECT_GT(bytes, 0);
    if (bytes <= 0)
        return {};
    std::string result(static_cast<std::size_t>(bytes), '\0');
    EXPECT_EQ(::WideCharToMultiByte(CP_ACP, 0, wide.data(), chars, result.data(), bytes, nullptr, nullptr), bytes);
    return result;
}

TEST(Func_Arguments_Environment, BorrowedCommandLine)
{
    const auto* w = ::GetCommandLineW();
    const auto* a = ::GetCommandLineA();
    ASSERT_NE(w, nullptr);
    ASSERT_NE(a, nullptr);
    const std::wstring wide(w);
    const std::string narrow(a);
    ASSERT_FALSE(wide.empty());
    ASSERT_TRUE(NameBytes(wide) == narrow);
    for (int iteration = 0; iteration < 2; ++iteration)
    {
        EXPECT_EQ(Base::InvokeGetCommandLineW().value(), w);
        EXPECT_EQ(Base::InvokeGetCommandLineA().value(), a);
        EXPECT_EQ(Kernel::InvokeGetCommandLineW().value(), w);
        EXPECT_EQ(Kernel::InvokeGetCommandLineA().value(), a);
        EXPECT_TRUE(std::wstring_view(w) == wide);
        EXPECT_TRUE(std::string_view(a) == narrow);
    }
}

template <typename Char, typename Query>
void SizedName(Query query, const std::basic_string<Char>& expected, DWORD shortage, bool optional)
{
    const Count size = static_cast<Count>(expected.size());
    std::array<Char, 512> name{};
    name.fill(Char('#'));
    Count length = 0;
    ::SetLastError(ERROR_SUCCESS);
    const auto needed = query(optional ? nullptr : name.data(), &length);
    const DWORD queryError = ::GetLastError();
    ASSERT_EQ(needed.value(), FALSE);
    EXPECT_EQ(queryError, shortage);
    ASSERT_EQ(length, size + 1U);
    ASSERT_LT(length, name.size());
    EXPECT_EQ(name[0], Char('#'));

    length = size;
    ::SetLastError(ERROR_SUCCESS);
    const auto small = query(name.data(), &length);
    const DWORD smallError = ::GetLastError();
    ASSERT_EQ(small.value(), FALSE);
    EXPECT_EQ(smallError, shortage);
    ASSERT_EQ(length, size + 1U);
    EXPECT_EQ(name[size], Char('#'));

    name.fill(Char('#'));
    ASSERT_EQ(query(name.data(), &length).value(), TRUE);
    EXPECT_EQ(length, size);
    EXPECT_TRUE(std::equal(expected.begin(), expected.end(), name.begin()));
    EXPECT_EQ(name[size], Char{});
    EXPECT_EQ(name[size + 1U], Char('#'));
}

template <typename Char, typename Get>
void NameFormat(Get get, Count kind, const std::basic_string<Char>& expected)
{
    SizedName<Char>([&](Char* output, Count* size) { return get(kind, output, size); },
                    expected, ERROR_MORE_DATA, true);
}

template <typename Char, typename Get>
void InvalidNameFormat(Get get)
{
    std::array<Char, 256> name{};
    Count length = 256U;
    ::SetLastError(ERROR_SUCCESS);
    const auto invalid = get(ComputerNameMax, name.data(), &length);
    const auto error = ::GetLastError();
    EXPECT_EQ(invalid.value(), FALSE);
    EXPECT_EQ(error, ERROR_INVALID_PARAMETER);
}

TEST(Func_Arguments_Environment, NameFormats)
{
    for (const auto format : { ComputerNameNetBIOS, ComputerNameDnsHostname })
    {
        SCOPED_TRACE(format);
        std::array<wchar_t, 512> reference{};
        DWORD length = 512U;
        ASSERT_EQ(::GetComputerNameExW(format, reference.data(), &length), TRUE);
        ASSERT_GT(length, 0U);
        ASSERT_LT(length, reference.size());
        const std::wstring expected(reference.data(), length);
        const auto narrow = NameBytes(expected);
        if (format == ComputerNameNetBIOS)
        {
            SizedName(Kernel::InvokeGetComputerNameA, narrow, ERROR_BUFFER_OVERFLOW, false);
            SizedName(Kernel::InvokeGetComputerNameW, expected, ERROR_BUFFER_OVERFLOW, false);
        }
        NameFormat(Base::InvokeGetComputerNameExW, format, expected);
        NameFormat(Base::InvokeGetComputerNameExA, format, narrow);
        NameFormat(Kernel::InvokeGetComputerNameExW, format, expected);
        NameFormat(Kernel::InvokeGetComputerNameExA, format, narrow);
    }
    InvalidNameFormat<char>(Base::InvokeGetComputerNameExA);
    InvalidNameFormat<wchar_t>(Base::InvokeGetComputerNameExW);
    InvalidNameFormat<char>(Kernel::InvokeGetComputerNameExA);
    InvalidNameFormat<wchar_t>(Kernel::InvokeGetComputerNameExW);
}

template <typename Char, typename Set>
void CurrentPath(Set set, const std::basic_string<Char>& first, const std::basic_string<Char>& second,
                 const std::basic_string<Char>& missing, const std::wstring& outer, const std::wstring& nested)
{
    std::vector<wchar_t> storage(32767);
    auto compare = [&](const std::wstring& expected)
    {
        const auto length = ::GetCurrentDirectoryW(static_cast<DWORD>(storage.size()), storage.data());
        ASSERT_EQ(length, expected.size());
        ASSERT_LT(length, storage.size());
        EXPECT_TRUE(std::wstring_view(storage.data(), length) == expected);
        EXPECT_EQ(storage[length], L'\0');
    };
    ASSERT_EQ(set(first.c_str()).value(), TRUE);
    compare(outer);
    ASSERT_EQ(set(second.c_str()).value(), TRUE);
    compare(nested);
    ::SetLastError(ERROR_SUCCESS);
    const auto absent = set(missing.c_str());
    const auto error = ::GetLastError();
    EXPECT_EQ(absent.value(), FALSE);
    EXPECT_EQ(error, ERROR_PATH_NOT_FOUND);
    compare(nested);
    ASSERT_EQ(set(first.c_str()).value(), TRUE);
    compare(outer);
}

void ChangeDirectory()
{
    std::vector<wchar_t> saved(32767);
    const DWORD count = ::GetCurrentDirectoryW(static_cast<DWORD>(saved.size()), saved.data());
    ASSERT_GT(count, 0U);
    ASSERT_LT(count, saved.size());
    Fix::ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    const auto outer = dir.Path();
    const auto child = dir.ChildPath(L"subdirectory");
    const auto absent = dir.ChildPath(L"missing\\next");
    ASSERT_EQ(::CreateDirectoryW(child.c_str(), nullptr), TRUE);
    CurrentPath(Base::InvokeSetCurrentDirectoryW, outer, child, absent, outer, child);
    CurrentPath(Kernel::InvokeSetCurrentDirectoryW, outer, child, absent, outer, child);
    CurrentPath(Base::InvokeSetCurrentDirectoryA, NameBytes(outer), NameBytes(child), NameBytes(absent), outer, child);
    CurrentPath(Kernel::InvokeSetCurrentDirectoryA, NameBytes(outer), NameBytes(child), NameBytes(absent), outer, child);
    EXPECT_EQ(::SetCurrentDirectoryW(saved.data()), TRUE);
    EXPECT_EQ(::RemoveDirectoryW(child.c_str()), TRUE);
}

int DirectoryWorker()
{
    ChangeDirectory();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar DirectoryState("ScopedDirectoryState", &DirectoryWorker);

TEST(Func_Arguments_Environment, DirectoryState)
{
    RequireWorker("ScopedDirectoryState");
}

} // namespace
