/// @file Func_Arguments_Paths.cpp
/// @brief Compare ANSI and Unicode directory queries against the process environment.
#include <gtest/gtest.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/Kernel32Exports.h>
#include <TestFixtures.h>
#include <array>
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#pragma comment(lib, "OneCore.lib")

namespace
{
namespace Base = CbNt::Layers::KernelBase;
namespace Kernel = CbNt::Layers::Kernel32;
using Count = std::uint32_t;
// A counted UTF-16 directory must fit in 65535 bytes including its terminator.
constexpr Count directoryCapacity = 32767U;

using FullPathA = Count(WINAPI*)(const char*, Count, char*, char**);
using FullPathW = Count(WINAPI*)(const wchar_t*, Count, wchar_t*, wchar_t**);
using AttributesA = std::int32_t(WINAPI*)(const char*, Count, WIN32_FILE_ATTRIBUTE_DATA*);
using AttributesW = std::int32_t(WINAPI*)(const wchar_t*, Count, WIN32_FILE_ATTRIBUTE_DATA*);
static_assert(std::is_same_v<Base::TFnGetFullPathNameA, FullPathA>);
static_assert(std::is_same_v<Base::TFnGetFullPathNameW, FullPathW>);
static_assert(std::is_same_v<Kernel::TFnGetFullPathNameA, FullPathA>);
static_assert(std::is_same_v<Kernel::TFnGetFullPathNameW, FullPathW>);
static_assert(std::is_same_v<Base::TFnGetFileAttributesExA, AttributesA>);
static_assert(std::is_same_v<Base::TFnGetFileAttributesExW, AttributesW>);
static_assert(std::is_same_v<Kernel::TFnGetFileAttributesExA, AttributesA>);
static_assert(std::is_same_v<Kernel::TFnGetFileAttributesExW, AttributesW>);
static_assert(sizeof(WIN32_FILE_ATTRIBUTE_DATA) == 36);

std::string Ansi(const std::wstring_view text)
{
    if (text.empty())
        return {};
    const auto units = static_cast<int>(text.size());
    const int bytes = ::WideCharToMultiByte(CP_ACP, 0, text.data(), units, nullptr, 0, nullptr, nullptr);
    EXPECT_GT(bytes, 0);
    if (bytes <= 0)
        return {};
    std::string result(static_cast<std::size_t>(bytes), '\0');
    EXPECT_EQ(::WideCharToMultiByte(CP_ACP, 0, text.data(), units, result.data(), bytes, nullptr, nullptr), bytes);
    return result;
}

template <typename Char>
void CheckTextAndGuard(const std::vector<Char>& buffer, const std::basic_string<Char>& expected)
{
    ASSERT_GE(buffer.size(), expected.size() + 3U);
    EXPECT_EQ(buffer.front(), Char('#'));
    EXPECT_TRUE(std::equal(expected.begin(), expected.end(), buffer.begin() + 1));
    EXPECT_EQ(buffer[expected.size() + 1U], Char{});
    EXPECT_EQ(buffer.back(), Char('#'));
}

enum class DirectoryKind { Existing, Temporary, Dll, Machine };

template <typename Char, typename Query>
void CheckDirectory(const Query& query, const std::basic_string<Char>& expected, const DirectoryKind kind)
{
    const auto chars = static_cast<Count>(expected.size());
    const Count need = chars + 1U;
    EXPECT_EQ(query(nullptr, 0U).value(), need);
    std::vector<Char> probe(need + 2U, Char('#'));
    EXPECT_EQ(query(probe.data() + 1, 0U).value(), need);
    EXPECT_TRUE(std::ranges::all_of(probe, [](Char c) { return c == Char('#'); }));

    EXPECT_EQ(query(probe.data() + 1, chars).value(), need);
    EXPECT_EQ(probe.front(), Char('#'));
    EXPECT_EQ(probe[chars + 1U], Char('#'));
    if (kind == DirectoryKind::Temporary && std::is_same_v<Char, wchar_t>)
    {
        ASSERT_GT(chars, 1U);
        EXPECT_TRUE(std::equal(expected.begin(), expected.end() - 1, probe.begin() + 1));
        EXPECT_EQ(probe[chars], Char{});
    }
    else if (kind == DirectoryKind::Dll && chars != 0U)
    {
        EXPECT_EQ(probe[1], Char{});
        if constexpr (std::is_same_v<Char, char>)
        {
            // ANSI conversion writes a terminated prefix before the error path
            // clears the first byte. The caller must ignore the remaining text.
            ASSERT_GT(chars, 2U);
            for (Count i = 1; i < chars - 1U; ++i)
                EXPECT_EQ(probe[i + 1U], expected[i]) << i;
            EXPECT_EQ(probe[chars], Char{});
        }
        else
        {
            EXPECT_TRUE(std::all_of(probe.begin() + 2, probe.end(), [](Char c) { return c == Char('#'); }));
        }
    }
    else
    {
        EXPECT_TRUE(std::ranges::all_of(probe, [](Char c) { return c == Char('#'); }));
    }

    for (const Count capacity : { need, need + 17U })
    {
        std::vector<Char> result(capacity + 2U, Char('#'));
        ::SetLastError(ERROR_SUCCESS);
        const auto got = query(result.data() + 1, capacity);
        const DWORD error = ::GetLastError();
        const bool ansiDll = std::is_same_v<Char, char> && kind == DirectoryKind::Dll && chars != 0U;
        EXPECT_EQ(got.value(), ansiDll ? chars - 1U : chars);
        if (chars == 0U)
            EXPECT_EQ(error, ERROR_SUCCESS);
        CheckTextAndGuard(result, expected);
    }
}

template <typename Reference, typename Narrow, typename Wide>
void CheckDirectoryPair(const Reference& read, const Narrow& narrow, const Wide& wide,
                        const DirectoryKind kind = DirectoryKind::Existing)
{
    std::vector<wchar_t> buffer(directoryCapacity, L'#');
    ::SetLastError(ERROR_SUCCESS);
    const auto count = read(buffer.data(), directoryCapacity);
    const auto error = ::GetLastError();
    ASSERT_LT(count, directoryCapacity);
    if (kind == DirectoryKind::Dll && count == 0U)
        ASSERT_EQ(error, ERROR_SUCCESS);
    else
        ASSERT_GT(count, 0U);
    ASSERT_EQ(buffer[count], L'\0');
    const std::wstring expected(buffer.data(), count);
    if (kind == DirectoryKind::Existing)
    {
        const DWORD attributes = ::GetFileAttributesW(expected.c_str());
        ASSERT_NE(attributes, INVALID_FILE_ATTRIBUTES);
        EXPECT_NE(attributes & FILE_ATTRIBUTE_DIRECTORY, 0U);
    }
    if (kind == DirectoryKind::Temporary)
        ASSERT_EQ(expected.back(), L'\\');
    {
        SCOPED_TRACE("UTF-16");
        CheckDirectory(wide, expected, kind);
    }
    SCOPED_TRACE("ANSI conversion");
    CheckDirectory(narrow, Ansi(expected), kind);
}

template <typename Narrow, typename Wide, typename Reference>
void LengthFirstPair(const Narrow narrow, const Wide wide, const Reference reference, const DirectoryKind kind)
{
    CheckDirectoryPair([&](wchar_t* p, Count n) { return reference(n, p); },
        [&](char* p, Count n) { return narrow(n, p); },
        [&](wchar_t* p, Count n) { return wide(n, p); }, kind);
}

TEST(Func_Arguments_Paths, SystemDirectory)
{
    CheckDirectoryPair(::GetSystemDirectoryW, Base::InvokeGetSystemDirectoryA, Base::InvokeGetSystemDirectoryW);
    CheckDirectoryPair(::GetSystemDirectoryW, Kernel::InvokeGetSystemDirectoryA, Kernel::InvokeGetSystemDirectoryW);
}

TEST(Func_Arguments_Paths, WindowsDirectory)
{
    CheckDirectoryPair(::GetWindowsDirectoryW, Base::InvokeGetWindowsDirectoryA, Base::InvokeGetWindowsDirectoryW);
    CheckDirectoryPair(::GetWindowsDirectoryW, Kernel::InvokeGetWindowsDirectoryA, Kernel::InvokeGetWindowsDirectoryW);
}

TEST(Func_Arguments_Paths, SystemWindowsDirectory)
{
    CheckDirectoryPair(::GetSystemWindowsDirectoryW, Base::InvokeGetSystemWindowsDirectoryA, Base::InvokeGetSystemWindowsDirectoryW);
    CheckDirectoryPair(::GetSystemWindowsDirectoryW, Kernel::InvokeGetSystemWindowsDirectoryA, Kernel::InvokeGetSystemWindowsDirectoryW);
}

TEST(Func_Arguments_Paths, SystemWow64Directory)
{
    CheckDirectoryPair(::GetSystemWow64DirectoryW, Base::InvokeGetSystemWow64DirectoryA, Base::InvokeGetSystemWow64DirectoryW);
    CheckDirectoryPair(::GetSystemWow64DirectoryW, Kernel::InvokeGetSystemWow64DirectoryA, Kernel::InvokeGetSystemWow64DirectoryW);
}

TEST(Func_Arguments_Paths, CurrentDirectory)
{
    LengthFirstPair(Base::InvokeGetCurrentDirectoryA, Base::InvokeGetCurrentDirectoryW,
                    ::GetCurrentDirectoryW, DirectoryKind::Existing);
    LengthFirstPair(Kernel::InvokeGetCurrentDirectoryA, Kernel::InvokeGetCurrentDirectoryW,
                    ::GetCurrentDirectoryW, DirectoryKind::Existing);
}

TEST(Func_Arguments_Paths, TempPath)
{
    LengthFirstPair(Base::InvokeGetTempPathA, Base::InvokeGetTempPathW,
                    ::GetTempPathW, DirectoryKind::Temporary);
    LengthFirstPair(Kernel::InvokeGetTempPathA, Kernel::InvokeGetTempPathW,
                    ::GetTempPathW, DirectoryKind::Temporary);
}

TEST(Func_Arguments_Paths, TempPath2)
{
    LengthFirstPair(Base::InvokeGetTempPath2A, Base::InvokeGetTempPath2W,
                    ::GetTempPath2W, DirectoryKind::Temporary);
    LengthFirstPair(Kernel::InvokeGetTempPath2A, Kernel::InvokeGetTempPath2W,
                    ::GetTempPath2W, DirectoryKind::Temporary);
}

// Only the disposable worker changes process directory state. It uses the
// installed system directory and never loads a fixture library.
template <typename Char, typename Set>
void CheckDllSelection(const Set& set, const std::basic_string<Char>& directory, const std::wstring& expected)
{
    std::array<wchar_t, MAX_PATH + 1U> observed{};
    ASSERT_EQ(set(directory.c_str()).value(), TRUE);
    ASSERT_EQ(::GetDllDirectoryW(MAX_PATH, observed.data()), expected.size());
    ASSERT_STREQ(observed.data(), expected.c_str());

    const Char empty[] = { Char{} };
    ASSERT_EQ(set(empty).value(), TRUE);
    observed.fill(L'#');
    ::SetLastError(ERROR_SUCCESS);
    const DWORD afterEmpty = ::GetDllDirectoryW(MAX_PATH, observed.data());
    const auto emptyError = ::GetLastError();
    EXPECT_EQ(afterEmpty, 0U);
    EXPECT_EQ(emptyError, ERROR_SUCCESS);
    EXPECT_EQ(observed.front(), L'\0');

    ASSERT_EQ(set(nullptr).value(), TRUE);
    observed.fill(L'#');
    ::SetLastError(ERROR_SUCCESS);
    const DWORD afterReset = ::GetDllDirectoryW(MAX_PATH, observed.data());
    const auto resetError = ::GetLastError();
    EXPECT_EQ(afterReset, 0U);
    EXPECT_EQ(resetError, ERROR_SUCCESS);
    EXPECT_EQ(observed.front(), L'\0');
}

void DirectorySelection()
{
    std::array<wchar_t, MAX_PATH + 1U> location{};
    const auto count = ::GetSystemDirectoryW(location.data(), MAX_PATH);
    ASSERT_GT(count, 0U);
    ASSERT_LT(count, location.size());
    const std::wstring expected(location.data(), count);
    ASSERT_NO_FATAL_FAILURE(CheckDllSelection(Kernel::InvokeSetDllDirectoryA, Ansi(expected), expected));
    ASSERT_NO_FATAL_FAILURE(CheckDllSelection(Kernel::InvokeSetDllDirectoryW, expected, expected));
    LengthFirstPair(Kernel::InvokeGetDllDirectoryA, Kernel::InvokeGetDllDirectoryW,
                    ::GetDllDirectoryW, DirectoryKind::Dll);
    ASSERT_EQ(::SetDllDirectoryW(expected.c_str()), TRUE);
    LengthFirstPair(Kernel::InvokeGetDllDirectoryA, Kernel::InvokeGetDllDirectoryW,
                    ::GetDllDirectoryW, DirectoryKind::Dll);
    EXPECT_EQ(::SetDllDirectoryW(nullptr), TRUE);
}

int DllDirectoryWorker()
{
    DirectorySelection();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const CbNt::Testing::ChildSpecRegistrar RegisterDllDirectory("DirectorySelection", &DllDirectoryWorker);

TEST(Func_Arguments_Paths, DllDirectory)
{
    const auto worker = CbNt::Testing::RunSelfChildProbe("DirectorySelection", 20000U);
    ASSERT_TRUE(worker.launched);
    ASSERT_FALSE(worker.timedOut);
    EXPECT_EQ(worker.exitCode, 0U) << worker.output;
}

TEST(Func_Arguments_Paths, MachineDirectory)
{
    for (const WORD machine : std::array<WORD, 2>{ IMAGE_FILE_MACHINE_I386, IMAGE_FILE_MACHINE_ARMNT })
    {
        SCOPED_TRACE(machine);
        CheckDirectoryPair([&](wchar_t* p, Count n) { return ::GetSystemWow64Directory2W(p, n, machine); },
            [&](char* p, Count n) { return Base::InvokeGetSystemWow64Directory2A(p, n, machine); },
            [&](wchar_t* p, Count n) { return Base::InvokeGetSystemWow64Directory2W(p, n, machine); },
            DirectoryKind::Machine);
    }
    std::array<char, 512> a{};
    std::array<wchar_t, 512> w{};
    a.fill('#');
    w.fill(L'#');
    ::SetLastError(ERROR_SUCCESS);
    const auto badA = Base::InvokeGetSystemWow64Directory2A(a.data(), 512, 0xFFFF);
    const auto errorA = ::GetLastError();
    ::SetLastError(ERROR_SUCCESS);
    const auto badW = Base::InvokeGetSystemWow64Directory2W(w.data(), 512, 0xFFFF);
    const auto errorW = ::GetLastError();
    EXPECT_EQ(badA.value(), 0U);
    EXPECT_EQ(badW.value(), 0U);
    EXPECT_EQ(errorA, ERROR_BAD_ARGUMENTS);
    EXPECT_EQ(errorW, ERROR_BAD_ARGUMENTS);
    EXPECT_TRUE(std::ranges::all_of(a, [](char c) { return c == '#'; }));
    EXPECT_TRUE(std::ranges::all_of(w, [](wchar_t c) { return c == L'#'; }));
}

template <typename Char, typename Query>
void CheckFullPath(const Query& query, const std::basic_string<Char>& input, const std::basic_string<Char>& path,
                   const std::basic_string<Char>& leaf)
{
    const Count length = static_cast<Count>(path.size());
    const Count need = length + 1U;
    SCOPED_TRACE(sizeof(Char));
    const auto required = query(input.c_str(), 0U, nullptr, nullptr).value();
    const Count beforeCollapse = static_cast<Count>(input.size()) + 1U;
    ASSERT_EQ(required, (std::is_same_v<Char, wchar_t>) ? beforeCollapse : need);
    EXPECT_EQ(query(path.c_str(), 0U, nullptr, nullptr).value(), need);
    std::vector<Char> buffer(required + 2U, Char('#'));
    EXPECT_EQ(query(path.c_str(), length, buffer.data() + 1, nullptr).value(), need);
    EXPECT_EQ(buffer[0], Char('#'));
    EXPECT_EQ(buffer[length + 1U], Char('#'));

    buffer.assign(required + 2U, Char('#'));
    Char* leafAddress = nullptr;
    ASSERT_EQ(query(input.c_str(), required, buffer.data() + 1, &leafAddress).value(), length);
    CheckTextAndGuard(buffer, path);
    ASSERT_GE(path.size(), leaf.size());
    ASSERT_EQ(leafAddress, buffer.data() + 1 + (path.size() - leaf.size()));
    EXPECT_TRUE(std::equal(leaf.begin(), leaf.end(), leafAddress));

    buffer.assign(required + 2U, Char('#'));
    ASSERT_EQ(query(path.c_str(), need, buffer.data() + 1, nullptr).value(), length);
    CheckTextAndGuard(buffer, path);

    const Char empty[] = { Char{} };
    ::SetLastError(ERROR_SUCCESS);
    const auto failed = query(empty, required, buffer.data() + 1, &leafAddress);
    const auto error = ::GetLastError();
    EXPECT_EQ(failed.value(), 0U);
    EXPECT_EQ(error, ERROR_INVALID_NAME);
}

TEST(Func_Arguments_Paths, FullPath)
{
    CbNt::Testing::ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    const std::wstring leaf = L"argument proof.txt";
    const std::wstring path = dir.ChildPath(leaf);
    const std::wstring input = dir.ChildPath(L"ghost\\..\\.\\argument proof.txt");
    CheckFullPath(Base::InvokeGetFullPathNameW, input, path, leaf);
    CheckFullPath(Kernel::InvokeGetFullPathNameW, input, path, leaf);
    CheckFullPath(Base::InvokeGetFullPathNameA, Ansi(input), Ansi(path), Ansi(leaf));
    CheckFullPath(Kernel::InvokeGetFullPathNameA, Ansi(input), Ansi(path), Ansi(leaf));
}

template <typename Char, typename Query>
void CheckFileAlias(const Query& query, const std::basic_string<Char>& input,
                    const std::basic_string<Char>& path, const std::basic_string<Char>& missing)
{
    const auto length = static_cast<Count>(path.size());
    const auto size = query(input.c_str(), nullptr, 0U).value();
    ASSERT_EQ(size, length + 1U);
    std::vector<Char> buffer(size + 2U, Char('#'));
    EXPECT_EQ(query(input.c_str(), buffer.data() + 1, length).value(), size);
    EXPECT_EQ(buffer.front(), Char('#'));
    EXPECT_EQ(buffer[length + 1U], Char('#'));
    buffer.assign(size + 2U, Char('#'));
    ASSERT_EQ(query(input.c_str(), buffer.data() + 1, size).value(), length);
    CheckTextAndGuard(buffer, path);
    const Count capacity = (std::max)(static_cast<Count>(input.size()) + 1U, size);
    buffer.assign(capacity + 2U, Char('#'));
    std::copy(input.begin(), input.end(), buffer.begin() + 1);
    buffer[1U + input.size()] = Char{};
    ASSERT_EQ(query(buffer.data() + 1, buffer.data() + 1, capacity).value(), length);
    CheckTextAndGuard(buffer, path);
    ::SetLastError(ERROR_SUCCESS);
    const auto absent = query(missing.c_str(), buffer.data() + 1, capacity);
    const auto error = ::GetLastError();
    EXPECT_EQ(absent.value(), 0U);
    EXPECT_EQ(error, ERROR_FILE_NOT_FOUND);
}

TEST(Func_Arguments_Paths, AliasRoundTrip)
{
    using namespace CbNt::Testing;
    ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile file(dir, L"Alias fixture for paths.txt", "data");
    ASSERT_TRUE(file.Valid());
    const auto& path = file.Path();
    const auto missing = dir.ChildPath(L"Absent name for alias lookup.txt");
    std::vector<wchar_t> reference(directoryCapacity);
    const auto count = ::GetShortPathNameW(path.c_str(), reference.data(), directoryCapacity);
    ASSERT_GT(count, 0U);
    ASSERT_LT(count, directoryCapacity);
    const std::wstring shortPath(reference.data(), count);
    const auto expanded = ::GetLongPathNameW(shortPath.c_str(), reference.data(), directoryCapacity);
    ASSERT_GT(expanded, 0U);
    ASSERT_LT(expanded, directoryCapacity);
    const std::wstring longPath(reference.data(), expanded);
    ASSERT_TRUE(longPath.ends_with(L"\\Alias fixture for paths.txt"));
    CheckFileAlias(Base::InvokeGetShortPathNameW, path, shortPath, missing);
    CheckFileAlias(Kernel::InvokeGetShortPathNameW, path, shortPath, missing);
    CheckFileAlias(Kernel::InvokeGetShortPathNameA, Ansi(path), Ansi(shortPath), Ansi(missing));
    CheckFileAlias(Base::InvokeGetLongPathNameW, shortPath, longPath, missing);
    CheckFileAlias(Kernel::InvokeGetLongPathNameW, shortPath, longPath, missing);
    CheckFileAlias(Base::InvokeGetLongPathNameA, Ansi(shortPath), Ansi(longPath), Ansi(missing));
    CheckFileAlias(Kernel::InvokeGetLongPathNameA, Ansi(shortPath), Ansi(longPath), Ansi(missing));
}

template <typename Char, typename Simple, typename Extended>
void CheckAttributes(const Simple& basic, const Extended& detailed,
                     const std::basic_string<Char>& filename, const std::basic_string<Char>& directory,
                     const std::basic_string<Char>& missing, const WIN32_FILE_ATTRIBUTE_DATA& reference)
{
    EXPECT_EQ(basic(filename.c_str()).value(), reference.dwFileAttributes);
    const DWORD dirFlags = basic(directory.c_str()).value();
    ASSERT_NE(dirFlags, INVALID_FILE_ATTRIBUTES);
    EXPECT_NE(dirFlags & FILE_ATTRIBUTE_DIRECTORY, 0U);
    WIN32_FILE_ATTRIBUTE_DATA data{};
    ASSERT_EQ(detailed(filename.c_str(), GetFileExInfoStandard, &data).value(), TRUE);
    EXPECT_EQ(data.dwFileAttributes, reference.dwFileAttributes);
    EXPECT_EQ(data.nFileSizeHigh, 0U);
    EXPECT_EQ(data.nFileSizeLow, 7U);
    EXPECT_EQ(::CompareFileTime(&data.ftLastWriteTime, &reference.ftLastWriteTime), 0);
    EXPECT_EQ(::CompareFileTime(&data.ftCreationTime, &reference.ftCreationTime), 0);
    ASSERT_EQ(detailed(directory.c_str(), GetFileExInfoStandard, &data).value(), TRUE);
    EXPECT_EQ(data.dwFileAttributes, dirFlags);

    ::SetLastError(ERROR_SUCCESS);
    const auto absent = basic(missing.c_str());
    const auto absence = ::GetLastError();
    EXPECT_EQ(absent.value(), INVALID_FILE_ATTRIBUTES);
    EXPECT_EQ(absence, ERROR_FILE_NOT_FOUND);
    ::SetLastError(ERROR_SUCCESS);
    const auto absentEx = detailed(missing.c_str(), GetFileExInfoStandard, &data);
    const auto absenceEx = ::GetLastError();
    EXPECT_EQ(absentEx.value(), FALSE);
    EXPECT_EQ(absenceEx, ERROR_FILE_NOT_FOUND);
    ::SetLastError(ERROR_SUCCESS);
    const auto rejected = detailed(filename.c_str(), GetFileExMaxInfoLevel, &data);
    const auto invalidLevel = ::GetLastError();
    EXPECT_EQ(rejected.value(), FALSE);
    EXPECT_EQ(invalidLevel, ERROR_INVALID_PARAMETER);
}

TEST(Func_Arguments_Paths, Attributes)
{
    using namespace CbNt::Testing;
    ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile file(dir, L"seven.txt", "1234567");
    ASSERT_TRUE(file.Valid());
    const std::wstring missing = dir.ChildPath(L"absent.txt");
    WIN32_FILE_ATTRIBUTE_DATA reference{};
    ASSERT_NE(::GetFileAttributesExW(file.Path().c_str(), GetFileExInfoStandard, &reference), FALSE);
    ASSERT_EQ(reference.nFileSizeLow, 7U);
    CheckAttributes(Base::InvokeGetFileAttributesW, Base::InvokeGetFileAttributesExW,
                    file.Path(), dir.Path(), missing, reference);
    CheckAttributes(Kernel::InvokeGetFileAttributesW, Kernel::InvokeGetFileAttributesExW,
                    file.Path(), dir.Path(), missing, reference);
    CheckAttributes(Base::InvokeGetFileAttributesA, Base::InvokeGetFileAttributesExA,
                    file.PathAnsi(), Ansi(dir.Path()), Ansi(missing), reference);
    CheckAttributes(Kernel::InvokeGetFileAttributesA, Kernel::InvokeGetFileAttributesExA,
                    file.PathAnsi(), Ansi(dir.Path()), Ansi(missing), reference);
}

template <typename Char, typename Query>
void CheckFinalPath(const Query& query, HANDLE file, const Count flags, const std::basic_string<Char>& path)
{
    const Count length = static_cast<Count>(path.size());
    SCOPED_TRACE(sizeof(Char));
    // On this build the ANSI query reports ANSI_STRING.Length, even if the
    // buffer cannot hold the final zero. The Unicode query includes the zero.
    constexpr bool narrow = std::is_same_v<Char, char>;
    const Count reported = query(file, nullptr, 0U, flags).value();
    ASSERT_EQ(reported, narrow ? length : length + 1U);
    const Count need = reported + (narrow ? 1U : 0U);
    std::vector<Char> buffer(need + 2U, Char('#'));
    EXPECT_EQ(query(file, buffer.data() + 1, length, flags).value(), reported);
    if constexpr (narrow)
        EXPECT_TRUE(std::ranges::all_of(buffer, [](Char c) { return c == Char('#'); }));
    EXPECT_EQ(buffer.front(), Char('#'));
    EXPECT_EQ(buffer[length + 1U], Char('#'));
    buffer.assign(need + 2U, Char('#'));
    ASSERT_EQ(query(file, buffer.data() + 1, need, flags).value(), length);
    CheckTextAndGuard(buffer, path);
}

template <typename Char, typename Query>
void CheckFinalFailures(const Query& query, HANDLE file)
{
    std::array<Char, 512> output{};
    ::SetLastError(ERROR_SUCCESS);
    const auto badFlags = query(file, output.data(), 512U, VOLUME_NAME_GUID | VOLUME_NAME_NT);
    const auto errorFlags = ::GetLastError();
    EXPECT_EQ(badFlags.value(), 0U);
    EXPECT_EQ(errorFlags, ERROR_INVALID_PARAMETER);

    ::SetLastError(ERROR_SUCCESS);
    const auto badHandle = query(nullptr, output.data(), 512U, VOLUME_NAME_DOS);
    const auto errorHandle = ::GetLastError();
    EXPECT_EQ(badHandle.value(), 0U);
    EXPECT_EQ(errorHandle, ERROR_INVALID_HANDLE);
}

TEST(Func_Arguments_Paths, FinalPathFromOpenFile)
{
    using namespace CbNt::Testing;
    ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile file(dir, L"flagged file.txt", "body");
    ASSERT_TRUE(file.Valid());
    ScopedWinHandle opened(::CreateFileW(file.Path().c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    ASSERT_TRUE(opened.Valid());
    const auto handle = opened.Get();
    constexpr std::array<Count, 4> modes{
        VOLUME_NAME_DOS | FILE_NAME_NORMALIZED,
        VOLUME_NAME_DOS | FILE_NAME_OPENED,
        VOLUME_NAME_NT | FILE_NAME_NORMALIZED,
        VOLUME_NAME_NONE | FILE_NAME_NORMALIZED
    };
    for (const auto flags : modes)
    {
        SCOPED_TRACE(flags);
        std::vector<wchar_t> reference(directoryCapacity);
        const DWORD count = ::GetFinalPathNameByHandleW(handle, reference.data(), directoryCapacity, flags);
        ASSERT_GT(count, 0U);
        ASSERT_LT(count, directoryCapacity);
        const std::wstring expected(reference.data(), count);
        ASSERT_TRUE(expected.ends_with(L"\\flagged file.txt"));
        if (flags == VOLUME_NAME_NT)
            EXPECT_TRUE(expected.starts_with(L"\\Device\\"));
        else if (flags == VOLUME_NAME_NONE)
            EXPECT_TRUE(expected.starts_with(L"\\") && !expected.starts_with(L"\\\\"));
        else
            EXPECT_TRUE(expected.starts_with(L"\\\\?\\"));
        CheckFinalPath(Base::InvokeGetFinalPathNameByHandleW, handle, flags, expected);
        CheckFinalPath(Kernel::InvokeGetFinalPathNameByHandleW, handle, flags, expected);
        CheckFinalPath(Base::InvokeGetFinalPathNameByHandleA, handle, flags, Ansi(expected));
        CheckFinalPath(Kernel::InvokeGetFinalPathNameByHandleA, handle, flags, Ansi(expected));
    }
    CheckFinalFailures<char>(Base::InvokeGetFinalPathNameByHandleA, handle);
    CheckFinalFailures<char>(Kernel::InvokeGetFinalPathNameByHandleA, handle);
    CheckFinalFailures<wchar_t>(Base::InvokeGetFinalPathNameByHandleW, handle);
    CheckFinalFailures<wchar_t>(Kernel::InvokeGetFinalPathNameByHandleW, handle);
}

} // namespace
