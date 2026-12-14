/// @file Func_Arguments_Console.cpp
/// @brief Measured console contracts in child processes with private input and output.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/Kernel32Exports.h>
#include <TestFixtures.h>
#include <TestHelpers.h>
#include <Windows.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <string_view>
#include <utility>

namespace
{
namespace Fix = CbNt::Testing;
namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;
using U32 = std::uint32_t;

template <class R, class V>
::testing::AssertionResult Returned(const R& result, const V expected, const DWORD error = ERROR_SUCCESS)
{
    const auto actualError = ::GetLastError();
    if (!result) return ::testing::AssertionFailure() << "Missing console export";
    if (*result != expected || (error != ERROR_SUCCESS && actualError != error))
    {
        return ::testing::AssertionFailure() << "Return " << *result << ", expected " << expected
                                            << ", last error " << actualError << ", expected " << error;
    }
    return ::testing::AssertionSuccess();
}

struct PrivateConsole final
{
    PrivateConsole() = default;
    PrivateConsole(const PrivateConsole&) = delete;
    PrivateConsole& operator=(const PrivateConsole&) = delete;
    ~PrivateConsole()
    {
        if (active) EXPECT_NE(::FreeConsole(), FALSE);
    }
    bool active = false;
};

Fix::ScopedWinHandle OpenConsole(const wchar_t* name)
{
    return Fix::ScopedWinHandle(::CreateFileW(name, GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0U, nullptr));
}

struct KBCalls final
{
    static constexpr auto AddConsoleAliasA = &KB::InvokeAddConsoleAliasA;
    static constexpr auto AddConsoleAliasW = &KB::InvokeAddConsoleAliasW;
    static constexpr auto AllocConsole = &KB::InvokeAllocConsole;
    static constexpr auto CreateConsoleScreenBuffer = &KB::InvokeCreateConsoleScreenBuffer;
    static constexpr auto ExpungeConsoleCommandHistoryA = &KB::InvokeExpungeConsoleCommandHistoryA;
    static constexpr auto ExpungeConsoleCommandHistoryW = &KB::InvokeExpungeConsoleCommandHistoryW;
    static constexpr auto FillConsoleOutputAttribute = &KB::InvokeFillConsoleOutputAttribute;
    static constexpr auto FillConsoleOutputCharacterA = &KB::InvokeFillConsoleOutputCharacterA;
    static constexpr auto FillConsoleOutputCharacterW = &KB::InvokeFillConsoleOutputCharacterW;
    static constexpr auto FlushConsoleInputBuffer = &KB::InvokeFlushConsoleInputBuffer;
    static constexpr auto FreeConsole = &KB::InvokeFreeConsole;
    static constexpr auto GetConsoleAliasA = &KB::InvokeGetConsoleAliasA;
    static constexpr auto GetConsoleAliasExesA = &KB::InvokeGetConsoleAliasExesA;
    static constexpr auto GetConsoleAliasExesLengthA = &KB::InvokeGetConsoleAliasExesLengthA;
    static constexpr auto GetConsoleAliasExesLengthW = &KB::InvokeGetConsoleAliasExesLengthW;
    static constexpr auto GetConsoleAliasExesW = &KB::InvokeGetConsoleAliasExesW;
    static constexpr auto GetConsoleAliasW = &KB::InvokeGetConsoleAliasW;
    static constexpr auto GetConsoleAliasesA = &KB::InvokeGetConsoleAliasesA;
    static constexpr auto GetConsoleAliasesLengthA = &KB::InvokeGetConsoleAliasesLengthA;
    static constexpr auto GetConsoleAliasesLengthW = &KB::InvokeGetConsoleAliasesLengthW;
    static constexpr auto GetConsoleAliasesW = &KB::InvokeGetConsoleAliasesW;
    static constexpr auto GetConsoleCP = &KB::InvokeGetConsoleCP;
    static constexpr auto GetConsoleCommandHistoryA = &KB::InvokeGetConsoleCommandHistoryA;
    static constexpr auto GetConsoleCommandHistoryLengthA = &KB::InvokeGetConsoleCommandHistoryLengthA;
    static constexpr auto GetConsoleCommandHistoryLengthW = &KB::InvokeGetConsoleCommandHistoryLengthW;
    static constexpr auto GetConsoleCommandHistoryW = &KB::InvokeGetConsoleCommandHistoryW;
    static constexpr auto GetConsoleCursorInfo = &KB::InvokeGetConsoleCursorInfo;
    static constexpr auto GetConsoleDisplayMode = &KB::InvokeGetConsoleDisplayMode;
    static constexpr auto GetConsoleFontSize = &KB::InvokeGetConsoleFontSize;
    static constexpr auto GetConsoleHistoryInfo = &KB::InvokeGetConsoleHistoryInfo;
    static constexpr auto GetConsoleMode = &KB::InvokeGetConsoleMode;
    static constexpr auto GetConsoleOutputCP = &KB::InvokeGetConsoleOutputCP;
    static constexpr auto GetConsoleProcessList = &KB::InvokeGetConsoleProcessList;
    static constexpr auto GetConsoleScreenBufferInfo = &KB::InvokeGetConsoleScreenBufferInfo;
    static constexpr auto GetConsoleScreenBufferInfoEx = &KB::InvokeGetConsoleScreenBufferInfoEx;
    static constexpr auto GetConsoleSelectionInfo = &KB::InvokeGetConsoleSelectionInfo;
    static constexpr auto GetConsoleTitleA = &KB::InvokeGetConsoleTitleA;
    static constexpr auto GetConsoleTitleW = &KB::InvokeGetConsoleTitleW;
    static constexpr auto GetConsoleWindow = &KB::InvokeGetConsoleWindow;
    static constexpr auto GetCurrentConsoleFont = &KB::InvokeGetCurrentConsoleFont;
    static constexpr auto GetCurrentConsoleFontEx = &KB::InvokeGetCurrentConsoleFontEx;
    static constexpr auto GetLargestConsoleWindowSize = &KB::InvokeGetLargestConsoleWindowSize;
    static constexpr auto GetNumberOfConsoleInputEvents = &KB::InvokeGetNumberOfConsoleInputEvents;
    static constexpr auto GetNumberOfConsoleMouseButtons = &KB::InvokeGetNumberOfConsoleMouseButtons;
    static constexpr auto PeekConsoleInputA = &KB::InvokePeekConsoleInputA;
    static constexpr auto PeekConsoleInputW = &KB::InvokePeekConsoleInputW;
    static constexpr auto ReadConsoleA = &KB::InvokeReadConsoleA;
    static constexpr auto ReadConsoleInputA = &KB::InvokeReadConsoleInputA;
    static constexpr auto ReadConsoleInputW = &KB::InvokeReadConsoleInputW;
    static constexpr auto ReadConsoleOutputA = &KB::InvokeReadConsoleOutputA;
    static constexpr auto ReadConsoleOutputAttribute = &KB::InvokeReadConsoleOutputAttribute;
    static constexpr auto ReadConsoleOutputCharacterA = &KB::InvokeReadConsoleOutputCharacterA;
    static constexpr auto ReadConsoleOutputCharacterW = &KB::InvokeReadConsoleOutputCharacterW;
    static constexpr auto ReadConsoleOutputW = &KB::InvokeReadConsoleOutputW;
    static constexpr auto ReadConsoleW = &KB::InvokeReadConsoleW;
    static constexpr auto ScrollConsoleScreenBufferA = &KB::InvokeScrollConsoleScreenBufferA;
    static constexpr auto ScrollConsoleScreenBufferW = &KB::InvokeScrollConsoleScreenBufferW;
    static constexpr auto SetConsoleActiveScreenBuffer = &KB::InvokeSetConsoleActiveScreenBuffer;
    static constexpr auto SetConsoleCP = &KB::InvokeSetConsoleCP;
    static constexpr auto SetConsoleCursorInfo = &KB::InvokeSetConsoleCursorInfo;
    static constexpr auto SetConsoleCursorPosition = &KB::InvokeSetConsoleCursorPosition;
    static constexpr auto SetConsoleHistoryInfo = &KB::InvokeSetConsoleHistoryInfo;
    static constexpr auto SetConsoleMode = &KB::InvokeSetConsoleMode;
    static constexpr auto SetConsoleNumberOfCommandsA = &KB::InvokeSetConsoleNumberOfCommandsA;
    static constexpr auto SetConsoleNumberOfCommandsW = &KB::InvokeSetConsoleNumberOfCommandsW;
    static constexpr auto SetConsoleOutputCP = &KB::InvokeSetConsoleOutputCP;
    static constexpr auto SetConsoleScreenBufferInfoEx = &KB::InvokeSetConsoleScreenBufferInfoEx;
    static constexpr auto SetConsoleScreenBufferSize = &KB::InvokeSetConsoleScreenBufferSize;
    static constexpr auto SetConsoleTextAttribute = &KB::InvokeSetConsoleTextAttribute;
    static constexpr auto SetConsoleTitleA = &KB::InvokeSetConsoleTitleA;
    static constexpr auto SetConsoleTitleW = &KB::InvokeSetConsoleTitleW;
    static constexpr auto SetConsoleWindowInfo = &KB::InvokeSetConsoleWindowInfo;
    static constexpr auto WriteConsoleA = &KB::InvokeWriteConsoleA;
    static constexpr auto WriteConsoleInputA = &KB::InvokeWriteConsoleInputA;
    static constexpr auto WriteConsoleInputW = &KB::InvokeWriteConsoleInputW;
    static constexpr auto WriteConsoleOutputA = &KB::InvokeWriteConsoleOutputA;
    static constexpr auto WriteConsoleOutputAttribute = &KB::InvokeWriteConsoleOutputAttribute;
    static constexpr auto WriteConsoleOutputCharacterA = &KB::InvokeWriteConsoleOutputCharacterA;
    static constexpr auto WriteConsoleOutputCharacterW = &KB::InvokeWriteConsoleOutputCharacterW;
    static constexpr auto WriteConsoleOutputW = &KB::InvokeWriteConsoleOutputW;
    static constexpr auto WriteConsoleW = &KB::InvokeWriteConsoleW;
};

struct K32Calls final
{
    static constexpr auto AddConsoleAliasA = &K32::InvokeAddConsoleAliasA;
    static constexpr auto AddConsoleAliasW = &K32::InvokeAddConsoleAliasW;
    static constexpr auto AllocConsole = &K32::InvokeAllocConsole;
    static constexpr auto CreateConsoleScreenBuffer = &K32::InvokeCreateConsoleScreenBuffer;
    static constexpr auto ExpungeConsoleCommandHistoryA = &K32::InvokeExpungeConsoleCommandHistoryA;
    static constexpr auto ExpungeConsoleCommandHistoryW = &K32::InvokeExpungeConsoleCommandHistoryW;
    static constexpr auto FillConsoleOutputAttribute = &K32::InvokeFillConsoleOutputAttribute;
    static constexpr auto FillConsoleOutputCharacterA = &K32::InvokeFillConsoleOutputCharacterA;
    static constexpr auto FillConsoleOutputCharacterW = &K32::InvokeFillConsoleOutputCharacterW;
    static constexpr auto FlushConsoleInputBuffer = &K32::InvokeFlushConsoleInputBuffer;
    static constexpr auto FreeConsole = &K32::InvokeFreeConsole;
    static constexpr auto GetConsoleAliasA = &K32::InvokeGetConsoleAliasA;
    static constexpr auto GetConsoleAliasExesA = &K32::InvokeGetConsoleAliasExesA;
    static constexpr auto GetConsoleAliasExesLengthA = &K32::InvokeGetConsoleAliasExesLengthA;
    static constexpr auto GetConsoleAliasExesLengthW = &K32::InvokeGetConsoleAliasExesLengthW;
    static constexpr auto GetConsoleAliasExesW = &K32::InvokeGetConsoleAliasExesW;
    static constexpr auto GetConsoleAliasW = &K32::InvokeGetConsoleAliasW;
    static constexpr auto GetConsoleAliasesA = &K32::InvokeGetConsoleAliasesA;
    static constexpr auto GetConsoleAliasesLengthA = &K32::InvokeGetConsoleAliasesLengthA;
    static constexpr auto GetConsoleAliasesLengthW = &K32::InvokeGetConsoleAliasesLengthW;
    static constexpr auto GetConsoleAliasesW = &K32::InvokeGetConsoleAliasesW;
    static constexpr auto GetConsoleCP = &K32::InvokeGetConsoleCP;
    static constexpr auto GetConsoleCommandHistoryA = &K32::InvokeGetConsoleCommandHistoryA;
    static constexpr auto GetConsoleCommandHistoryLengthA = &K32::InvokeGetConsoleCommandHistoryLengthA;
    static constexpr auto GetConsoleCommandHistoryLengthW = &K32::InvokeGetConsoleCommandHistoryLengthW;
    static constexpr auto GetConsoleCommandHistoryW = &K32::InvokeGetConsoleCommandHistoryW;
    static constexpr auto GetConsoleCursorInfo = &K32::InvokeGetConsoleCursorInfo;
    static constexpr auto GetConsoleDisplayMode = &K32::InvokeGetConsoleDisplayMode;
    static constexpr auto GetConsoleFontSize = &K32::InvokeGetConsoleFontSize;
    static constexpr auto GetConsoleHistoryInfo = &K32::InvokeGetConsoleHistoryInfo;
    static constexpr auto GetConsoleMode = &K32::InvokeGetConsoleMode;
    static constexpr auto GetConsoleOutputCP = &K32::InvokeGetConsoleOutputCP;
    static constexpr auto GetConsoleProcessList = &K32::InvokeGetConsoleProcessList;
    static constexpr auto GetConsoleScreenBufferInfo = &K32::InvokeGetConsoleScreenBufferInfo;
    static constexpr auto GetConsoleScreenBufferInfoEx = &K32::InvokeGetConsoleScreenBufferInfoEx;
    static constexpr auto GetConsoleSelectionInfo = &K32::InvokeGetConsoleSelectionInfo;
    static constexpr auto GetConsoleTitleA = &K32::InvokeGetConsoleTitleA;
    static constexpr auto GetConsoleTitleW = &K32::InvokeGetConsoleTitleW;
    static constexpr auto GetConsoleWindow = &K32::InvokeGetConsoleWindow;
    static constexpr auto GetCurrentConsoleFont = &K32::InvokeGetCurrentConsoleFont;
    static constexpr auto GetCurrentConsoleFontEx = &K32::InvokeGetCurrentConsoleFontEx;
    static constexpr auto GetLargestConsoleWindowSize = &K32::InvokeGetLargestConsoleWindowSize;
    static constexpr auto GetNumberOfConsoleInputEvents = &K32::InvokeGetNumberOfConsoleInputEvents;
    static constexpr auto GetNumberOfConsoleMouseButtons = &K32::InvokeGetNumberOfConsoleMouseButtons;
    static constexpr auto PeekConsoleInputA = &K32::InvokePeekConsoleInputA;
    static constexpr auto PeekConsoleInputW = &K32::InvokePeekConsoleInputW;
    static constexpr auto ReadConsoleA = &K32::InvokeReadConsoleA;
    static constexpr auto ReadConsoleInputA = &K32::InvokeReadConsoleInputA;
    static constexpr auto ReadConsoleInputW = &K32::InvokeReadConsoleInputW;
    static constexpr auto ReadConsoleOutputA = &K32::InvokeReadConsoleOutputA;
    static constexpr auto ReadConsoleOutputAttribute = &K32::InvokeReadConsoleOutputAttribute;
    static constexpr auto ReadConsoleOutputCharacterA = &K32::InvokeReadConsoleOutputCharacterA;
    static constexpr auto ReadConsoleOutputCharacterW = &K32::InvokeReadConsoleOutputCharacterW;
    static constexpr auto ReadConsoleOutputW = &K32::InvokeReadConsoleOutputW;
    static constexpr auto ReadConsoleW = &K32::InvokeReadConsoleW;
    static constexpr auto ScrollConsoleScreenBufferA = &K32::InvokeScrollConsoleScreenBufferA;
    static constexpr auto ScrollConsoleScreenBufferW = &K32::InvokeScrollConsoleScreenBufferW;
    static constexpr auto SetConsoleActiveScreenBuffer = &K32::InvokeSetConsoleActiveScreenBuffer;
    static constexpr auto SetConsoleCP = &K32::InvokeSetConsoleCP;
    static constexpr auto SetConsoleCursorInfo = &K32::InvokeSetConsoleCursorInfo;
    static constexpr auto SetConsoleCursorPosition = &K32::InvokeSetConsoleCursorPosition;
    static constexpr auto SetConsoleHistoryInfo = &K32::InvokeSetConsoleHistoryInfo;
    static constexpr auto SetConsoleMode = &K32::InvokeSetConsoleMode;
    static constexpr auto SetConsoleNumberOfCommandsA = &K32::InvokeSetConsoleNumberOfCommandsA;
    static constexpr auto SetConsoleNumberOfCommandsW = &K32::InvokeSetConsoleNumberOfCommandsW;
    static constexpr auto SetConsoleOutputCP = &K32::InvokeSetConsoleOutputCP;
    static constexpr auto SetConsoleScreenBufferInfoEx = &K32::InvokeSetConsoleScreenBufferInfoEx;
    static constexpr auto SetConsoleScreenBufferSize = &K32::InvokeSetConsoleScreenBufferSize;
    static constexpr auto SetConsoleTextAttribute = &K32::InvokeSetConsoleTextAttribute;
    static constexpr auto SetConsoleTitleA = &K32::InvokeSetConsoleTitleA;
    static constexpr auto SetConsoleTitleW = &K32::InvokeSetConsoleTitleW;
    static constexpr auto SetConsoleWindowInfo = &K32::InvokeSetConsoleWindowInfo;
    static constexpr auto WriteConsoleA = &K32::InvokeWriteConsoleA;
    static constexpr auto WriteConsoleInputA = &K32::InvokeWriteConsoleInputA;
    static constexpr auto WriteConsoleInputW = &K32::InvokeWriteConsoleInputW;
    static constexpr auto WriteConsoleOutputA = &K32::InvokeWriteConsoleOutputA;
    static constexpr auto WriteConsoleOutputAttribute = &K32::InvokeWriteConsoleOutputAttribute;
    static constexpr auto WriteConsoleOutputCharacterA = &K32::InvokeWriteConsoleOutputCharacterA;
    static constexpr auto WriteConsoleOutputCharacterW = &K32::InvokeWriteConsoleOutputCharacterW;
    static constexpr auto WriteConsoleOutputW = &K32::InvokeWriteConsoleOutputW;
    static constexpr auto WriteConsoleW = &K32::InvokeWriteConsoleW;
};

template <class C>
void ConsoleAliases()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    char source[] = "cat", target[] = "hello", exe[] = "cbnt42.exe", empty[] = "";
    wchar_t sourceW[] = L"cat", targetW[] = L"world", exeW[] = L"cbnt42.exe", emptyW[] = L"";
    std::array<char, 32> narrow{};
    std::array<wchar_t, 32> wide{};
    ASSERT_TRUE(Returned(C::AddConsoleAliasA(source, target, exe), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::AddConsoleAliasW(sourceW, targetW, exeW), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesLengthA(), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesLengthW(), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthA(exe), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthW(exeW), 0U, ERROR_INVALID_HANDLE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    ASSERT_TRUE(Returned(C::AddConsoleAliasA(empty, target, exe), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::AddConsoleAliasW(emptyW, targetW, exeW), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 32U, exe), 0U, ERROR_GEN_FAILURE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 64U, exeW), 0U, ERROR_GEN_FAILURE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthA(exe), 0U));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthW(exeW), 0U));
    ASSERT_TRUE(Returned(C::AddConsoleAliasA(source, target, exe), TRUE));

    // Byte counts include the terminator. A short nonempty target buffer
    // returns a nonzero count together with ERROR_INSUFFICIENT_BUFFER.
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 0U, exe), 0U, ERROR_INSUFFICIENT_BUFFER));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 0U, exeW), 0U, ERROR_INSUFFICIENT_BUFFER));
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 2U, exe), 4U, ERROR_INSUFFICIENT_BUFFER));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 2U, exeW), 2U, ERROR_INSUFFICIENT_BUFFER));
    narrow.fill('!');
    wide.fill(L'!');
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 6U, exe), 6U));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 12U, exeW), 12U));
    EXPECT_EQ(std::string_view(narrow.data(), 6), std::string_view("hello\0", 6));
    EXPECT_EQ(std::wstring_view(wide.data(), 6), std::wstring_view(L"hello\0", 6));
    EXPECT_EQ(narrow[6], '!');
    EXPECT_EQ(wide[6], L'!');

    const auto bytes = C::GetConsoleAliasesLengthA(exe);
    const auto wideBytes = C::GetConsoleAliasesLengthW(exeW);
    ASSERT_TRUE(Returned(bytes, 10U));
    ASSERT_TRUE(Returned(wideBytes, 20U));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesA(narrow.data(), 2U, exe), 0U, ERROR_BUFFER_OVERFLOW));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesW(wide.data(), 2U, exeW), 0U, ERROR_BUFFER_OVERFLOW));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesA(narrow.data(), *bytes, exe), *bytes));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesW(wide.data(), *wideBytes, exeW), *wideBytes));
    EXPECT_EQ(std::string_view(narrow.data(), 10), std::string_view("cat=hello\0", 10));
    EXPECT_EQ(std::wstring_view(wide.data(), 10), std::wstring_view(L"cat=hello\0", 10));
    EXPECT_EQ(narrow[10], '!');
    EXPECT_EQ(wide[10], L'!');

    const auto exBytes = C::GetConsoleAliasExesLengthA();
    const auto exWideBytes = C::GetConsoleAliasExesLengthW();
    ASSERT_TRUE(Returned(exBytes, 11U));
    ASSERT_TRUE(Returned(exWideBytes, 22U));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesA(narrow.data(), 2U), 0U, ERROR_BUFFER_OVERFLOW));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesW(wide.data(), 2U), 0U, ERROR_BUFFER_OVERFLOW));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesA(narrow.data(), *exBytes), *exBytes));
    ASSERT_TRUE(Returned(C::GetConsoleAliasExesW(wide.data(), *exWideBytes), *exWideBytes));
    EXPECT_EQ(std::string_view(narrow.data(), 11), std::string_view(exe, 11));
    EXPECT_EQ(std::wstring_view(wide.data(), 11), std::wstring_view(exeW, 11));
    EXPECT_EQ(narrow[11], '!');
    EXPECT_EQ(wide[11], L'!');

    ASSERT_TRUE(Returned(C::AddConsoleAliasW(sourceW, targetW, exeW), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 32U, exe), 6U));
    EXPECT_EQ(std::string_view(narrow.data(), 6), std::string_view("world\0", 6));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 64U, exeW), 12U));
    EXPECT_EQ(std::wstring_view(wide.data(), 6), std::wstring_view(L"world\0", 6));
    ASSERT_TRUE(Returned(C::AddConsoleAliasA(source, nullptr, exe), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasW(sourceW, wide.data(), 64U, exeW), 0U, ERROR_GEN_FAILURE));
    ASSERT_TRUE(Returned(C::AddConsoleAliasA(source, target, exe), TRUE));
    ASSERT_TRUE(Returned(C::AddConsoleAliasW(sourceW, targetW, exeW), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesW(wide.data(), *wideBytes, exeW), *wideBytes));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesA(narrow.data(), *bytes, exe), *bytes));
    EXPECT_EQ(std::string_view(narrow.data(), 10), std::string_view("cat=world\0", 10));
    EXPECT_EQ(std::wstring_view(wide.data(), 10), std::wstring_view(L"cat=world\0", 10));
    ASSERT_TRUE(Returned(C::AddConsoleAliasW(sourceW, nullptr, exeW), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasA(source, narrow.data(), 32U, exe), 0U, ERROR_GEN_FAILURE));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthA(exe), 0U));
    ASSERT_TRUE(Returned(C::GetConsoleAliasesLengthW(exeW), 0U));
}


std::array<INPUT_RECORD, 4> CommandKeys()
{
    std::array<INPUT_RECORD, 4> keys{};
    constexpr wchar_t text[] = L"abc\r";
    for (std::size_t i = 0; i < keys.size(); ++i)
    {
        keys[i].EventType = KEY_EVENT;
        auto& key = keys[i].Event.KeyEvent;
        key.bKeyDown = TRUE;
        key.wRepeatCount = 1;
        key.wVirtualKeyCode = i == 3 ? VK_RETURN : static_cast<WORD>('A' + i);
        key.uChar.UnicodeChar = text[i];
    }
    return keys;
}

template <class C>
void ConsoleInput()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto input = OpenConsole(L"CONIN$");
    ASSERT_TRUE(input.Valid());
    const HANDLE handle = input.Get();
    const auto keys = CommandKeys();
    std::array<INPUT_RECORD, 2> read{};
    U32 count = 0;
    const auto invalid = INVALID_HANDLE_VALUE;
    ASSERT_TRUE(Returned(C::FlushConsoleInputBuffer(invalid), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetNumberOfConsoleInputEvents(invalid, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleInputA(invalid, keys.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleInputW(invalid, keys.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::PeekConsoleInputA(invalid, read.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::PeekConsoleInputW(invalid, read.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ReadConsoleInputA(invalid, read.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ReadConsoleInputW(invalid, read.data(), 1, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::FlushConsoleInputBuffer(handle), TRUE));
    const auto checkCount = [&](const U32 expected)
    {
        U32 observed = 99U;
        ASSERT_TRUE(Returned(C::GetNumberOfConsoleInputEvents(handle, &observed), TRUE));
        ASSERT_EQ(observed, expected);
    };
    ASSERT_NO_FATAL_FAILURE(checkCount(0U));
    ASSERT_TRUE(Returned(C::PeekConsoleInputA(handle, read.data(), 2, &count), TRUE));
    EXPECT_EQ(count, 0U);
    ASSERT_TRUE(Returned(C::PeekConsoleInputW(handle, read.data(), 1, &count), TRUE));
    EXPECT_EQ(count, 0U);

    ASSERT_TRUE(Returned(C::WriteConsoleInputW(handle, keys.data(), 2, &count), TRUE));
    ASSERT_EQ(count, 2U);
    ASSERT_TRUE(Returned(C::PeekConsoleInputA(handle, read.data(), 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    ASSERT_EQ(read[0].EventType, KEY_EVENT);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.AsciiChar, 'a');
    ASSERT_TRUE(Returned(C::PeekConsoleInputW(handle, read.data(), 2, &count), TRUE));
    ASSERT_EQ(count, 2U);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.UnicodeChar, L'a');
    EXPECT_EQ(read[1].Event.KeyEvent.uChar.UnicodeChar, L'b');
    ASSERT_NO_FATAL_FAILURE(checkCount(2U));
    ASSERT_TRUE(Returned(C::ReadConsoleInputA(handle, read.data(), 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.AsciiChar, 'a');
    ASSERT_NO_FATAL_FAILURE(checkCount(1U));
    ASSERT_TRUE(Returned(C::ReadConsoleInputW(handle, read.data(), 2, &count), TRUE));
    ASSERT_EQ(count, 1U);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.UnicodeChar, L'b');
    ASSERT_NO_FATAL_FAILURE(checkCount(0U));

    ASSERT_TRUE(Returned(C::WriteConsoleInputA(handle, &keys[2], 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    ASSERT_NO_FATAL_FAILURE(checkCount(1U));
    ASSERT_TRUE(Returned(C::ReadConsoleInputW(handle, read.data(), 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.UnicodeChar, L'c');
    ASSERT_TRUE(Returned(C::WriteConsoleInputW(handle, &keys[2], 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    ASSERT_NO_FATAL_FAILURE(checkCount(1U));
    ASSERT_TRUE(Returned(C::ReadConsoleInputA(handle, read.data(), 1, &count), TRUE));
    ASSERT_EQ(count, 1U);
    EXPECT_EQ(read[0].Event.KeyEvent.uChar.AsciiChar, 'c');
    ASSERT_TRUE(Returned(C::WriteConsoleInputA(handle, keys.data(), 2, &count), TRUE));
    ASSERT_EQ(count, 2U);
    ASSERT_NO_FATAL_FAILURE(checkCount(2U));
    ASSERT_TRUE(Returned(C::FlushConsoleInputBuffer(handle), TRUE));
    ASSERT_NO_FATAL_FAILURE(checkCount(0U));
}

template <class C>
void ConsoleHistory()
{
    std::array<wchar_t, MAX_PATH> path{};
    const auto pathLength = ::GetModuleFileNameW(nullptr, path.data(), MAX_PATH);
    ASSERT_GT(pathLength, 0U);
    ASSERT_LT(pathLength, static_cast<DWORD>(path.size()));
    const auto fileName = std::wstring_view(path.data(), pathLength);
    const auto slash = fileName.find_last_of(L'\\');
    ASSERT_NE(slash, std::wstring_view::npos);
    wchar_t* const exeW = path.data() + slash + 1U;
    std::array<char, MAX_PATH> name{};
    for (std::size_t i = 0; exeW[i] != L'\0'; ++i)
    {
        ASSERT_LT(static_cast<unsigned int>(exeW[i]), 128U);
        name[i] = static_cast<char>(exeW[i]);
    }
    char* const exe = name.data();
    std::array<char, 16> narrow{};
    std::array<wchar_t, 16> wide{};
    CONSOLE_HISTORY_INFO history{ sizeof(CONSOLE_HISTORY_INFO), 7U, 3U, 0U };
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleHistoryInfo(&history), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleHistoryInfo(&history), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsA(12U, exe), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsW(12U, exeW), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryA(narrow.data(), 16U, exe), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryW(wide.data(), 32U, exeW), 0U, ERROR_INVALID_HANDLE));

    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto input = OpenConsole(L"CONIN$");
    ASSERT_TRUE(input.Valid());
    const HANDLE handle = input.Get();
    history = { sizeof(history), 7U, 3U, 0U };
    const auto verifyHistory = [&](const DWORD flags)
    {
        CONSOLE_HISTORY_INFO current{};
        current.cbSize = sizeof(current);
        ASSERT_TRUE(Returned(C::GetConsoleHistoryInfo(&current), TRUE));
        EXPECT_EQ(current.HistoryBufferSize, 7U);
        EXPECT_EQ(current.NumberOfHistoryBuffers, 3U);
        // On build 26100 the returned byte can contain unrelated bits,
        // including a set low bit with duplicate suppression disabled.
        // Verify the observable policy on every host, including that build.
        if (Fix::GetVerifiedWindowsBuildNumber() != 26100U)
        {
            EXPECT_EQ(current.dwFlags, flags);
        }
        for (const auto initial : { L'a', L'd', L'a' })
        {
            auto events = CommandKeys();
            for (std::size_t i = 0; i < 3; ++i)
            {
                auto& event = events[i].Event.KeyEvent;
                event.uChar.UnicodeChar = static_cast<wchar_t>(initial + i);
                event.wVirtualKeyCode = static_cast<WORD>(initial - L'a' + L'A' + i);
            }
            DWORD done = 0;
            ASSERT_NE(::FlushConsoleInputBuffer(handle), FALSE);
            ASSERT_NE(::WriteConsoleInputW(handle, events.data(), 4U, &done), FALSE);
            ASSERT_EQ(done, 4U);
            std::array<wchar_t, 8> line{};
            ASSERT_NE(::ReadConsoleW(handle, line.data(), 8U, &done, nullptr), FALSE);
            ASSERT_EQ(done, 5U);
            EXPECT_EQ(std::wstring_view(line.data(), done), initial == L'a' ? L"abc\r\n" : L"def\r\n");
        }
        // A consecutive repeat can be coalesced independently. The intervening
        // line distinguishes a move-to-end policy from keeping both copies.
        const bool suppress = flags == HISTORY_NO_DUP_FLAG;
        const auto wantedA = suppress ? std::string_view("def\0abc\0", 8) : std::string_view("abc\0def\0abc\0", 12);
        const auto wantedW = suppress ? std::wstring_view(L"def\0abc\0", 8) : std::wstring_view(L"abc\0def\0abc\0", 12);
        narrow.fill('!');
        wide.fill(L'!');
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryA(narrow.data(), 16U, exe), wantedA.size()));
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryW(wide.data(), 32U, exeW), 2U * wantedW.size()));
        EXPECT_EQ(std::string_view(narrow.data(), wantedA.size()), wantedA);
        EXPECT_EQ(std::wstring_view(wide.data(), wantedW.size()), wantedW);
        EXPECT_EQ(narrow[wantedA.size()], '!');
        EXPECT_EQ(wide[wantedW.size()], L'!');
        ASSERT_TRUE(C::ExpungeConsoleCommandHistoryA(exe));
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 0U));
        ASSERT_TRUE(C::ExpungeConsoleCommandHistoryW(exeW));
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 0U));
    };
    ASSERT_TRUE(Returned(C::SetConsoleHistoryInfo(&history), TRUE));
    ASSERT_NO_FATAL_FAILURE(verifyHistory(0U));
    history.dwFlags = HISTORY_NO_DUP_FLAG;
    ASSERT_TRUE(Returned(C::SetConsoleHistoryInfo(&history), TRUE));
    ASSERT_NO_FATAL_FAILURE(verifyHistory(HISTORY_NO_DUP_FLAG));
    history.dwFlags = 0x80000000U;
    ASSERT_TRUE(Returned(C::SetConsoleHistoryInfo(&history), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_NO_FATAL_FAILURE(verifyHistory(HISTORY_NO_DUP_FLAG));
    history.cbSize = 0;
    ASSERT_TRUE(Returned(C::SetConsoleHistoryInfo(&history), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleHistoryInfo(&history), FALSE, ERROR_INVALID_PARAMETER));

    U32 count{};
    ASSERT_TRUE(Returned(C::ReadConsoleA(INVALID_HANDLE_VALUE, narrow.data(), 12, &count, nullptr),
                         FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ReadConsoleW(INVALID_HANDLE_VALUE, wide.data(), 12, &count, nullptr),
                         FALSE, ERROR_INVALID_HANDLE));
    const auto keys = CommandKeys();
    auto queue = [&]()
    {
        ASSERT_TRUE(Returned(C::FlushConsoleInputBuffer(handle), TRUE));
        ASSERT_TRUE(Returned(C::WriteConsoleInputW(handle, keys.data(), 4, &count), TRUE));
        ASSERT_EQ(count, 4U);
        ASSERT_TRUE(Returned(C::GetNumberOfConsoleInputEvents(handle, &count), TRUE));
        ASSERT_EQ(count, 4U);
    };
    // A complete line, including Enter, must be in the queue before a blocking read.
    ASSERT_NO_FATAL_FAILURE(queue());
    ASSERT_TRUE(Returned(C::ReadConsoleA(handle, narrow.data(), 12, &count, nullptr), TRUE));
    ASSERT_EQ(count, 5U);
    EXPECT_EQ(std::string_view(narrow.data(), 5), "abc\r\n");
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 8U));
    ASSERT_NO_FATAL_FAILURE(queue());
    ASSERT_TRUE(Returned(C::ReadConsoleA(handle, narrow.data(), 8, &count, nullptr), TRUE));
    ASSERT_EQ(count, 5U);
    EXPECT_EQ(std::string_view(narrow.data(), 5), "abc\r\n");
    // HISTORY_NO_DUP_FLAG must retain exactly one copy of this command.
    const auto lengthA = C::GetConsoleCommandHistoryLengthA(exe);
    const auto lengthW = C::GetConsoleCommandHistoryLengthW(exeW);
    ASSERT_TRUE(Returned(lengthA, 4U));
    ASSERT_TRUE(Returned(lengthW, 8U));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryA(narrow.data(), 2U, exe), 0U, ERROR_BUFFER_OVERFLOW));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryW(wide.data(), 2U, exeW), 0U, ERROR_BUFFER_OVERFLOW));
    narrow.fill('!');
    wide.fill(L'!');
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryA(narrow.data(), *lengthA, exe), 4U));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryW(wide.data(), *lengthW, exeW), 8U));
    EXPECT_EQ(std::string_view(narrow.data(), 4), std::string_view("abc\0", 4));
    EXPECT_EQ(std::wstring_view(wide.data(), 4), std::wstring_view(L"abc\0", 4));
    EXPECT_EQ(narrow[4], '!');
    EXPECT_EQ(wide[4], L'!');
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsA(12U, exe), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 8U));
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsW(0U, exeW), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 0U));
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsW(12U, exeW), TRUE));
    CONSOLE_READCONSOLE_CONTROL control{ sizeof(control), 0, 0, 0 };
    for (const bool populated : { false, true })
    {
        ASSERT_NO_FATAL_FAILURE(queue());
        ASSERT_TRUE(Returned(C::ReadConsoleW(handle, wide.data(), 12, &count, populated ? &control : nullptr), TRUE));
        ASSERT_EQ(count, 5U);
        EXPECT_EQ(std::wstring_view(wide.data(), 5), L"abc\r\n");
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 4U));
        char unrelated[] = "cbnt-no-history.exe";
        wchar_t unrelatedW[] = L"cbnt-no-history.exe";
        if (populated)
        {
            ASSERT_TRUE(C::ExpungeConsoleCommandHistoryW(unrelatedW));
            ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 8U));
            ASSERT_TRUE(C::ExpungeConsoleCommandHistoryW(exeW));
        }
        else
        {
            ASSERT_TRUE(C::ExpungeConsoleCommandHistoryA(unrelated));
            ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 4U));
            ASSERT_TRUE(C::ExpungeConsoleCommandHistoryA(exe));
        }
        ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthW(exeW), 0U));
    }
    ASSERT_TRUE(Returned(C::SetConsoleNumberOfCommandsA(0U, exe), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleCommandHistoryLengthA(exe), 0U));
}


template <class C>
void ConsoleState()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    std::array<U32, 8> owners{};
    std::array<char, 32> ansi{};
    std::array<wchar_t, 32> wide{};
    ASSERT_TRUE(Returned(C::GetConsoleProcessList(owners.data(), 8U), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleCP(), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleOutputCP(), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleTitleA(ansi.data(), 32U), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleTitleW(wide.data(), 32U), 0U, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleTitleA("detached"), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleTitleW(L"detached"), FALSE, ERROR_INVALID_HANDLE));
    CONSOLE_SELECTION_INFO selection{};
    U32 display{}, buttons{};
    ASSERT_TRUE(Returned(C::GetConsoleSelectionInfo(&selection), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleDisplayMode(&display), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetNumberOfConsoleMouseButtons(&buttons), FALSE, ERROR_INVALID_HANDLE));

    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    ASSERT_TRUE(Returned(C::AllocConsole(), FALSE, ERROR_ACCESS_DENIED));
    ASSERT_TRUE(Returned(C::GetConsoleProcessList(owners.data(), 0U), 0U, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleProcessList(owners.data(), 1U), 1U));
    EXPECT_EQ(owners[0], ::GetCurrentProcessId());
    owners.fill(0xABABABABU);
    ASSERT_TRUE(Returned(C::GetConsoleProcessList(owners.data(), 8U), 1U));
    EXPECT_EQ(owners[0], ::GetCurrentProcessId());
    EXPECT_EQ(owners[1], 0xABABABABU);

    ASSERT_TRUE(Returned(C::GetConsoleSelectionInfo(&selection), TRUE));
    EXPECT_EQ(selection.dwFlags, static_cast<DWORD>(CONSOLE_NO_SELECTION));
    ASSERT_TRUE(Returned(C::GetConsoleDisplayMode(&display), TRUE));
    EXPECT_EQ(display, 0U);
    DWORD expectedButtons{};
    ASSERT_NE(::GetNumberOfConsoleMouseButtons(&expectedButtons), FALSE);
    buttons = 0xFFFFFFFFU;
    ASSERT_TRUE(Returned(C::GetNumberOfConsoleMouseButtons(&buttons), TRUE));
    EXPECT_EQ(buttons, expectedButtons);

    for (const U32 page : { 437U, static_cast<U32>(CP_UTF8) })
    {
        ASSERT_TRUE(Returned(C::SetConsoleCP(page), TRUE));
        ASSERT_TRUE(Returned(C::SetConsoleOutputCP(page), TRUE));
        ASSERT_TRUE(Returned(C::GetConsoleCP(), page));
        ASSERT_TRUE(Returned(C::GetConsoleOutputCP(), page));
    }
    ASSERT_TRUE(Returned(C::SetConsoleCP(0xFFFFFFFFU), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::SetConsoleOutputCP(0xFFFFFFFFU), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleCP(), static_cast<U32>(CP_UTF8)));
    ASSERT_TRUE(Returned(C::GetConsoleOutputCP(), static_cast<U32>(CP_UTF8)));

    ASSERT_TRUE(Returned(C::SetConsoleTitleA("cbnt"), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleTitleA(ansi.data(), 2), 0U));
    ASSERT_TRUE(Returned(C::GetConsoleTitleW(wide.data(), 2), 4U));
    ansi.fill('!');
    wide.fill(L'!');
    ASSERT_TRUE(Returned(C::GetConsoleTitleA(ansi.data(), 5), 4U));
    ASSERT_TRUE(Returned(C::GetConsoleTitleW(wide.data(), 5), 4U));
    EXPECT_EQ(std::string_view(ansi.data(), 5), std::string_view("cbnt\0", 5));
    EXPECT_EQ(std::wstring_view(wide.data(), 5), std::wstring_view(L"cbnt\0", 5));
    EXPECT_EQ(ansi[5], '!');
    EXPECT_EQ(wide[5], L'!');
    ASSERT_TRUE(Returned(C::SetConsoleTitleW(L"console"), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleTitleA(ansi.data(), 32), 7U));
    ASSERT_TRUE(Returned(C::GetConsoleTitleW(wide.data(), 32), 7U));
    EXPECT_EQ(std::string_view(ansi.data(), 8), std::string_view("console\0", 8));
    EXPECT_EQ(std::wstring_view(wide.data(), 8), std::wstring_view(L"console\0", 8));

    const auto consoleWindow = C::GetConsoleWindow();
    ASSERT_TRUE(consoleWindow && *consoleWindow != nullptr);
    EXPECT_NE(::IsWindow(*consoleWindow), FALSE);
    const auto repeat = C::GetConsoleWindow();
    ASSERT_TRUE(repeat && *repeat == *consoleWindow);
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    console.active = false;
    const auto detached = C::GetConsoleWindow();
    ASSERT_TRUE(detached && *detached == nullptr);
    ASSERT_TRUE(Returned(C::GetConsoleProcessList(owners.data(), 8U), 0U, ERROR_INVALID_HANDLE));
}

template <class C>
void ConsoleScreen()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto invalid = INVALID_HANDLE_VALUE;
    const auto original = OpenConsole(L"CONOUT$");
    ASSERT_TRUE(original.Valid());
    constexpr U32 rw = GENERIC_READ | GENERIC_WRITE;
    constexpr U32 share = FILE_SHARE_READ | FILE_SHARE_WRITE;
    const auto bad = C::CreateConsoleScreenBuffer(rw, share, nullptr, 0xFFFFFFFFU, nullptr);
    const auto badError = ::GetLastError();
    ASSERT_TRUE(bad && *bad == INVALID_HANDLE_VALUE);
    EXPECT_EQ(badError, ERROR_INVALID_PARAMETER);
    const auto first = C::CreateConsoleScreenBuffer(rw, share, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
    ASSERT_TRUE(first && *first != nullptr && *first != invalid);
    const Fix::ScopedWinHandle buffer(*first);
    SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
    const auto second = C::CreateConsoleScreenBuffer(rw, 0U, &sa, CONSOLE_TEXTMODE_BUFFER, nullptr);
    ASSERT_TRUE(second && *second != nullptr && *second != invalid);
    const Fix::ScopedWinHandle other(*second);
    ASSERT_NE(other.Get(), buffer.Get());
    DWORD handleFlags = 0;
    ASSERT_NE(::GetHandleInformation(buffer.Get(), &handleFlags), FALSE);
    EXPECT_EQ(handleFlags & HANDLE_FLAG_INHERIT, 0U);
    ASSERT_NE(::GetHandleInformation(other.Get(), &handleFlags), FALSE);
    EXPECT_EQ(handleFlags & HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);

    const HANDLE h = buffer.Get();
    U32 mode{};
    ASSERT_TRUE(Returned(C::GetConsoleMode(invalid, &mode), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleMode(invalid, ENABLE_PROCESSED_OUTPUT), FALSE, ERROR_INVALID_HANDLE));
    constexpr U32 processed = ENABLE_PROCESSED_OUTPUT;
    constexpr U32 wrapped = ENABLE_PROCESSED_OUTPUT | ENABLE_WRAP_AT_EOL_OUTPUT;
    for (const U32 flags : { processed, wrapped })
    {
        ASSERT_TRUE(Returned(C::SetConsoleMode(h, flags), TRUE));
        ASSERT_TRUE(Returned(C::GetConsoleMode(h, &mode), TRUE));
        EXPECT_EQ(mode, flags);
    }
    ASSERT_TRUE(Returned(C::SetConsoleMode(h, 0x80000000U), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleMode(h, &mode), TRUE));
    EXPECT_EQ(mode, wrapped);

    CONSOLE_SCREEN_BUFFER_INFO info{};
    CONSOLE_SCREEN_BUFFER_INFOEX extended{};
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(invalid, &info), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(h, &extended), FALSE, ERROR_INVALID_PARAMETER));
    extended.cbSize = sizeof(extended);
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(invalid, &extended), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(h, &info), TRUE));
    ASSERT_GT(info.dwSize.X, 8);
    ASSERT_GT(info.dwSize.Y, 2);
    const COORD oldSize = info.dwSize;
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferSize(h, COORD{ 0, 0 }), FALSE, ERROR_INVALID_PARAMETER));
    const COORD next{ static_cast<SHORT>(oldSize.X + 1), static_cast<SHORT>(oldSize.Y + 1) };
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferSize(h, next), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(h, &extended), TRUE));
    EXPECT_EQ(extended.dwSize.X, next.X);
    EXPECT_EQ(extended.dwSize.Y, next.Y);
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferSize(h, oldSize), TRUE));

    CONSOLE_CURSOR_INFO cursor{ 0, TRUE };
    ASSERT_TRUE(Returned(C::SetConsoleCursorInfo(h, &cursor), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::GetConsoleCursorInfo(invalid, &cursor), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleCursorPosition(h, COORD{ -1, -1 }), FALSE, ERROR_INVALID_PARAMETER));
    ASSERT_TRUE(Returned(C::SetConsoleTextAttribute(invalid, FOREGROUND_RED), FALSE, ERROR_INVALID_HANDLE));
    for (const bool alternate : { false, true })
    {
        const CONSOLE_CURSOR_INFO desired{ alternate ? 100U : 1U, alternate ? FALSE : TRUE };
        const COORD at{ static_cast<SHORT>(alternate ? 4 : 1), static_cast<SHORT>(alternate ? 1 : 0) };
        const WORD color = alternate ? FOREGROUND_RED : FOREGROUND_GREEN;
        ASSERT_TRUE(Returned(C::SetConsoleCursorInfo(h, &desired), TRUE));
        ASSERT_TRUE(Returned(C::GetConsoleCursorInfo(h, &cursor), TRUE));
        EXPECT_EQ(cursor.dwSize, desired.dwSize);
        EXPECT_EQ(cursor.bVisible, desired.bVisible);
        ASSERT_TRUE(Returned(C::SetConsoleCursorPosition(h, at), TRUE));
        ASSERT_TRUE(Returned(C::SetConsoleTextAttribute(h, color), TRUE));
        ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(h, &info), TRUE));
        ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(h, &extended), TRUE));
        EXPECT_EQ(info.dwSize.X, oldSize.X);
        EXPECT_EQ(info.dwSize.Y, oldSize.Y);
        EXPECT_EQ(info.dwCursorPosition.X, at.X);
        EXPECT_EQ(info.dwCursorPosition.Y, at.Y);
        EXPECT_EQ(info.wAttributes, color);
        EXPECT_EQ(extended.dwCursorPosition.X, at.X);
        EXPECT_EQ(extended.dwCursorPosition.Y, at.Y);
        EXPECT_EQ(extended.wAttributes, color);
    }
    ASSERT_TRUE(Returned(C::SetConsoleActiveScreenBuffer(invalid), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleActiveScreenBuffer(h), TRUE));
    {
        const auto active = OpenConsole(L"CONOUT$");
        ASSERT_TRUE(active.Valid());
        ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(active.Get(), &info), TRUE));
        EXPECT_EQ(info.wAttributes, FOREGROUND_RED);
        EXPECT_EQ(info.dwCursorPosition.X, 4);
        EXPECT_EQ(info.dwCursorPosition.Y, 1);
    }
    ASSERT_TRUE(Returned(C::SetConsoleActiveScreenBuffer(original.Get()), TRUE));
}


template <class C>
void ConsoleOutput()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto opened = OpenConsole(L"CONOUT$");
    ASSERT_TRUE(opened.Valid());
    const HANDLE h = opened.Get();
    const auto invalid = INVALID_HANDLE_VALUE;
    constexpr COORD at{ 2, 0 };
    U32 count{};
    std::array<char, 8> narrow{};
    std::array<wchar_t, 8> wide{};
    std::array<WORD, 8> attributes{};
    constexpr std::array<WORD, 4> colors{ FOREGROUND_RED, FOREGROUND_BLUE, FOREGROUND_GREEN, FOREGROUND_INTENSITY };
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterA(invalid, narrow.data(), 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterW(invalid, wide.data(), 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleOutputCharacterA(invalid, "x", 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleOutputCharacterW(invalid, L"x", 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::FillConsoleOutputCharacterA(invalid, 'x', 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::FillConsoleOutputCharacterW(invalid, L'x', 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::FillConsoleOutputAttribute(invalid, 7, 1, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleOutputAttribute(invalid, colors.data(), 4, at, &count), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ReadConsoleOutputAttribute(invalid, attributes.data(), 4, at, &count), FALSE, ERROR_INVALID_HANDLE));

    ASSERT_TRUE(Returned(C::FillConsoleOutputCharacterA(h, 'a', 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    ASSERT_TRUE(Returned(C::FillConsoleOutputCharacterW(h, L'b', 2, COORD{ 4, 0 }, &count), TRUE));
    EXPECT_EQ(count, 2U);
    ASSERT_TRUE(Returned(C::WriteConsoleOutputCharacterW(h, L"CD", 2, at, &count), TRUE));
    EXPECT_EQ(count, 2U);
    ASSERT_TRUE(Returned(C::WriteConsoleOutputCharacterA(h, "EF", 2, COORD{ 6, 0 }, &count), TRUE));
    EXPECT_EQ(count, 2U);
    ASSERT_TRUE(Returned(C::FillConsoleOutputAttribute(h, 7, 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    ASSERT_TRUE(Returned(C::WriteConsoleOutputAttribute(h, colors.data(), 4, COORD{ 3, 0 }, &count), TRUE));
    EXPECT_EQ(count, 4U);
    narrow.fill('!');
    wide.fill(L'!');
    attributes.fill(0xABCDU);
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterA(h, narrow.data(), 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterW(h, wide.data(), 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    EXPECT_EQ(std::string_view(narrow.data(), 7), "CDbbEF!");
    EXPECT_EQ(std::wstring_view(wide.data(), 7), L"CDbbEF!");
    ASSERT_TRUE(Returned(C::ReadConsoleOutputAttribute(h, attributes.data(), 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    EXPECT_EQ(attributes[0], 7U);
    EXPECT_TRUE(std::equal(colors.begin(), colors.end(), attributes.begin() + 1));
    EXPECT_EQ(attributes[5], 7U);
    EXPECT_EQ(attributes[6], 0xABCDU);

    ASSERT_TRUE(Returned(C::WriteConsoleA(invalid, "a", 1, &count, nullptr), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::WriteConsoleW(invalid, L"a", 1, &count, nullptr), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::SetConsoleCursorPosition(h, at), TRUE));
    ASSERT_TRUE(Returned(C::WriteConsoleA(h, "123", 2, &count, nullptr), TRUE));
    EXPECT_EQ(count, 2U);
    ASSERT_TRUE(Returned(C::WriteConsoleW(h, L"34", 2, nullptr, nullptr), TRUE));
    ASSERT_TRUE(Returned(C::WriteConsoleA(h, "5", 1, nullptr, nullptr), TRUE));
    ASSERT_TRUE(Returned(C::WriteConsoleW(h, L"6", 1, &count, nullptr), TRUE));
    EXPECT_EQ(count, 1U);
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterA(h, narrow.data(), 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    ASSERT_TRUE(Returned(C::ReadConsoleOutputCharacterW(h, wide.data(), 6, at, &count), TRUE));
    EXPECT_EQ(count, 6U);
    EXPECT_EQ(std::string_view(narrow.data(), 7), "123456!");
    EXPECT_EQ(std::wstring_view(wide.data(), 7), L"123456!");
    CONSOLE_SCREEN_BUFFER_INFO state{};
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(h, &state), TRUE));
    EXPECT_EQ(state.dwCursorPosition.X, 8);
    EXPECT_EQ(state.dwCursorPosition.Y, 0);
}

template <class C>
void ConsoleRectangles()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto output = OpenConsole(L"CONOUT$");
    ASSERT_TRUE(output.Valid());
    const auto h = output.Get();
    const auto invalid = INVALID_HANDLE_VALUE;
    std::array<CHAR_INFO, 4> cells{};
    std::array<CHAR_INFO, 4> received{};
    constexpr COORD extent{ 2, 2 };
    constexpr COORD zero{};
    constexpr SMALL_RECT area{ 0, 0, 1, 1 };
    SMALL_RECT rect = area;
    ASSERT_TRUE(Returned(C::WriteConsoleOutputA(invalid, cells.data(), extent, zero, &rect), FALSE, ERROR_INVALID_HANDLE));
    rect = area;
    ASSERT_TRUE(Returned(C::WriteConsoleOutputW(invalid, cells.data(), extent, zero, &rect), FALSE, ERROR_INVALID_HANDLE));
    rect = area;
    ASSERT_TRUE(Returned(C::ReadConsoleOutputA(invalid, received.data(), extent, zero, &rect), FALSE, ERROR_INVALID_HANDLE));
    rect = area;
    ASSERT_TRUE(Returned(C::ReadConsoleOutputW(invalid, received.data(), extent, zero, &rect), FALSE, ERROR_INVALID_HANDLE));
    for (std::size_t i = 0; i != cells.size(); ++i)
    {
        cells[i].Char.UnicodeChar = static_cast<wchar_t>(L'A' + i);
        cells[i].Attributes = static_cast<WORD>(i + 1);
    }
    auto verifyArea = [&]()
    {
        EXPECT_EQ(rect.Left, 0);
        EXPECT_EQ(rect.Top, 0);
        EXPECT_EQ(rect.Right, 1);
        EXPECT_EQ(rect.Bottom, 1);
    };
    rect = area;
    ASSERT_TRUE(Returned(C::WriteConsoleOutputW(h, cells.data(), extent, zero, &rect), TRUE));
    verifyArea();
    ASSERT_TRUE(Returned(C::ReadConsoleOutputA(h, received.data(), extent, zero, &rect), TRUE));
    verifyArea();
    for (std::size_t i = 0; i != cells.size(); ++i)
    {
        EXPECT_EQ(received[i].Char.AsciiChar, static_cast<char>('A' + i));
        EXPECT_EQ(received[i].Attributes, cells[i].Attributes);
        cells[i].Char.AsciiChar = static_cast<char>('a' + i);
    }
    ASSERT_TRUE(Returned(C::WriteConsoleOutputA(h, cells.data(), extent, zero, &rect), TRUE));
    verifyArea();
    received.fill({});
    ASSERT_TRUE(Returned(C::ReadConsoleOutputW(h, received.data(), extent, zero, &rect), TRUE));
    verifyArea();
    for (std::size_t i = 0; i != cells.size(); ++i)
    {
        EXPECT_EQ(received[i].Char.UnicodeChar, static_cast<wchar_t>(L'a' + i));
        EXPECT_EQ(received[i].Attributes, cells[i].Attributes);
    }

    CHAR_INFO fill{};
    fill.Char.UnicodeChar = L'_';
    fill.Attributes = FOREGROUND_RED;
    constexpr SMALL_RECT top{ 0, 0, 1, 0 };
    constexpr SMALL_RECT bottom{ 0, 1, 1, 1 };
    constexpr COORD down{ 0, 1 };
    ASSERT_TRUE(Returned(C::ScrollConsoleScreenBufferW(invalid, &top, nullptr, down, &fill), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::ScrollConsoleScreenBufferA(invalid, &top, nullptr, down, &fill), FALSE, ERROR_INVALID_HANDLE));
    for (const auto* clip : std::array<const SMALL_RECT*, 2>{ nullptr, &area })
    {
        ASSERT_TRUE(Returned(C::ScrollConsoleScreenBufferW(h, &top, clip, down, &fill), TRUE));
        ASSERT_TRUE(Returned(C::ReadConsoleOutputA(h, received.data(), extent, zero, &rect), TRUE));
        EXPECT_EQ(received[0].Char.AsciiChar, '_');
        EXPECT_EQ(received[0].Attributes, fill.Attributes);
        EXPECT_EQ(received[1].Char.AsciiChar, '_');
        EXPECT_EQ(received[2].Char.AsciiChar, 'a');
        EXPECT_EQ(received[3].Char.AsciiChar, 'b');
        ASSERT_TRUE(Returned(C::ScrollConsoleScreenBufferA(h, &bottom, clip, zero, &fill), TRUE));
        ASSERT_TRUE(Returned(C::ReadConsoleOutputW(h, received.data(), extent, zero, &rect), TRUE));
        EXPECT_EQ(received[0].Char.UnicodeChar, L'a');
        EXPECT_EQ(received[1].Char.UnicodeChar, L'b');
        EXPECT_EQ(received[2].Char.UnicodeChar, L'_');
        EXPECT_EQ(received[3].Char.UnicodeChar, L'_');
        EXPECT_EQ(received[3].Attributes, fill.Attributes);
    }
}


template <class C>
void ConsoleGeometry()
{
    ASSERT_TRUE(Returned(C::FreeConsole(), TRUE));
    PrivateConsole console;
    ASSERT_TRUE(Returned(C::AllocConsole(), TRUE));
    console.active = true;
    const auto output = OpenConsole(L"CONOUT$");
    ASSERT_TRUE(output.Valid());
    const auto h = output.Get();
    const auto invalid = INVALID_HANDLE_VALUE;
    CONSOLE_FONT_INFO current{};
    CONSOLE_FONT_INFOEX extended{};
    ASSERT_TRUE(Returned(C::GetCurrentConsoleFont(invalid, FALSE, &current), FALSE, ERROR_INVALID_HANDLE));
    ASSERT_TRUE(Returned(C::GetCurrentConsoleFontEx(h, FALSE, &extended), FALSE, ERROR_INVALID_PARAMETER));
    extended.cbSize = sizeof(extended);
    ASSERT_TRUE(Returned(C::GetCurrentConsoleFontEx(invalid, FALSE, &extended), FALSE, ERROR_INVALID_HANDLE));
    for (int maximum : { FALSE, TRUE })
    {
        ASSERT_TRUE(Returned(C::GetCurrentConsoleFont(h, maximum, &current), TRUE));
        ASSERT_TRUE(Returned(C::GetCurrentConsoleFontEx(h, maximum, &extended), TRUE));
        EXPECT_EQ(current.nFont, extended.nFont);
        EXPECT_EQ(current.dwFontSize.X, extended.dwFontSize.X);
        EXPECT_EQ(current.dwFontSize.Y, extended.dwFontSize.Y);
        // Compare the size lookup with the SDK result for exactly this buffer
        // and index. A fixed positive minimum is not a portable font oracle.
        ::SetLastError(ERROR_SUCCESS);
        const auto reference = ::GetConsoleFontSize(h, current.nFont);
        const auto referenceError = ::GetLastError();
        ::SetLastError(ERROR_SUCCESS);
        const auto size = C::GetConsoleFontSize(h, current.nFont);
        const auto cellError = ::GetLastError();
        ASSERT_TRUE(size && size->X == reference.X && size->Y == reference.Y)
            << "reference " << reference.X << ", " << reference.Y << " at index " << current.nFont;
        if (reference.X == 0 && reference.Y == 0 && referenceError != ERROR_SUCCESS)
        {
            EXPECT_EQ(cellError, referenceError);
            EXPECT_EQ(referenceError, ERROR_INVALID_PARAMETER) << "index " << current.nFont;
        }
        else
        {
            EXPECT_GE(size->X, 0);
            EXPECT_GE(size->Y, 0);
            if (size->X == 0 && size->Y == 0)
            {
                EXPECT_EQ(cellError, ERROR_SUCCESS);
                EXPECT_EQ(referenceError, ERROR_SUCCESS);
                EXPECT_EQ(current.nFont, extended.nFont);
            }
            if (!maximum)
            {
                EXPECT_EQ(size->X, current.dwFontSize.X);
                EXPECT_EQ(size->Y, current.dwFontSize.Y);
            }
        }
    }
    const auto missing = C::GetConsoleFontSize(h, 0xFFFFFFFFU);
    const auto fontError = ::GetLastError();
    ASSERT_TRUE(missing && missing->X == 0 && missing->Y == 0);
    EXPECT_EQ(fontError, ERROR_INVALID_PARAMETER);

    const auto absent = C::GetLargestConsoleWindowSize(invalid);
    const auto sizeError = ::GetLastError();
    ASSERT_TRUE(absent && absent->X == 0 && absent->Y == 0);
    EXPECT_EQ(sizeError, ERROR_INVALID_HANDLE);
    const auto largest = C::GetLargestConsoleWindowSize(h);
    ASSERT_TRUE(largest && largest->X > 0 && largest->Y > 0);
    CONSOLE_SCREEN_BUFFER_INFO before{};
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(h, &before), TRUE));
    EXPECT_EQ(before.dwMaximumWindowSize.X, (std::min)(before.dwSize.X, largest->X));
    EXPECT_EQ(before.dwMaximumWindowSize.Y, (std::min)(before.dwSize.Y, largest->Y));

    // Use an inactive buffer. The active console host can follow its cursor
    // or resize its viewport independently of this child.
    Fix::ScopedWinHandle viewport(::CreateConsoleScreenBuffer(
        GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr));
    ASSERT_TRUE(viewport.Valid());
    const auto view = viewport.Get();
    CONSOLE_SCREEN_BUFFER_INFO initial{};
    ASSERT_NE(::GetConsoleScreenBufferInfo(view, &initial), FALSE);
    if (initial.dwSize.Y <= initial.srWindow.Bottom + 1)
    {
        ASSERT_LT(initial.dwSize.Y, 32766);
        const COORD resized{ initial.dwSize.X, static_cast<SHORT>(initial.dwSize.Y + 2) };
        ASSERT_TRUE(Returned(C::SetConsoleScreenBufferSize(view, resized), TRUE));
        ASSERT_NE(::GetConsoleScreenBufferInfo(view, &initial), FALSE);
    }
    const SMALL_RECT original = initial.srWindow;
    ASSERT_LT(original.Top, original.Bottom);
    ASSERT_LT(original.Bottom + 1, initial.dwSize.Y);
    const COORD cursor{ original.Left, static_cast<SHORT>(original.Top + 1) };
    ASSERT_NE(::SetConsoleCursorPosition(view, cursor), FALSE);
    SMALL_RECT flipped{ 1, 0, 0, 0 };
    ASSERT_TRUE(Returned(C::SetConsoleWindowInfo(view, TRUE, &flipped), FALSE, ERROR_INVALID_PARAMETER));

    const auto compare = [](const SMALL_RECT& actual, const SMALL_RECT& expected)
    {
        EXPECT_EQ(actual.Left, expected.Left);
        EXPECT_EQ(actual.Right, expected.Right);
        EXPECT_EQ(actual.Top, expected.Top);
        EXPECT_EQ(actual.Bottom, expected.Bottom);
    };
    // Test the SDK entry independently, restore, then make the same relative
    // request through the export being checked. Preserve exact geometry even
    // for a host which accepts the scroll but pins its viewport.
    constexpr SMALL_RECT shift{ 0, 1, 0, 1 };
    CONSOLE_SCREEN_BUFFER_INFO referenceMove{};
    ASSERT_NE(::SetConsoleWindowInfo(view, FALSE, &shift), FALSE);
    ASSERT_NE(::GetConsoleScreenBufferInfo(view, &referenceMove), FALSE);
    if (referenceMove.srWindow.Top == original.Top)
    {
        compare(referenceMove.srWindow, original);
    }
    else
    {
        const SMALL_RECT translated{ original.Left, static_cast<SHORT>(original.Top + 1),
                                     original.Right, static_cast<SHORT>(original.Bottom + 1) };
        compare(referenceMove.srWindow, translated);
    }
    ASSERT_NE(::SetConsoleWindowInfo(view, TRUE, &original), FALSE);
    CONSOLE_SCREEN_BUFFER_INFO restored{};
    ASSERT_NE(::GetConsoleScreenBufferInfo(view, &restored), FALSE);
    compare(restored.srWindow, original);
    // Some hosts shrink a private buffer to the viewport on an absolute
    // request. Recreate the initial extent before replaying the relative move.
    if (restored.dwSize.X != initial.dwSize.X || restored.dwSize.Y != initial.dwSize.Y)
    {
        ASSERT_NE(::SetConsoleScreenBufferSize(view, initial.dwSize), FALSE);
    }
    ASSERT_NE(::SetConsoleCursorPosition(view, cursor), FALSE);
    CONSOLE_SCREEN_BUFFER_INFO replay{};
    ASSERT_NE(::GetConsoleScreenBufferInfo(view, &replay), FALSE);
    ASSERT_EQ(replay.dwSize.X, initial.dwSize.X);
    ASSERT_EQ(replay.dwSize.Y, initial.dwSize.Y);
    compare(replay.srWindow, original);
    ASSERT_EQ(replay.dwCursorPosition.X, cursor.X);
    ASSERT_EQ(replay.dwCursorPosition.Y, cursor.Y);

    ASSERT_TRUE(Returned(C::SetConsoleWindowInfo(view, FALSE, &shift), TRUE));
    CONSOLE_SCREEN_BUFFER_INFO moved{};
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(view, &moved), TRUE));
    compare(moved.srWindow, referenceMove.srWindow);
    EXPECT_EQ(moved.dwSize.X, referenceMove.dwSize.X);
    EXPECT_EQ(moved.dwSize.Y, referenceMove.dwSize.Y);
    EXPECT_EQ(moved.dwCursorPosition.X, referenceMove.dwCursorPosition.X);
    EXPECT_EQ(moved.dwCursorPosition.Y, referenceMove.dwCursorPosition.Y);
    ASSERT_TRUE(Returned(C::SetConsoleWindowInfo(view, TRUE, &original), TRUE));
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfo(view, &moved), TRUE));
    compare(moved.srWindow, original);
    EXPECT_EQ(moved.dwSize.X, restored.dwSize.X);
    EXPECT_EQ(moved.dwSize.Y, restored.dwSize.Y);
    EXPECT_EQ(moved.dwCursorPosition.X, restored.dwCursorPosition.X);
    EXPECT_EQ(moved.dwCursorPosition.Y, restored.dwCursorPosition.Y);

    CONSOLE_SCREEN_BUFFER_INFOEX edit{};
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferInfoEx(h, &edit), FALSE, ERROR_INVALID_PARAMETER));
    edit.cbSize = sizeof(edit);
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(h, &edit), TRUE));
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferInfoEx(invalid, &edit), FALSE, ERROR_INVALID_HANDLE));
    edit.wAttributes = FOREGROUND_RED | FOREGROUND_BLUE;
    edit.ColorTable[5] = RGB(34, 67, 89);
    ASSERT_TRUE(Returned(C::SetConsoleScreenBufferInfoEx(h, &edit), TRUE));
    CONSOLE_SCREEN_BUFFER_INFOEX updated{};
    updated.cbSize = sizeof(updated);
    ASSERT_TRUE(Returned(C::GetConsoleScreenBufferInfoEx(h, &updated), TRUE));
    EXPECT_EQ(updated.wAttributes, edit.wAttributes);
    EXPECT_EQ(updated.ColorTable[5], edit.ColorTable[5]);
}


int KBConsoleAliases()
{
    ConsoleAliases<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleAliases("KBConsoleAliases", &KBConsoleAliases);

int K32ConsoleAliases()
{
    ConsoleAliases<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleAliases("K32ConsoleAliases", &K32ConsoleAliases);

int KBConsoleInput()
{
    ConsoleInput<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleInput("KBConsoleInput", &KBConsoleInput);

int K32ConsoleInput()
{
    ConsoleInput<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleInput("K32ConsoleInput", &K32ConsoleInput);

int KBConsoleHistory()
{
    ConsoleHistory<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleHistory("KBConsoleHistory", &KBConsoleHistory);

int K32ConsoleHistory()
{
    ConsoleHistory<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleHistory("K32ConsoleHistory", &K32ConsoleHistory);

int KBConsoleState()
{
    ConsoleState<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleState("KBConsoleState", &KBConsoleState);

int K32ConsoleState()
{
    ConsoleState<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleState("K32ConsoleState", &K32ConsoleState);

int KBConsoleScreen()
{
    ConsoleScreen<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleScreen("KBConsoleScreen", &KBConsoleScreen);

int K32ConsoleScreen()
{
    ConsoleScreen<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleScreen("K32ConsoleScreen", &K32ConsoleScreen);

int KBConsoleOutput()
{
    ConsoleOutput<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleOutput("KBConsoleOutput", &KBConsoleOutput);

int K32ConsoleOutput()
{
    ConsoleOutput<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleOutput("K32ConsoleOutput", &K32ConsoleOutput);

int KBConsoleRectangles()
{
    ConsoleRectangles<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleRectangles("KBConsoleRectangles", &KBConsoleRectangles);

int K32ConsoleRectangles()
{
    ConsoleRectangles<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleRectangles("K32ConsoleRectangles", &K32ConsoleRectangles);

int KBConsoleGeometry()
{
    ConsoleGeometry<KBCalls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterKBConsoleGeometry("KBConsoleGeometry", &KBConsoleGeometry);

int K32ConsoleGeometry()
{
    ConsoleGeometry<K32Calls>();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterK32ConsoleGeometry("K32ConsoleGeometry", &K32ConsoleGeometry);

} // namespace

TEST(Func_Arguments_Console, Aliases)
{
    for (const auto* worker : { "KBConsoleAliases", "K32ConsoleAliases" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, Input)
{
    for (const auto* worker : { "KBConsoleInput", "K32ConsoleInput" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, History)
{
    for (const auto* worker : { "KBConsoleHistory", "K32ConsoleHistory" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, State)
{
    for (const auto* worker : { "KBConsoleState", "K32ConsoleState" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, Screen)
{
    for (const auto* worker : { "KBConsoleScreen", "K32ConsoleScreen" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, Output)
{
    for (const auto* worker : { "KBConsoleOutput", "K32ConsoleOutput" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, Rectangles)
{
    for (const auto* worker : { "KBConsoleRectangles", "K32ConsoleRectangles" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}

TEST(Func_Arguments_Console, Geometry)
{
    for (const auto* worker : { "KBConsoleGeometry", "K32ConsoleGeometry" })
    {
        SCOPED_TRACE(worker);
        const auto child = Fix::RunSelfChildProbe(worker, 20000U);
        ASSERT_TRUE(child.launched);
        ASSERT_FALSE(child.timedOut);
        EXPECT_EQ(child.exitCode, 0U) << child.output;
    }
}
