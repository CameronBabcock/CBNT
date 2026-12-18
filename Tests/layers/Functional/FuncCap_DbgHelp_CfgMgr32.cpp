/// @file FuncCap_DbgHelp_CfgMgr32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining dbghelp.dll exports
///        (RangeMap, SymMatch*, DIA string, SymInitialize/Modules/Symbols/StackWalk/Lines/Types,
///        FileTree search, SymSrv index/store, MiniDumpReadDumpStream) and cfgmgr32.dll exports
///        (CM_*_Range_List interval algebra, all read-only PnP _Ex/A/W queries, LogConf/ResDes,
///        CM_Register_Notification, CMP_* queries, and DevQuery read-only APIs).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/CfgMgr32Exports.h>
#include <Layers/DbgHelpExports.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace DBG = CbNt::Layers::DbgHelp;
namespace CM = CbNt::Layers::CfgMgr32;
namespace Fix = CbNt::Testing;

struct LocalApiVersion
{
    std::uint16_t majorVersion;
    std::uint16_t minorVersion;
    std::uint16_t revision;
    std::uint16_t reserved;
};

struct LocalSymbolInfoA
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

struct LocalSymbolInfoW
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

struct LocalImagehlpSymbol64
{
    std::uint32_t sizeOfStruct;
    std::uint64_t address;
    std::uint32_t size;
    std::uint32_t flags;
    std::uint32_t maxNameLength;
    char name[128];
};

struct LocalAddress64
{
    std::uint64_t offset;
    std::uint16_t segment;
    std::uint32_t mode; // AddrModeFlat = 3
};

struct LocalKdHelp64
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

struct LocalStackFrame64
{
    LocalAddress64 addrPC;
    LocalAddress64 addrReturn;
    LocalAddress64 addrFrame;
    LocalAddress64 addrStack;
    LocalAddress64 addrBStore;
    void* funcTableEntry;
    std::uint64_t params[4];
    std::int32_t farCall;
    std::int32_t virtualFrame;
    std::uint64_t reserved[3];
    LocalKdHelp64 kdHelp;
};

struct LocalStackFrameEx
{
    LocalAddress64 addrPC;
    LocalAddress64 addrReturn;
    LocalAddress64 addrFrame;
    LocalAddress64 addrStack;
    LocalAddress64 addrBStore;
    void* funcTableEntry;
    std::uint64_t params[4];
    std::int32_t farCall;
    std::int32_t virtualFrame;
    std::uint64_t reserved[3];
    LocalKdHelp64 kdHelp;
    std::uint32_t stackFrameSize;
    std::uint32_t inlineFrameContext;
};

struct LocalSymSrvIndexInfoA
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

struct LocalSymSrvIndexInfoW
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

struct LocalImagehlpLine64
{
    std::uint32_t sizeOfStruct;
    void* key;
    std::uint32_t lineNumber;
    char* fileName;
    std::uint64_t address;
};

struct LocalImagehlpLineW64
{
    std::uint32_t sizeOfStruct;
    void* key;
    std::uint32_t lineNumber;
    wchar_t* fileName;
    std::uint64_t address;
};

std::int32_t CALLBACK CountSymModCallback32(const char* /*name*/, std::uint32_t /*base*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountModCallbackA(const char* /*name*/, std::uintptr_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountModCallback64(const char* /*name*/, std::uint64_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountModCallbackW64(const wchar_t* /*name*/, std::uint64_t /*base*/, std::uint32_t /*size*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountProcCallback(HANDLE /*hProc*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK CountSymInfoCallback(void* /*pSymInfo*/, std::uint32_t /*symSize*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 16U) ? 1 : 0;
}

std::int32_t CALLBACK CountLegacySym64Callback(const char* /*name*/, std::uint64_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountLegacySymW64Callback(const wchar_t* /*name*/, std::uint64_t /*addr*/, std::uint32_t /*sz*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountSrcFileCallback(void* /*pSrc*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t CALLBACK CountLineCallback(void* /*pLine*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t CALLBACK DirTreeCallbackA(const char* /*filePath*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1; // Stop after finding match
}

std::int32_t CALLBACK DirTreeCallbackW(const wchar_t* /*filePath*/, void* ctx)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

std::int32_t CALLBACK SymEventCallback64(HANDLE /*hProc*/, std::uint32_t /*actionCode*/, std::uint64_t /*cbData*/, std::uint64_t /*userCtx*/)
{
    return 0; // Defer to default handler
}

std::uint64_t CALLBACK SymFuncEntryCallback64(HANDLE /*hProc*/, std::uint64_t /*addrBase*/, std::uint64_t /*userCtx*/)
{
    return 0ULL;
}

std::uint64_t CALLBACK DummyGetModBase64(HANDLE hProc, std::uint64_t addr)
{
    return DBG::InvokeSymGetModuleBase64(hProc, addr).value_or(0ULL);
}

void* CALLBACK DummyFuncTableAccess64(HANDLE hProc, std::uint64_t addr)
{
    return DBG::InvokeSymFunctionTableAccess64(hProc, addr).value_or(nullptr);
}

struct ScopedSymSession
{
    HANDLE hProc{ nullptr };
    bool ok{ false };

    explicit ScopedSymSession(HANDLE proc, bool invade) noexcept
        : hProc(proc)
    {
        ok = DBG::InvokeSymInitialize(hProc, nullptr, invade ? 1 : 0).value_or(0) != 0;
    }

    ~ScopedSymSession() noexcept
    {
        if (ok)
        {
            ::CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymCleanup(hProc), "SymCleanup");
        }
    }
};

struct LocalCmNotifyFilter
{
    std::uint32_t cbSize;
    std::uint32_t flags;
    std::uint32_t filterType;
    std::uint32_t reserved;
    union
    {
        struct
        {
            GUID classGuid;
        } deviceInterface;
        struct
        {
            HANDLE hTarget;
        } deviceHandle;
        struct
        {
            wchar_t instanceId[200];
        } deviceInstance;
    };
};

std::uint32_t CALLBACK DummyCmNotifyCallback(void* /*hNotify*/, void* /*ctx*/, std::uint32_t /*action*/, void* /*eventData*/, std::uint32_t /*eventDataSize*/)
{
    return 0U;
}

struct LocalDevPropKey
{
    GUID fmtid;
    std::uint32_t pid;
};

struct LocalDevPropCompKey
{
    LocalDevPropKey key;
    std::uint32_t store;
    const wchar_t* localeName;
};

struct LocalDevProperty
{
    LocalDevPropCompKey compKey;
    std::uint32_t type;
    std::uint32_t bufferSize;
    void* buffer;
};

struct LocalDevObject
{
    std::uint32_t objectType;
    const wchar_t* pszObjectId;
    std::uint32_t cPropertyCount;
    const LocalDevProperty* pProperties;
};

struct LocalDevQueryActionData
{
    std::uint32_t action; // 0 = StateChange, 1 = Add, 2 = Update, 3 = Remove
    union
    {
        std::uint32_t state; // 1 = EnumCompleted
        LocalDevObject devObject;
    };
};

struct DevQuerySyncState
{
    HANDLE hDone{ nullptr };
    std::atomic<std::uint32_t> addCount{ 0U };
};

void WINAPI DevQueryCallback(void* /*hDevQuery*/, void* pContext, const void* pActionData)
{
    auto* st = static_cast<DevQuerySyncState*>(pContext);
    const auto* act = static_cast<const LocalDevQueryActionData*>(pActionData);
    if (st == nullptr || act == nullptr)
    {
        return;
    }
    if (act->action == 1U /*DevQueryResultAdd*/)
    {
        st->addCount.fetch_add(1U, std::memory_order_relaxed);
    }
    else if (act->action == 0U /*DevQueryResultStateChange*/ && (act->state == 1U || act->state == 2U || act->state == 3U))
    {
        if (st->hDone != nullptr)
        {
            ::SetEvent(st->hDone);
        }
    }
}

} // namespace

// ============================================================================
// 1. DbgHelp Pure Utilities, RangeMap, Wildcard Match, DIA String, Options
// ============================================================================
TEST(Func_CapDbgHelp, RangeMapStringMatchDiaStringAndOptions)
{
    // ExtensionApiVersion
    const auto* apiVer = static_cast<const LocalApiVersion*>(DBG::InvokeExtensionApiVersion().value_or(nullptr));
    ASSERT_NE(apiVer, nullptr);
    EXPECT_GE(apiVer->majorVersion, 1U);

    // GetSymLoadError / SetSymLoadError round-trip
    const auto origErr = DBG::InvokeGetSymLoadError().value_or(0U);
    EXPECT_TRUE(DBG::InvokeSetSymLoadError(0x00001234U).has_value());
    EXPECT_EQ(DBG::InvokeGetSymLoadError().value_or(0U), 0x00001234U);
    EXPECT_TRUE(DBG::InvokeSetSymLoadError(origErr).has_value());

    // SymGetExtendedOption / SymSetExtendedOption
    const auto origOpt = DBG::InvokeSymGetExtendedOption(0U /*SYMOPT_EX_DISABLEACCESSTIMEUPDATE*/).value_or(0);
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetExtendedOption(0U, origOpt), 0ULL, "InvokeSymSetExtendedOption");

    // SymAllocDiaString / SymFreeDiaString
    const std::u16string diaSrc = u"CBNT_DIA_STRING";
    std::uint16_t* diaStr = DBG::InvokeSymAllocDiaString(std::bit_cast<const std::uint16_t*>(diaSrc.c_str())).value_or(nullptr);
    ASSERT_NE(diaStr, nullptr);
    EXPECT_EQ(std::memcmp(diaStr, diaSrc.data(), diaSrc.size() * sizeof(std::uint16_t)), 0);
    EXPECT_TRUE(DBG::InvokeSymFreeDiaString(diaStr).has_value());

    // SymMatchFileName / W + SymMatchString / A / W
    char* stopA1 = nullptr;
    char* stopA2 = nullptr;
    EXPECT_NE(DBG::InvokeSymMatchFileName("C:\\Windows\\System32\\ntdll.dll", "ntdll.dll", &stopA1, &stopA2).value_or(0), 0);
    EXPECT_EQ(DBG::InvokeSymMatchFileName("C:\\Windows\\System32\\ntdll.dll", "kernel32.dll", &stopA1, &stopA2).value_or(1), 0);

    wchar_t* stopW1 = nullptr;
    wchar_t* stopW2 = nullptr;
    EXPECT_NE(DBG::InvokeSymMatchFileNameW(L"C:\\Windows\\System32\\ntdll.dll", L"ntdll.dll", &stopW1, &stopW2).value_or(0), 0);
    EXPECT_EQ(DBG::InvokeSymMatchFileNameW(L"C:\\Windows\\System32\\ntdll.dll", L"kernel32.dll", &stopW1, &stopW2).value_or(1), 0);

    EXPECT_NE(DBG::InvokeSymMatchString("NtReadFile", "Nt*File", 1).value_or(0), 0);
    EXPECT_EQ(DBG::InvokeSymMatchString("NtReadFile", "nt*file", 1).value_or(1), 0);
    EXPECT_NE(DBG::InvokeSymMatchStringA("NtReadFile", "nt*file", 0).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymMatchStringW(L"NtWriteFile", L"Nt*File", 1).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymMatchStringW(L"NtWriteFile", L"nt*file", 0).value_or(0), 0);

    // SymGetHomeDirectory / W + SymSetHomeDirectory / W (restore!)
    std::array<char, MAX_PATH> homeA{};
    CbNt::Testing::ExpectValNe(DBG::InvokeSymGetHomeDirectory(0U /*hdBase*/, homeA.data(), homeA.size()), 0ULL, "InvokeSymGetHomeDirectory");
    std::array<wchar_t, MAX_PATH> homeW{};
    CbNt::Testing::ExpectValNe(DBG::InvokeSymGetHomeDirectoryW(0U, homeW.data(), homeW.size()), 0ULL, "InvokeSymGetHomeDirectoryW");
    Fix::ScopedTempDir td(L"cbnt_dbg_home");
    ASSERT_TRUE(td.Valid());
    const std::wstring tmpHomeW = td.Path();
    std::string tmpHomeA(tmpHomeW.size(), '\0');
    for (std::size_t i = 0U; i < tmpHomeW.size(); ++i)
    {
        tmpHomeA[i] = static_cast<char>(tmpHomeW[i]);
    }
    {
        const auto rShA = DBG::InvokeSymSetHomeDirectory(nullptr, tmpHomeA.c_str());
        ASSERT_TRUE(rShA.has_value());
        if (*rShA != nullptr)
        {
            EXPECT_GT(std::strlen(static_cast<const char*>(*rShA)), 0U);
        }
        const auto rShW = DBG::InvokeSymSetHomeDirectoryW(nullptr, tmpHomeW.c_str());
        ASSERT_TRUE(rShW.has_value());
        if (*rShW != nullptr)
        {
            EXPECT_GT(std::wcslen(static_cast<const wchar_t*>(*rShW)), 0U);
        }
        if (homeW[0] != L'\0')
        {
            const auto rRestW = DBG::InvokeSymSetHomeDirectoryW(nullptr, homeW.data());
            ASSERT_TRUE(rRestW.has_value());
            if (*rRestW != nullptr)
            {
                EXPECT_GT(std::wcslen(static_cast<const wchar_t*>(*rRestW)), 0U);
            }
        }
    }

    // SymGetParentWindow / SymSetParentWindow with HWND_MESSAGE
    HWND origHwnd = nullptr;
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymGetParentWindow(&origHwnd), "InvokeSymGetParentWindow");
    Fix::ScopedMessageWindow msgWin;
    if (msgWin.Valid())
    {
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymSetParentWindow(msgWin.Get()), "InvokeSymSetParentWindow");
        HWND curHwnd = nullptr;
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymGetParentWindow(&curHwnd), "InvokeSymGetParentWindow");
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymSetParentWindow(origHwnd), "InvokeSymSetParentWindow");
    }

    // RangeMap full lifecycle over current executable PE image
    void* rmap = DBG::InvokeRangeMapCreate().value_or(nullptr);
    ASSERT_NE(rmap, nullptr);
    HMODULE hSelf = ::GetModuleHandleW(nullptr);
    ASSERT_NE(hSelf, nullptr);
    const std::uint64_t baseAddr = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hSelf));
    std::uint32_t imgSize = 0x10000U;
    if (const auto* dos = std::bit_cast<const IMAGE_DOS_HEADER*>(hSelf); dos->e_magic == IMAGE_DOS_SIGNATURE)
    {
        const auto* nt = std::bit_cast<const IMAGE_NT_HEADERS*>(
            std::bit_cast<const std::uint8_t*>(hSelf) + dos->e_lfanew);
        imgSize = nt->OptionalHeader.SizeOfImage;
    }
    const auto addRes = DBG::InvokeRangeMapAddPeImageSections(rmap, L"self.exe", hSelf, imgSize, baseAddr, 0xABCDULL, 0U);
    EXPECT_TRUE(addRes.has_value());
    if (addRes && *addRes != 0)
    {
        std::array<std::uint8_t, 64> readBuf{};
        std::uint32_t doneBytes = 0U;
        if (DBG::InvokeRangeMapRead(rmap, baseAddr, readBuf.data(), 2U, 0U, &doneBytes).value_or(0) != 0)
        {
            EXPECT_EQ(doneBytes, 2U);
            EXPECT_EQ(readBuf[0], static_cast<std::uint8_t>('M'));
            EXPECT_EQ(readBuf[1], static_cast<std::uint8_t>('Z'));
        }
        std::uint32_t writtenBytes = 0U;
        CbNt::Testing::ExpectValEq(DBG::InvokeRangeMapWrite(rmap, baseAddr + imgSize + 0x10000ULL, readBuf.data(), 4U, 0U, &writtenBytes), 0ULL, "InvokeRangeMapWrite");
        EXPECT_NE(DBG::InvokeRangeMapRemove(rmap, 0xABCDULL).value_or(0), 0);
    }
    EXPECT_TRUE(DBG::InvokeRangeMapFree(rmap).has_value());
}

// ============================================================================
// 2. DbgHelp Symbol Engine, Modules, Custom Symbols, StackWalk, Tree, SymSrv, MiniDump
// ============================================================================
TEST(Func_CapDbgHelp, SymbolEngineModulesStackWalkFileSearchSymSrvAndMiniDump)
{
    HANDLE hProc = ::GetCurrentProcess();
    ScopedSymSession sym(hProc, true);
    ASSERT_TRUE(sym.ok);

    // Search paths & refresh & process enum
    Fix::ScopedTempDir td(L"cbnt_dbg_sym");
    ASSERT_TRUE(td.Valid());
    const std::wstring dirW = td.Path();
    std::string dirA(dirW.size(), '\0');
    for (std::size_t i = 0U; i < dirW.size(); ++i)
    {
        dirA[i] = static_cast<char>(dirW[i]);
    }
    EXPECT_NE(DBG::InvokeSymSetSearchPath(hProc, dirA.c_str()).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymSetSearchPathW(hProc, dirW.c_str()).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymRefreshModuleList(hProc).value_or(0), 0);

    std::uint32_t procCnt = 0U;
    EXPECT_NE(DBG::InvokeSymEnumProcesses(std::bit_cast<void*>(&CountProcCallback), &procCnt).value_or(0), 0);
    EXPECT_GE(procCnt, 1U);

    // Register callbacks (then clear)
    EXPECT_NE(DBG::InvokeSymRegisterCallback64(hProc, std::bit_cast<void*>(&SymEventCallback64), 0ULL).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymRegisterCallbackW64(hProc, std::bit_cast<void*>(&SymEventCallback64), 0ULL).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymRegisterFunctionEntryCallback64(hProc, std::bit_cast<void*>(&SymFuncEntryCallback64), 0ULL).value_or(0), 0);
    CbNt::Testing::ExpectValEq(DBG::InvokeSymRegisterCallback64(hProc, nullptr, 0ULL), 0ULL, "InvokeSymRegisterCallback64");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymRegisterFunctionEntryCallback64(hProc, nullptr, 0ULL), 0ULL, "InvokeSymRegisterFunctionEntryCallback64");

    // Module enumeration (all variants)
    std::uint32_t cnt1 = 0U;
    EXPECT_NE(DBG::InvokeEnumerateLoadedModules64(hProc, std::bit_cast<void*>(&CountModCallback64), &cnt1).value_or(0), 0);
    EXPECT_GT(cnt1, 0U);
    std::uint32_t cnt2 = 0U;
    EXPECT_NE(DBG::InvokeEnumerateLoadedModulesW64(hProc, std::bit_cast<void*>(&CountModCallbackW64), &cnt2).value_or(0), 0);
    EXPECT_GT(cnt2, 0U);
    std::uint32_t cnt3 = 0U;
    EXPECT_NE(DBG::InvokeEnumerateLoadedModulesEx(hProc, std::bit_cast<void*>(&CountModCallback64), &cnt3).value_or(0), 0);
    EXPECT_GT(cnt3, 0U);
    std::uint32_t cnt4 = 0U;
    EXPECT_NE(DBG::InvokeEnumerateLoadedModulesExW(hProc, std::bit_cast<void*>(&CountModCallbackW64), &cnt4).value_or(0), 0);
    EXPECT_GT(cnt4, 0U);
#if !defined(_WIN64)
    std::uint32_t cnt32 = 0U;
    EXPECT_NE(DBG::InvokeEnumerateLoadedModules(hProc, std::bit_cast<void*>(&CountModCallbackA), &cnt32).value_or(0), 0);
    EXPECT_GT(cnt32, 0U);
    std::uint32_t cntSymMod32 = 0U;
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymEnumerateModules(hProc, std::bit_cast<void*>(&CountSymModCallback32), &cntSymMod32), "InvokeSymEnumerateModules");
#else
    static_cast<void>(&CountSymModCallback32);
    static_cast<void>(&CountModCallbackA);
#endif

    // Load virtual module -> SymAddSymbol / W -> query via all symbol APIs -> SymDeleteSymbol / W -> SymUnloadModule64
    constexpr std::uint64_t kVirtBase = 0x55000000ULL;
    const auto loadedBase = DBG::InvokeSymLoadModuleExW(hProc, nullptr, L"cbnt_virt_mod.dll", L"cbnt_virt", kVirtBase, 0x10000U, nullptr, 0x00000001U /*SLMFLAG_VIRTUAL*/).value_or(0ULL);
    ASSERT_EQ(loadedBase, kVirtBase);

    EXPECT_NE(DBG::InvokeSymAddSymbol(hProc, kVirtBase, "CbntTestSymA", kVirtBase + 0x100ULL, 0x40U, 0U).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymAddSymbolW(hProc, kVirtBase, L"CbntTestSymW", kVirtBase + 0x200ULL, 0x40U, 0U).value_or(0), 0);

    std::uint32_t sc1 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbols(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc1).value_or(0), 0);
    EXPECT_GE(sc1, 2U);
    std::uint32_t sc2 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbolsW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc2).value_or(0), 0);
    EXPECT_GE(sc2, 2U);
    std::uint32_t sc3 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbolsEx(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &sc3, 1U /*SYMENUM_OPTIONS_DEFAULT*/).value_or(0), 0);
    EXPECT_GE(sc3, 2U);
    std::uint32_t sc4 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbolsExW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &sc4, 1U).value_or(0), 0);
    EXPECT_GE(sc4, 2U);
    std::uint32_t sc5 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSym(hProc, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &sc5).value_or(0), 0);
    EXPECT_GE(sc5, 2U);
    std::uint32_t sc6 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbolsForAddr(hProc, kVirtBase + 0x100ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc6).value_or(0), 0);
    EXPECT_GE(sc6, 1U);
    std::uint32_t sc7 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumSymbolsForAddrW(hProc, kVirtBase + 0x200ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc7).value_or(0), 0);
    EXPECT_GE(sc7, 1U);
    std::uint32_t sc8 = 0U;
    EXPECT_NE(DBG::InvokeSymSearch(hProc, kVirtBase, 0U, 0U, "*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc8, 1U).value_or(0), 0);
    EXPECT_GE(sc8, 2U);
    std::uint32_t sc9 = 0U;
    EXPECT_NE(DBG::InvokeSymSearchW(hProc, kVirtBase, 0U, 0U, L"*", 0ULL, std::bit_cast<void*>(&CountSymInfoCallback), &sc9, 1U).value_or(0), 0);
    EXPECT_GE(sc9, 2U);

    std::uint32_t leg1 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumerateSymbols64(hProc, kVirtBase, std::bit_cast<void*>(&CountLegacySym64Callback), &leg1).value_or(0), 0);
    EXPECT_GE(leg1, 2U);
    std::uint32_t leg2 = 0U;
    EXPECT_NE(DBG::InvokeSymEnumerateSymbolsW64(hProc, kVirtBase, std::bit_cast<void*>(&CountLegacySymW64Callback), &leg2).value_or(0), 0);
    EXPECT_GE(leg2, 2U);

    // SymGetSymFromName64 / Addr64 / Next64 / Prev64 / SymUnDName64
    LocalImagehlpSymbol64 legSym{};
    legSym.sizeOfStruct = sizeof(LocalImagehlpSymbol64) - 128U + 1U;
    legSym.maxNameLength = 127U;
    if (DBG::InvokeSymGetSymFromName64(hProc, "CbntTestSymA", &legSym).value_or(0) != 0)
    {
        EXPECT_EQ(legSym.address, kVirtBase + 0x100ULL);
        std::array<char, 128> undec{};
        EXPECT_NE(DBG::InvokeSymUnDName64(&legSym, undec.data(), static_cast<std::uint32_t>(undec.size())).value_or(0), 0);
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymGetSymNext64(hProc, &legSym), "InvokeSymGetSymNext64");
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymGetSymPrev64(hProc, &legSym), "InvokeSymGetSymPrev64");
    }
    std::uint64_t disp64 = 0ULL;
    LocalImagehlpSymbol64 legSymAddr{};
    legSymAddr.sizeOfStruct = sizeof(LocalImagehlpSymbol64) - 128U + 1U;
    legSymAddr.maxNameLength = 127U;
    if (DBG::InvokeSymGetSymFromAddr64(hProc, kVirtBase + 0x104ULL, &disp64, &legSymAddr).value_or(0) != 0)
    {
        EXPECT_EQ(disp64, 4ULL);
    }

    // SymNext / W / Prev / W + SymFromIndex / W
    LocalSymbolInfoA siA{};
    siA.sizeOfStruct = sizeof(LocalSymbolInfoA) - 128U + 1U;
    siA.maxNameLen = 127U;
    if (DBG::InvokeSymFromName(hProc, "CbntTestSymA", &siA).value_or(0) != 0)
    {
        CbNt::Testing::ExpectValEq(DBG::InvokeSymNext(hProc, &siA), 0ULL, "InvokeSymNext");
        CbNt::Testing::ExpectValEq(DBG::InvokeSymPrev(hProc, &siA), 0ULL, "InvokeSymPrev");
        LocalSymbolInfoA siIdx{};
        siIdx.sizeOfStruct = sizeof(LocalSymbolInfoA) - 128U + 1U;
        siIdx.maxNameLen = 127U;
        CbNt::Testing::ExpectValEq(DBG::InvokeSymFromIndex(hProc, kVirtBase, siA.index, &siIdx), 0ULL, "InvokeSymFromIndex");
    }
    LocalSymbolInfoW siW{};
    siW.sizeOfStruct = sizeof(LocalSymbolInfoW) - (128U * sizeof(wchar_t)) + sizeof(wchar_t);
    siW.maxNameLen = 127U;
    if (DBG::InvokeSymFromNameW(hProc, L"CbntTestSymW", &siW).value_or(0) != 0)
    {
        CbNt::Testing::ExpectValEq(DBG::InvokeSymNextW(hProc, &siW), 0ULL, "InvokeSymNextW");
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymPrevW(hProc, &siW), "InvokeSymPrevW");
        LocalSymbolInfoW siIdxW{};
        siIdxW.sizeOfStruct = sizeof(LocalSymbolInfoW) - (128U * sizeof(wchar_t)) + sizeof(wchar_t);
        siIdxW.maxNameLen = 127U;
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymFromIndexW(hProc, kVirtBase, siW.index, &siIdxW), "InvokeSymFromIndexW");
    }

    // Types / Lines / Source / Omap negative-or-empty queries on virtual module
    std::uint32_t tCnt = 0U;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumTypes(hProc, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &tCnt), 0ULL, "InvokeSymEnumTypes");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumTypesW(hProc, kVirtBase, std::bit_cast<void*>(&CountSymInfoCallback), &tCnt), 0ULL, "InvokeSymEnumTypesW");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumTypesByName(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSymInfoCallback), &tCnt), 0ULL, "InvokeSymEnumTypesByName");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumTypesByNameW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSymInfoCallback), &tCnt), 0ULL, "InvokeSymEnumTypesByNameW");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetTypeFromName(hProc, kVirtBase, "int", &siA), 0ULL, "InvokeSymGetTypeFromName");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetTypeFromNameW(hProc, kVirtBase, L"int", &siW), 0ULL, "InvokeSymGetTypeFromNameW");
    std::uint32_t sCnt = 0U;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumSourceFiles(hProc, kVirtBase, "*", std::bit_cast<void*>(&CountSrcFileCallback), &sCnt), 0ULL, "InvokeSymEnumSourceFiles");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumSourceFilesW(hProc, kVirtBase, L"*", std::bit_cast<void*>(&CountSrcFileCallback), &sCnt), 0ULL, "InvokeSymEnumSourceFilesW");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumLines(hProc, kVirtBase, nullptr, nullptr, std::bit_cast<void*>(&CountLineCallback), &sCnt), 0ULL, "InvokeSymEnumLines");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumLinesW(hProc, kVirtBase, nullptr, nullptr, std::bit_cast<void*>(&CountLineCallback), &sCnt), 0ULL, "InvokeSymEnumLinesW");
    LocalImagehlpLine64 l64{};
    l64.sizeOfStruct = sizeof(l64);
    std::uint32_t lDisp = 0U;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromAddr64(hProc, kVirtBase + 0x100ULL, &lDisp, &l64), 0ULL, "InvokeSymGetLineFromAddr64");
    LocalImagehlpLineW64 lw64{};
    lw64.sizeOfStruct = sizeof(lw64);
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromAddrW64(hProc, kVirtBase + 0x100ULL, &lDisp, &lw64), 0ULL, "InvokeSymGetLineFromAddrW64");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineNext64(hProc, &l64), 0ULL, "InvokeSymGetLineNext64");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLinePrev64(hProc, &l64), 0ULL, "InvokeSymGetLinePrev64");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineNextW64(hProc, &lw64), 0ULL, "InvokeSymGetLineNextW64");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLinePrevW64(hProc, &lw64), 0ULL, "InvokeSymGetLinePrevW64");
    void* omapTo = nullptr;
    void* omapFrom = nullptr;
    std::uint64_t cTo = 0ULL;
    std::uint64_t cFrom = 0ULL;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetOmaps(hProc, kVirtBase, &omapTo, &cTo, &omapFrom, &cFrom), 0ULL, "InvokeSymGetOmaps");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetScopeFromAddr(hProc, kVirtBase + 0x100ULL), 0ULL, "InvokeSymSetScopeFromAddr");

    EXPECT_NE(DBG::InvokeSymDeleteSymbol(hProc, kVirtBase, "CbntTestSymA", kVirtBase + 0x100ULL, 0U).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymDeleteSymbolW(hProc, kVirtBase, L"CbntTestSymW", kVirtBase + 0x200ULL, 0U).value_or(0), 0);
    EXPECT_NE(DBG::InvokeSymUnloadModule64(hProc, kVirtBase).value_or(0), 0);

    // SymLoadModuleEx (ANSI) -> Unload
    const auto loadedA = DBG::InvokeSymLoadModuleEx(hProc, nullptr, "cbnt_virt_a.dll", "cbnt_va", kVirtBase + 0x20000ULL, 0x10000U, nullptr, 0x00000001U /*SLMFLAG_VIRTUAL*/).value_or(0ULL);
    if (loadedA != 0ULL)
    {
        EXPECT_NE(DBG::InvokeSymUnloadModule64(hProc, loadedA).value_or(0), 0);
    }

    // Live StackWalk64 / StackWalkEx / StackWalk2 + SymFunctionTableAccess64
    CONTEXT ctx{};
    ::RtlCaptureContext(&ctx);
    LocalStackFrame64 sf{};
#if defined(_WIN64)
    constexpr std::uint32_t kMachine = IMAGE_FILE_MACHINE_AMD64;
    sf.addrPC.offset = ctx.Rip;
    sf.addrFrame.offset = ctx.Rbp;
    sf.addrStack.offset = ctx.Rsp;
#else
    constexpr std::uint32_t kMachine = IMAGE_FILE_MACHINE_I386;
    sf.addrPC.offset = ctx.Eip;
    sf.addrFrame.offset = ctx.Ebp;
    sf.addrStack.offset = ctx.Esp;
#endif
    sf.addrPC.mode = 3U;
    sf.addrFrame.mode = 3U;
    sf.addrStack.mode = 3U;

#if defined(_M_X64)
    CbNt::Testing::ExpectValNe(DBG::InvokeSymFunctionTableAccess64(hProc, sf.addrPC.offset), 0ULL, "InvokeSymFunctionTableAccess64");
    CbNt::Testing::ExpectValNe(DBG::InvokeSymFunctionTableAccess64AccessRoutines(hProc, sf.addrPC.offset, nullptr, std::bit_cast<void*>(&DummyGetModBase64)), 0ULL, "InvokeSymFunctionTableAccess64AccessRoutines");
#else
    // On x86, SymFunctionTableAccess64 returns PFPO_DATA when adjacent PDB/FPO data is loaded (e.g. CI),
    // or nullptr when no FPO entry covers the PC. Verify live PC consistency + unmapped-address null boundary.
    {
        const auto rFtaPc = DBG::InvokeSymFunctionTableAccess64(hProc, sf.addrPC.offset);
        const auto rFtaArPc = DBG::InvokeSymFunctionTableAccess64AccessRoutines(hProc, sf.addrPC.offset, nullptr, std::bit_cast<void*>(&DummyGetModBase64));
        ASSERT_TRUE(rFtaPc.has_value());
        ASSERT_TRUE(rFtaArPc.has_value());
        EXPECT_EQ(*rFtaPc, *rFtaArPc);
        CbNt::Testing::ExpectPtrNull(DBG::InvokeSymFunctionTableAccess64(hProc, 0x1000ULL), "InvokeSymFunctionTableAccess64[x86_unmapped]");
        CbNt::Testing::ExpectPtrNull(DBG::InvokeSymFunctionTableAccess64AccessRoutines(hProc, 0x1000ULL, nullptr, std::bit_cast<void*>(&DummyGetModBase64)), "InvokeSymFunctionTableAccess64AccessRoutines[x86_unmapped]");
    }
#endif
    std::uint32_t unwindSz = 0U;
    CbNt::Testing::ExpectBoolFlag(DBG::InvokeSymGetUnwindInfo(hProc, sf.addrPC.offset, nullptr, &unwindSz), "InvokeSymGetUnwindInfo");

    CONTEXT ctxWalk1 = ctx;
    std::uint32_t frames64 = 0U;
    while (frames64 < 6U &&
           DBG::InvokeStackWalk64(
               kMachine, hProc, ::GetCurrentThread(), &sf, &ctxWalk1, nullptr,
               std::bit_cast<void*>(&DummyFuncTableAccess64),
               std::bit_cast<void*>(&DummyGetModBase64), nullptr).value_or(0) != 0)
    {
        ++frames64;
    }
    EXPECT_GE(frames64, 1U);

    LocalStackFrameEx sfEx{};
    sfEx.addrPC = sf.addrPC;
    sfEx.addrFrame = sf.addrFrame;
    sfEx.addrStack = sf.addrStack;
    sfEx.stackFrameSize = sizeof(sfEx);
    CONTEXT ctxWalk2 = ctx;
    EXPECT_NE(DBG::InvokeStackWalkEx(
        kMachine, hProc, ::GetCurrentThread(), &sfEx, &ctxWalk2, nullptr,
        std::bit_cast<void*>(&DummyFuncTableAccess64),
        std::bit_cast<void*>(&DummyGetModBase64), nullptr, 0U).value_or(0), 0);

    CONTEXT ctxWalk3 = ctx;
    sfEx.addrPC.offset = sf.addrPC.offset;
    sfEx.addrFrame.offset = sf.addrFrame.offset;
    sfEx.addrStack.offset = sf.addrStack.offset;
    EXPECT_NE(DBG::InvokeStackWalk2(
        kMachine, hProc, ::GetCurrentThread(), &sfEx, &ctxWalk3, nullptr,
        std::bit_cast<void*>(&DummyFuncTableAccess64),
        std::bit_cast<void*>(&DummyGetModBase64), nullptr, nullptr, 0U).value_or(0), 0);

    // SearchTreeForFile / W + EnumDirTree / W on temp file
    Fix::ScopedTempFile tf(td, L"cbnt_find_me.txt", "hello");
    ASSERT_TRUE(tf.Valid());
    std::array<char, MAX_PATH> foundA{};
    EXPECT_NE(DBG::InvokeSearchTreeForFile(dirA.c_str(), "cbnt_find_me.txt", foundA.data()).value_or(0), 0);
    EXPECT_NE(std::strstr(foundA.data(), "cbnt_find_me.txt"), nullptr);

    std::array<wchar_t, MAX_PATH> foundW{};
    EXPECT_NE(DBG::InvokeSearchTreeForFileW(dirW.c_str(), L"cbnt_find_me.txt", foundW.data()).value_or(0), 0);
    EXPECT_NE(std::wcsstr(foundW.data(), L"cbnt_find_me.txt"), nullptr);

    std::uint32_t dtCntA = 0U;
    std::array<char, MAX_PATH> dtOutA{};
    EXPECT_NE(DBG::InvokeEnumDirTree(hProc, dirA.c_str(), "cbnt_find_me.txt", dtOutA.data(), std::bit_cast<void*>(&DirTreeCallbackA), &dtCntA).value_or(0), 0);
    EXPECT_GE(dtCntA, 1U);

    std::uint32_t dtCntW = 0U;
    std::array<wchar_t, MAX_PATH> dtOutW{};
    EXPECT_NE(DBG::InvokeEnumDirTreeW(hProc, dirW.c_str(), L"cbnt_find_me.txt", dtOutW.data(), std::bit_cast<void*>(&DirTreeCallbackW), &dtCntW).value_or(0), 0);
    EXPECT_GE(dtCntW, 1U);

    // FindExecutableImage / Ex / ExW on System32\ntdll.dll
    std::array<char, MAX_PATH> sysA{};
    const auto sysLenA = ::GetSystemDirectoryA(sysA.data(), MAX_PATH);
    ASSERT_GT(sysLenA, 0U);
    std::array<wchar_t, MAX_PATH> sysW{};
    const auto sysLenW = ::GetSystemDirectoryW(sysW.data(), MAX_PATH);
    ASSERT_GT(sysLenW, 0U);

    std::array<char, MAX_PATH> imgFoundA{};
    HANDLE hImg1 = DBG::InvokeFindExecutableImage("ntdll.dll", sysA.data(), imgFoundA.data()).value_or(nullptr);
    if (hImg1 != nullptr && hImg1 != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(hImg1);
    }
    HANDLE hImg2 = DBG::InvokeFindExecutableImageEx("ntdll.dll", sysA.data(), imgFoundA.data(), nullptr, nullptr).value_or(nullptr);
    if (hImg2 != nullptr && hImg2 != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(hImg2);
    }
    std::array<wchar_t, MAX_PATH> imgFoundW{};
    HANDLE hImg3 = DBG::InvokeFindExecutableImageExW(L"ntdll.dll", sysW.data(), imgFoundW.data(), nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(hImg3, nullptr);
    ASSERT_NE(hImg3, INVALID_HANDLE_VALUE);
    ::CloseHandle(hImg3);
    EXPECT_NE(std::wcsstr(imgFoundW.data(), L"ntdll.dll"), nullptr);

    // SymSrvGetFileIndexes / W + SymSrvGetFileIndexInfo / W + SymSrvIsStore / W
    std::array<char, MAX_PATH> selfA{};
    const auto selfLenA = ::GetModuleFileNameA(nullptr, selfA.data(), MAX_PATH);
    ASSERT_GT(selfLenA, 0U);
    std::array<wchar_t, MAX_PATH> selfW{};
    const auto selfLenW = ::GetModuleFileNameW(nullptr, selfW.data(), MAX_PATH);
    ASSERT_GT(selfLenW, 0U);
    GUID idxGuid{};
    std::uint32_t v1 = 0U;
    std::uint32_t v2 = 0U;
    const auto sfiA = DBG::InvokeSymSrvGetFileIndexes(selfA.data(), &idxGuid, &v1, &v2, 0U);
    EXPECT_TRUE(sfiA.has_value());
    if (sfiA && *sfiA != 0)
    {
        EXPECT_GT(v1, 0U);
    }
    const auto sfiW = DBG::InvokeSymSrvGetFileIndexesW(selfW.data(), &idxGuid, &v1, &v2, 0U);
    CbNt::Testing::ExpectBoolFlag(sfiW, "InvokeSymSrvGetFileIndexesW");

    LocalSymSrvIndexInfoA iiA{};
    iiA.sizeofstruct = sizeof(iiA);
    const auto iiResA = DBG::InvokeSymSrvGetFileIndexInfo(selfA.data(), &iiA, 0U);
    CbNt::Testing::ExpectBoolFlag(iiResA, "InvokeSymSrvGetFileIndexInfo");
    LocalSymSrvIndexInfoW iiW{};
    iiW.sizeofstruct = sizeof(iiW);
    const auto iiResW = DBG::InvokeSymSrvGetFileIndexInfoW(selfW.data(), &iiW, 0U);
    CbNt::Testing::ExpectBoolFlag(iiResW, "InvokeSymSrvGetFileIndexInfoW");

    std::array<char, 128> idxStrA{};
    const auto isResA = DBG::InvokeSymSrvGetFileIndexString(hProc, nullptr, selfA.data(), idxStrA.data(), idxStrA.size(), 0U);
    CbNt::Testing::ExpectBoolFlag(isResA, "InvokeSymSrvGetFileIndexString");
    std::array<wchar_t, 128> idxStrW{};
    const auto isResW = DBG::InvokeSymSrvGetFileIndexStringW(hProc, nullptr, selfW.data(), idxStrW.data(), idxStrW.size(), 0U);
    CbNt::Testing::ExpectBoolFlag(isResW, "InvokeSymSrvGetFileIndexStringW");

    CbNt::Testing::ExpectValEq(DBG::InvokeSymSrvIsStore(hProc, dirA.c_str()), 0ULL, "InvokeSymSrvIsStore");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSrvIsStoreW(hProc, dirW.c_str()), 0ULL, "InvokeSymSrvIsStoreW");

    // MiniDumpWriteDump -> map file -> MiniDumpReadDumpStream
    const std::wstring dmpPath = td.ChildPath(L"cbnt_mini.dmp");
    HANDLE hDmp = ::CreateFileW(dmpPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    ASSERT_NE(hDmp, INVALID_HANDLE_VALUE);
    const auto dmpOk = DBG::InvokeMiniDumpWriteDump(hProc, ::GetCurrentProcessId(), hDmp, 0U /*MiniDumpNormal*/, nullptr, nullptr, nullptr).value_or(0);
    ASSERT_NE(dmpOk, 0);

    LARGE_INTEGER dmpSz{};
    ASSERT_NE(::GetFileSizeEx(hDmp, &dmpSz), 0);
    ASSERT_GT(dmpSz.QuadPart, 32LL);
    Fix::ScopedFileMapping dmpMap(hDmp, static_cast<std::size_t>(dmpSz.QuadPart), PAGE_READONLY, FILE_MAP_READ);
    ASSERT_TRUE(dmpMap.Valid());
    const auto* dmpBytes = static_cast<const char*>(dmpMap.View());
    EXPECT_EQ(std::memcmp(dmpBytes, "MDMP", 4U), 0);

    void* pDir = nullptr;
    void* pStream = nullptr;
    std::uint32_t cbStream = 0U;
    EXPECT_NE(DBG::InvokeMiniDumpReadDumpStream(dmpMap.View(), 7U /*SystemInfoStream*/, &pDir, &pStream, &cbStream).value_or(0), 0);
    EXPECT_NE(pStream, nullptr);
    EXPECT_GT(cbStream, 0U);
    ::CloseHandle(hDmp);
    // Restore dbghelp process-global SymLoadError back to 0 for subsequent tests in --mode=all
    static_cast<void>(DBG::InvokeSetSymLoadError(0U));
}

// ============================================================================
// 3. CfgMgr32 Range-List Interval Algebra + All Read-Only PnP _Ex / A / W Queries
// ============================================================================
TEST(Func_CapCfgMgr32, RangeListAlgebraAndReadOnlyPnpQueries)
{
    constexpr std::uint32_t kCrSuccess = 0U;

    // A. Pure in-memory CM_*_Range_List interval algebra (12 exports)
    std::uintptr_t rl1 = 0U;
    std::uintptr_t rl2 = 0U;
    std::uintptr_t rlMerged = 0U;
    std::uintptr_t rlInter = 0U;
    std::uintptr_t rlInv = 0U;
    std::uintptr_t rlDup = 0U;
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rl1, 0U).value_or(1U), kCrSuccess);
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rl2, 0U).value_or(1U), kCrSuccess);
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rlMerged, 0U).value_or(1U), kCrSuccess);
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rlInter, 0U).value_or(1U), kCrSuccess);
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rlInv, 0U).value_or(1U), kCrSuccess);
    ASSERT_EQ(CM::InvokeCM_Create_Range_List(&rlDup, 0U).value_or(1U), kCrSuccess);

    EXPECT_EQ(CM::InvokeCM_Add_Range(0x1000ULL, 0x1FFFULL, rl1, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Add_Range(0x3000ULL, 0x3FFFULL, rl1, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Add_Range(0x1800ULL, 0x3500ULL, rl2, 0U).value_or(1U), kCrSuccess);

    // Occupied vs available tests
    EXPECT_NE(CM::InvokeCM_Test_Range_Available(0x1000ULL, 0x1FFFULL, rl1, 0U).value_or(0U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Test_Range_Available(0x2000ULL, 0x2FFFULL, rl1, 0U).value_or(1U), kCrSuccess);

    // CM_Find_Range finds free gap [0x2000, 0x2FFF] (ullAlignment is a bitmask of required zero low bits: ~0xFFFULL)
    std::uint64_t foundStart = 0ULL;
    EXPECT_EQ(CM::InvokeCM_Find_Range(&foundStart, 0x1000ULL, 0x1000U, ~0xFFFULL, 0x4000ULL, rl1, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(foundStart, 0x2000ULL);

    // CM_First_Range + CM_Next_Range
    std::uint64_t rStart = 0ULL;
    std::uint64_t rEnd = 0ULL;
    std::uintptr_t rElem = 0U;
    ASSERT_EQ(CM::InvokeCM_First_Range(rl1, &rStart, &rEnd, &rElem, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(rStart, 0x1000ULL);
    EXPECT_EQ(rEnd, 0x1FFFULL);
    ASSERT_EQ(CM::InvokeCM_Next_Range(&rElem, &rStart, &rEnd, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(rStart, 0x3000ULL);
    EXPECT_EQ(rEnd, 0x3FFFULL);

    // Dup / Merge / Intersect / Invert / Delete
    EXPECT_EQ(CM::InvokeCM_Dup_Range_List(rl1, rlDup, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Merge_Range_List(rl1, rl2, rlMerged, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Intersect_Range_List(rl1, rl2, rlInter, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Invert_Range_List(rl1, rlInv, 0x4FFFULL, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Delete_Range(0x1000ULL, 0x1FFFULL, rlDup, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Test_Range_Available(0x1000ULL, 0x1FFFULL, rlDup, 0U).value_or(1U), kCrSuccess);

    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rlDup, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rlInv, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rlInter, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rlMerged, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rl2, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Free_Range_List(rl1, 0U).value_or(1U), kCrSuccess);

    // B. Local machine connection & disconnect (A/W)
    void* hMachA = nullptr;
    EXPECT_EQ(CM::InvokeCM_Connect_MachineA(nullptr, &hMachA).value_or(1U), kCrSuccess);
    if (hMachA != nullptr)
    {
        EXPECT_EQ(CM::InvokeCM_Disconnect_Machine(hMachA).value_or(1U), kCrSuccess);
    }
    void* hMachW = nullptr;
    EXPECT_EQ(CM::InvokeCM_Connect_MachineW(nullptr, &hMachW).value_or(1U), kCrSuccess);
    if (hMachW != nullptr)
    {
        EXPECT_EQ(CM::InvokeCM_Disconnect_Machine(hMachW).value_or(1U), kCrSuccess);
    }

    // C. Read-only PnP root devnode tree & _Ex/A/W queries (zero mutation!)
    std::uint32_t rootDev = 0U;
    ASSERT_EQ(CM::InvokeCM_Locate_DevNode_ExA(&rootDev, nullptr, 0U, nullptr).value_or(1U), kCrSuccess);
    std::uint32_t childDev = 0U;
    ASSERT_EQ(CM::InvokeCM_Get_Child_Ex(&childDev, rootDev, 0U, nullptr).value_or(1U), kCrSuccess);
    std::uint32_t parentDev = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Parent_Ex(&parentDev, childDev, 0U, nullptr).value_or(1U), kCrSuccess);
    EXPECT_EQ(parentDev, rootDev);
    std::uint32_t sibDev = 0U;
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Sibling_Ex(&sibDev, childDev, 0U, nullptr), 0ULL, "InvokeCM_Get_Sibling_Ex");
    std::uint32_t depth = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Depth_Ex(&depth, childDev, 0U, nullptr).value_or(1U), kCrSuccess);
    EXPECT_EQ(depth, 1U);

    std::uint32_t idSz = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_Size_Ex(&idSz, childDev, 0U, nullptr).value_or(1U), kCrSuccess);
    EXPECT_GT(idSz, 0U);
    std::array<char, 260> devIdA{};
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_ExA(childDev, devIdA.data(), 260U, 0U, nullptr).value_or(1U), kCrSuccess);
    EXPECT_GT(std::strlen(devIdA.data()), 0U);

    std::uint32_t listSzA = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_List_Size_ExA(&listSzA, nullptr, 0U, nullptr).value_or(1U), kCrSuccess);
    ASSERT_GT(listSzA, 0U);
    std::vector<char> listA(listSzA + 2U, '\0');
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_List_ExA(nullptr, listA.data(), listSzA, 0U, nullptr).value_or(1U), kCrSuccess);

    std::uint32_t listSzW = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_List_Size_ExW(&listSzW, nullptr, 0U, nullptr).value_or(1U), kCrSuccess);
    ASSERT_GT(listSzW, 0U);
    std::vector<wchar_t> listW(listSzW + 2U, L'\0');
    EXPECT_EQ(CM::InvokeCM_Get_Device_ID_List_ExW(nullptr, listW.data(), listSzW, 0U, nullptr).value_or(1U), kCrSuccess);

    std::uint32_t devSt = 0U;
    std::uint32_t devProb = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_DevNode_Status_Ex(&devSt, &devProb, childDev, 0U, nullptr).value_or(1U), kCrSuccess);

    std::uint32_t regType = 0U;
    std::uint32_t propLen = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_Property_ExA(childDev, 1U /*CM_DRP_DEVICEDESC*/, &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_DevNode_Registry_Property_ExA");
    propLen = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_Property_ExW(childDev, 1U, &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_DevNode_Registry_Property_ExW");

    std::uint32_t pkCnt = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Property_Keys_Ex(childDev, nullptr, &pkCnt, 0U, nullptr), "InvokeCM_Get_DevNode_Property_Keys_Ex");
    if (pkCnt > 0U)
    {
        std::vector<LocalDevPropKey> keys(pkCnt);
        if (CM::InvokeCM_Get_DevNode_Property_Keys_Ex(childDev, keys.data(), &pkCnt, 0U, nullptr).value_or(1U) == kCrSuccess)
        {
            std::uint32_t pt = 0U;
            std::uint32_t ps = 0U;
            CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Property_ExW(childDev, &keys[0], &pt, nullptr, &ps, 0U, nullptr), "InvokeCM_Get_DevNode_Property_ExW");
        }
    }
    propLen = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyA(childDev, "CBNT_NONE", &regType, nullptr, &propLen, 0U), "InvokeCM_Get_DevNode_Custom_PropertyA");
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyW(childDev, L"CBNT_NONE", &regType, nullptr, &propLen, 0U), "InvokeCM_Get_DevNode_Custom_PropertyW");
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExA(childDev, "CBNT_NONE", &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_DevNode_Custom_Property_ExA");
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExW(childDev, L"CBNT_NONE", &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_DevNode_Custom_Property_ExW");

    // Enumerators, Classes, Keys (KEY_READ only!)
    std::array<char, 128> enumA{};
    std::uint32_t enumLenA = 128U;
    EXPECT_EQ(CM::InvokeCM_Enumerate_EnumeratorsA(0U, enumA.data(), &enumLenA, 0U).value_or(1U), kCrSuccess);
    enumLenA = 128U;
    EXPECT_EQ(CM::InvokeCM_Enumerate_Enumerators_ExA(0U, enumA.data(), &enumLenA, 0U, nullptr).value_or(1U), kCrSuccess);
    std::array<wchar_t, 128> enumW{};
    std::uint32_t enumLenW = 128U;
    EXPECT_EQ(CM::InvokeCM_Enumerate_EnumeratorsW(0U, enumW.data(), &enumLenW, 0U).value_or(1U), kCrSuccess);
    enumLenW = 128U;
    EXPECT_EQ(CM::InvokeCM_Enumerate_Enumerators_ExW(0U, enumW.data(), &enumLenW, 0U, nullptr).value_or(1U), kCrSuccess);

    GUID clsGuid{};
    ASSERT_EQ(CM::InvokeCM_Enumerate_Classes_Ex(0U, &clsGuid, 0U, nullptr).value_or(1U), kCrSuccess);
    std::array<char, 128> clsNameA{};
    std::uint32_t clsLenA = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Name_ExA(&clsGuid, clsNameA.data(), &clsLenA, 0U, nullptr).value_or(1U), kCrSuccess);
    std::array<wchar_t, 128> clsNameW{};
    std::uint32_t clsLenW = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Name_ExW(&clsGuid, clsNameW.data(), &clsLenW, 0U, nullptr).value_or(1U), kCrSuccess);

    clsLenA = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Key_NameA(&clsGuid, clsNameA.data(), &clsLenA, 0U).value_or(1U), kCrSuccess);
    clsLenA = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Key_Name_ExA(&clsGuid, clsNameA.data(), &clsLenA, 0U, nullptr).value_or(1U), kCrSuccess);
    clsLenW = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Key_NameW(&clsGuid, clsNameW.data(), &clsLenW, 0U).value_or(1U), kCrSuccess);
    clsLenW = 128U;
    EXPECT_EQ(CM::InvokeCM_Get_Class_Key_Name_ExW(&clsGuid, clsNameW.data(), &clsLenW, 0U, nullptr).value_or(1U), kCrSuccess);

    std::uint32_t cpkCnt = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Class_Property_Keys_Ex(&clsGuid, nullptr, &cpkCnt, 0U, nullptr), "InvokeCM_Get_Class_Property_Keys_Ex");
    if (cpkCnt > 0U)
    {
        std::vector<LocalDevPropKey> ckeys(cpkCnt);
        if (CM::InvokeCM_Get_Class_Property_Keys_Ex(&clsGuid, ckeys.data(), &cpkCnt, 0U, nullptr).value_or(1U) == kCrSuccess)
        {
            std::uint32_t pt = 0U;
            std::uint32_t ps = 0U;
            CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Class_PropertyW(&clsGuid, &ckeys[0], &pt, nullptr, &ps, 0U), "InvokeCM_Get_Class_PropertyW");
            ps = 0U;
            CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Class_Property_ExW(&clsGuid, &ckeys[0], &pt, nullptr, &ps, 0U, nullptr), "InvokeCM_Get_Class_Property_ExW");
        }
    }
    propLen = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyA(&clsGuid, 1U, &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_Class_Registry_PropertyA");
    propLen = 0U;
    CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyW(&clsGuid, 1U, &regType, nullptr, &propLen, 0U, nullptr), "InvokeCM_Get_Class_Registry_PropertyW");

    HKEY hkCls = nullptr;
    if (CM::InvokeCM_Open_Class_KeyA(&clsGuid, nullptr, KEY_READ, 1U /*RegDisposition_OpenExisting*/, &hkCls, 0U).value_or(1U) == kCrSuccess && hkCls != nullptr)
    {
        ::RegCloseKey(hkCls);
    }
    hkCls = nullptr;
    if (CM::InvokeCM_Open_Class_KeyW(&clsGuid, nullptr, KEY_READ, 1U, &hkCls, 0U).value_or(1U) == kCrSuccess && hkCls != nullptr)
    {
        ::RegCloseKey(hkCls);
    }
    hkCls = nullptr;
    if (CM::InvokeCM_Open_Class_Key_ExA(&clsGuid, nullptr, KEY_READ, 1U, &hkCls, 0U, nullptr).value_or(1U) == kCrSuccess && hkCls != nullptr)
    {
        ::RegCloseKey(hkCls);
    }
    hkCls = nullptr;
    if (CM::InvokeCM_Open_Class_Key_ExW(&clsGuid, nullptr, KEY_READ, 1U, &hkCls, 0U, nullptr).value_or(1U) == kCrSuccess && hkCls != nullptr)
    {
        ::RegCloseKey(hkCls);
    }
    HKEY hkDev = nullptr;
    if (CM::InvokeCM_Open_DevNode_Key(childDev, KEY_READ, 0U, 1U, &hkDev, 1U /*CM_REGISTRY_HARDWARE*/).value_or(1U) == kCrSuccess && hkDev != nullptr)
    {
        ::RegCloseKey(hkDev);
    }
    hkDev = nullptr;
    if (CM::InvokeCM_Open_DevNode_Key_Ex(childDev, KEY_READ, 0U, 1U, &hkDev, 1U, nullptr).value_or(1U) == kCrSuccess && hkDev != nullptr)
    {
        ::RegCloseKey(hkDev);
    }

    // Device interfaces (GUID_DEVINTERFACE_VOLUME = {53F5630D-B6BF-11D0-94F2-00A0C91EFB8B})
    GUID volIfGuid = { 0x53F5630DU, 0xB6BFU, 0x11D0U, { 0x94U, 0xF2U, 0x00U, 0xA0U, 0xC9U, 0x1EU, 0xFBU, 0x8BU } };
    std::uint32_t ifLenA = 0U;
    if (CM::InvokeCM_Get_Device_Interface_List_Size_ExA(&ifLenA, &volIfGuid, nullptr, 0U, nullptr).value_or(1U) == kCrSuccess && ifLenA > 1U)
    {
        std::vector<char> ifBufA(ifLenA + 2U, '\0');
        EXPECT_EQ(CM::InvokeCM_Get_Device_Interface_ListA(&volIfGuid, nullptr, ifBufA.data(), ifLenA, 0U).value_or(1U), kCrSuccess);
        EXPECT_EQ(CM::InvokeCM_Get_Device_Interface_List_ExA(&volIfGuid, nullptr, ifBufA.data(), ifLenA, 0U, nullptr).value_or(1U), kCrSuccess);
        HKEY hkIf = nullptr;
        if (CM::InvokeCM_Open_Device_Interface_KeyA(ifBufA.data(), KEY_READ, 1U, &hkIf, 0U).value_or(1U) == kCrSuccess && hkIf != nullptr)
        {
            ::RegCloseKey(hkIf);
        }
        hkIf = nullptr;
        if (CM::InvokeCM_Open_Device_Interface_Key_ExA(ifBufA.data(), KEY_READ, 1U, &hkIf, 0U, nullptr).value_or(1U) == kCrSuccess && hkIf != nullptr)
        {
            ::RegCloseKey(hkIf);
        }
        std::array<char, 260> aliasA{};
        std::uint32_t aliasLenA = 260U;
        CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Device_Interface_AliasA(ifBufA.data(), &volIfGuid, aliasA.data(), &aliasLenA, 0U), 0ULL, "InvokeCM_Get_Device_Interface_AliasA");
        CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Device_Interface_Alias_ExA(ifBufA.data(), &volIfGuid, aliasA.data(), &aliasLenA, 0U, nullptr), 0ULL, "InvokeCM_Get_Device_Interface_Alias_ExA");
    }
    std::uint32_t ifLenW = 0U;
    if (CM::InvokeCM_Get_Device_Interface_List_Size_ExW(&ifLenW, &volIfGuid, nullptr, 0U, nullptr).value_or(1U) == kCrSuccess && ifLenW > 1U)
    {
        std::vector<wchar_t> ifBufW(ifLenW + 2U, L'\0');
        EXPECT_EQ(CM::InvokeCM_Get_Device_Interface_List_ExW(&volIfGuid, nullptr, ifBufW.data(), ifLenW, 0U, nullptr).value_or(1U), kCrSuccess);
        std::uint32_t ipkCnt = 0U;
        CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Property_KeysW(ifBufW.data(), nullptr, &ipkCnt, 0U), "InvokeCM_Get_Device_Interface_Property_KeysW");
        CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Property_Keys_ExW(ifBufW.data(), nullptr, &ipkCnt, 0U, nullptr), "InvokeCM_Get_Device_Interface_Property_Keys_ExW");
        if (ipkCnt > 0U)
        {
            std::vector<LocalDevPropKey> ikeys(ipkCnt);
            if (CM::InvokeCM_Get_Device_Interface_Property_KeysW(ifBufW.data(), ikeys.data(), &ipkCnt, 0U).value_or(1U) == kCrSuccess)
            {
                std::uint32_t pt = 0U;
                std::uint32_t ps = 0U;
                CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_PropertyW(ifBufW.data(), &ikeys[0], &pt, nullptr, &ps, 0U), "InvokeCM_Get_Device_Interface_PropertyW");
                ps = 0U;
                CbNt::Testing::ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Property_ExW(ifBufW.data(), &ikeys[0], &pt, nullptr, &ps, 0U, nullptr), "InvokeCM_Get_Device_Interface_Property_ExW");
            }
        }
        HKEY hkIfW = nullptr;
        if (CM::InvokeCM_Open_Device_Interface_KeyW(ifBufW.data(), KEY_READ, 1U, &hkIfW, 0U).value_or(1U) == kCrSuccess && hkIfW != nullptr)
        {
            ::RegCloseKey(hkIfW);
        }
        hkIfW = nullptr;
        if (CM::InvokeCM_Open_Device_Interface_Key_ExW(ifBufW.data(), KEY_READ, 1U, &hkIfW, 0U, nullptr).value_or(1U) == kCrSuccess && hkIfW != nullptr)
        {
            ::RegCloseKey(hkIfW);
        }
        std::array<wchar_t, 260> aliasW{};
        std::uint32_t aliasLenW = 260U;
        CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Device_Interface_AliasW(ifBufW.data(), &volIfGuid, aliasW.data(), &aliasLenW, 0U), 0ULL, "InvokeCM_Get_Device_Interface_AliasW");
        CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Device_Interface_Alias_ExW(ifBufW.data(), &volIfGuid, aliasW.data(), &aliasLenW, 0U, nullptr), 0ULL, "InvokeCM_Get_Device_Interface_Alias_ExW");
    }

    // Global state, HW profile, dock station, version, LogConf/ResDes, PnP notification, CMP queries
    std::uint32_t gState = 0U;
    EXPECT_EQ(CM::InvokeCM_Get_Global_State(&gState, 0U).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Get_Global_State_Ex(&gState, 0U, nullptr).value_or(1U), kCrSuccess);
    std::int32_t dockPresent = 0;
    EXPECT_EQ(CM::InvokeCM_Is_Dock_Station_Present(&dockPresent).value_or(1U), kCrSuccess);
    EXPECT_EQ(CM::InvokeCM_Is_Dock_Station_Present_Ex(&dockPresent, nullptr).value_or(1U), kCrSuccess);
    EXPECT_NE(CM::InvokeCM_Is_Version_Available_Ex(0x0400U, nullptr).value_or(0), 0);

    std::uint32_t hwFlags = 0U;
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_HW_Prof_FlagsA(devIdA.data(), 0U, &hwFlags, 0U), 0ULL, "InvokeCM_Get_HW_Prof_FlagsA");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_HW_Prof_Flags_ExA(devIdA.data(), 0U, &hwFlags, 0U, nullptr), 0ULL, "InvokeCM_Get_HW_Prof_Flags_ExA");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_HW_Prof_FlagsW(listW.data(), 0U, &hwFlags, 0U), 0ULL, "InvokeCM_Get_HW_Prof_FlagsW");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_HW_Prof_Flags_ExW(listW.data(), 0U, &hwFlags, 0U, nullptr), 0ULL, "InvokeCM_Get_HW_Prof_Flags_ExW");

    std::array<std::uint8_t, 256> hwProfBuf{};
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Hardware_Profile_InfoA(0U, hwProfBuf.data(), 0U), 0ULL, "InvokeCM_Get_Hardware_Profile_InfoA");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Hardware_Profile_InfoW(0U, hwProfBuf.data(), 0U), 0ULL, "InvokeCM_Get_Hardware_Profile_InfoW");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Hardware_Profile_Info_ExA(0U, hwProfBuf.data(), 0U, nullptr), 0ULL, "InvokeCM_Get_Hardware_Profile_Info_ExA");
    CbNt::Testing::ExpectValEq(CM::InvokeCM_Get_Hardware_Profile_Info_ExW(0U, hwProfBuf.data(), 0U, nullptr), 0ULL, "InvokeCM_Get_Hardware_Profile_Info_ExW");

    LOG_CONF hLogConf = 0U;
    if (CM::InvokeCM_Get_First_Log_Conf(&hLogConf, childDev, 2U /*ALLOC_LOG_CONF*/).value_or(1U) == kCrSuccess && hLogConf != 0U)
    {
        std::uint32_t prio = 0U;
        { const auto cr = CM::InvokeCM_Get_Log_Conf_Priority(hLogConf, &prio, 0U); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Log_Conf_Priority"; EXPECT_LE(*cr, 0x40U); }
        { const auto cr = CM::InvokeCM_Get_Log_Conf_Priority_Ex(hLogConf, &prio, 0U, nullptr); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Log_Conf_Priority_Ex"; EXPECT_LE(*cr, 0x40U); }
        LOG_CONF hNextLc = 0U;
        if (CM::InvokeCM_Get_Next_Log_Conf(&hNextLc, hLogConf, 0U).value_or(1U) == kCrSuccess && hNextLc != 0U)
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(CM::InvokeCM_Free_Log_Conf_Handle(hNextLc), "InvokeCM_Free_Log_Conf_Handle");
        }
        std::uintptr_t hRd = 0U;
        std::uint32_t resId = 0U;
        if (CM::InvokeCM_Get_Next_Res_Des(&hRd, hLogConf, 0U /*ResType_All*/, &resId, 0U).value_or(1U) == kCrSuccess && hRd != 0U)
        {
            std::uint32_t rdSz = 0U;
            { const auto cr = CM::InvokeCM_Get_Res_Des_Data_Size(&rdSz, hRd, 0U); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Res_Des_Data_Size"; EXPECT_LE(*cr, 0x40U); }
            { const auto cr = CM::InvokeCM_Get_Res_Des_Data_Size_Ex(&rdSz, hRd, 0U, nullptr); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Res_Des_Data_Size_Ex"; EXPECT_LE(*cr, 0x40U); }
            if (rdSz > 0U && rdSz <= 4096U)
            {
                std::vector<std::uint8_t> rdBuf(rdSz);
                { const auto cr = CM::InvokeCM_Get_Res_Des_Data(hRd, rdBuf.data(), rdSz, 0U); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Res_Des_Data"; EXPECT_LE(*cr, 0x40U); }
                { const auto cr = CM::InvokeCM_Get_Res_Des_Data_Ex(hRd, rdBuf.data(), rdSz, 0U, nullptr); ASSERT_TRUE(cr.has_value()) << "InvokeCM_Get_Res_Des_Data_Ex"; EXPECT_LE(*cr, 0x40U); }
            }
            CbNt::Testing::ExpectStatusZeroOrNeg(CM::InvokeCM_Free_Res_Des_Handle(hRd), "InvokeCM_Free_Res_Des_Handle");
        }
        CbNt::Testing::ExpectStatusZeroOrNeg(CM::InvokeCM_Free_Log_Conf_Handle(hLogConf), "InvokeCM_Free_Log_Conf_Handle");
    }
    hLogConf = 0U;
    if (CM::InvokeCM_Get_First_Log_Conf_Ex(&hLogConf, childDev, 2U, nullptr).value_or(1U) == kCrSuccess && hLogConf != 0U)
    {
        LOG_CONF hNextLc = 0U;
        if (CM::InvokeCM_Get_Next_Log_Conf_Ex(&hNextLc, hLogConf, 0U, nullptr).value_or(1U) == kCrSuccess && hNextLc != 0U)
        {
            CbNt::Testing::ExpectStatusZeroOrNeg(CM::InvokeCM_Free_Log_Conf_Handle(hNextLc), "InvokeCM_Free_Log_Conf_Handle");
        }
        CbNt::Testing::ExpectStatusZeroOrNeg(CM::InvokeCM_Free_Log_Conf_Handle(hLogConf), "InvokeCM_Free_Log_Conf_Handle");
    }

    // CM_Register_Notification + CM_Unregister_Notification
    LocalCmNotifyFilter nflt{};
    nflt.cbSize = sizeof(nflt);
    nflt.flags = 0x00000001U /*CM_NOTIFY_FILTER_FLAG_ALL_INTERFACE_CLASSES*/;
    nflt.filterType = 0U /*CM_NOTIFY_FILTER_TYPE_DEVICEINTERFACE*/;
    void* hNotif = nullptr;
    ASSERT_EQ(CM::InvokeCM_Register_Notification(&nflt, nullptr, std::bit_cast<void*>(&DummyCmNotifyCallback), &hNotif).value_or(1U), kCrSuccess);
    ASSERT_NE(hNotif, nullptr);
    EXPECT_EQ(CM::InvokeCM_Unregister_Notification(hNotif).value_or(1U), kCrSuccess);

    // CMP_* read-only queries
    CbNt::Testing::ExpectValEq(CM::InvokeCMP_WaitNoPendingInstallEvents(0U), 0ULL, "InvokeCMP_WaitNoPendingInstallEvents");
    std::uint32_t cmpSz = 0U;
    if (CM::InvokeCMP_Get_Device_ID_List_Size(&cmpSz, nullptr, 0).value_or(1U) == kCrSuccess && cmpSz > 0U)
    {
        std::vector<wchar_t> cmpBuf(cmpSz + 2U, L'\0');
        EXPECT_EQ(CM::InvokeCMP_Get_Device_ID_List(nullptr, cmpBuf.data(), cmpSz, 0).value_or(1U), kCrSuccess);
    }
    std::uint32_t blkLen = 0U;
    CbNt::Testing::ExpectValNe(CM::InvokeCMP_GetBlockedDriverInfo(nullptr, &blkLen, 0U, nullptr), 0ULL, "InvokeCMP_GetBlockedDriverInfo");
    std::uint32_t srvFlags = 0U;
    CbNt::Testing::ExpectValEq(CM::InvokeCMP_GetServerSideDeviceInstallFlags(&srvFlags, 0, 0U), 0ULL, "InvokeCMP_GetServerSideDeviceInstallFlags");
}

// ============================================================================
// 4. CfgMgr32 DevQuery Read-Only APIs (Sync + Async Queries & Property Lookup)
// ============================================================================
TEST(Func_CapCfgMgr32, DevQueryReadOnlySyncAndAsyncApis)
{
    constexpr std::uint32_t kDevObjectTypeDevice = 3U;
    constexpr std::uint32_t kDevQueryFlagNone = 0U;

    // DEVPKEY_Device_FriendlyName = {A45C254E-DF1C-4EFD-8020-67D146A850E0}, pid=14
    // DEVPKEY_Device_InstanceId   = {78C34FC8-104A-4ACA-9EA4-524D52996E57}, pid=256
    LocalDevPropCompKey reqKey{};
    reqKey.key.fmtid = { 0x78C34FC8U, 0x104AU, 0x4ACAU, { 0x9EU, 0xA4U, 0x52U, 0x4DU, 0x52U, 0x99U, 0x6EU, 0x57U } };
    reqKey.key.pid = 256U;
    reqKey.store = 1U; // DEVPROP_STORE_SYSTEM

    // A. DevGetObjects + DevFreeObjects
    std::uint32_t objCnt = 0U;
    void* pObjs = nullptr;
    ASSERT_GE(CM::InvokeDevGetObjects(kDevObjectTypeDevice, kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, &objCnt, &pObjs).value_or(-1), 0);
    ASSERT_GT(objCnt, 0U);
    ASSERT_NE(pObjs, nullptr);
    const auto* objs = static_cast<const LocalDevObject*>(pObjs);
    ASSERT_NE(objs[0].pszObjectId, nullptr);
    const std::wstring firstDevId(objs[0].pszObjectId);

    // DevFindProperty on first returned object
    if (objs[0].cPropertyCount > 0U && objs[0].pProperties != nullptr)
    {
        const void* fp = CM::InvokeDevFindProperty(&reqKey.key, 1U, nullptr, objs[0].cPropertyCount, objs[0].pProperties).value_or(nullptr);
        EXPECT_NE(fp, nullptr);
    }
    EXPECT_TRUE(CM::InvokeDevFreeObjects(objCnt, pObjs).has_value());

    // B. DevGetObjectsEx + DevFreeObjects
    std::uint32_t objCntEx = 0U;
    void* pObjsEx = nullptr;
    ASSERT_GE(CM::InvokeDevGetObjectsEx(kDevObjectTypeDevice, kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, 0U, nullptr, &objCntEx, &pObjsEx).value_or(-1), 0);
    EXPECT_GT(objCntEx, 0U);
    if (pObjsEx != nullptr)
    {
        EXPECT_TRUE(CM::InvokeDevFreeObjects(objCntEx, pObjsEx).has_value());
    }

    // C. DevGetObjectProperties + DevGetObjectPropertiesEx + DevFreeObjectProperties
    std::uint32_t propCnt = 0U;
    void* pProps = nullptr;
    ASSERT_GE(CM::InvokeDevGetObjectProperties(kDevObjectTypeDevice, firstDevId.c_str(), kDevQueryFlagNone, 1U, &reqKey, &propCnt, &pProps).value_or(-1), 0);
    EXPECT_GE(propCnt, 1U);
    if (pProps != nullptr)
    {
        EXPECT_TRUE(CM::InvokeDevFreeObjectProperties(propCnt, pProps).has_value());
    }
    propCnt = 0U;
    pProps = nullptr;
    ASSERT_GE(CM::InvokeDevGetObjectPropertiesEx(kDevObjectTypeDevice, firstDevId.c_str(), kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, &propCnt, &pProps).value_or(-1), 0);
    EXPECT_GE(propCnt, 1U);
    if (pProps != nullptr)
    {
        EXPECT_TRUE(CM::InvokeDevFreeObjectProperties(propCnt, pProps).has_value());
    }

    // D. Async DevCreateObjectQuery / Ex / FromId / FromIdEx / FromIds / FromIdsEx + DevCloseObjectQuery
    std::wstring multiId = firstDevId;
    multiId.push_back(L'\0');
    multiId.push_back(L'\0');

    auto runAsyncQuery = [](auto startFn)
    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        const auto hr = startFn(&st, &hQ);
        EXPECT_GE(hr, 0);
        if (hr >= 0 && hQ != nullptr)
        {
            EXPECT_EQ(::WaitForSingleObject(st.hDone, 5000U), WAIT_OBJECT_0);
            EXPECT_GT(st.addCount.load(), 0U);
            EXPECT_TRUE(CM::InvokeDevCloseObjectQuery(hQ).has_value());
        }
        ::CloseHandle(st.hDone);
    };

    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQuery(kDevObjectTypeDevice, kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQuery");
        return r.value_or(-1);
    });
    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQueryEx(kDevObjectTypeDevice, kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQueryEx");
        return r.value_or(-1);
    });
    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQueryFromId(kDevObjectTypeDevice, firstDevId.c_str(), kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQueryFromId");
        return r.value_or(-1);
    });
    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQueryFromIdEx(kDevObjectTypeDevice, firstDevId.c_str(), kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQueryFromIdEx");
        return r.value_or(-1);
    });
    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQueryFromIds(kDevObjectTypeDevice, multiId.c_str(), kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQueryFromIds");
        return r.value_or(-1);
    });
    runAsyncQuery([&](DevQuerySyncState* st, void** phQ) {
        const auto r = CM::InvokeDevCreateObjectQueryFromIdsEx(kDevObjectTypeDevice, multiId.c_str(), kDevQueryFlagNone, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQueryCallback), st, phQ);
        CbNt::Testing::ExpectHrOk(r, "DevCreateObjectQueryFromIdsEx");
        return r.value_or(-1);
    });
}
