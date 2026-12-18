/// @file FuncRaii_DbgCfg_DbgHelp.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary coverage for `dbghelp.dll`.
///        Exercises live PE image helpers, RangeMap, symbol sessions, virtual modules,
///        custom symbols, StackWalk, directory/file search, MiniDumpReadDumpStream,
///        SymSrv metadata queries, DIA/ordinal boundaries, and child-isolated global hooks.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/DbgHelpExports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{

namespace DBG = CbNt::Layers::DbgHelp;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

HANDLE BogusProcessHandle() noexcept
{
    return std::bit_cast<HANDLE>(std::uintptr_t{ 0x0000BAD0U });
}

HMODULE BogusModuleHandle() noexcept
{
    return std::bit_cast<HMODULE>(std::uintptr_t{ 0x0000BAD0U });
}

// ============================================================================
// RAII Guards (zero symbol/range-map/handle leaks, zero static_cast<void>)
// ============================================================================

class ScopedSymSession final
{
public:
    ScopedSymSession(HANDLE hProcess, bool invadeProcess) noexcept
        : m_hProcess(hProcess)
    {
        const auto res = DBG::InvokeSymInitialize(hProcess, nullptr, invadeProcess ? 1 : 0);
        m_active = res.has_value() && (*res != 0);
    }

    ScopedSymSession(const ScopedSymSession&) = delete;
    ScopedSymSession& operator=(const ScopedSymSession&) = delete;

    ~ScopedSymSession() noexcept
    {
        if (m_active)
        {
            const auto res = DBG::InvokeSymCleanup(m_hProcess);
            m_cleanOk = res.has_value() && (*res != 0);
        }
    }

    [[nodiscard]] bool Active() const noexcept { return m_active; }
    [[nodiscard]] HANDLE Process() const noexcept { return m_hProcess; }

private:
    HANDLE m_hProcess{ nullptr };
    bool m_active{ false };
    bool m_cleanOk{ true };
};

class ScopedRangeMap final
{
public:
    ScopedRangeMap() noexcept
    {
        const auto res = DBG::InvokeRangeMapCreate();
        if (res.has_value())
        {
            m_handle = *res;
        }
    }

    ScopedRangeMap(const ScopedRangeMap&) = delete;
    ScopedRangeMap& operator=(const ScopedRangeMap&) = delete;

    ~ScopedRangeMap() noexcept
    {
        if (m_handle != nullptr)
        {
            const auto res = DBG::InvokeRangeMapFree(m_handle);
            m_freeOk = res.has_value();
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != nullptr; }

private:
    void* m_handle{ nullptr };
    bool m_freeOk{ true };
};

// ============================================================================
// Standard Win32 DbgHelp POD Layouts (strict /W4 /WX portable definitions)
// ============================================================================

struct SymbolInfoHeaderA final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    char name[1];
};
static_assert(sizeof(SymbolInfoHeaderA) == 88U);

struct SymbolInfoHeaderW final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    wchar_t name[1];
};
static_assert(sizeof(SymbolInfoHeaderW) == 88U);

struct ImagehlpSymbolAHeader final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t address;
    std::uint32_t size;
    std::uint32_t flags;
    std::uint32_t maxNameLength;
    char name[1];
};
static_assert(sizeof(ImagehlpSymbolAHeader) == 24U);

struct ImagehlpSymbol64Header final
{
    std::uint32_t sizeOfStruct;
    std::uint64_t address;
    std::uint32_t size;
    std::uint32_t flags;
    std::uint32_t maxNameLength;
    char name[1];
};
static_assert(sizeof(ImagehlpSymbol64Header) == 32U);

struct SymbolInfoA final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    char name[128];
};

struct SymbolInfoW final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    wchar_t name[128];
};

struct ImagehlpSymbolA final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t address;
    std::uint32_t size;
    std::uint32_t flags;
    std::uint32_t maxNameLength;
    char name[128];
};

struct ImagehlpSymbol64 final
{
    std::uint32_t sizeOfStruct;
    std::uint64_t address;
    std::uint32_t size;
    std::uint32_t flags;
    std::uint32_t maxNameLength;
    char name[128];
};

struct ImagehlpLineA final
{
    std::uint32_t sizeOfStruct;
    void* key;
    std::uint32_t lineNumber;
    char* fileName;
    std::uint32_t address;
};

struct ImagehlpLine64 final
{
    std::uint32_t sizeOfStruct;
    void* key;
    std::uint32_t lineNumber;
    char* fileName;
    std::uint64_t address;
};

struct ImagehlpLineW64 final
{
    std::uint32_t sizeOfStruct;
    void* key;
    std::uint32_t lineNumber;
    wchar_t* fileName;
    std::uint64_t address;
};

struct Address64 final
{
    std::uint64_t offset;
    std::uint16_t segment;
    std::uint32_t mode;
};

struct KdHelp64 final
{
    std::uint64_t thread;
    std::uint32_t thCallbackStack;
    std::uint32_t thCallbackBStore;
    std::uint32_t nextCallback;
    std::uint32_t framePointer;
    std::uint64_t kiCallUserMode;
    std::uint64_t keUserCallbackDispatcher;
    std::uint64_t systemRangeStart;
    std::uint64_t kiUserExceptionDispatcher;
    std::uint64_t stackBase;
    std::uint64_t stackLimit;
    std::uint32_t buildVersion;
    std::uint32_t retpolineStubFunctionTableSize;
    std::uint64_t retpolineStubFunctionTable;
    std::uint32_t retpolineStubOffset;
    std::uint32_t retpolineStubSize;
    std::uint64_t reserved0[2];
};

struct StackFrameEx final
{
    Address64 addrPC;
    Address64 addrReturn;
    Address64 addrFrame;
    Address64 addrStack;
    Address64 addrBStore;
    void* funcTableEntry;
    std::uint64_t params[4];
    std::int32_t farCall;
    std::int32_t virtualFrame;
    std::uint64_t reserved[3];
    KdHelp64 kdHelp;
    std::uint32_t stackFrameSize;
    std::uint32_t inlineFrameContext;
};

struct Address32 final
{
    std::uint32_t offset;
    std::uint16_t segment;
    std::uint32_t mode;
};

struct KdHelp32 final
{
    std::uint32_t thread;
    std::uint32_t thCallbackStack;
    std::uint32_t nextCallback;
    std::uint32_t framePointer;
    std::uint32_t kiCallUserMode;
    std::uint32_t keUserCallbackDispatcher;
    std::uint32_t systemRangeStart;
    std::uint32_t thCallbackBStore;
    std::uint32_t kiUserExceptionDispatcher;
    std::uint64_t stackBase;
    std::uint64_t stackLimit;
    std::uint32_t reserved[5];
};

struct StackFrame32 final
{
    Address32 addrPC;
    Address32 addrReturn;
    Address32 addrFrame;
    Address32 addrStack;
    void* funcTableEntry;
    std::uint32_t params[4];
    std::int32_t farCall;
    std::int32_t virtualFrame;
    std::uint32_t reserved[3];
    KdHelp32 kdHelp;
    Address32 addrBStore;
};

struct SymSrvIndexInfoA final
{
    std::uint32_t sizeofstruct;
    char file[MAX_PATH + 1];
    std::int32_t stripped;
    std::uint32_t timestamp;
    std::uint32_t size;
    char dbgfile[MAX_PATH + 1];
    char pdbfile[MAX_PATH + 1];
    GUID guid;
    std::uint32_t sig;
    std::uint32_t age;
};

struct SymSrvIndexInfoW final
{
    std::uint32_t sizeofstruct;
    wchar_t file[MAX_PATH + 1];
    std::int32_t stripped;
    std::uint32_t timestamp;
    std::uint32_t size;
    wchar_t dbgfile[MAX_PATH + 1];
    wchar_t pdbfile[MAX_PATH + 1];
    GUID guid;
    std::uint32_t sig;
    std::uint32_t age;
};

struct ImagehlpStackFrame final
{
    std::uint64_t instructionOffset;
    std::uint64_t returnOffset;
    std::uint64_t frameOffset;
    std::uint64_t stackOffset;
    std::uint64_t backingStoreOffset;
    std::uint64_t funcTableEntry;
    std::uint64_t params[4];
    std::uint64_t reserved[5];
    std::int32_t virtualFrame;
    std::uint32_t reserved2;
};

struct SymGetTypeInfoParams final
{
    std::uint32_t sizeOfStruct;
    std::uint32_t flags;
    std::uint32_t numIds;
    std::uint32_t* typeIds;
    std::uint64_t tagFilter;
    std::uint32_t numReqs;
    void* reqs;
};

// ============================================================================
// Callbacks
// ============================================================================

std::int32_t CALLBACK CountModCallbackA(const char* /*name*/, std::uintptr_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountModCallback64(const char* /*name*/, std::uint64_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountModCallbackW64(const wchar_t* /*name*/, std::uint64_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountSymMod32Callback(const char* /*name*/, std::uint32_t /*base*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountSymMod64Callback(const char* /*name*/, std::uint64_t /*base*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountSymModW64Callback(const wchar_t* /*name*/, std::uint64_t /*base*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 4U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountSymInfoCallback(void* /*sym*/, std::uint32_t /*symSize*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
        return (*cnt < 8U) ? 1 : 0;
    }
    return 0;
}

std::int32_t CALLBACK CountLegacySym32Callback(const char* /*name*/, std::uint32_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountLegacySym64Callback(const char* /*name*/, std::uint64_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountLegacySymW32Callback(const wchar_t* /*name*/, std::uint32_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountLegacySymW64Callback(const wchar_t* /*name*/, std::uint64_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountGenericCallback(void* /*item*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountDirTreeCallbackA(const char* /*path*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1; // Stop on first hit
}

std::int32_t CALLBACK CountDirTreeCallbackW(const wchar_t* /*path*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK NoopSymEventCallback32(HANDLE /*hProc*/, std::uint32_t /*action*/, std::uintptr_t /*data*/, std::uintptr_t /*ctx*/)
{
    return 0;
}

std::int32_t CALLBACK NoopSymEventCallback64(HANDLE /*hProc*/, std::uint32_t /*action*/, std::uint64_t /*data*/, std::uint64_t /*ctx*/)
{
    return 0;
}

std::int32_t CALLBACK NoopFuncEntryCallback32(HANDLE /*hProc*/, std::uint32_t /*addr*/, void* /*ctx*/)
{
    return 0;
}

void* CALLBACK NullFuncTableAccess64(HANDLE /*hProc*/, std::uint64_t /*addrBase*/)
{
    return nullptr;
}

std::uint64_t CALLBACK SelfModBase64(HANDLE /*hProc*/, std::uint64_t /*addr*/)
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr)));
}

std::int32_t CALLBACK NoopTokenCallback(void* /*token*/, std::size_t /*size*/)
{
    return 0;
}

std::string NarrowAscii(const std::wstring& wide)
{
    std::string out(wide.size(), '\0');
    for (std::size_t i = 0U; i < wide.size(); ++i)
    {
        out[i] = static_cast<char>(wide[i]);
    }
    return out;
}

// ============================================================================
// Child-isolated worker for global DbgHelp hooks, home dir, extended options,
// debugger extension stubs, and user-dump boundaries.
// ============================================================================

int ChildRunDbgHelpGlobalAndIsolatedApis()
{
    ChildOutcomeTracker v;

    // 1. SymGetExtendedOption / SymSetExtendedOption (distinct option IDs)
    v.VerifyEq(DBG::InvokeSymGetExtendedOption(0xFFFFFFFFU), 0, "SymGetExtendedOption[invalid]");
    v.VerifyEq(DBG::InvokeSymGetExtendedOption(0U), 0, "SymGetExtendedOption[opt0]");
    v.VerifyEq(DBG::InvokeSymSetExtendedOption(0xFFFFFFFFU, 0), 0, "SymSetExtendedOption[invalid_0]");
    v.VerifyEq(DBG::InvokeSymSetExtendedOption(0U, 0), 0, "SymSetExtendedOption[opt0_0]");

    // 2. SymSetHomeDirectory / SymGetHomeDirectoryW (live + negative boundary)
    ScopedSymSession childSym(::GetCurrentProcess(), false);
    v.VerifyCond(childSym.Active(), "SymInitialize[child]");
    Fix::ScopedTempDir td(L"cbnt_raii_dbg_home");
    if (td.Valid())
    {
        const std::string dirA = NarrowAscii(td.Path());
        v.VerifyNonNull(DBG::InvokeSymSetHomeDirectory(::GetCurrentProcess(), dirA.c_str()), "SymSetHomeDirectory[live]");

        std::array<wchar_t, MAX_PATH> homeBuf{};
        v.VerifyNonNull(DBG::InvokeSymGetHomeDirectoryW(0U /*hdBase*/, homeBuf.data(), homeBuf.size()), "SymGetHomeDirectoryW[live]");
    }
    v.VerifyNull(DBG::InvokeSymGetHomeDirectoryW(0U, nullptr, 0U), "SymGetHomeDirectoryW[null_zero]");

    // 3. Process-global interrupt & source-server callback hooks (void returns)
    std::uint32_t interruptFlag = 0U;
    v.VerifyVoid(DBG::InvokeSetCheckUserInterruptShared(&interruptFlag), "SetCheckUserInterruptShared[ptr]");
    v.VerifyVoid(DBG::InvokeSetCheckUserInterruptShared(nullptr), "SetCheckUserInterruptShared[null_clear]");
    v.VerifyVoid(DBG::InvokeSymRegisterGetSourcePathPartCallback(nullptr, nullptr), "SymRegisterGetSourcePathPartCallback[null]");
    v.VerifyVoid(DBG::InvokeSymRegisterSourceFileUrlListCallback(nullptr, nullptr), "SymRegisterSourceFileUrlListCallback[null]");

    // 4. DbgHelpCreateUserDump / W negative boundaries
    v.VerifyEq(DBG::InvokeDbgHelpCreateUserDump("", nullptr, nullptr), 0, "DbgHelpCreateUserDump[empty]");
    v.VerifyEq(DBG::InvokeDbgHelpCreateUserDumpW(L"", nullptr, nullptr), 0, "DbgHelpCreateUserDumpW[empty]");

    // 5. Debugger extension entrypoints (void returns; safe on bogus handles)
    v.VerifyVoid(DBG::Invokedh(BogusProcessHandle(), BogusProcessHandle(), 0ULL, 0U, ""), "dh[bogus]");
    v.VerifyVoid(DBG::Invokefptr(BogusProcessHandle(), BogusProcessHandle(), 0ULL, 0U, ""), "fptr[bogus]");
    v.VerifyVoid(DBG::Invokestack_force_ebp(BogusProcessHandle(), BogusProcessHandle(), 0ULL, 0U, ""), "stack_force_ebp[bogus]");

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegDbgHelpIsolated(
    "raii_dbgcfg_dbghelp_isolated",
    &ChildRunDbgHelpGlobalAndIsolatedApis);

} // namespace

// ============================================================================
// 1. Live PE Image Helpers, RangeMap, File/Dir Search, UnDecorate & SymMatch
// ============================================================================
TEST(Func_Raii_DbgCfg_DbgHelp, PeImageHelpersRangeMapAndFileSearch)
{
    HMODULE hSelf = ::GetModuleHandleW(nullptr);
    ASSERT_NE(hSelf, nullptr);

    // GetTimestampForLoadedLibrary: live PE timestamp + invalid module boundary
    const auto tsLive = DBG::InvokeGetTimestampForLoadedLibrary(hSelf);
    ASSERT_TRUE(tsLive.has_value());
    EXPECT_GT(*tsLive, 0U);
    ExpectValEq(DBG::InvokeGetTimestampForLoadedLibrary(BogusModuleHandle()), 0U, "GetTimestampForLoadedLibrary[bogus]");

    // ImageDirectoryEntryToData / Ex: live image (import/debug dir) + null base boundary
    std::uint32_t dirSize = 0U;
    const auto dirData = DBG::InvokeImageDirectoryEntryToData(hSelf, 1U, IMAGE_DIRECTORY_ENTRY_IMPORT, &dirSize);
    ASSERT_TRUE(dirData.has_value());
    EXPECT_NE(*dirData, nullptr);
    EXPECT_GT(dirSize, 0U);
    ExpectPtrNull(DBG::InvokeImageDirectoryEntryToData(nullptr, 0U, 0U, &dirSize), "ImageDirectoryEntryToData[null]");

    IMAGE_SECTION_HEADER* foundSec = nullptr;
    std::uint32_t dirSizeEx = 0U;
    const auto dirDataEx = DBG::InvokeImageDirectoryEntryToDataEx(hSelf, 1U, IMAGE_DIRECTORY_ENTRY_IMPORT, &dirSizeEx, &foundSec);
    ASSERT_TRUE(dirDataEx.has_value());
    EXPECT_NE(*dirDataEx, nullptr);
    EXPECT_GT(dirSizeEx, 0U);
    // When MappedAsImage == TRUE (1U), ImageDirectoryEntryToDataEx leaves *FoundHeader == nullptr by design.
    EXPECT_EQ(foundSec, nullptr);
    ExpectPtrNull(DBG::InvokeImageDirectoryEntryToDataEx(nullptr, 0U, 0U, &dirSizeEx, &foundSec), "ImageDirectoryEntryToDataEx[null]");

    // ImageRvaToSection / ImageRvaToVa: live NT headers + null boundary
    const auto ntRes = DBG::InvokeImageNtHeader(hSelf);
    ASSERT_TRUE(ntRes.has_value());
    auto* ntHdr = static_cast<IMAGE_NT_HEADERS*>(*ntRes);
    ASSERT_NE(ntHdr, nullptr);
    const std::uint32_t entryRva = ntHdr->OptionalHeader.AddressOfEntryPoint;
    if (entryRva != 0U)
    {
        ExpectPtrNonNull(DBG::InvokeImageRvaToSection(ntHdr, hSelf, entryRva), "ImageRvaToSection[live]");
        IMAGE_SECTION_HEADER* lastSec = nullptr;
        ExpectPtrNonNull(DBG::InvokeImageRvaToVa(ntHdr, hSelf, entryRva, &lastSec), "ImageRvaToVa[live]");
    }
    ExpectPtrNull(DBG::InvokeImageRvaToSection(nullptr, nullptr, 0U), "ImageRvaToSection[null]");
    ExpectPtrNull(DBG::InvokeImageRvaToVa(nullptr, nullptr, 0U, nullptr), "ImageRvaToVa[null]");

    // RangeMapAddPeImageSections: live file-mapped ntdll.dll PE image + invalid null boundary
    ScopedRangeMap rmap;
    ASSERT_TRUE(rmap.Valid());
    std::array<wchar_t, MAX_PATH> sysForMapW{};
    ASSERT_GT(::GetSystemDirectoryW(sysForMapW.data(), MAX_PATH), 0U);
    const std::wstring ntdllForMapW = std::wstring(sysForMapW.data()) + L"\\ntdll.dll";
    HANDLE hNtdllFile = ::CreateFileW(ntdllForMapW.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    ASSERT_NE(hNtdllFile, INVALID_HANDLE_VALUE);
    LARGE_INTEGER ntdllSz{};
    ASSERT_NE(::GetFileSizeEx(hNtdllFile, &ntdllSz), 0);
    ASSERT_GT(ntdllSz.QuadPart, 4096LL);
    {
        Fix::ScopedFileMapping ntdllMap(hNtdllFile, static_cast<std::size_t>(ntdllSz.QuadPart), PAGE_READONLY, FILE_MAP_READ);
        ASSERT_TRUE(ntdllMap.Valid());
        // Flat file mapping (MappedAsImage == FALSE / 0U) resolves section header into *foundSecFile.
        IMAGE_SECTION_HEADER* foundSecFile = nullptr;
        std::uint32_t dirSizeFile = 0U;
        const auto dirDataFile = DBG::InvokeImageDirectoryEntryToDataEx(
            ntdllMap.View(), 0U, IMAGE_DIRECTORY_ENTRY_EXPORT, &dirSizeFile, &foundSecFile);
        ASSERT_TRUE(dirDataFile.has_value());
        EXPECT_NE(*dirDataFile, nullptr);
        EXPECT_GT(dirSizeFile, 0U);
        EXPECT_NE(foundSecFile, nullptr);

        ExpectBoolTrue(
            DBG::InvokeRangeMapAddPeImageSections(
                rmap.Get(), L"ntdll.dll", ntdllMap.View(),
                static_cast<std::uint32_t>(ntdllSz.QuadPart), 0x70000000ULL, 0x1122ULL, 1U /*IMAGEHLP_RMAP_MAPPED_FLAT*/),
            "RangeMapAddPeImageSections[live_ntdll]");
        ExpectBoolTrue(DBG::InvokeRangeMapRemove(rmap.Get(), 0x1122ULL), "RangeMapRemove[live_ntdll]");
    }
    ::CloseHandle(hNtdllFile);
    ExpectBoolFalse(
        DBG::InvokeRangeMapAddPeImageSections(nullptr, nullptr, nullptr, 0U, 0ULL, 0ULL, 0U),
        "RangeMapAddPeImageSections[null_flag0]");

    // MakeSureDirectoryPathExists + SearchTreeForFile(W) + EnumDirTree(W) inside ScopedTempDir
    Fix::ScopedTempDir td(L"cbnt_raii_dbg_tree");
    ASSERT_TRUE(td.Valid());
    const std::wstring nestedW = td.ChildPath(L"sub1\\sub2\\");
    const std::string nestedA = NarrowAscii(nestedW);
    ExpectBoolTrue(DBG::InvokeMakeSureDirectoryPathExists(nestedA.c_str()), "MakeSureDirectoryPathExists[nested]");
    ExpectBoolFalse(DBG::InvokeMakeSureDirectoryPathExists(""), "MakeSureDirectoryPathExists[empty]");

    Fix::ScopedTempFile probeFile(td, L"raii_probe_target.txt", "dbghelp-raii-probe");
    ASSERT_TRUE(probeFile.Valid());
    const std::string rootA = NarrowAscii(td.Path());

    std::array<char, MAX_PATH> foundA{};
    ExpectBoolTrue(DBG::InvokeSearchTreeForFile(rootA.c_str(), "raii_probe_target.txt", foundA.data()), "SearchTreeForFile[live]");
    ExpectBoolFalse(DBG::InvokeSearchTreeForFile(rootA.c_str(), "no_such_cbnt_file_999.bin", foundA.data()), "SearchTreeForFile[missing]");

    std::array<wchar_t, MAX_PATH> foundW{};
    ExpectBoolTrue(DBG::InvokeSearchTreeForFileW(td.Path().c_str(), L"raii_probe_target.txt", foundW.data()), "SearchTreeForFileW[live]");
    ExpectBoolFalse(DBG::InvokeSearchTreeForFileW(td.Path().c_str(), L"no_such_cbnt_file_999.bin", foundW.data()), "SearchTreeForFileW[missing]");

    std::uint32_t enumTreeA = 0U;
    std::array<char, MAX_PATH> dtBufA{};
    ExpectBoolTrue(
        DBG::InvokeEnumDirTree(::GetCurrentProcess(), rootA.c_str(), "raii_probe_target.txt", dtBufA.data(),
                               std::bit_cast<void*>(&CountDirTreeCallbackA), &enumTreeA),
        "EnumDirTree[live]");
    EXPECT_GE(enumTreeA, 1U);
    ExpectBoolFalse(
        DBG::InvokeEnumDirTree(BogusProcessHandle(), rootA.c_str(), "no_such_cbnt_file_999.bin", nullptr, nullptr, nullptr),
        "EnumDirTree[missing]");

    std::uint32_t enumTreeW = 0U;
    std::array<wchar_t, MAX_PATH> dtBufW{};
    ExpectBoolTrue(
        DBG::InvokeEnumDirTreeW(::GetCurrentProcess(), td.Path().c_str(), L"raii_probe_target.txt", dtBufW.data(),
                                std::bit_cast<void*>(&CountDirTreeCallbackW), &enumTreeW),
        "EnumDirTreeW[live]");
    EXPECT_GE(enumTreeW, 1U);
    ExpectBoolFalse(
        DBG::InvokeEnumDirTreeW(BogusProcessHandle(), td.Path().c_str(), L"no_such_cbnt_file_999.bin", nullptr, nullptr, nullptr),
        "EnumDirTreeW[missing]");

    // FindExecutableImage / Ex / ExW + FindDebugInfoFileEx(W) + FindFileInPath / SearchPath
    std::array<char, MAX_PATH> sysA{};
    ASSERT_GT(::GetSystemDirectoryA(sysA.data(), MAX_PATH), 0U);
    std::array<wchar_t, MAX_PATH> sysW{};
    ASSERT_GT(::GetSystemDirectoryW(sysW.data(), MAX_PATH), 0U);

    std::array<char, MAX_PATH> imgPathA{};
    const auto hImg1 = DBG::InvokeFindExecutableImage("ntdll.dll", sysA.data(), imgPathA.data());
    ASSERT_TRUE(hImg1.has_value());
    if (*hImg1 != nullptr && *hImg1 != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(*hImg1);
    }
    ExpectPtrNull(DBG::InvokeFindExecutableImage("", "", imgPathA.data()), "FindExecutableImage[empty]");

    const auto hImg2 = DBG::InvokeFindExecutableImageEx("ntdll.dll", sysA.data(), imgPathA.data(), nullptr, nullptr);
    ASSERT_TRUE(hImg2.has_value());
    if (*hImg2 != nullptr && *hImg2 != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(*hImg2);
    }
    ExpectPtrNull(DBG::InvokeFindExecutableImageEx("", "", imgPathA.data(), nullptr, nullptr), "FindExecutableImageEx[empty]");

    std::array<wchar_t, MAX_PATH> imgPathW{};
    const auto hImg3 = DBG::InvokeFindExecutableImageExW(L"ntdll.dll", sysW.data(), imgPathW.data(), nullptr, nullptr);
    ASSERT_TRUE(hImg3.has_value());
    ASSERT_NE(*hImg3, nullptr);
    ASSERT_NE(*hImg3, INVALID_HANDLE_VALUE);
    ::CloseHandle(*hImg3);
    ExpectPtrNull(DBG::InvokeFindExecutableImageExW(L"", L"", imgPathW.data(), nullptr, nullptr), "FindExecutableImageExW[empty]");

    ExpectPtrNull(DBG::InvokeFindDebugInfoFileEx("cbnt_none.dbg", rootA.c_str(), imgPathA.data(), nullptr, nullptr), "FindDebugInfoFileEx[missing]");
    ExpectPtrNull(DBG::InvokeFindDebugInfoFileExW(L"cbnt_none.dbg", td.Path().c_str(), imgPathW.data(), nullptr, nullptr), "FindDebugInfoFileExW[missing]");

    std::uint32_t dummyId = 0U;
    ExpectBoolFalse(DBG::InvokeFindFileInPath(BogusProcessHandle(), rootA.c_str(), "cbnt_none.pdb", &dummyId, 0U, 0U, 0U, imgPathA.data()), "FindFileInPath[missing_f0]");
    ExpectBoolFalse(DBG::InvokeFindFileInPath(BogusProcessHandle(), "", "", nullptr, 0U, 0U, 2U /*SSRVOPT_DWORD*/, nullptr), "FindFileInPath[empty_f2]");
    ExpectBoolFalse(DBG::InvokeFindFileInSearchPath(BogusProcessHandle(), rootA.c_str(), "cbnt_none.pdb", 0U, 0U, 0U, imgPathA.data()), "FindFileInSearchPath[missing]");

    // SymMatchStringA + UnDecorateSymbolNameW (live positive + flags + negative)
    ExpectBoolTrue(DBG::InvokeSymMatchStringA("CbntRaiiSymbol", "Cbnt*Symbol", 1), "SymMatchStringA[case_match]");
    ExpectBoolTrue(DBG::InvokeSymMatchStringA("cbntraiisymbol", "CBNT*SYMBOL", 0), "SymMatchStringA[nocase_match]");
    ExpectBoolFalse(DBG::InvokeSymMatchStringA("Alpha", "Omega*", 1), "SymMatchStringA[mismatch]");

    std::array<wchar_t, 128> undecW{};
    ExpectValNe(DBG::InvokeUnDecorateSymbolNameW(L"?CbntRaiiFunc@@YAHXZ", undecW.data(), static_cast<std::uint32_t>(undecW.size()), 0U), 0U, "UnDecorateSymbolNameW[complete]");
    ExpectValNe(DBG::InvokeUnDecorateSymbolNameW(L"?CbntRaiiFunc@@YAHXZ", undecW.data(), static_cast<std::uint32_t>(undecW.size()), 0x1000U /*UNDNAME_NAME_ONLY*/), 0U, "UnDecorateSymbolNameW[name_only]");
    ExpectValEq(DBG::InvokeUnDecorateSymbolNameW(L"", undecW.data(), 0U, 0U), 0U, "UnDecorateSymbolNameW[empty_zero]");
}

// ============================================================================
// 2. Live Symbol Engine, Modules, Virtual Module Symbols, Lines, Types, StackWalk
// ============================================================================
TEST(Func_Raii_DbgCfg_DbgHelp, SymbolEngineModulesSymbolsLinesAndStackWalk)
{
    HANDLE hProc = ::GetCurrentProcess();
    HANDLE hBogus = BogusProcessHandle();
    ScopedSymSession sym(hProc, true);
    ASSERT_TRUE(sym.Active());

    Fix::ScopedTempDir td(L"cbnt_raii_dbg_sym");
    ASSERT_TRUE(td.Valid());
    const std::string dirA = NarrowAscii(td.Path());

    // Search path get/set, refresh, invalid module cleanup
    ExpectBoolTrue(DBG::InvokeSymSetSearchPath(hProc, dirA.c_str()), "SymSetSearchPath[live]");
    ExpectBoolFalse(DBG::InvokeSymSetSearchPath(hBogus, dirA.c_str()), "SymSetSearchPath[bogus]");
    ExpectBoolTrue(DBG::InvokeSymSetSearchPathW(hProc, td.Path().c_str()), "SymSetSearchPathW[live]");
    ExpectBoolFalse(DBG::InvokeSymSetSearchPathW(hBogus, td.Path().c_str()), "SymSetSearchPathW[bogus]");

    std::array<char, MAX_PATH * 2> spBufA{};
    ExpectBoolTrue(DBG::InvokeSymGetSearchPath(hProc, spBufA.data(), static_cast<std::uint32_t>(spBufA.size())), "SymGetSearchPath[live]");
    ExpectBoolFalse(DBG::InvokeSymGetSearchPath(hBogus, spBufA.data(), 0U), "SymGetSearchPath[bogus_zero]");

    std::array<wchar_t, MAX_PATH * 2> spBufW{};
    ExpectBoolTrue(DBG::InvokeSymGetSearchPathW(hProc, spBufW.data(), static_cast<std::uint32_t>(spBufW.size())), "SymGetSearchPathW[live]");
    ExpectBoolFalse(DBG::InvokeSymGetSearchPathW(hBogus, spBufW.data(), 0U), "SymGetSearchPathW[bogus_zero]");

    ExpectBoolTrue(DBG::InvokeSymRefreshModuleList(hProc), "SymRefreshModuleList[live]");
    ExpectBoolFalse(DBG::InvokeSymRefreshModuleList(hBogus), "SymRefreshModuleList[bogus]");
    ExpectVoidOk(DBG::InvokeRemoveInvalidModuleList(hProc), "RemoveInvalidModuleList[live]");
    ExpectVoidOk(DBG::InvokeRemoveInvalidModuleList(hBogus), "RemoveInvalidModuleList[bogus]");

    // Module enumeration (64-bit / Ex / W + D0+W32 EnumerateLoadedModules & SymEnumerateModules)
    std::uint32_t modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeEnumerateLoadedModules64(hProc, std::bit_cast<void*>(&CountModCallback64), &modCnt), "EnumerateLoadedModules64[live]");
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModules64(hBogus, nullptr, nullptr), "EnumerateLoadedModules64[bogus]");

    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeEnumerateLoadedModulesW64(hProc, std::bit_cast<void*>(&CountModCallbackW64), &modCnt), "EnumerateLoadedModulesW64[live]");
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModulesW64(hBogus, nullptr, nullptr), "EnumerateLoadedModulesW64[bogus]");

    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeEnumerateLoadedModulesEx(hProc, std::bit_cast<void*>(&CountModCallback64), &modCnt), "EnumerateLoadedModulesEx[live]");
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModulesEx(hBogus, nullptr, nullptr), "EnumerateLoadedModulesEx[bogus]");

    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeEnumerateLoadedModulesExW(hProc, std::bit_cast<void*>(&CountModCallbackW64), &modCnt), "EnumerateLoadedModulesExW[live]");
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModulesExW(hBogus, nullptr, nullptr), "EnumerateLoadedModulesExW[bogus]");

    // D0 + W32_D1: EnumerateLoadedModules & SymEnumerateModules (2 unguarded boundaries + live x86 flow)
    modCnt = 0U;
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModules(hBogus, nullptr, nullptr), "EnumerateLoadedModules[bogus_null]");
    ExpectBoolFalse(DBG::InvokeEnumerateLoadedModules(hBogus, std::bit_cast<void*>(&CountModCallbackA), &modCnt), "EnumerateLoadedModules[bogus_cb]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateModules(hBogus, nullptr, nullptr), "SymEnumerateModules[bogus_null]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateModules(hBogus, std::bit_cast<void*>(&CountSymMod32Callback), &modCnt), "SymEnumerateModules[bogus_cb]");
#if !defined(_WIN64)
    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeEnumerateLoadedModules(hProc, std::bit_cast<void*>(&CountModCallbackA), &modCnt), "EnumerateLoadedModules[live_x86]");
    EXPECT_GT(modCnt, 0U);
    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumerateModules(hProc, std::bit_cast<void*>(&CountSymMod32Callback), &modCnt), "SymEnumerateModules[live_x86]");
    EXPECT_GT(modCnt, 0U);
#endif

    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumerateModules64(hProc, std::bit_cast<void*>(&CountSymMod64Callback), &modCnt), "SymEnumerateModules64[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateModules64(hBogus, nullptr, nullptr), "SymEnumerateModules64[bogus]");
    modCnt = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumerateModulesW64(hProc, std::bit_cast<void*>(&CountSymModW64Callback), &modCnt), "SymEnumerateModulesW64[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateModulesW64(hBogus, nullptr, nullptr), "SymEnumerateModulesW64[bogus]");

    // Register & immediately clear process callbacks
    ExpectBoolTrue(DBG::InvokeSymRegisterCallbackW64(hProc, std::bit_cast<void*>(&NoopSymEventCallback64), 0ULL), "SymRegisterCallbackW64[live]");
    ExpectBoolFalse(DBG::InvokeSymRegisterCallbackW64(hBogus, nullptr, 0ULL), "SymRegisterCallbackW64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymRegisterCallback(hBogus, std::bit_cast<void*>(&NoopSymEventCallback32), nullptr), "SymRegisterCallback[bogus]");
    ExpectBoolFalse(DBG::InvokeSymRegisterFunctionEntryCallback(hBogus, std::bit_cast<void*>(&NoopFuncEntryCallback32), nullptr), "SymRegisterFunctionEntryCallback[bogus]");
    // Clear W64 callback before continuing
    ExpectBoolFalse(DBG::InvokeSymRegisterCallback64(hProc, nullptr, 0ULL), "SymRegisterCallback64[clear]");

    // Virtual module load -> add symbols -> enumerate/query -> delete -> unload
    constexpr std::uint64_t kVirtBase = 0x56000000ULL;
    constexpr std::uint32_t kVirtSize = 0x10000U;
    constexpr std::uint32_t kSlmVirtual = 0x00000001U;

    const auto modBaseW = DBG::InvokeSymLoadModuleExW(hProc, nullptr, L"raii_virt_w.dll", L"raii_vw", kVirtBase, kVirtSize, nullptr, kSlmVirtual);
    ASSERT_TRUE(modBaseW.has_value());
    ASSERT_EQ(*modBaseW, kVirtBase);
    ExpectValEq(DBG::InvokeSymLoadModuleExW(hBogus, nullptr, L"", L"", 0ULL, 0U, nullptr, 0U), 0ULL, "SymLoadModuleExW[bogus]");

    const auto modBaseA = DBG::InvokeSymLoadModuleEx(hProc, nullptr, "raii_virt_a.dll", "raii_va", kVirtBase + 0x20000ULL, kVirtSize, nullptr, kSlmVirtual);
    ASSERT_TRUE(modBaseA.has_value());
    if (*modBaseA != 0ULL)
    {
        ExpectBoolTrue(DBG::InvokeSymUnloadModule64(hProc, *modBaseA), "SymUnloadModule64[virt_a]");
    }
    ExpectValEq(DBG::InvokeSymLoadModuleEx(hBogus, nullptr, "", "", 0ULL, 0U, nullptr, 0U), 0ULL, "SymLoadModuleEx[bogus]");

    // Legacy SymLoadModule / SymLoadModule64 / SymUnloadModule boundary
    ExpectValEq(DBG::InvokeSymLoadModule(hBogus, nullptr, "", "", 0U, 0U), 0U, "SymLoadModule[bogus]");
    ExpectValEq(DBG::InvokeSymLoadModule64(hBogus, nullptr, "", "", 0ULL, 0U), 0ULL, "SymLoadModule64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymUnloadModule(hBogus, 0U), "SymUnloadModule[bogus]");

    // SymAddSymbol / W + negative
    ExpectBoolTrue(DBG::InvokeSymAddSymbol(hProc, kVirtBase, "RaiiSymAlpha", kVirtBase + 0x100ULL, 0x40U, 0U), "SymAddSymbol[live]");
    ExpectBoolFalse(DBG::InvokeSymAddSymbol(hBogus, 0ULL, "", 0ULL, 0U, 1U), "SymAddSymbol[bogus_f1]");
    ExpectBoolTrue(DBG::InvokeSymAddSymbolW(hProc, kVirtBase, L"RaiiSymBeta", kVirtBase + 0x200ULL, 0x40U, 0U), "SymAddSymbolW[live]");
    ExpectBoolFalse(DBG::InvokeSymAddSymbolW(hBogus, 0ULL, L"", 0ULL, 0U, 1U), "SymAddSymbolW[bogus_f1]");

    // Symbol enumeration on live virtual module (+ negative with non-null callback!)
    std::uint32_t sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSym(hProc, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSym[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumSym(hBogus, 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSym[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbols(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbols[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbols(hBogus, 0ULL, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbols[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbolsW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsW[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbolsW(hBogus, 0ULL, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsW[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbolsEx(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc, 1U), "SymEnumSymbolsEx[live_opt1]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbolsEx(hBogus, 0ULL, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc, 2U), "SymEnumSymbolsEx[bogus_opt2]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbolsExW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc, 1U), "SymEnumSymbolsExW[live_opt1]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbolsExW(hBogus, 0ULL, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc, 2U), "SymEnumSymbolsExW[bogus_opt2]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbolsForAddr(hProc, kVirtBase + 0x100ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsForAddr[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbolsForAddr(hBogus, 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsForAddr[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumSymbolsForAddrW(hProc, kVirtBase + 0x200ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsForAddrW[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumSymbolsForAddrW(hBogus, 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumSymbolsForAddrW[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymSearch(hProc, kVirtBase, 0U, 0U, "*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc, 1U), "SymSearch[live_opt1]");
    ExpectBoolFalse(DBG::InvokeSymSearch(hBogus, 0ULL, 0U, 0U, "*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc, 2U), "SymSearch[bogus_opt2]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymSearchW(hProc, kVirtBase, 0U, 0U, L"*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc, 1U), "SymSearchW[live_opt1]");
    ExpectBoolFalse(DBG::InvokeSymSearchW(hBogus, 0ULL, 0U, 0U, L"*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc, 2U), "SymSearchW[bogus_opt2]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumerateSymbols64(hProc, kVirtBase, std::bit_cast<void*>(&CountLegacySym64Callback), &sc), "SymEnumerateSymbols64[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateSymbols64(hBogus, 0ULL, std::bit_cast<void*>(&CountLegacySym64Callback), &sc), "SymEnumerateSymbols64[bogus]");

    sc = 0U;
    ExpectBoolTrue(DBG::InvokeSymEnumerateSymbolsW64(hProc, kVirtBase, std::bit_cast<void*>(&CountLegacySymW64Callback), &sc), "SymEnumerateSymbolsW64[live]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateSymbolsW64(hBogus, 0ULL, std::bit_cast<void*>(&CountLegacySymW64Callback), &sc), "SymEnumerateSymbolsW64[bogus]");

    ExpectBoolFalse(DBG::InvokeSymEnumerateSymbols(hBogus, 0U, std::bit_cast<void*>(&CountLegacySym32Callback), &sc), "SymEnumerateSymbols[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumerateSymbolsW(hBogus, 0U, std::bit_cast<void*>(&CountLegacySymW32Callback), &sc), "SymEnumerateSymbolsW[bogus]");

    // SymFromAddr / W / Index / W / Token / W / InlineContext / W / Next / Prev
    SymbolInfoA siA{};
    siA.sizeOfStruct = sizeof(SymbolInfoHeaderA);
    siA.maxNameLen = 127U;
    std::uint64_t disp64 = 0ULL;
    ExpectBoolTrue(DBG::InvokeSymFromAddr(hProc, kVirtBase + 0x104ULL, &disp64, &siA), "SymFromAddr[live]");
    EXPECT_EQ(disp64, 4ULL);
    ExpectBoolFalse(DBG::InvokeSymFromAddr(hBogus, 0ULL, &disp64, &siA), "SymFromAddr[bogus]");

    SymbolInfoW siW{};
    siW.sizeOfStruct = sizeof(SymbolInfoHeaderW);
    siW.maxNameLen = 127U;
    disp64 = 0ULL;
    ExpectBoolTrue(DBG::InvokeSymFromAddrW(hProc, kVirtBase + 0x208ULL, &disp64, &siW), "SymFromAddrW[live]");
    EXPECT_EQ(disp64, 8ULL);
    ExpectBoolFalse(DBG::InvokeSymFromAddrW(hBogus, 0ULL, &disp64, &siW), "SymFromAddrW[bogus]");

    ExpectBoolFalse(DBG::InvokeSymNext(hBogus, &siA), "SymNext[bogus]");
    ExpectBoolFalse(DBG::InvokeSymNextW(hBogus, &siW), "SymNextW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymPrev(hBogus, &siA), "SymPrev[bogus]");
    ExpectBoolFalse(DBG::InvokeSymPrevW(hBogus, &siW), "SymPrevW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromIndex(hBogus, kVirtBase, 0U, &siA), "SymFromIndex[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromIndexW(hBogus, kVirtBase, 0U, &siW), "SymFromIndexW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromToken(hBogus, kVirtBase, 0U, &siA), "SymFromToken[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromTokenW(hBogus, kVirtBase, 0U, &siW), "SymFromTokenW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromInlineContext(hBogus, kVirtBase, 0U, &disp64, &siA), "SymFromInlineContext[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFromInlineContextW(hBogus, kVirtBase, 0U, &disp64, &siW), "SymFromInlineContextW[bogus]");

    // Legacy SymGetSym* + SymUnDName64
    ImagehlpSymbol64 leg64{};
    leg64.sizeOfStruct = sizeof(ImagehlpSymbol64Header);
    leg64.maxNameLength = 127U;
    ExpectBoolTrue(DBG::InvokeSymGetSymFromName64(hProc, "RaiiSymAlpha", &leg64), "SymGetSymFromName64[live]");
    ExpectBoolFalse(DBG::InvokeSymGetSymFromName64(hBogus, "RaiiSymAlpha", &leg64), "SymGetSymFromName64[bogus]");

    std::array<char, 128> undec64{};
    ExpectBoolTrue(DBG::InvokeSymUnDName64(&leg64, undec64.data(), static_cast<std::uint32_t>(undec64.size())), "SymUnDName64[live]");
    ExpectBoolFalse(DBG::InvokeSymUnDName64(nullptr, nullptr, 0U), "SymUnDName64[null]");

    ExpectBoolTrue(DBG::InvokeSymGetSymFromAddr64(hProc, kVirtBase + 0x104ULL, &disp64, &leg64), "SymGetSymFromAddr64[live]");
    ExpectBoolFalse(DBG::InvokeSymGetSymFromAddr64(hBogus, 0ULL, &disp64, &leg64), "SymGetSymFromAddr64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymNext64(hBogus, &leg64), "SymGetSymNext64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymPrev64(hBogus, &leg64), "SymGetSymPrev64[bogus]");

    ImagehlpSymbolA leg32{};
    leg32.sizeOfStruct = sizeof(ImagehlpSymbolAHeader);
    leg32.maxNameLength = 127U;
    std::uint32_t disp32 = 0U;
    ExpectBoolFalse(DBG::InvokeSymGetSymFromAddr(hBogus, 0U, &disp32, &leg32), "SymGetSymFromAddr[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymFromName(hBogus, "RaiiSymAlpha", &leg32), "SymGetSymFromName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymNext(hBogus, &leg32), "SymGetSymNext[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymPrev(hBogus, &leg32), "SymGetSymPrev[bogus]");

    // Module info & scope & type boundaries
    ExpectValEq(DBG::InvokeSymGetModuleBase(hBogus, 0U), 0U, "SymGetModuleBase[bogus]");
    std::array<std::uint8_t, 2048> modInfoBuf{};
    ExpectBoolFalse(DBG::InvokeSymGetModuleInfo(hBogus, 0U, modInfoBuf.data()), "SymGetModuleInfo[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetModuleInfo64(hBogus, 0ULL, modInfoBuf.data()), "SymGetModuleInfo64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetModuleInfoW(hBogus, 0U, modInfoBuf.data()), "SymGetModuleInfoW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetModuleInfoW64(hBogus, 0ULL, modInfoBuf.data()), "SymGetModuleInfoW64[bogus]");

    ExpectBoolFalse(DBG::InvokeSymGetScope(hBogus, kVirtBase, 0U, &siA), "SymGetScope[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetScopeW(hBogus, kVirtBase, 0U, &siW), "SymGetScopeW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymSetScopeFromAddr(hBogus, kVirtBase), "SymSetScopeFromAddr[bogus]");
    ExpectBoolFalse(DBG::InvokeSymSetScopeFromIndex(hBogus, kVirtBase, 0U), "SymSetScopeFromIndex[bogus]");
    ExpectBoolFalse(DBG::InvokeSymSetScopeFromInlineContext(hBogus, kVirtBase, 0U), "SymSetScopeFromInlineContext[bogus]");

    ImagehlpStackFrame ihSf{};
    ExpectBoolFalse(DBG::InvokeSymSetContext(hBogus, &ihSf, nullptr), "SymSetContext[bogus]");

    ExpectBoolFalse(DBG::InvokeSymEnumTypes(hBogus, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumTypes[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumTypesW(hBogus, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumTypesW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumTypesByName(hBogus, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumTypesByName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumTypesByNameW(hBogus, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc), "SymEnumTypesByNameW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetTypeFromName(hBogus, kVirtBase, "int", &siA), "SymGetTypeFromName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetTypeFromNameW(hBogus, kVirtBase, L"int", &siW), "SymGetTypeFromNameW[bogus]");

    std::uint32_t typeOut = 0U;
    ExpectBoolFalse(DBG::InvokeSymGetTypeInfo(hBogus, kVirtBase, 0U, 0U, &typeOut), "SymGetTypeInfo[bogus]");
    SymGetTypeInfoParams tip{};
    tip.sizeOfStruct = sizeof(tip);
    ExpectBoolFalse(DBG::InvokeSymGetTypeInfoEx(hBogus, kVirtBase, &tip), "SymGetTypeInfoEx[bogus]");

    // Lines, source files, inline traces, omaps, source tokens & streams
    ExpectBoolFalse(DBG::InvokeSymEnumLines(hBogus, kVirtBase, nullptr, nullptr, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumLines[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumLinesW(hBogus, kVirtBase, nullptr, nullptr, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumLinesW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceLines(hBogus, kVirtBase, nullptr, nullptr, 0U, 0U, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceLines[bogus_f0]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceLines(hBogus, kVirtBase, nullptr, nullptr, 1U, 1U, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceLines[bogus_f1]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceLinesW(hBogus, kVirtBase, nullptr, nullptr, 0U, 0U, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceLinesW[bogus_f0]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceLinesW(hBogus, kVirtBase, nullptr, nullptr, 1U, 1U, std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceLinesW[bogus_f1]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceFiles(hBogus, kVirtBase, "*", std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceFiles[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceFilesW(hBogus, kVirtBase, L"*", std::bit_cast<void*>(&CountGenericCallback), &sc), "SymEnumSourceFilesW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymEnumSourceFileTokens(hBogus, kVirtBase, std::bit_cast<void*>(&NoopTokenCallback)), "SymEnumSourceFileTokens[bogus]");

    ImagehlpLineA line32{};
    line32.sizeOfStruct = sizeof(line32);
    ImagehlpLine64 line64{};
    line64.sizeOfStruct = sizeof(line64);
    ImagehlpLineW64 lineW64{};
    lineW64.sizeOfStruct = sizeof(lineW64);
    std::uint32_t lineDisp = 0U;
    std::int32_t nameDisp = 0;

    ExpectBoolFalse(DBG::InvokeSymGetLineFromAddr(hBogus, 0U, &lineDisp, &line32), "SymGetLineFromAddr[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromAddr64(hBogus, 0ULL, &lineDisp, &line64), "SymGetLineFromAddr64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromAddrW64(hBogus, 0ULL, &lineDisp, &lineW64), "SymGetLineFromAddrW64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromInlineContext(hBogus, 0ULL, 0U, 0ULL, &lineDisp, &line64), "SymGetLineFromInlineContext[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromInlineContextW(hBogus, 0ULL, 0U, 0ULL, &lineDisp, &lineW64), "SymGetLineFromInlineContextW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromName(hBogus, "m", "f.cpp", 1U, &nameDisp, &line32), "SymGetLineFromName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromName64(hBogus, "m", "f.cpp", 1U, &nameDisp, &line64), "SymGetLineFromName64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromNameW64(hBogus, L"m", L"f.cpp", 1U, &nameDisp, &lineW64), "SymGetLineFromNameW64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineNext(hBogus, &line32), "SymGetLineNext[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineNext64(hBogus, &line64), "SymGetLineNext64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineNextW64(hBogus, &lineW64), "SymGetLineNextW64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLinePrev(hBogus, &line32), "SymGetLinePrev[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLinePrev64(hBogus, &line64), "SymGetLinePrev64[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLinePrevW64(hBogus, &lineW64), "SymGetLinePrevW64[bogus]");

    // x64-only SymGetLine*Ex exports (absent from SysWOW64 dbghelp.dll)
#if defined(_M_X64)
    ExpectBoolFalse(DBG::InvokeSymGetLineFromAddrEx(hBogus, 0ULL, nullptr, &lineDisp, &line64), "SymGetLineFromAddrEx[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineFromNameEx(hBogus, "m", "f.cpp", 1U, nullptr, &nameDisp, &line64), "SymGetLineFromNameEx[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLineNextEx(hBogus, nullptr, &line64), "SymGetLineNextEx[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetLinePrevEx(hBogus, nullptr, &line64), "SymGetLinePrevEx[bogus]");
#else
    EXPECT_EQ(DBG::ResolveSymGetLineFromAddrEx().error().code, CbNt::LoadErrorCode::ExportNotFound);
    EXPECT_EQ(DBG::ResolveSymGetLineFromNameEx().error().code, CbNt::LoadErrorCode::ExportNotFound);
    EXPECT_EQ(DBG::ResolveSymGetLineNextEx().error().code, CbNt::LoadErrorCode::ExportNotFound);
    EXPECT_EQ(DBG::ResolveSymGetLinePrevEx().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif

    // SymGetFileLineOffsets64 returns LINE_ERROR (0xFFFFFFFFU) on failure
    std::array<std::uint64_t, 4> lineOffsets{};
    ExpectValEq(DBG::InvokeSymGetFileLineOffsets64(hBogus, "m", "f.cpp", lineOffsets.data(), 4U), 0xFFFFFFFFU, "SymGetFileLineOffsets64[bogus]");

    // Inline trace + omaps
    ExpectValEq(DBG::InvokeSymAddrIncludeInlineTrace(hBogus, 0ULL), 0U, "SymAddrIncludeInlineTrace[bogus]");
    ExpectValEq(DBG::InvokeSymCompareInlineTrace(hBogus, 0ULL, 0U, 0ULL, 0ULL, 0ULL), 0U, "SymCompareInlineTrace[bogus]");
    std::uint32_t curCtx = 0U;
    std::uint32_t curFrame = 0U;
    ExpectBoolFalse(DBG::InvokeSymQueryInlineTrace(hBogus, 0ULL, 0U, 0ULL, 0ULL, &curCtx, &curFrame), "SymQueryInlineTrace[bogus]");

    void* omapTo = nullptr;
    void* omapFrom = nullptr;
    std::uint64_t cTo = 0ULL;
    std::uint64_t cFrom = 0ULL;
    ExpectBoolFalse(DBG::InvokeSymGetOmaps(hBogus, kVirtBase, &omapTo, &cTo, &omapFrom, &cFrom), "SymGetOmaps[bogus]");

    // Source streams, checksums, tokens, source file & symbol file lookups
    std::array<std::uint8_t, 16> srcData{};
    ExpectBoolFalse(DBG::InvokeSymAddSourceStream(hBogus, kVirtBase, "srcsrv", srcData.data(), srcData.size()), "SymAddSourceStream[bogus]");
    ExpectBoolFalse(DBG::InvokeSymAddSourceStreamA(hBogus, kVirtBase, "srcsrv", srcData.data(), srcData.size()), "SymAddSourceStreamA[bogus]");
    ExpectBoolFalse(DBG::InvokeSymAddSourceStreamW(hBogus, kVirtBase, L"srcsrv", srcData.data(), srcData.size()), "SymAddSourceStreamW[bogus]");

    std::array<char, MAX_PATH> pathA{};
    std::array<wchar_t, MAX_PATH> pathW{};
    std::array<char, MAX_PATH> dbgA{};
    std::array<wchar_t, MAX_PATH> dbgW{};
    std::uint32_t chkType = 0U;
    std::array<std::uint8_t, 32> chkBuf{};
    std::uint32_t chkWritten = 0U;
    void* srcTok = nullptr;
    std::uint32_t srcTokSz = 0U;

    ExpectBoolFalse(DBG::InvokeSymGetSourceFile(hBogus, kVirtBase, nullptr, "f.cpp", pathA.data(), static_cast<std::uint32_t>(pathA.size())), "SymGetSourceFile[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileW(hBogus, kVirtBase, nullptr, L"f.cpp", pathW.data(), static_cast<std::uint32_t>(pathW.size())), "SymGetSourceFileW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileChecksum(hBogus, kVirtBase, "f.cpp", &chkType, chkBuf.data(), static_cast<std::uint32_t>(chkBuf.size()), &chkWritten), "SymGetSourceFileChecksum[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileChecksumW(hBogus, kVirtBase, L"f.cpp", &chkType, chkBuf.data(), static_cast<std::uint32_t>(chkBuf.size()), &chkWritten), "SymGetSourceFileChecksumW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileToken(hBogus, kVirtBase, "f.cpp", &srcTok, &srcTokSz), "SymGetSourceFileToken[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileTokenW(hBogus, kVirtBase, L"f.cpp", &srcTok, &srcTokSz), "SymGetSourceFileTokenW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileTokenByTokenName(hBogus, kVirtBase, "f.cpp", "tok", "", &srcTok, &srcTokSz), "SymGetSourceFileTokenByTokenName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileTokenByTokenNameW(hBogus, kVirtBase, L"f.cpp", L"tok", L"", &srcTok, &srcTokSz), "SymGetSourceFileTokenByTokenNameW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileFromToken(hBogus, nullptr, "", pathA.data(), static_cast<std::uint32_t>(pathA.size())), "SymGetSourceFileFromToken[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileFromTokenW(hBogus, nullptr, L"", pathW.data(), static_cast<std::uint32_t>(pathW.size())), "SymGetSourceFileFromTokenW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileFromTokenByTokenName(hBogus, nullptr, "tok", "", pathA.data(), static_cast<std::uint32_t>(pathA.size())), "SymGetSourceFileFromTokenByTokenName[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceFileFromTokenByTokenNameW(hBogus, nullptr, L"tok", L"", pathW.data(), static_cast<std::uint32_t>(pathW.size())), "SymGetSourceFileFromTokenByTokenNameW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceVarFromToken(hBogus, nullptr, "", "VAR", pathA.data(), static_cast<std::uint32_t>(pathA.size())), "SymGetSourceVarFromToken[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSourceVarFromTokenW(hBogus, nullptr, L"", L"VAR", pathW.data(), static_cast<std::uint32_t>(pathW.size())), "SymGetSourceVarFromTokenW[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymbolFile(hBogus, dirA.c_str(), "cbnt_none.exe", 0U, pathA.data(), pathA.size(), dbgA.data(), dbgA.size()), "SymGetSymbolFile[bogus]");
    ExpectBoolFalse(DBG::InvokeSymGetSymbolFileW(hBogus, td.Path().c_str(), L"cbnt_none.exe", 0U, pathW.data(), pathW.size(), dbgW.data(), dbgW.size()), "SymGetSymbolFileW[bogus]");
    ExpectPtrNull(DBG::InvokeSymFindDebugInfoFile(hBogus, "cbnt_none.dbg", pathA.data(), nullptr, nullptr), "SymFindDebugInfoFile[bogus]");
    ExpectPtrNull(DBG::InvokeSymFindDebugInfoFileW(hBogus, L"cbnt_none.dbg", pathW.data(), nullptr, nullptr), "SymFindDebugInfoFileW[bogus]");
    ExpectPtrNull(DBG::InvokeSymFindExecutableImage(hBogus, "cbnt_none.exe", pathA.data(), nullptr, nullptr), "SymFindExecutableImage[bogus]");
    ExpectPtrNull(DBG::InvokeSymFindExecutableImageW(hBogus, L"cbnt_none.exe", pathW.data(), nullptr, nullptr), "SymFindExecutableImageW[bogus]");

    std::uint32_t fid = 0U;
    ExpectBoolFalse(DBG::InvokeSymFindFileInPath(hBogus, dirA.c_str(), "cbnt_none.pdb", &fid, 0U, 0U, 0U, pathA.data(), nullptr, nullptr), "SymFindFileInPath[bogus]");
    ExpectBoolFalse(DBG::InvokeSymFindFileInPathW(hBogus, td.Path().c_str(), L"cbnt_none.pdb", &fid, 0U, 0U, 0U, pathW.data(), nullptr, nullptr), "SymFindFileInPathW[bogus]");
    ExpectBoolFalse(DBG::InvokeReportSymbolLoadSummary(hBogus, L"cbnt_none.dll", nullptr), "ReportSymbolLoadSummary[bogus]");

    // Live StackWalkEx / StackWalk2 + StackWalk + SymFunctionTableAccess + SymGetUnwindInfo
    CONTEXT ctx{};
    ::RtlCaptureContext(&ctx);
    StackFrameEx sfEx{};
#if defined(_WIN64)
    constexpr std::uint32_t kMachine = IMAGE_FILE_MACHINE_AMD64;
    sfEx.addrPC.offset = ctx.Rip;
    sfEx.addrFrame.offset = ctx.Rbp;
    sfEx.addrStack.offset = ctx.Rsp;
#else
    constexpr std::uint32_t kMachine = IMAGE_FILE_MACHINE_I386;
    sfEx.addrPC.offset = ctx.Eip;
    sfEx.addrFrame.offset = ctx.Ebp;
    sfEx.addrStack.offset = ctx.Esp;
#endif
    sfEx.addrPC.mode = 3U;
    sfEx.addrFrame.mode = 3U;
    sfEx.addrStack.mode = 3U;
    sfEx.stackFrameSize = sizeof(sfEx);

    CONTEXT ctx1 = ctx;
    ExpectBoolTrue(
        DBG::InvokeStackWalkEx(kMachine, hProc, ::GetCurrentThread(), &sfEx, &ctx1, nullptr,
                               std::bit_cast<void*>(&NullFuncTableAccess64),
                               std::bit_cast<void*>(&SelfModBase64), nullptr, 0U),
        "StackWalkEx[live_f0]");

    StackFrameEx sf2{};
    sf2.addrPC = sfEx.addrPC;
    sf2.addrFrame = sfEx.addrFrame;
    sf2.addrStack = sfEx.addrStack;
    sf2.stackFrameSize = sizeof(sf2);
    CONTEXT ctx2 = ctx;
    ExpectBoolTrue(
        DBG::InvokeStackWalk2(kMachine, hProc, ::GetCurrentThread(), &sf2, &ctx2, nullptr,
                              std::bit_cast<void*>(&NullFuncTableAccess64),
                              std::bit_cast<void*>(&SelfModBase64), nullptr, nullptr, 0U),
        "StackWalk2[live_f0]");
    ExpectBoolFalse(
        DBG::InvokeStackWalk2(kMachine, hBogus, hBogus, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 1U),
        "StackWalk2[bogus_f1]");

    StackFrame32 sf32Live{};
    sf32Live.addrPC.mode = 3U;
    sf32Live.addrFrame.mode = 3U;
    sf32Live.addrStack.mode = 3U;
    ExpectBoolTrue(
        DBG::InvokeStackWalk(IMAGE_FILE_MACHINE_I386, hProc, ::GetCurrentThread(), &sf32Live, nullptr, nullptr, nullptr, nullptr, nullptr),
        "StackWalk[i386_live]");
    StackFrame32 sf32Bad{};
    ExpectBoolFalse(
        DBG::InvokeStackWalk(0U /*IMAGE_FILE_MACHINE_UNKNOWN*/, hBogus, hBogus, &sf32Bad, nullptr, nullptr, nullptr, nullptr, nullptr),
        "StackWalk[unknown_machine]");

    ExpectPtrNull(DBG::InvokeSymFunctionTableAccess(hBogus, 0U), "SymFunctionTableAccess[bogus]");
    ExpectPtrNull(
        DBG::InvokeSymFunctionTableAccess64AccessRoutines(hBogus, 0x1000ULL, nullptr, std::bit_cast<void*>(&SelfModBase64)),
        "SymFunctionTableAccess64AccessRoutines[bogus]");

    std::uint32_t unwindSz = 0U;
    ExpectBoolFalse(DBG::InvokeSymGetUnwindInfo(hBogus, 0ULL, nullptr, &unwindSz), "SymGetUnwindInfo[bogus]");

    // Clean up custom symbols & virtual module
    ExpectBoolTrue(DBG::InvokeSymDeleteSymbol(hProc, kVirtBase, "RaiiSymAlpha", kVirtBase + 0x100ULL, 0U), "SymDeleteSymbol[live]");
    ExpectBoolFalse(DBG::InvokeSymDeleteSymbol(hBogus, 0ULL, "", 0ULL, 1U), "SymDeleteSymbol[bogus_f1]");
    ExpectBoolTrue(DBG::InvokeSymDeleteSymbolW(hProc, kVirtBase, L"RaiiSymBeta", kVirtBase + 0x200ULL, 0U), "SymDeleteSymbolW[live]");
    ExpectBoolFalse(DBG::InvokeSymDeleteSymbolW(hBogus, 0ULL, L"", 0ULL, 1U), "SymDeleteSymbolW[bogus_f1]");
    ExpectBoolTrue(DBG::InvokeSymUnloadModule64(hProc, kVirtBase), "SymUnloadModule64[virt_w]");
}

// ============================================================================
// 3. MiniDumpWriteDump + MiniDumpReadDumpStream, SymSrv Metadata, DIA & Ordinals
// ============================================================================
TEST(Func_Raii_DbgCfg_DbgHelp, MiniDumpSymSrvDiaAndOrdinalBoundaries)
{
    HANDLE hProc = ::GetCurrentProcess();
    HANDLE hBogus = BogusProcessHandle();

    Fix::ScopedTempDir td(L"cbnt_raii_dbg_dmp");
    ASSERT_TRUE(td.Valid());
    const std::string dirA = NarrowAscii(td.Path());

    // Live MiniDumpWriteDump -> ScopedFileMapping -> MiniDumpReadDumpStream
    const std::wstring dmpPath = td.ChildPath(L"raii_self.dmp");
    HANDLE hDmp = ::CreateFileW(dmpPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    ASSERT_NE(hDmp, INVALID_HANDLE_VALUE);
    ExpectBoolTrue(
        DBG::InvokeMiniDumpWriteDump(hProc, ::GetCurrentProcessId(), hDmp, 0U /*MiniDumpNormal*/, nullptr, nullptr, nullptr),
        "MiniDumpWriteDump[live]");

    LARGE_INTEGER dmpSz{};
    ASSERT_NE(::GetFileSizeEx(hDmp, &dmpSz), 0);
    ASSERT_GT(dmpSz.QuadPart, 32LL);
    {
        Fix::ScopedFileMapping dmpMap(hDmp, static_cast<std::size_t>(dmpSz.QuadPart), PAGE_READONLY, FILE_MAP_READ);
        ASSERT_TRUE(dmpMap.Valid());

        void* pDir = nullptr;
        void* pStream = nullptr;
        std::uint32_t cbStream = 0U;
        ExpectBoolTrue(
            DBG::InvokeMiniDumpReadDumpStream(dmpMap.View(), 7U /*SystemInfoStream*/, &pDir, &pStream, &cbStream),
            "MiniDumpReadDumpStream[live_sysinfo]");
        EXPECT_NE(pStream, nullptr);
        EXPECT_GT(cbStream, 0U);

        // Invalid stream number boundary on same live dump
        ExpectBoolFalse(
            DBG::InvokeMiniDumpReadDumpStream(dmpMap.View(), 0xFFFFU, &pDir, &pStream, &cbStream),
            "MiniDumpReadDumpStream[invalid_stream]");
    }
    ::CloseHandle(hDmp);

    // SymSrv live metadata queries on System32\ntdll.dll (always present with PE+CodeView) + store/supplement boundaries
    std::array<char, MAX_PATH> sysDirA{};
    ASSERT_GT(::GetSystemDirectoryA(sysDirA.data(), MAX_PATH), 0U);
    const std::string ntdllA = std::string(sysDirA.data()) + "\\ntdll.dll";
    std::array<wchar_t, MAX_PATH> sysDirW{};
    ASSERT_GT(::GetSystemDirectoryW(sysDirW.data(), MAX_PATH), 0U);
    const std::wstring ntdllW = std::wstring(sysDirW.data()) + L"\\ntdll.dll";

    GUID idxGuid{};
    std::uint32_t val1 = 0U;
    std::uint32_t val2 = 0U;
    ExpectBoolTrue(DBG::InvokeSymSrvGetFileIndexes(ntdllA.c_str(), &idxGuid, &val1, &val2, 0U), "SymSrvGetFileIndexes[live_ntdll]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexes("", &idxGuid, &val1, &val2, 1U), "SymSrvGetFileIndexes[empty_f1]");
    ExpectBoolTrue(DBG::InvokeSymSrvGetFileIndexesW(ntdllW.c_str(), &idxGuid, &val1, &val2, 0U), "SymSrvGetFileIndexesW[live_ntdll]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexesW(L"", &idxGuid, &val1, &val2, 1U), "SymSrvGetFileIndexesW[empty_f1]");

    SymSrvIndexInfoA iiA{};
    iiA.sizeofstruct = sizeof(iiA);
    ExpectBoolTrue(DBG::InvokeSymSrvGetFileIndexInfo(ntdllA.c_str(), &iiA, 0U), "SymSrvGetFileIndexInfo[live_ntdll]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexInfo("", &iiA, 1U), "SymSrvGetFileIndexInfo[empty_f1]");

    SymSrvIndexInfoW iiW{};
    iiW.sizeofstruct = sizeof(iiW);
    ExpectBoolTrue(DBG::InvokeSymSrvGetFileIndexInfoW(ntdllW.c_str(), &iiW, 0U), "SymSrvGetFileIndexInfoW[live_ntdll]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexInfoW(L"", &iiW, 1U), "SymSrvGetFileIndexInfoW[empty_f1]");

    ScopedSymSession sym(hProc, false);
    ASSERT_TRUE(sym.Active());

    // Note: SymSrvGetFileIndexString* may depend on external symsrv.dll when invoked on live paths;
    // verify deterministic boundary contracts on empty/null args with distinct flags.
    std::array<char, 128> idxStrA{};
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexString(hBogus, nullptr, "", idxStrA.data(), 0U, 0U), "SymSrvGetFileIndexString[empty_f0]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexString(hBogus, dirA.c_str(), "", idxStrA.data(), idxStrA.size(), 1U), "SymSrvGetFileIndexString[empty_f1]");

    std::array<wchar_t, 128> idxStrW{};
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexStringW(hBogus, nullptr, L"", idxStrW.data(), 0U, 0U), "SymSrvGetFileIndexStringW[empty_f0]");
    ExpectBoolFalse(DBG::InvokeSymSrvGetFileIndexStringW(hBogus, td.Path().c_str(), L"", idxStrW.data(), idxStrW.size(), 1U), "SymSrvGetFileIndexStringW[empty_f1]");

    ExpectBoolFalse(DBG::InvokeSymSrvIsStore(hProc, dirA.c_str()), "SymSrvIsStore[temp_dir]");
    ExpectBoolFalse(DBG::InvokeSymSrvIsStoreW(hProc, td.Path().c_str()), "SymSrvIsStoreW[temp_dir]");
    ExpectPtrNull(DBG::InvokeSymSrvDeltaName(hBogus, dirA.c_str(), "pdb", "a.pdb", "b.pdb"), "SymSrvDeltaName[bogus]");
    ExpectPtrNull(DBG::InvokeSymSrvDeltaNameW(hBogus, td.Path().c_str(), L"pdb", L"a.pdb", L"b.pdb"), "SymSrvDeltaNameW[bogus]");
    ExpectPtrNull(DBG::InvokeSymSrvGetSupplement(hBogus, dirA.c_str(), "node", "file"), "SymSrvGetSupplement[bogus]");
    ExpectPtrNull(DBG::InvokeSymSrvGetSupplementW(hBogus, td.Path().c_str(), L"node", L"file"), "SymSrvGetSupplementW[bogus]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreFile(hBogus, "", "", 0U), "SymSrvStoreFile[empty_f0]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreFile(hBogus, "", "", 1U), "SymSrvStoreFile[empty_f1]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreFileW(hBogus, L"", L"", 0U), "SymSrvStoreFileW[empty_f0]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreFileW(hBogus, L"", L"", 1U), "SymSrvStoreFileW[empty_f1]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreSupplement(hBogus, "", "", "", 0U), "SymSrvStoreSupplement[empty_f0]");
    ExpectPtrNull(DBG::InvokeSymSrvStoreSupplementW(hBogus, L"", L"", L"", 0U), "SymSrvStoreSupplementW[empty_f0]");

    // D0: DIA session/source/omap & undocumented ordinals (valid non-null zeroed stack structs!)
    alignas(8) std::array<std::uint8_t, 64> ctxZero{};
    alignas(8) std::array<std::uint8_t, 64> ctxSized{};
    const std::uint32_t kHeader32 = 32U;
    std::memcpy(ctxSized.data(), &kHeader32, sizeof(kHeader32));

    void* outPtr = nullptr;
    ExpectBoolFalse(DBG::InvokeSymGetDiaSession(ctxZero.data(), 0ULL, &outPtr), "SymGetDiaSession[zero]");
    ExpectBoolFalse(DBG::InvokeSymGetDiaSession(ctxSized.data(), 0x1000ULL, &outPtr), "SymGetDiaSession[sized32]");

    ExpectBoolFalse(DBG::InvokeSymGetDiaSource(ctxZero.data(), 0ULL, &outPtr), "SymGetDiaSource[zero]");
    ExpectBoolFalse(DBG::InvokeSymGetDiaSource(ctxSized.data(), 0x1000ULL, &outPtr), "SymGetDiaSource[sized32]");

    ExpectBoolFalse(DBG::InvokeSymSetDiaSession(ctxZero.data(), 0ULL, ctxSized.data()), "SymSetDiaSession[zero]");

    std::uint64_t omapBlock = 0ULL;
    ExpectBoolFalse(DBG::InvokeSymGetOmapBlockBase(ctxZero.data(), 0ULL, &omapBlock), "SymGetOmapBlockBase[zero]");
    ExpectBoolFalse(DBG::InvokeSymGetOmapBlockBase(ctxSized.data(), 0x1000ULL, &omapBlock), "SymGetOmapBlockBase[sized32]");

    // Undocumented ordinals 1101..1110, 1115..1120 (D0 ordinals get >= 2 distinct flows!)
    std::uint32_t outU32 = 0U;
    std::int32_t outI32 = 0;
    std::array<std::uint8_t, 64> auxBuf{};
    std::array<std::uint16_t, 16> wideWords{};

    // Note: Ordinal_1101/1102 return TRUE when callback==nullptr; pass non-null buffer with bogus handle for FALSE
    ExpectBoolFalse(DBG::InvokeOrdinal_1101(hBogus, 0ULL, "", "", 0U, ctxZero.data(), 0U, auxBuf.data(), ctxSized.data()), "Ordinal_1101[bogus_f0]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1101(hBogus, 0ULL, "", "", 1U, ctxZero.data(), 1U, auxBuf.data(), ctxSized.data()), "Ordinal_1101[bogus_f1]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1102(hBogus, 0ULL, L"", L"", 0U, ctxZero.data(), 0U, auxBuf.data(), ctxSized.data()), "Ordinal_1102[bogus_f0]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1102(hBogus, 0ULL, L"", L"", 1U, ctxZero.data(), 1U, auxBuf.data(), ctxSized.data()), "Ordinal_1102[bogus_f1]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1103(ctxZero.data(), 0ULL, auxBuf.data(), &outU32, ctxSized.data()), "Ordinal_1103[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1103(ctxSized.data(), 0x1000ULL, auxBuf.data(), &outU32, ctxZero.data()), "Ordinal_1103[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1104(ctxZero.data(), wideWords.data(), wideWords.data(), 0U, auxBuf.data(), &outI32, ctxSized.data()), "Ordinal_1104[zero]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1105(ctxZero.data(), auxBuf.data(), ctxSized.data()), "Ordinal_1105[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1105(ctxSized.data(), auxBuf.data(), ctxZero.data()), "Ordinal_1105[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1106(ctxZero.data(), auxBuf.data(), ctxSized.data()), "Ordinal_1106[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1106(ctxSized.data(), auxBuf.data(), ctxZero.data()), "Ordinal_1106[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1107(ctxZero.data(), 0ULL, auxBuf.data(), &outU32, ctxSized.data()), "Ordinal_1107[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1107(ctxSized.data(), 0x1000ULL, auxBuf.data(), &outU32, ctxZero.data()), "Ordinal_1107[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1108(ctxZero.data(), "", "", 0U, auxBuf.data(), &outI32, ctxSized.data()), "Ordinal_1108[zero]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1109(ctxZero.data(), auxBuf.data(), ctxSized.data()), "Ordinal_1109[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1109(ctxSized.data(), auxBuf.data(), ctxZero.data()), "Ordinal_1109[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1110(ctxZero.data(), auxBuf.data(), ctxSized.data()), "Ordinal_1110[zero]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1110(ctxSized.data(), auxBuf.data(), ctxZero.data()), "Ordinal_1110[sized32]");

    ExpectBoolFalse(DBG::InvokeOrdinal_1115(ctxZero.data(), 0ULL, 0U, auxBuf.data(), 0ULL, &outU32, ctxSized.data()), "Ordinal_1115[f0]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1115(ctxZero.data(), 1ULL, 1U, auxBuf.data(), 1ULL, &outU32, ctxSized.data()), "Ordinal_1115[f1]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1116(ctxZero.data(), 0ULL, 0U, auxBuf.data(), 0ULL, &outU32, ctxSized.data()), "Ordinal_1116[f0]");
    ExpectBoolFalse(DBG::InvokeOrdinal_1116(ctxZero.data(), 1ULL, 1U, auxBuf.data(), 1ULL, &outU32, ctxSized.data()), "Ordinal_1116[f1]");
    const std::uint64_t selfBase = std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr));
    std::uint32_t ordCnt = 0U;
    ExpectBoolTrue(
        DBG::InvokeOrdinal_1117(hProc, selfBase, "*", nullptr, std::bit_cast<void*>(&CountSymInfoCallback), &ordCnt),
        "Ordinal_1117[live]");
    ExpectBoolFalse(
        DBG::InvokeOrdinal_1117(nullptr, 0ULL, "", nullptr, nullptr, nullptr),
        "Ordinal_1117[null]");
    ExpectBoolTrue(
        DBG::InvokeOrdinal_1118(hProc, selfBase, L"*", nullptr, std::bit_cast<void*>(&CountSymInfoCallback), &ordCnt),
        "Ordinal_1118[live]");
    ExpectBoolFalse(
        DBG::InvokeOrdinal_1118(nullptr, 0ULL, L"", nullptr, nullptr, nullptr),
        "Ordinal_1118[null]");
    ExpectValNe(
        DBG::InvokeOrdinal_1119(hProc, selfBase, 0U, &outI32),
        0U,
        "Ordinal_1119[live]");
    ExpectValEq(
        DBG::InvokeOrdinal_1119(nullptr, 0ULL, 0U, &outI32),
        0U,
        "Ordinal_1119[null]");
    ExpectBoolFalse(
        DBG::InvokeOrdinal_1120(hProc, selfBase, 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &ordCnt),
        "Ordinal_1120[unmatched]");
    ExpectBoolFalse(
        DBG::InvokeOrdinal_1120(nullptr, 0ULL, 0ULL, auxBuf.data(), ctxSized.data()),
        "Ordinal_1120[null]");

    // Restore process-global SymLoadError to 0
    const auto rstErr = DBG::InvokeSetSymLoadError(0U);
    EXPECT_TRUE(rstErr.has_value());
}

// ============================================================================
// 4. Child-Isolated Global State, Home Dir, Extended Options & Debug Extensions
// ============================================================================
TEST(Func_Raii_DbgCfg_DbgHelp, ChildIsolatedGlobalStateAndDebugExtApis)
{
    const auto res = Fix::RunSelfChildProbe("raii_dbgcfg_dbghelp_isolated", 15000U);
    ASSERT_TRUE(res.launched) << "launchErr=" << res.launchError;
    ASSERT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}
