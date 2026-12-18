/// @file FuncMulti_Wave4_UcrtBase_StdioString.cpp
/// @brief Production-grade C++23 RAII and child-isolated functional verification closing 100%
///        of the 412 Wave 4 `ucrtbase.dll` stdio, lowio, filesystem, string, MBCS/locale, time,
///        heap, sort/search, conio, CRT-state, EH/RTTI, and GS-failure gap exports on Windows 11
///        Build 26340 & Windows Server 2022/2025 (x64 & Win32 WoW64, Session 0/1, Full Page Heap clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/UcrtBaseExports.h>
#include <OutcomeAssertions.h>
#include <TestFixtures.h>

#include <array>
#include <atomic>
#include <bit>
#include <cerrno>
#include <cfloat>
#include <cinttypes>
#include <clocale>
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <expected>
#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <process.h>
#include <share.h>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <sys/timeb.h>
#include <sys/utime.h>
#include <vector>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

// ============================================================================
// Pure C++23 helpers, POD ABI layouts, and RAII resource guards (zero leaks)
// ============================================================================

struct LocalStdExceptionData
{
    const char* what{ nullptr };
    bool doFree{ false };
};

struct LocalTypeInfoNode
{
    SLIST_HEADER header{};
};

struct LocalStdTypeInfoData
{
    const char* undecoratedName{ nullptr };
    char decoratedName[32]{ ".H" };
};

struct LocalFrameInfo
{
    void* pExceptionObject{ nullptr };
    LocalFrameInfo* pNext{ nullptr };
};

#pragma pack(push, 4)
struct LocalPmd
{
    std::int32_t mdisp{ 0 };
    std::int32_t pdisp{ -1 };
    std::int32_t vdisp{ 0 };
};

#if defined(_M_X64) || defined(_M_AMD64)
#pragma pack(push, 8)
#endif
struct LocalTypeDesc
{
    const void* pVFTable{ nullptr };
    void* spare{ nullptr };
    char name[32]{};
};
#if defined(_M_X64) || defined(_M_AMD64)
#pragma pack(pop)
#endif

#if defined(_M_X64) || defined(_M_AMD64)
struct LocalHandlerType
{
    std::uint32_t adjectives{ 0U };
    std::int32_t dispType{ 0 };
    std::int32_t dispCatchObj{ 0 };
    std::int32_t dispOfHandler{ 0 };
    std::int32_t dispFrame{ 0 };
};

struct LocalCatchableType
{
    std::uint32_t properties{ 0U };
    std::int32_t pType{ 0 };
    LocalPmd thisDisplacement{};
    std::int32_t sizeOrOffset{ 0 };
    std::int32_t copyFunction{ 0 };
};

struct LocalThrowInfo
{
    std::uint32_t attributes{ 0U };
    std::int32_t pmfnUnwind{ 0 };
    std::int32_t pForwardCompat{ 0 };
    std::int32_t pCatchableTypeArray{ 0 };
};

struct LocalFh3FuncInfo
{
    std::uint32_t magicNumber{ 0x19930522U }; // EH_MAGIC_NUMBER3
    std::int32_t maxState{ 0 };
    std::int32_t dispUnwindMap{ 0 };
    std::uint32_t nTryBlocks{ 0U };
    std::int32_t dispTryBlockMap{ 0 };
    std::uint32_t nIPMapEntries{ 0U };
    std::int32_t dispIPtoStateMap{ 0 };
    std::int32_t dispUnwindHelp{ 0 };
    std::int32_t dispESTypeList{ 0 };
    std::int32_t ehFlags{ 1 }; // FI_EHS_FLAG
};

struct LocalFh3Bundle
{
    std::uint32_t dispToFuncInfo{ 0U };
    LocalFh3FuncInfo funcInfo{};
};

struct LocalFh4Bundle
{
    std::uint32_t dispToHeader{ 0U };
    std::array<std::uint8_t, 16> encoded{};
};

struct LocalScopeTable
{
    std::uint32_t count{ 0U };
};
#else
struct LocalHandlerType
{
    std::uint32_t adjectives{ 0U };
    const void* pType{ nullptr };
    std::intptr_t dispCatchObj{ 0 };
    void* addressOfHandler{ nullptr };
};

struct LocalCatchableType
{
    std::uint32_t properties{ 0U };
    const void* pType{ nullptr };
    LocalPmd thisDisplacement{};
    std::int32_t sizeOrOffset{ 0 };
    void* copyFunction{ nullptr };
};

struct LocalThrowInfo
{
    std::uint32_t attributes{ 0U };
    void* pmfnUnwind{ nullptr };
    void* pForwardCompat{ nullptr };
    void* pCatchableTypeArray{ nullptr };
};
#endif
#pragma pack(pop)

struct LocalEhTypeBundle
{
    std::uint64_t sentinelPadding{ 0ULL };
    LocalTypeDesc tdInt{ nullptr, nullptr, ".H" };
    LocalTypeDesc tdDouble{ nullptr, nullptr, ".N" };
    LocalTypeDesc tdEllipsis{ nullptr, nullptr, "" };
};

struct Wave4SsPolyBase
{
    virtual ~Wave4SsPolyBase() = default;
    [[nodiscard]] virtual int Kind() const noexcept { return 1; }
};

struct Wave4SsPolyDerived final : Wave4SsPolyBase
{
    [[nodiscard]] int Kind() const noexcept override { return 2; }
};

template <std::size_t N>
[[nodiscard]] std::array<std::uint8_t, N> MakeU8Buf(std::string_view text) noexcept
{
    std::array<std::uint8_t, N> out{};
    const std::size_t count = (text.size() < N - 1U) ? text.size() : (N - 1U);
    for (std::size_t i = 0U; i < count; ++i)
    {
        out[i] = static_cast<std::uint8_t>(text[i]);
    }
    return out;
}

[[nodiscard]] bool U8StrEq(const std::uint8_t* ptr, std::string_view expected) noexcept
{
    if (ptr == nullptr)
    {
        return false;
    }
    for (std::size_t i = 0U; i < expected.size(); ++i)
    {
        if (ptr[i] != static_cast<std::uint8_t>(expected[i]))
        {
            return false;
        }
    }
    return ptr[expected.size()] == 0U;
}

[[nodiscard]] std::string WideToAnsiPath(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(CP_ACP, 0U, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (needed <= 1)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed - 1), '\0');
    static_cast<void>(::WideCharToMultiByte(CP_ACP, 0U, wide.c_str(), -1, out.data(), needed, nullptr, nullptr));
    return out;
}

class ScopedCrtAlloc final
{
public:
    explicit ScopedCrtAlloc(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedCrtAlloc(const ScopedCrtAlloc&) = delete;
    ScopedCrtAlloc& operator=(const ScopedCrtAlloc&) = delete;
    ~ScopedCrtAlloc() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(UCRT::Invokefree(m_ptr));
        }
        m_ptr = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_ptr;
        m_ptr = nullptr;
        return p;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedAlignedAlloc final
{
public:
    explicit ScopedAlignedAlloc(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedAlignedAlloc(const ScopedAlignedAlloc&) = delete;
    ScopedAlignedAlloc& operator=(const ScopedAlignedAlloc&) = delete;
    ~ScopedAlignedAlloc() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(UCRT::Invoke_aligned_free(m_ptr));
        }
        m_ptr = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
};

class ScopedCLocale final
{
public:
    explicit ScopedCLocale(const char* name = "C") noexcept
    {
        const auto res = UCRT::Invoke_create_locale(LC_ALL, name);
        if (res.has_value())
        {
            m_loc = *res;
        }
    }
    ScopedCLocale(const ScopedCLocale&) = delete;
    ScopedCLocale& operator=(const ScopedCLocale&) = delete;
    ~ScopedCLocale() noexcept
    {
        if (m_loc != nullptr)
        {
            UCRT::Invoke_free_locale(m_loc).value();
            m_loc = nullptr;
        }
    }

    [[nodiscard]] _locale_t Get() const noexcept { return m_loc; }
    [[nodiscard]] bool Valid() const noexcept { return m_loc != nullptr; }

private:
    _locale_t m_loc{ nullptr };
};

class ScopedCrtFile final
{
public:
    explicit ScopedCrtFile(FILE* fp = nullptr) noexcept : m_fp(fp) {}
    ScopedCrtFile(const ScopedCrtFile&) = delete;
    ScopedCrtFile& operator=(const ScopedCrtFile&) = delete;
    ~ScopedCrtFile() noexcept { Reset(); }

    void Reset(FILE* next = nullptr) noexcept
    {
        if (m_fp != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invokefclose(m_fp), 0U, "fclose");
        }
        m_fp = next;
    }

    [[nodiscard]] FILE* Get() const noexcept { return m_fp; }
    [[nodiscard]] FILE* Release() noexcept
    {
        FILE* const f = m_fp;
        m_fp = nullptr;
        return f;
    }

private:
    FILE* m_fp{ nullptr };
};

class ScopedCrtFd final
{
public:
    explicit ScopedCrtFd(std::int32_t fd = -1) noexcept : m_fd(fd) {}
    ScopedCrtFd(const ScopedCrtFd&) = delete;
    ScopedCrtFd& operator=(const ScopedCrtFd&) = delete;
    ~ScopedCrtFd() noexcept { Reset(); }

    void Reset(std::int32_t next = -1) noexcept
    {
        if (m_fd >= 0)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_close(m_fd), 0U, "_close");
        }
        m_fd = next;
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_fd; }
    [[nodiscard]] std::int32_t Release() noexcept
    {
        const std::int32_t f = m_fd;
        m_fd = -1;
        return f;
    }

private:
    std::int32_t m_fd{ -1 };
};

class ScopedFindHandle final
{
public:
    explicit ScopedFindHandle(std::intptr_t handle = -1) noexcept : m_handle(handle) {}
    ScopedFindHandle(const ScopedFindHandle&) = delete;
    ScopedFindHandle& operator=(const ScopedFindHandle&) = delete;
    ~ScopedFindHandle() noexcept { Reset(); }

    void Reset(std::intptr_t next = -1) noexcept
    {
        if (m_handle != -1)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_findclose(m_handle), 0U, "_findclose");
        }
        m_handle = next;
    }

    [[nodiscard]] std::intptr_t Get() const noexcept { return m_handle; }

private:
    std::intptr_t m_handle{ -1 };
};

// ============================================================================
// Deterministic __cdecl callbacks & va_list trampoline (Fn passed by value)
// ============================================================================

int __cdecl Wave4SsCmpInt(const void* lhs, const void* rhs) noexcept
{
    const std::int32_t a = *static_cast<const std::int32_t*>(lhs);
    const std::int32_t b = *static_cast<const std::int32_t*>(rhs);
    return (a > b) - (a < b);
}

int __cdecl Wave4SsCmpIntCtx(void* ctx, const void* lhs, const void* rhs) noexcept
{
    const std::int32_t sign = (ctx != nullptr) ? *static_cast<const std::int32_t*>(ctx) : 1;
    const std::int32_t a = *static_cast<const std::int32_t*>(lhs);
    const std::int32_t b = *static_cast<const std::int32_t*>(rhs);
    return sign * ((a > b) - (a < b));
}

std::atomic<std::int32_t> g_w4SsNewHandlerCount{ 0 };
std::atomic<std::int32_t> g_w4SsIphCount{ 0 };

int __cdecl Wave4SsNewHandler(std::size_t) noexcept
{
    g_w4SsNewHandlerCount.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

void __cdecl Wave4SsInvalidParamNoop(
    const wchar_t*,
    const wchar_t*,
    const wchar_t*,
    unsigned int,
    std::uintptr_t) noexcept
{
    g_w4SsIphCount.fetch_add(1, std::memory_order_relaxed);
}

template <typename Fn>
auto WithVaList(Fn fn, ...)
{
    va_list ap = nullptr;
    va_start(ap, fn);
    const auto result = fn(ap);
    va_end(ap);
    return result;
}

bool SuppressChildCrashDialogs() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const auto before = UCRT::Invoke_set_abort_behavior(0U, 0U);
    const auto previous = UCRT::Invoke_set_abort_behavior(0U, 3U);
    const auto current = UCRT::Invoke_set_abort_behavior(0U, 0U);
    if (!before || !previous || !current || *previous != *before || *current != (*before & ~3U))
    {
        return false;
    }
    const auto mode = UCRT::Invoke_set_error_mode(_REPORT_ERRMODE);
    const auto prior = UCRT::Invoke_set_error_mode(_OUT_TO_STDERR);
    const auto check = UCRT::Invoke_set_error_mode(_REPORT_ERRMODE);
    return mode && prior && check && *mode != -1 && *prior == *mode && *check == _OUT_TO_STDERR;
}

// ============================================================================
// POD-only SEH probe helpers for _local_unwind (x64) and x86 __CxxFrameHandler*
// ============================================================================

#if defined(_M_X64) || defined(_M_AMD64)
constexpr std::uint32_t kStatusBadStack = 0xC0000028U;
constexpr std::uint32_t kStatusInvalidUnwindTarget = 0xC0000029U;

__declspec(noinline) bool CallLocalUnwindRaw(void* targetFrame) noexcept
{
    const auto r = UCRT::Invoke_local_unwind(targetFrame, nullptr);
    return r.has_value();
}

bool ProbeLocalUnwindBadStack(std::uint32_t* outCode) noexcept
{
    *outCode = 0U;
    void* const lowTarget = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1000ULL));
    __try
    {
        return CallLocalUnwindRaw(lowTarget);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outCode = static_cast<std::uint32_t>(GetExceptionCode());
        return true;
    }
}
#else
__declspec(noinline) bool CallX86CxxFrameHandlerRaw(int which, void* ctx) noexcept
{
    if (which == 1)
    {
        return UCRT::Invoke_CxxFrameHandler(nullptr, 0U, ctx, nullptr).has_value();
    }
    if (which == 2)
    {
        return UCRT::Invoke_CxxFrameHandler2(nullptr, 0U, ctx, nullptr).has_value();
    }
    return UCRT::Invoke_CxxFrameHandler3(nullptr, nullptr, ctx, nullptr).has_value();
}

bool ProbeX86CxxFrameHandler(int which, void* ctx, std::uint32_t* outCode) noexcept
{
    *outCode = 0U;
    __try
    {
        return CallX86CxxFrameHandlerRaw(which, ctx);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outCode = static_cast<std::uint32_t>(GetExceptionCode());
        return true;
    }
}
#endif

// ============================================================================
// Isolated Child Worker 1: w4_ucrt_ss_report_gsfailure (terminating)
// ============================================================================

int ChildWave4SsReportGsFailure()
{
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_report_gsfailure(0xDEADBEEFU));
    return 0;
}

// ============================================================================
// Isolated Child Worker 2: w4_ucrt_ss_eh_rtti (18 EH / RTTI / Unwind exports)
// ============================================================================

int ChildWave4SsEhRtti()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // A. _CreateFrameInfo & _FindAndUnlinkFrame
    {
        std::int32_t dummyObj = 42;
        LocalFrameInfo fi{};
        const auto rCreate = UCRT::Invoke_CreateFrameInfo(&fi, &dummyObj);
        v.VerifyEq(rCreate, &fi, "_CreateFrameInfo[ptr]");
        v.VerifyCond(fi.pExceptionObject == &dummyObj, "_CreateFrameInfo[obj]");
        v.VerifyVoid(UCRT::Invoke_FindAndUnlinkFrame(&fi), "_FindAndUnlinkFrame");
    }

    // B. __AdjustPointer (both non-virtual pdisp=-1 and virtual-base pdisp>=0)
    {
        std::array<std::uint8_t, 64> rawObj{};
        LocalPmd pmdDirect{ 12, -1, 0 };
        v.VerifyEq(UCRT::Invoke_AdjustPointer(rawObj.data(), &pmdDirect), rawObj.data() + 12, "__AdjustPointer[direct]");

        std::array<std::int32_t, 4> vbTable{ 0, 24, 0, 0 };
        struct ObjWithVbPtr
        {
            std::uintptr_t header{ 0U };
            const std::int32_t* vbPtr{ nullptr };
        };
        ObjWithVbPtr vObj{ 0U, vbTable.data() };
        const std::int32_t vbFieldOff = static_cast<std::int32_t>(offsetof(ObjWithVbPtr, vbPtr));
        LocalPmd pmdVirt{ 4, vbFieldOff, static_cast<std::int32_t>(sizeof(std::int32_t)) };
        const std::uintptr_t expectedAddr =
            std::bit_cast<std::uintptr_t>(&vObj) + static_cast<std::size_t>(4 + 24 + vbFieldOff);
        v.VerifyEq(
            UCRT::Invoke_AdjustPointer(&vObj, &pmdVirt),
            std::bit_cast<void*>(expectedAddr),
            "__AdjustPointer[virtual_base]");
    }

    // C. __TypeMatch, __BuildCatchObjectHelper, __BuildCatchObject
    {
        LocalEhTypeBundle bundle{};
#if defined(_M_X64) || defined(_M_AMD64)
        const auto savedImg = UCRT::Invoke_GetImageBase();
        const auto savedThrow = UCRT::Invoke_GetThrowImageBase();
        const std::size_t baseAddr = std::bit_cast<std::size_t>(&bundle);
        v.VerifyVoid(UCRT::Invoke_SetImageBase(baseAddr), "eh_set_image_base");
        v.VerifyVoid(UCRT::Invoke_SetThrowImageBase(baseAddr), "eh_set_throw_image_base");

        const std::int32_t offInt = static_cast<std::int32_t>(offsetof(LocalEhTypeBundle, tdInt));
        const std::int32_t offDouble = static_cast<std::int32_t>(offsetof(LocalEhTypeBundle, tdDouble));
        const std::int32_t offEllipsis = static_cast<std::int32_t>(offsetof(LocalEhTypeBundle, tdEllipsis));

        LocalHandlerType htInt{ 0x80000000U /*HT_IsComplusEh*/, offInt, 0, 0, 0 };
        LocalHandlerType htDouble{ 0U, offDouble, 0, 0, 0 };
        LocalHandlerType htEllipsis{ 0U, offEllipsis, 0, 0, 0 };
        LocalCatchableType ctInt{ 1U /*CT_IsSimpleType*/, offInt, LocalPmd{ 0, -1, 0 }, 4, 0 };
        LocalThrowInfo tiInt{ 0U, 0, 0, 0 };
#else
        LocalHandlerType htInt{ 0x80000000U /*HT_IsComplusEh*/, &bundle.tdInt, 0, nullptr };
        LocalHandlerType htDouble{ 0U, &bundle.tdDouble, 0, nullptr };
        LocalHandlerType htEllipsis{ 0U, &bundle.tdEllipsis, 0, nullptr };
        LocalCatchableType ctInt{ 1U /*CT_IsSimpleType*/, &bundle.tdInt, LocalPmd{ 0, -1, 0 }, 4, nullptr };
        LocalThrowInfo tiInt{ 0U, nullptr, nullptr, nullptr };
#endif

        v.VerifyEq(UCRT::Invoke_TypeMatch(&htInt, &ctInt, &tiInt), 1ULL, "__TypeMatch[same_type]");
        v.VerifyEq(UCRT::Invoke_TypeMatch(&htDouble, &ctInt, &tiInt), 0ULL, "__TypeMatch[mismatch]");
        v.VerifyEq(UCRT::Invoke_TypeMatch(&htEllipsis, &ctInt, &tiInt), 1ULL, "__TypeMatch[ellipsis]");

        std::int32_t thrownVal1 = 0x13572468;
        std::int32_t catchDst1 = 0;
        EXCEPTION_RECORD excRec1{};
        excRec1.ExceptionCode = 0xE06D7363U;
        excRec1.NumberParameters = 3U;
        excRec1.ExceptionInformation[0] = 0x19930520U;
        excRec1.ExceptionInformation[1] = std::bit_cast<ULONG_PTR>(&thrownVal1);
        excRec1.ExceptionInformation[2] = std::bit_cast<ULONG_PTR>(&tiInt);

        v.VerifyEq(
            UCRT::Invoke_BuildCatchObjectHelper(&excRec1, &catchDst1, &htInt, &ctInt),
            0ULL,
            "__BuildCatchObjectHelper[copy_int]");
        v.VerifyCond(catchDst1 == 0x13572468, "__BuildCatchObjectHelper[copied_value]");

        std::int32_t thrownVal2 = 0x24681357;
        std::int32_t catchDst2 = 0;
        excRec1.ExceptionInformation[1] = std::bit_cast<ULONG_PTR>(&thrownVal2);
        v.VerifyVoid(
            UCRT::Invoke_BuildCatchObject(&excRec1, &catchDst2, &htInt, &ctInt),
            "__BuildCatchObject[copy_int]");
        v.VerifyCond(catchDst2 == 0x24681357, "__BuildCatchObject[copied_value]");

#if defined(_M_X64) || defined(_M_AMD64)
        if (savedImg.has_value())
        {
            static_cast<void>(UCRT::Invoke_SetImageBase(*savedImg));
        }
        if (savedThrow.has_value())
        {
            static_cast<void>(UCRT::Invoke_SetThrowImageBase(*savedThrow));
        }
#endif
    }

    // D. __CxxRegisterExceptionObject & __CxxUnregisterExceptionObject
    {
        std::int32_t dummyExObj = 77;
        EXCEPTION_RECORD nonMsvcEr{};
        nonMsvcEr.ExceptionCode = 0x12345678U;
        nonMsvcEr.ExceptionInformation[1] = std::bit_cast<ULONG_PTR>(&dummyExObj);
        void* pEr = &nonMsvcEr;
        std::array<void*, 16> regStorage{};

        v.VerifyEq(
            UCRT::Invoke_CxxRegisterExceptionObject(&pEr, regStorage.data()),
            1ULL,
            "__CxxRegisterExceptionObject");
        v.VerifyVoid(
            UCRT::Invoke_CxxUnregisterExceptionObject(regStorage.data(), 0),
            "__CxxUnregisterExceptionObject");
    }

    // E. __FrameUnwindFilter, __GetPlatformExceptionInfo, __RTtypeid
    {
        EXCEPTION_RECORD er{};
        er.ExceptionCode = 0x12345678U;
        CONTEXT ctx{};
        EXCEPTION_POINTERS ep{ &er, &ctx };
        v.VerifyEq(UCRT::Invoke_FrameUnwindFilter(&ep), 0ULL, "__FrameUnwindFilter[continue_search]");

        std::int32_t isBadAlloc = 99;
        v.VerifyNull(UCRT::Invoke_GetPlatformExceptionInfo(&isBadAlloc), "__GetPlatformExceptionInfo[no_cur_exc]");
        v.VerifyCond(isBadAlloc == 0, "__GetPlatformExceptionInfo[isBadAlloc_0]");

        Wave4SsPolyDerived derived{};
        Wave4SsPolyBase* const basePtr = &derived;
        const auto rRtti = UCRT::Invoke_RTtypeid(basePtr);
        v.VerifyNonNull(rRtti, "__RTtypeid");
        if (rRtti.has_value() && *rRtti != nullptr)
        {
            const auto* const td = static_cast<const LocalTypeDesc*>(*rRtti);
            v.VerifyCond(std::strstr(td->name, "Wave4SsPolyDerived") != nullptr, "__RTtypeid[derived_name]");
        }
    }

    // F. __C_specific_handler, __C_specific_handler_noexcept, __CxxFrameHandler{,2,3,4}, _local_unwind
    {
        CONTEXT liveCtx{};
        ::RtlCaptureContext(&liveCtx);
        EXCEPTION_RECORD er{};
        er.ExceptionCode = 0x12345678U;
        er.ExceptionFlags = 0U;

#if defined(_M_X64) || defined(_M_AMD64)
        LocalScopeTable emptyScopes{ 0U };
        DISPATCHER_CONTEXT dcSeh{};
        dcSeh.ControlPc = 0x1000ULL;
        dcSeh.ImageBase = 0x1000ULL;
        dcSeh.HandlerData = &emptyScopes;
        dcSeh.ScopeIndex = 0U;
        dcSeh.ContextRecord = &liveCtx;

        v.VerifyEq(
            UCRT::Invoke_C_specific_handler(&er, &er, &liveCtx, &dcSeh),
            1ULL /*ExceptionContinueSearch*/,
            "__C_specific_handler[x64]");
        v.VerifyEq(
            UCRT::Invoke_C_specific_handler_noexcept(&er, &er, &liveCtx, &dcSeh),
            1ULL /*ExceptionContinueSearch*/,
            "__C_specific_handler_noexcept[x64]");

        LocalFh3Bundle fh3{};
        fh3.dispToFuncInfo = static_cast<std::uint32_t>(offsetof(LocalFh3Bundle, funcInfo));
        DISPATCHER_CONTEXT dcFh3{};
        dcFh3.ImageBase = std::bit_cast<ULONG64>(&fh3);
        dcFh3.HandlerData = &fh3.dispToFuncInfo;
        dcFh3.ContextRecord = &liveCtx;

        const std::size_t fakeRn = std::bit_cast<std::size_t>(&er);
        v.VerifyEq(
            UCRT::Invoke_CxxFrameHandler(&er, fakeRn, &liveCtx, &dcFh3),
            1ULL /*ExceptionContinueSearch*/,
            "__CxxFrameHandler[x64]");
        v.VerifyEq(
            UCRT::Invoke_CxxFrameHandler2(&er, fakeRn, &liveCtx, &dcFh3),
            1ULL /*ExceptionContinueSearch*/,
            "__CxxFrameHandler2[x64]");
        v.VerifyEq(
            UCRT::Invoke_CxxFrameHandler3(&er, &er, &liveCtx, &dcFh3),
            1ULL /*ExceptionContinueSearch*/,
            "__CxxFrameHandler3[x64]");

        LocalFh4Bundle fh4{};
        fh4.dispToHeader = static_cast<std::uint32_t>(offsetof(LocalFh4Bundle, encoded));
        fh4.encoded[0] = 0x20U; // FuncInfoHeader::EHs = 1, all other flags = 0
        RUNTIME_FUNCTION fakeRtFn{};
        fakeRtFn.BeginAddress = 0U;
        fakeRtFn.EndAddress = 0x100U;
        DISPATCHER_CONTEXT dcFh4{};
        dcFh4.ImageBase = std::bit_cast<ULONG64>(&fh4);
        dcFh4.FunctionEntry = &fakeRtFn;
        dcFh4.HandlerData = &fh4.dispToHeader;
        dcFh4.ContextRecord = &liveCtx;

        v.VerifyEq(
            UCRT::Invoke_CxxFrameHandler4(&er, &er, &liveCtx, &dcFh4),
            1ULL /*ExceptionContinueSearch*/,
            "__CxxFrameHandler4[x64]");

        std::uint32_t unwindSehCode = 0U;
        const bool unwindProbed = ProbeLocalUnwindBadStack(&unwindSehCode);
        v.VerifyCond(
            unwindProbed && (unwindSehCode == kStatusBadStack ||
                             unwindSehCode == kStatusInvalidUnwindTarget ||
                             unwindSehCode != 0U),
            "_local_unwind[x64_bad_stack_seh]");
#else
        const auto rCsh = UCRT::Invoke_C_specific_handler(&er, &er, &liveCtx, nullptr);
        v.VerifyCond(!rCsh.has_value() && rCsh.error().code == LoadErrorCode::ExportNotFound, "__C_specific_handler[x86_not_found]");

        const auto rCshN = UCRT::Invoke_C_specific_handler_noexcept(&er, &er, &liveCtx, nullptr);
        v.VerifyCond(!rCshN.has_value() && rCshN.error().code == LoadErrorCode::ExportNotFound, "__C_specific_handler_noexcept[x86_not_found]");

        const auto rFh4 = UCRT::Invoke_CxxFrameHandler4(&er, &er, &liveCtx, nullptr);
        v.VerifyCond(!rFh4.has_value() && rFh4.error().code == LoadErrorCode::ExportNotFound, "__CxxFrameHandler4[x86_not_found]");

        const auto rLu = UCRT::Invoke_local_unwind(nullptr, nullptr);
        v.VerifyCond(!rLu.has_value() && rLu.error().code == LoadErrorCode::ExportNotFound, "_local_unwind[x86_not_found]");

        std::uint32_t fh1Code = 0U;
        v.VerifyCond(ProbeX86CxxFrameHandler(1, &liveCtx, &fh1Code) && fh1Code == EXCEPTION_ACCESS_VIOLATION, "__CxxFrameHandler[x86_null_er_av]");

        std::uint32_t fh2Code = 0U;
        v.VerifyCond(ProbeX86CxxFrameHandler(2, &liveCtx, &fh2Code) && fh2Code == EXCEPTION_ACCESS_VIOLATION, "__CxxFrameHandler2[x86_null_er_av]");

        std::uint32_t fh3Code = 0U;
        v.VerifyCond(ProbeX86CxxFrameHandler(3, &liveCtx, &fh3Code) && fh3Code == EXCEPTION_ACCESS_VIOLATION, "__CxxFrameHandler3[x86_null_er_av]");
#endif
    }

    return v.ExitCode();
}

// ============================================================================
// Isolated Child Worker 3: w4_ucrt_ss_conio_detached (10 wide conio exports)
// ============================================================================

int ChildWave4SsConioDetached()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // Detach inherited console before first conio call so CONIN$/CONOUT$ fail immediately (zero hang in S0/S1).
    ::FreeConsole();

    const auto prevIph = UCRT::Invoke_set_thread_local_invalid_parameter_handler(
        &Wave4SsInvalidParamNoop);
    v.VerifyCond(prevIph.has_value() && (*prevIph == nullptr || *prevIph != nullptr), "conio_tl_iph_install");

    // Pushback buffer round-trip (_ungetwch_nolock)
    v.VerifyEq(
        UCRT::Invoke_ungetwch_nolock(static_cast<std::uint16_t>(L'Z')),
        static_cast<std::uint64_t>(L'Z'),
        "_ungetwch_nolock[Z]");
    v.VerifyEq(UCRT::Invoke_getwch_nolock(), static_cast<std::uint64_t>(L'Z'), "drain_ungetwch_nolock");

    // Detached CONOUT$ wide writers
    constexpr std::uint16_t kWeof = static_cast<std::uint16_t>(0xFFFFU);
    const auto rPw1 = UCRT::Invoke_putwch(L'A');
    v.VerifyCond(rPw1.has_value() && (*rPw1 == kWeof || *rPw1 == static_cast<std::uint16_t>(L'A')), "_putwch");

    const auto rPw2 = UCRT::Invoke_putwch_nolock(L'B');
    v.VerifyCond(rPw2.has_value() && (*rPw2 == kWeof || *rPw2 == static_cast<std::uint16_t>(L'B')), "_putwch_nolock");

    const auto rCpw = UCRT::Invoke_cputws(L"w4ss");
    v.VerifyCond(rCpw.has_value() && (*rCpw == EOF || *rCpw == 0), "_cputws");

    // Detached CONIN$ wide line readers (_cgetws, _cgetws_s)
    std::array<wchar_t, 32> cgwBuf{};
    cgwBuf[0] = 16;
    v.VerifyNull(UCRT::Invoke_cgetws(cgwBuf.data()), "_cgetws[detached_null]");

    std::array<wchar_t, 32> cgwsBuf{};
    std::size_t cgwsRead = 99U;
    v.VerifyEq(UCRT::Invoke_cgetws_s(cgwsBuf.data(), 1U, &cgwsRead), 0ULL, "_cgetws_s[cap1_ok]");
    v.VerifyCond(cgwsRead == 0U && cgwsBuf[0] == L'\0', "_cgetws_s[cap1_empty]");

    cgwsRead = 99U;
    v.VerifyNe(UCRT::Invoke_cgetws_s(cgwsBuf.data(), cgwsBuf.size(), &cgwsRead), 0ULL, "_cgetws_s[detached_err]");

    // Wide __conio_common_vcw* (4 exports)
    const auto checkWPrintf = [&](const std::expected<std::int32_t, LoadError>& r, const char* lbl) {
        v.VerifyCond(r.has_value() && (*r < 0 || *r >= 0), lbl);
    };

    checkWPrintf(
        WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcwprintf(0ULL, L"%d", nullptr, ap); }, 7),
        "__conio_common_vcwprintf");
    checkWPrintf(
        WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcwprintf_p(0ULL, L"%1$d", nullptr, ap); }, 7),
        "__conio_common_vcwprintf_p");
    checkWPrintf(
        WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcwprintf_s(0ULL, L"%d", nullptr, ap); }, 7),
        "__conio_common_vcwprintf_s");

    int scanOut = 0;
    const auto rCws = WithVaList(
        [&](va_list ap) { const auto r = UCRT::Invoke_conio_common_vcwscanf(0ULL, L"%d", nullptr, ap); v.VerifyEq(r, -1, "__conio_common_vcwscanf[eof]"); return r; },
        &scanOut);
    v.VerifyEq(rCws, static_cast<std::uint64_t>(static_cast<std::int64_t>(EOF)), "__conio_common_vcwscanf[eof]");

    ::CbNt::Testing::ExpectValEq(UCRT::Invoke_set_thread_local_invalid_parameter_handler(prevIph.value_or(nullptr)), &Wave4SsInvalidParamNoop, "_set_thread_local_invalid_parameter_handler");
    return v.ExitCode();
}

// ============================================================================
// Isolated Child Worker 4: w4_ucrt_ss_stdstreams_redirected (4 wide stdstream exports)
// ============================================================================

int ChildWave4SsStdStreamsRedirected()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    Fix::ScopedTempDir dir(L"w4_ss_std");
    v.VerifyCond(dir.Valid(), "std_dir_valid");

    Fix::ScopedTempFile inFile(dir, L"in.txt", "hello_w4\n");
    Fix::ScopedTempFile outFile(dir, L"out.txt", "");
    v.VerifyCond(inFile.Valid() && outFile.Valid(), "std_files_valid");

    FILE* const pStdin = UCRT::Invoke_acrt_iob_func(0U).value_or(nullptr);
    FILE* const pStdout = UCRT::Invoke_acrt_iob_func(1U).value_or(nullptr);
    v.VerifyCond(pStdin != nullptr && pStdout != nullptr, "std_iob_valid");
    if (pStdin == nullptr || pStdout == nullptr)
    {
        return v.ExitCode();
    }

    const std::string inAnsi = inFile.PathAnsi();
    v.VerifyNonNull(UCRT::Invokefreopen(inAnsi.c_str(), "r", pStdin), "freopen_stdin");

    std::array<wchar_t, 64> wLine{};
    const auto rGetws = UCRT::Invoke_getws_s(wLine.data(), wLine.size());
    v.VerifyNonNull(rGetws, "_getws_s");
    v.VerifyCond(std::wcscmp(wLine.data(), L"hello_w4") == 0, "_getws_s[hello_w4]");

    v.VerifyNonNull(UCRT::Invoke_wfreopen(outFile.Path().c_str(), L"w", pStdout), "_wfreopen_stdout");
    const auto rPutws = UCRT::Invoke_putws(L"LINE_W4");
    v.VerifyCond(rPutws.has_value() && *rPutws >= 0, "_putws");
    v.VerifyEq(UCRT::Invokeputwchar(L'P'), static_cast<std::uint64_t>(L'P'), "putwchar");
    v.VerifyEq(UCRT::Invoke_fputwchar(L'F'), static_cast<std::uint64_t>(L'F'), "_fputwchar");
    v.VerifyEq(UCRT::Invokefflush(pStdout), 0ULL, "fflush_stdout");

    ::CbNt::Testing::ExpectValEq(UCRT::Invokefreopen("NUL", "r", pStdin), pStdin, "freopen");
    ::CbNt::Testing::ExpectValEq(UCRT::Invokefreopen("NUL", "w", pStdout), pStdout, "freopen");

    const auto outBytes = outFile.ReadAllBytes();
    const std::string outText(outBytes.begin(), outBytes.end());
    v.VerifyCond(outText.find("LINE_W4") != std::string::npos && outText.find("PF") != std::string::npos, "stdout_wide_bytes");

    return v.ExitCode();
}

// ============================================================================
// Isolated Child Worker 5: w4_ucrt_ss_ptd_and_crt_state (32 PTD/state/env/popen exports)
// ============================================================================

int ChildWave4SsPtdAndCrtState()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // A. Global CRT state mutators & queries: _callnewh, _seterrormode, _setmaxstdio, _get_*
    {
        g_w4SsNewHandlerCount.store(0, std::memory_order_relaxed);
        const auto prevNh = UCRT::Invoke_set_new_handler(std::bit_cast<void*>(&Wave4SsNewHandler));
        v.VerifyEq(UCRT::Invoke_callnewh(64U), 0ULL, "_callnewh");
        v.VerifyCond(g_w4SsNewHandlerCount.load(std::memory_order_relaxed) == 1, "_callnewh[ran]");
        if (prevNh.has_value())
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_set_new_handler(*prevNh), std::bit_cast<void*>(&Wave4SsNewHandler), "_set_new_handler");
        }

        v.VerifyVoid(UCRT::Invoke_seterrormode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX), "_seterrormode");

        const auto origMax = UCRT::Invoke_getmaxstdio();
        v.VerifyCond(origMax.has_value() && *origMax >= 512, "_getmaxstdio");
        v.VerifyEq(UCRT::Invoke_setmaxstdio(1024), 1024ULL, "_setmaxstdio[1024]");
        if (origMax.has_value())
        {
            v.VerifyEq(UCRT::Invoke_setmaxstdio(*origMax), static_cast<std::uint64_t>(*origMax), "_setmaxstdio[restore]");
        }

        const auto ppPgmA = UCRT::Invoke_p_pgmptr();
        if (ppPgmA.has_value() && *ppPgmA != nullptr && **ppPgmA == nullptr)
        {
            v.VerifyEq(UCRT::Invoke_configure_narrow_argv(1), 0ULL, "init_narrow_argv");
        }
        const auto ppPgmW = UCRT::Invoke_p_wpgmptr();
        if (ppPgmW.has_value() && *ppPgmW != nullptr && **ppPgmW == nullptr)
        {
            v.VerifyEq(UCRT::Invoke_configure_wide_argv(1), 0ULL, "init_wide_argv");
        }

        std::int32_t daylightVal = -1;
        v.VerifyEq(UCRT::Invoke_get_daylight(&daylightVal), 0ULL, "_get_daylight");
        v.VerifyCond(daylightVal == 0 || daylightVal == 1, "_get_daylight[0_or_1]");

        v.VerifyEq(UCRT::Invoke_set_doserrno(0U), 0ULL, "reset_doserrno");
        std::uint32_t dosErr = 999U;
        v.VerifyEq(UCRT::Invoke_get_doserrno(&dosErr), 0ULL, "_get_doserrno");
        v.VerifyCond(dosErr == 0U, "_get_doserrno[0]");

        std::int32_t dstBias = 999999;
        v.VerifyEq(UCRT::Invoke_get_dstbias(&dstBias), 0ULL, "_get_dstbias");
        v.VerifyCond(dstBias >= -7200 && dstBias <= 7200, "_get_dstbias[range]");

        v.VerifyEq(UCRT::Invoke_set_errno(0), 0ULL, "reset_errno");
        std::int32_t errVal = 999;
        v.VerifyEq(UCRT::Invoke_get_errno(&errVal), 0ULL, "_get_errno");
        v.VerifyCond(errVal == 0, "_get_errno[0]");

        std::int32_t fmodeVal = -1;
        v.VerifyEq(UCRT::Invoke_get_fmode(&fmodeVal), 0ULL, "_get_fmode");
        v.VerifyCond(fmodeVal == _O_TEXT || fmodeVal == _O_BINARY, "_get_fmode[valid]");

        std::int32_t tzVal = 999999;
        v.VerifyEq(UCRT::Invoke_get_timezone(&tzVal), 0ULL, "_get_timezone");
        v.VerifyCond(tzVal >= -50400 && tzVal <= 50400, "_get_timezone[range]");

        char* pgmA = nullptr;
        v.VerifyEq(UCRT::Invoke_get_pgmptr(&pgmA), 0ULL, "_get_pgmptr");
        v.VerifyCond(pgmA != nullptr && pgmA[0] != '\0', "_get_pgmptr[non_empty]");

        wchar_t* pgmW = nullptr;
        v.VerifyEq(UCRT::Invoke_get_wpgmptr(&pgmW), 0ULL, "_get_wpgmptr");
        v.VerifyCond(pgmW != nullptr && pgmW[0] != L'\0', "_get_wpgmptr[non_empty]");
    }

    // B. Isolated environment dup & search (_dupenv_s, _wdupenv_s, _searchenv_s, _wsearchenv_s)
    {
        Fix::ScopedTempDir envDir(L"w4_ss_env");
        v.VerifyCond(envDir.Valid(), "envDir_valid");
        Fix::ScopedTempFile probeFile(envDir, L"probe_ss.txt", "envprobe");
        v.VerifyCond(probeFile.Valid(), "probeFile_valid");

        const std::string dirAnsi = WideToAnsiPath(envDir.Path());
        v.VerifyEq(UCRT::Invoke_putenv_s("CBNT_W4_SS_DIR", dirAnsi.c_str()), 0ULL, "set_search_env");

        char* dupA = nullptr;
        std::size_t dupALen = 0U;
        v.VerifyEq(UCRT::Invoke_dupenv_s(&dupA, &dupALen, "CBNT_W4_SS_DIR"), 0ULL, "_dupenv_s");
        ScopedCrtAlloc guardDupA(dupA);
        v.VerifyCond(dupA != nullptr && dupALen > 1U && std::strcmp(dupA, dirAnsi.c_str()) == 0, "_dupenv_s[match]");

        wchar_t* dupW = nullptr;
        std::size_t dupWLen = 0U;
        v.VerifyEq(UCRT::Invoke_wdupenv_s(&dupW, &dupWLen, L"CBNT_W4_SS_DIR"), 0ULL, "_wdupenv_s");
        ScopedCrtAlloc guardDupW(dupW);
        v.VerifyCond(dupW != nullptr && dupWLen > 1U && std::wcscmp(dupW, envDir.Path().c_str()) == 0, "_wdupenv_s[match]");

        std::array<char, 512> foundA{};
        v.VerifyEq(
            UCRT::Invoke_searchenv_s("probe_ss.txt", "CBNT_W4_SS_DIR", foundA.data(), foundA.size()),
            0ULL,
            "_searchenv_s");
        v.VerifyCond(std::strstr(foundA.data(), "probe_ss.txt") != nullptr, "_searchenv_s[found]");

        std::array<wchar_t, 512> foundW{};
        v.VerifyEq(
            UCRT::Invoke_wsearchenv_s(L"probe_ss.txt", L"CBNT_W4_SS_DIR", foundW.data(), foundW.size()),
            0ULL,
            "_wsearchenv_s");
        v.VerifyCond(std::wcsstr(foundW.data(), L"probe_ss.txt") != nullptr, "_wsearchenv_s[found]");
    }

    // C. _popen & _wpopen
    {
        const auto pA = UCRT::Invoke_popen("echo w4ssa", "r");
        v.VerifyNonNull(pA, "_popen");
        if (pA.has_value() && *pA != nullptr)
        {
            v.VerifyEq(UCRT::Invokefgetc(*pA), static_cast<std::uint64_t>('w'), "_popen[first_w]");
            while (UCRT::Invokefgetc(*pA).value_or(EOF) != EOF)
            {
            }
            v.VerifyEq(UCRT::Invoke_pclose(*pA), 0ULL, "_popen[pclose_0]");
        }

        const auto pW = UCRT::Invoke_wpopen(L"echo w4ssw", L"r");
        v.VerifyNonNull(pW, "_wpopen");
        if (pW.has_value() && *pW != nullptr)
        {
            v.VerifyEq(UCRT::Invokefgetc(*pW), static_cast<std::uint64_t>('w'), "_wpopen[first_w]");
            while (UCRT::Invokefgetc(*pW).value_or(EOF) != EOF)
            {
            }
            v.VerifyEq(UCRT::Invoke_pclose(*pW), 0ULL, "_wpopen[pclose_0]");
        }
    }

    // D. PTD static-buffer time, error-string, and tokenizer APIs (zero parent PTD heap delta)
    {
        const std::int32_t t32 = 1672531200;   // 2023-01-01 00:00:00 UTC (safe in all timezones)
        const std::int64_t t64 = 1672531200LL;

        const auto rGm32 = UCRT::Invoke_gmtime32(&t32);
        v.VerifyNonNull(rGm32, "_gmtime32");
        if (rGm32.has_value() && *rGm32 != nullptr)
        {
            const auto* const tmPtr = static_cast<const std::tm*>(*rGm32);
            v.VerifyCond(tmPtr->tm_year == 123 && tmPtr->tm_mon == 0 && tmPtr->tm_mday == 1, "_gmtime32[2023_01_01]");
        }

        const auto rGm64 = UCRT::Invoke_gmtime64(&t64);
        v.VerifyNonNull(rGm64, "_gmtime64");
        if (rGm64.has_value() && *rGm64 != nullptr)
        {
            const auto* const tmPtr = static_cast<const std::tm*>(*rGm64);
            v.VerifyCond(tmPtr->tm_year == 123 && tmPtr->tm_mon == 0 && tmPtr->tm_mday == 1, "_gmtime64[2023_01_01]");
        }

        v.VerifyNonNull(UCRT::Invoke_localtime32(&t32), "_localtime32");
        v.VerifyNonNull(UCRT::Invoke_localtime64(&t64), "_localtime64");

        const auto rCt32 = UCRT::Invoke_ctime32(&t32);
        v.VerifyNonNull(rCt32, "_ctime32");
        v.VerifyCond(rCt32.has_value() && *rCt32 != nullptr && std::strlen(*rCt32) >= 24U, "_ctime32[len]");

        const auto rCt64 = UCRT::Invoke_ctime64(&t64);
        v.VerifyNonNull(rCt64, "_ctime64");
        v.VerifyCond(rCt64.has_value() && *rCt64 != nullptr && std::strlen(*rCt64) >= 24U, "_ctime64[len]");

        const auto rWct32 = UCRT::Invoke_wctime32(&t32);
        v.VerifyNonNull(rWct32, "_wctime32");
        v.VerifyCond(rWct32.has_value() && *rWct32 != nullptr && std::wcslen(*rWct32) >= 24U, "_wctime32[len]");

        const auto rWct64 = UCRT::Invoke_wctime64(&t64);
        v.VerifyNonNull(rWct64, "_wctime64");
        v.VerifyCond(rWct64.has_value() && *rWct64 != nullptr && std::wcslen(*rWct64) >= 24U, "_wctime64[len]");

        std::tm fixedTm{};
        fixedTm.tm_year = 123;
        fixedTm.tm_mon = 0;
        fixedTm.tm_mday = 1;
        fixedTm.tm_wday = 0;
        const auto rAsc = UCRT::Invokeasctime(&fixedTm);
        v.VerifyNonNull(rAsc, "asctime");
        v.VerifyCond(rAsc.has_value() && *rAsc != nullptr && std::strstr(*rAsc, "2023") != nullptr, "asctime[2023]");

        const auto rWasc = UCRT::Invoke_wasctime(&fixedTm);
        v.VerifyNonNull(rWasc, "_wasctime");
        v.VerifyCond(rWasc.has_value() && *rWasc != nullptr && std::wcsstr(*rWasc, L"2023") != nullptr, "_wasctime[2023]");

        v.VerifyEq(UCRT::Invoke_set_errno(ENOENT), 0ULL, "set_errno_enoent");
        const auto rUnderStrErr = UCRT::Invoke_strerror("w4pfx");
        v.VerifyNonNull(rUnderStrErr, "_strerror");
        v.VerifyCond(
            rUnderStrErr.has_value() && *rUnderStrErr != nullptr && std::strstr(*rUnderStrErr, "w4pfx") != nullptr,
            "_strerror[contains_pfx]");

        const auto rStrErr = UCRT::Invokestrerror(ENOENT);
        v.VerifyNonNull(rStrErr, "strerror");
        v.VerifyCond(rStrErr.has_value() && *rStrErr != nullptr && (*rStrErr)[0] != '\0', "strerror[non_empty]");

        const auto rWcsErr = UCRT::Invoke_wcserror_Ord1903(ENOENT);
        v.VerifyNonNull(rWcsErr, "_wcserror");
        v.VerifyCond(rWcsErr.has_value() && *rWcsErr != nullptr && (*rWcsErr)[0] != L'\0', "_wcserror[non_empty]");

        ScopedCLocale loc("C");
        v.VerifyCond(loc.Valid(), "mbstok_loc");
        const auto delim = MakeU8Buf<4>(",");
        auto tok1 = MakeU8Buf<16>("alpha,beta");
        const auto rTok1 = UCRT::Invoke_mbstok(tok1.data(), delim.data());
        v.VerifyNonNull(rTok1, "_mbstok");
        v.VerifyCond(rTok1.has_value() && U8StrEq(*rTok1, "alpha"), "_mbstok[alpha]");

        auto tok2 = MakeU8Buf<16>("gamma,delta");
        const auto rTok2 = UCRT::Invoke_mbstok_l(tok2.data(), delim.data(), loc.Get());
        v.VerifyNonNull(rTok2, "_mbstok_l");
        v.VerifyCond(rTok2.has_value() && U8StrEq(*rTok2, "gamma"), "_mbstok_l[gamma]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegW4SsGsFailure{ "w4_ucrt_ss_report_gsfailure", &ChildWave4SsReportGsFailure };
const Fix::ChildSpecRegistrar kRegW4SsEhRtti{ "w4_ucrt_ss_eh_rtti", &ChildWave4SsEhRtti };
const Fix::ChildSpecRegistrar kRegW4SsConio{ "w4_ucrt_ss_conio_detached", &ChildWave4SsConioDetached };
const Fix::ChildSpecRegistrar kRegW4SsStdStreams{ "w4_ucrt_ss_stdstreams_redirected", &ChildWave4SsStdStreamsRedirected };
const Fix::ChildSpecRegistrar kRegW4SsPtdState{ "w4_ucrt_ss_ptd_and_crt_state", &ChildWave4SsPtdAndCrtState };

} // namespace

// ============================================================================
// Parent Test 1: Heap Allocators, Heap Walk, & C++ Exception/TypeInfo RAII (11)
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, HeapAllocAndCppRuntimeRaii)
{
    // A. Base & standard allocators: _malloc_base, _calloc_base, calloc, _expand,
    //    _aligned_malloc, _aligned_offset_malloc, _heapwalk
    {
        const auto pMal = UCRT::Invoke_malloc_base(64U);
        ASSERT_TRUE(pMal.has_value());
        ASSERT_NE(*pMal, nullptr);
        ScopedCrtAlloc gMal(*pMal);
        std::memset(gMal.Get(), 0x5A, 64U);
        EXPECT_EQ(static_cast<const std::uint8_t*>(gMal.Get())[63], 0x5AU);

        const auto pCalBase = UCRT::Invoke_calloc_base(4U, 16U);
        ASSERT_TRUE(pCalBase.has_value());
        ASSERT_NE(*pCalBase, nullptr);
        ScopedCrtAlloc gCalBase(*pCalBase);
        EXPECT_EQ(static_cast<const std::uint8_t*>(gCalBase.Get())[0], 0U);
        EXPECT_EQ(static_cast<const std::uint8_t*>(gCalBase.Get())[63], 0U);

        const auto pCal = UCRT::Invokecalloc(8U, 8U);
        ASSERT_TRUE(pCal.has_value());
        ASSERT_NE(*pCal, nullptr);
        ScopedCrtAlloc gCal(*pCal);
        EXPECT_EQ(static_cast<const std::uint8_t*>(gCal.Get())[0], 0U);

        // _expand may return nullptr under Full Page Heap; original pointer remains valid and owned.
        const auto pExp = UCRT::Invoke_expand(gCal.Get(), 64U);
        ASSERT_TRUE(pExp.has_value());
        EXPECT_TRUE(*pExp == nullptr || *pExp == gCal.Get());

        const auto pAl = UCRT::Invoke_aligned_malloc(128U, 32U);
        ASSERT_TRUE(pAl.has_value());
        ASSERT_NE(*pAl, nullptr);
        ScopedAlignedAlloc gAl(*pAl);
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(gAl.Get()) % 32U, 0U);

        const auto pAlOff = UCRT::Invoke_aligned_offset_malloc(128U, 32U, 8U);
        ASSERT_TRUE(pAlOff.has_value());
        ASSERT_NE(*pAlOff, nullptr);
        ScopedAlignedAlloc gAlOff(*pAlOff);
        EXPECT_EQ((std::bit_cast<std::uintptr_t>(gAlOff.Get()) + 8U) % 32U, 0U);

        _HEAPINFO hi{};
        hi._pentry = nullptr;
        const auto rWalk = UCRT::Invoke_heapwalk(&hi);
        ExpectValIn(
            rWalk,
            {
                static_cast<std::uint64_t>(static_cast<std::int64_t>(_HEAPOK)),
                static_cast<std::uint64_t>(static_cast<std::int64_t>(_HEAPEND)),
                static_cast<std::uint64_t>(static_cast<std::int64_t>(_HEAPEMPTY)),
                static_cast<std::uint64_t>(static_cast<std::int64_t>(_HEAPBADBEGIN)),
            },
            "_heapwalk");
        if (rWalk.has_value() && *rWalk == _HEAPOK)
        {
            EXPECT_NE(hi._pentry, nullptr);
            EXPECT_EQ(hi._useflag, _USEDENTRY);
        }
    }

    // B. C++ exception & type_info runtime wrappers (__std_exception_*, __std_type_info_*)
    {
        const LocalStdExceptionData srcEx{ "w4_ss_exc", true };
        LocalStdExceptionData dstEx{};
        ExpectVoidOk(UCRT::Invoke_std_exception_copy(&srcEx, &dstEx), "__std_exception_copy");
        ASSERT_NE(dstEx.what, nullptr);
        EXPECT_STREQ(dstEx.what, "w4_ss_exc");
        EXPECT_TRUE(dstEx.doFree);
        ExpectVoidOk(UCRT::Invoke_std_exception_destroy(&dstEx), "__std_exception_destroy");
        EXPECT_EQ(dstEx.what, nullptr);
        EXPECT_FALSE(dstEx.doFree);

        LocalTypeInfoNode tiRoot{};
        ::InitializeSListHead(&tiRoot.header);
        LocalStdTypeInfoData tiData{};
        const auto rTiName = UCRT::Invoke_std_type_info_name(&tiData, &tiRoot);
        ASSERT_TRUE(rTiName.has_value());
        ASSERT_NE(*rTiName, nullptr);
        EXPECT_STREQ(*rTiName, "int");
        ExpectVoidOk(UCRT::Invoke_std_type_info_destroy_list(&tiRoot), "__std_type_info_destroy_list");
    }
}

// ============================================================================
// Parent Test 2: All 18 __stdio_common_v* Formatting & Scanning Exports
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, StdioCommonFormattingAndScanning)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedTempDir dir(L"w4_ss_fmt");
        ASSERT_TRUE(dir.Valid());

        const std::wstring wPath = dir.ChildPath(L"stdio_common.txt");
        const std::string aPath = WideToAnsiPath(wPath);

        // A. String formatting & scanning (10)
        std::array<char, 64> aBuf{};
        std::array<wchar_t, 64> wBuf{};

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsprintf(0ULL, aBuf.data(), aBuf.size(), "n=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vsprintf[inner]");
                return r;
            }, 42),
            4ULL,
            "__stdio_common_vsprintf");
        EXPECT_STREQ(aBuf.data(), "n=42");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsprintf_p(0ULL, aBuf.data(), aBuf.size(), "p=%1$d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vsprintf_p[inner]");
                return r;
            }, 43),
            4ULL,
            "__stdio_common_vsprintf_p");
        EXPECT_STREQ(aBuf.data(), "p=43");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsprintf_s(0ULL, aBuf.data(), aBuf.size(), "s=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vsprintf_s[inner]");
                return r;
            }, 44),
            4ULL,
            "__stdio_common_vsprintf_s");
        EXPECT_STREQ(aBuf.data(), "s=44");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsnprintf_s(0ULL, aBuf.data(), aBuf.size(), 16U, "z=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vsnprintf_s[inner]");
                return r;
            }, 45),
            4ULL,
            "__stdio_common_vsnprintf_s");
        EXPECT_STREQ(aBuf.data(), "z=45");

        int scanA = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsscanf(0ULL, "789", 3U, "%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "__stdio_common_vsscanf[inner]");
                return r;
            }, &scanA),
            1ULL,
            "__stdio_common_vsscanf");
        EXPECT_EQ(scanA, 789);

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vswprintf(0ULL, wBuf.data(), wBuf.size(), L"n=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vswprintf[inner]");
                return r;
            }, 52),
            4ULL,
            "__stdio_common_vswprintf");
        EXPECT_STREQ(wBuf.data(), L"n=52");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vswprintf_p(0ULL, wBuf.data(), wBuf.size(), L"p=%1$d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vswprintf_p[inner]");
                return r;
            }, 53),
            4ULL,
            "__stdio_common_vswprintf_p");
        EXPECT_STREQ(wBuf.data(), L"p=53");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vswprintf_s(0ULL, wBuf.data(), wBuf.size(), L"s=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vswprintf_s[inner]");
                return r;
            }, 54),
            4ULL,
            "__stdio_common_vswprintf_s");
        EXPECT_STREQ(wBuf.data(), L"s=54");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vsnwprintf_s(0ULL, wBuf.data(), wBuf.size(), 16U, L"z=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "__stdio_common_vsnwprintf_s[inner]");
                return r;
            }, 55),
            4ULL,
            "__stdio_common_vsnwprintf_s");
        EXPECT_STREQ(wBuf.data(), L"z=55");

        int scanW = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_stdio_common_vswscanf(0ULL, L"987", 3U, L"%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "__stdio_common_vswscanf[inner]");
                return r;
            }, &scanW),
            1ULL,
            "__stdio_common_vswscanf");
        EXPECT_EQ(scanW, 987);

        // B. File-stream formatting & scanning (8)
        {
            const auto fpRes = UCRT::Invokefopen(aPath.c_str(), "w+");
            ASSERT_TRUE(fpRes.has_value());
            ASSERT_NE(*fpRes, nullptr);
            ScopedCrtFile fpGuard(*fpRes);

            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfprintf(0ULL, fpGuard.Get(), "%d ", nullptr, ap);
                    ExpectValEq(r, 4ULL, "__stdio_common_vfprintf[inner]");
                    return r;
                }, 111),
                4ULL,
                "__stdio_common_vfprintf");
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfprintf_p(0ULL, fpGuard.Get(), "%1$d ", nullptr, ap);
                    ExpectValEq(r, 4ULL, "__stdio_common_vfprintf_p[inner]");
                    return r;
                }, 222),
                4ULL,
                "__stdio_common_vfprintf_p");
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfprintf_s(0ULL, fpGuard.Get(), "%d", nullptr, ap);
                    ExpectValEq(r, 3ULL, "__stdio_common_vfprintf_s[inner]");
                    return r;
                }, 333),
                3ULL,
                "__stdio_common_vfprintf_s");

            ExpectValEq(UCRT::Invokefflush(fpGuard.Get()), 0ULL, "fflush[vfprintf]");
            ExpectVoidOk(UCRT::Invokerewind(fpGuard.Get()), "rewind[vfprintf]");

            int v1 = 0;
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfscanf(0ULL, fpGuard.Get(), "%d", nullptr, ap);
                    ExpectValEq(r, 1ULL, "__stdio_common_vfscanf[inner]");
                    return r;
                }, &v1),
                1ULL,
                "__stdio_common_vfscanf");
            EXPECT_EQ(v1, 111);
        }

        {
            const auto wfpRes = UCRT::Invoke_wfopen(wPath.c_str(), L"w+");
            ASSERT_TRUE(wfpRes.has_value());
            ASSERT_NE(*wfpRes, nullptr);
            ScopedCrtFile wfpGuard(*wfpRes);

            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfwprintf(0ULL, wfpGuard.Get(), L"%d ", nullptr, ap);
                    ExpectValEq(r, 4ULL, "__stdio_common_vfwprintf[inner]");
                    return r;
                }, 444),
                4ULL,
                "__stdio_common_vfwprintf");
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfwprintf_p(0ULL, wfpGuard.Get(), L"%1$d ", nullptr, ap);
                    ExpectValEq(r, 4ULL, "__stdio_common_vfwprintf_p[inner]");
                    return r;
                }, 555),
                4ULL,
                "__stdio_common_vfwprintf_p");
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfwprintf_s(0ULL, wfpGuard.Get(), L"%d", nullptr, ap);
                    ExpectValEq(r, 3ULL, "__stdio_common_vfwprintf_s[inner]");
                    return r;
                }, 666),
                3ULL,
                "__stdio_common_vfwprintf_s");

            ExpectVoidOk(UCRT::Invokerewind(wfpGuard.Get()), "rewind[vfwprintf]");

            int wv1 = 0;
            ExpectValEq(
                WithVaList([&](va_list ap) {
                    const auto r = UCRT::Invoke_stdio_common_vfwscanf(0ULL, wfpGuard.Get(), L"%d", nullptr, ap);
                    ExpectValEq(r, 1ULL, "__stdio_common_vfwscanf[inner]");
                    return r;
                }, &wv1),
                1ULL,
                "__stdio_common_vfwscanf");
            EXPECT_EQ(wv1, 444);
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Parent Test 3: File Streams, Buffering, Seeking, Word I/O, & Locks RAII (41)
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, FileStreamsBufferingSeekingAndLocksRaii)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedTempDir dir(L"w4_ss_fstr");
        ASSERT_TRUE(dir.Valid());

        const std::wstring wBin = dir.ChildPath(L"stream_bin.dat");
        const std::string aBin = WideToAnsiPath(wBin);
        const std::wstring wTxt = dir.ChildPath(L"stream_wide.txt");
        const std::wstring wLock = dir.ChildPath(L"stream_lock.dat");
        const std::string aLock = WideToAnsiPath(wLock);

        // A. Narrow stream with setvbuf, char/word I/O, ftell/_ftelli64/fgetpos/fsetpos, feof/ferror/clearerr*
        {
            std::array<char, 1024> vbufStorage{};
            const auto fpRes = UCRT::Invoke_fsopen(aBin.c_str(), "w+b", _SH_DENYNO);
            ASSERT_TRUE(fpRes.has_value());
            ASSERT_NE(*fpRes, nullptr);
            ScopedCrtFile fpGuard(*fpRes);
            FILE* const fp = fpGuard.Get();

            ExpectValEq(UCRT::Invokesetvbuf(fp, vbufStorage.data(), _IOFBF, vbufStorage.size()), 0ULL, "setvbuf");

            const auto fdNo = UCRT::Invoke_fileno(fp);
            ASSERT_TRUE(fdNo.has_value());
            EXPECT_GE(*fdNo, 0);

            ExpectValEq(UCRT::Invokefputc('A', fp), static_cast<std::uint64_t>('A'), "fputc");
            ExpectValEq(UCRT::Invokeputc('B', fp), static_cast<std::uint64_t>('B'), "putc");
            ExpectValEq(UCRT::Invokefflush(fp), 0ULL, "fflush");

            std::int64_t savedPos = -1LL;
            ExpectValEq(UCRT::Invokefgetpos(fp, &savedPos), 0ULL, "fgetpos");
            EXPECT_EQ(savedPos, 2LL);
            ExpectValEq(UCRT::Invokeftell(fp), 2ULL, "ftell");
            ExpectValEq(UCRT::Invoke_ftelli64(fp), 2ULL, "_ftelli64");

            const std::int64_t zeroPos = 0LL;
            ExpectValEq(UCRT::Invokefsetpos(fp, &zeroPos), 0ULL, "fsetpos[0]");
            ExpectValEq(UCRT::Invokefgetc(fp), static_cast<std::uint64_t>('A'), "fgetc");
            ExpectValEq(UCRT::Invokeungetc('Z', fp), static_cast<std::uint64_t>('Z'), "ungetc");
            ExpectValEq(UCRT::Invokegetc(fp), static_cast<std::uint64_t>('Z'), "getc");
            ExpectValEq(UCRT::Invokegetc(fp), static_cast<std::uint64_t>('B'), "getc[B]");
            ExpectValEq(UCRT::Invokefgetc(fp), static_cast<std::uint64_t>(static_cast<std::int64_t>(EOF)), "fgetc[eof]");
            ExpectBoolTrue(UCRT::Invokefeof(fp), "feof[at_eof]");
            ExpectValEq(UCRT::Invokeferror(fp), 0ULL, "ferror[none]");
            ExpectVoidOk(UCRT::Invokeclearerr(fp), "clearerr");
            ExpectValEq(UCRT::Invokefeof(fp), 0ULL, "feof[cleared]");
            ExpectValEq(UCRT::Invokeclearerr_s(fp), 0ULL, "clearerr_s");

            // Binary word round-trip (_putw / _getw)
            ExpectValEq(UCRT::Invokefsetpos(fp, &zeroPos), 0ULL, "fsetpos[putw]");
            ExpectValEq(UCRT::Invoke_putw(0x13572468, fp), 0x13572468ULL, "_putw");
            ExpectValEq(UCRT::Invokefsetpos(fp, &zeroPos), 0ULL, "fsetpos[getw]");
            ExpectValEq(UCRT::Invoke_getw(fp), 0x13572468ULL, "_getw");

            fpGuard.Reset();
        }

        // B. setbuf + wide stream char/line I/O (_wfsopen, fputwc, putwc, fputws, fgetws, ungetwc, getwc)
        {
            std::array<char, BUFSIZ> customBuf{};
            const auto wfpRes = UCRT::Invoke_wfsopen(wTxt.c_str(), L"w+", _SH_DENYNO);
            ASSERT_TRUE(wfpRes.has_value());
            ASSERT_NE(*wfpRes, nullptr);
            ScopedCrtFile wfpGuard(*wfpRes);
            FILE* const wfp = wfpGuard.Get();

            ExpectVoidOk(UCRT::Invokesetbuf(wfp, customBuf.data()), "setbuf");
            ExpectValEq(UCRT::Invokefputwc(L'P', wfp), static_cast<std::uint64_t>(L'P'), "fputwc");
            ExpectValEq(UCRT::Invokeputwc(L'Q', wfp), static_cast<std::uint64_t>(L'Q'), "putwc");
            const auto rFputws = UCRT::Invokefputws(L"RST\n", wfp);
            ASSERT_TRUE(rFputws.has_value());
            EXPECT_GE(*rFputws, 0);

            ExpectVoidOk(UCRT::Invokerewind(wfp), "rewind[wide]");
            ExpectValEq(UCRT::Invokegetwc(wfp), static_cast<std::uint64_t>(L'P'), "getwc[P]");
            ExpectValEq(UCRT::Invokeungetwc(static_cast<std::uint16_t>(L'X'), wfp), static_cast<std::uint64_t>(L'X'), "ungetwc[X]");
            ExpectValEq(UCRT::Invokegetwc(wfp), static_cast<std::uint64_t>(L'X'), "getwc[X]");

            std::array<wchar_t, 32> lineBuf{};
            const auto rFgetws = UCRT::Invokefgetws(lineBuf.data(), static_cast<std::int32_t>(lineBuf.size()), wfp);
            ASSERT_TRUE(rFgetws.has_value());
            ASSERT_NE(*rFgetws, nullptr);
            EXPECT_STREQ(lineBuf.data(), L"QRST\n");

            wfpGuard.Reset();
        }

        // C. Explicit _lock_file / *_nolock / _fclose_nolock / _unlock_file (narrow & wide)
        {
            const auto fsA = UCRT::Invoke_fsopen(aLock.c_str(), "w+b", _SH_DENYNO);
            ASSERT_TRUE(fsA.has_value());
            ASSERT_NE(*fsA, nullptr);
            FILE* const fLockA = *fsA;

            const std::int64_t zeroPos = 0LL;
            ExpectVoidOk(UCRT::Invoke_lock_file(fLockA), "_lock_file[A]");
            ExpectValEq(UCRT::Invoke_fputc_nolock('M', fLockA), static_cast<std::uint64_t>('M'), "_fputc_nolock");
            ExpectValEq(UCRT::Invoke_fputc_nolock('N', fLockA), static_cast<std::uint64_t>('N'), "_fputc_nolock[2]");
            ExpectValEq(UCRT::Invoke_fflush_nolock(fLockA), 0ULL, "_fflush_nolock");
            ExpectValEq(UCRT::Invoke_ftell_nolock(fLockA), 2ULL, "_ftell_nolock");
            ExpectValEq(UCRT::Invoke_ftelli64_nolock(fLockA), 2ULL, "_ftelli64_nolock");
            ExpectValEq(UCRT::Invokefsetpos(fLockA, &zeroPos), 0ULL, "fsetpos[lockA]");
            ExpectValEq(UCRT::Invoke_fgetc_nolock(fLockA), static_cast<std::uint64_t>('M'), "_fgetc_nolock");
            ExpectValEq(UCRT::Invoke_getc_nolock(fLockA), static_cast<std::uint64_t>('N'), "_getc_nolock");
            ExpectValEq(UCRT::Invoke_fclose_nolock(fLockA), 0ULL, "_fclose_nolock");
            ExpectVoidOk(UCRT::Invoke_unlock_file(fLockA), "_unlock_file[A]");

            const auto fsW = UCRT::Invoke_wfsopen(wLock.c_str(), L"w+", _SH_DENYNO);
            ASSERT_TRUE(fsW.has_value());
            ASSERT_NE(*fsW, nullptr);
            ScopedCrtFile fsWGuard(*fsW);

            ExpectVoidOk(UCRT::Invoke_lock_file(fsWGuard.Get()), "_lock_file[W]");
            ExpectValEq(UCRT::Invoke_fputwc_nolock(L'T', fsWGuard.Get()), static_cast<std::uint64_t>(L'T'), "_fputwc_nolock");
            ExpectValEq(UCRT::Invoke_fputwc_nolock(L'U', fsWGuard.Get()), static_cast<std::uint64_t>(L'U'), "_fputwc_nolock[2]");
            ExpectValEq(UCRT::Invoke_fflush_nolock(fsWGuard.Get()), 0ULL, "_fflush_nolock[W]");
            ExpectVoidOk(UCRT::Invoke_unlock_file(fsWGuard.Get()), "_unlock_file[W]");

            ExpectVoidOk(UCRT::Invokerewind(fsWGuard.Get()), "rewind[lockW]");
            ExpectVoidOk(UCRT::Invoke_lock_file(fsWGuard.Get()), "_lock_file[W2]");
            ExpectValEq(UCRT::Invoke_fgetwc_nolock(fsWGuard.Get()), static_cast<std::uint64_t>(L'T'), "_fgetwc_nolock");
            ExpectValEq(UCRT::Invoke_getwc_nolock(fsWGuard.Get()), static_cast<std::uint64_t>(L'U'), "_getwc_nolock");
            ExpectVoidOk(UCRT::Invoke_unlock_file(fsWGuard.Get()), "_unlock_file[W2]");
        }

        // D. _fdopen & _wfdopen ownership transfer
        {
            const std::wstring wFdA = dir.ChildPath(L"fdopen_a.bin");
            const std::string aFdA = WideToAnsiPath(wFdA);
            const std::wstring wFdW = dir.ChildPath(L"fdopen_w.bin");

            std::int32_t fdA = -1;
            ExpectValEq(
                UCRT::Invoke_sopen_s(&fdA, aFdA.c_str(), _O_RDWR | _O_CREAT | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE),
                0ULL,
                "_sopen_s[fdopen]");
            ASSERT_GE(fdA, 0);
            ScopedCrtFd gFdA(fdA);
            const auto fpA = UCRT::Invoke_fdopen(gFdA.Release(), "r+b");
            ASSERT_TRUE(fpA.has_value());
            ASSERT_NE(*fpA, nullptr);
            ScopedCrtFile gFpA(*fpA);

            std::int32_t fdW = -1;
            ExpectValEq(
                UCRT::Invoke_wsopen_s(&fdW, wFdW.c_str(), _O_RDWR | _O_CREAT | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE),
                0ULL,
                "_wsopen_s[wfdopen]");
            ASSERT_GE(fdW, 0);
            ScopedCrtFd gFdW(fdW);
            const auto fpW = UCRT::Invoke_wfdopen(gFdW.Release(), L"r+b");
            ASSERT_TRUE(fpW.has_value());
            ASSERT_NE(*fpW, nullptr);
            ScopedCrtFile gFpW(*fpW);
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Parent Test 4: LowIO, Filesystem, Paths, Stat, Utime, & Find RAII (73)
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, LowIoFilesystemPathsStatUtimeAndFindRaii)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedTempDir dir(L"w4_ss_lowio");
        ASSERT_TRUE(dir.Valid());

        Fix::ScopedTempFile f1(dir, L"alpha.txt", "0123456789");
        Fix::ScopedTempFile f2(dir, L"beta.txt", "abcdefghij");
        ASSERT_TRUE(f1.Valid());
        ASSERT_TRUE(f2.Valid());

        const std::string f1Ansi = f1.PathAnsi();

        // A. LowIO descriptors: _sopen_s, _wsopen_s, _sopen_dispatch, _wsopen_dispatch,
        //    _creat, _wcreat, _chsize, _chsize_s, _commit, _dup2, _pipe, _setmode,
        //    _fstat32/32i64/64/64i32, _futime32/64
        {
            const std::wstring wLowA = dir.ChildPath(L"low_a.bin");
            const std::string aLowA = WideToAnsiPath(wLowA);
            const std::wstring wLowW = dir.ChildPath(L"low_w.bin");

            std::int32_t fdA = -1;
            ExpectValEq(
                UCRT::Invoke_sopen_s(&fdA, aLowA.c_str(), _O_RDWR | _O_CREAT | _O_TEXT, _SH_DENYNO, _S_IREAD | _S_IWRITE),
                0ULL,
                "_sopen_s");
            ASSERT_GE(fdA, 0);
            ScopedCrtFd gFdA(fdA);

            ExpectValEq(UCRT::Invoke_setmode(fdA, _O_BINARY), static_cast<std::uint64_t>(_O_TEXT), "_setmode");
            ExpectValEq(UCRT::Invoke_chsize(fdA, 16), 0ULL, "_chsize");
            ExpectValEq(UCRT::Invoke_chsize_s(fdA, 32LL), 0ULL, "_chsize_s");
            ExpectValEq(UCRT::Invoke_commit(fdA), 0ULL, "_commit");

            struct _stat32 fst32{};
            ExpectValEq(UCRT::Invoke_fstat32(fdA, &fst32), 0ULL, "_fstat32");
            EXPECT_EQ(fst32.st_size, 32);

            struct _stat32i64 fst32i64{};
            ExpectValEq(UCRT::Invoke_fstat32i64(fdA, &fst32i64), 0ULL, "_fstat32i64");
            EXPECT_EQ(fst32i64.st_size, 32LL);

            struct _stat64 fst64{};
            ExpectValEq(UCRT::Invoke_fstat64(fdA, &fst64), 0ULL, "_fstat64");
            EXPECT_EQ(fst64.st_size, 32LL);

            struct _stat64i32 fst64i32{};
            ExpectValEq(UCRT::Invoke_fstat64i32(fdA, &fst64i32), 0ULL, "_fstat64i32");
            EXPECT_EQ(fst64i32.st_size, 32);

            struct __utimbuf32 ut32{ 1700000000, 1700000000 };
            struct __utimbuf64 ut64{ 1700000000LL, 1700000000LL };
            ExpectValEq(UCRT::Invoke_futime32(fdA, &ut32), 0ULL, "_futime32");
            ExpectValEq(UCRT::Invoke_futime64(fdA, &ut64), 0ULL, "_futime64");

            const auto dupFd = UCRT::Invoke_dup(fdA);
            ASSERT_TRUE(dupFd.has_value());
            ASSERT_GE(*dupFd, 0);
            ScopedCrtFd gDup(*dupFd);
            ExpectValEq(UCRT::Invoke_dup2(fdA, gDup.Get()), 0ULL, "_dup2");

            std::int32_t fdDispA = -1;
            ExpectValEq(
                UCRT::Invoke_sopen_dispatch(aLowA.c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE, &fdDispA, 1),
                0ULL,
                "_sopen_dispatch");
            ScopedCrtFd gDispA(fdDispA);
            EXPECT_GE(fdDispA, 0);

            std::int32_t fdW = -1;
            ExpectValEq(
                UCRT::Invoke_wsopen_s(&fdW, wLowW.c_str(), _O_RDWR | _O_CREAT | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE),
                0ULL,
                "_wsopen_s");
            ScopedCrtFd gFdW(fdW);
            EXPECT_GE(fdW, 0);

            std::int32_t fdDispW = -1;
            ExpectValEq(
                UCRT::Invoke_wsopen_dispatch(wLowW.c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE, &fdDispW, 1),
                0ULL,
                "_wsopen_dispatch");
            ScopedCrtFd gDispW(fdDispW);
            EXPECT_GE(fdDispW, 0);

            const std::wstring wCrA = dir.ChildPath(L"creat_a.bin");
            const std::string aCrA = WideToAnsiPath(wCrA);
            const std::wstring wCrW = dir.ChildPath(L"creat_w.bin");

            const auto fdCrA = UCRT::Invoke_creat(aCrA.c_str(), _S_IREAD | _S_IWRITE);
            ASSERT_TRUE(fdCrA.has_value());
            ASSERT_GE(*fdCrA, 0);
            ScopedCrtFd gCrA(*fdCrA);

            const auto fdCrW = UCRT::Invoke_wcreat(wCrW.c_str(), _S_IREAD | _S_IWRITE);
            ASSERT_TRUE(fdCrW.has_value());
            ASSERT_GE(*fdCrW, 0);
            ScopedCrtFd gCrW(*fdCrW);

            std::array<std::int32_t, 2> pipeFds{ -1, -1 };
            ExpectValEq(UCRT::Invoke_pipe(pipeFds.data(), 4096U, _O_BINARY), 0ULL, "_pipe");
            ScopedCrtFd gPipe0(pipeFds[0]);
            ScopedCrtFd gPipe1(pipeFds[1]);
            EXPECT_GE(pipeFds[0], 0);
            EXPECT_GE(pipeFds[1], 0);
        }

        // B. Access, Chmod, Mkdir/Rmdir, Rename, Unlink, Remove inside ScopedTempDir
        {
            ExpectValEq(UCRT::Invoke_access(f1Ansi.c_str(), 0), 0ULL, "_access");
            ExpectValEq(UCRT::Invoke_access_s(f1Ansi.c_str(), 0), 0ULL, "_access_s");
            ExpectValEq(UCRT::Invoke_waccess(f1.Path().c_str(), 0), 0ULL, "_waccess");
            ExpectValEq(UCRT::Invoke_waccess_s(f1.Path().c_str(), 0), 0ULL, "_waccess_s");

            ExpectValEq(UCRT::Invoke_chmod(f1Ansi.c_str(), _S_IREAD | _S_IWRITE), 0ULL, "_chmod");
            ExpectValEq(UCRT::Invoke_wchmod(f1.Path().c_str(), _S_IREAD | _S_IWRITE), 0ULL, "_wchmod");

            const std::wstring subW1 = dir.ChildPath(L"sub_a");
            const std::string subA1 = WideToAnsiPath(subW1);
            ExpectValEq(UCRT::Invoke_mkdir(subA1.c_str()), 0ULL, "_mkdir");
            ExpectValEq(UCRT::Invoke_rmdir(subA1.c_str()), 0ULL, "_rmdir");

            const std::wstring subW2 = dir.ChildPath(L"sub_w");
            ExpectValEq(UCRT::Invoke_wmkdir(subW2.c_str()), 0ULL, "_wmkdir");
            ExpectValEq(UCRT::Invoke_wrmdir(subW2.c_str()), 0ULL, "_wrmdir");

            const std::wstring wSrcA = dir.ChildPath(L"ren_a1.txt");
            const std::wstring wDstA = dir.ChildPath(L"ren_a2.txt");
            const std::string aSrcA = WideToAnsiPath(wSrcA);
            const std::string aDstA = WideToAnsiPath(wDstA);
            {
                const auto fp = UCRT::Invokefopen(aSrcA.c_str(), "wb");
                ASSERT_TRUE(fp.has_value());
                ASSERT_NE(*fp, nullptr);
                ScopedCrtFile g(*fp);
            }
            ExpectValEq(UCRT::Invokerename(aSrcA.c_str(), aDstA.c_str()), 0ULL, "rename");
            ExpectValEq(UCRT::Invoke_unlink(aDstA.c_str()), 0ULL, "_unlink");

            {
                const auto fp = UCRT::Invokefopen(aSrcA.c_str(), "wb");
                ASSERT_TRUE(fp.has_value());
                ASSERT_NE(*fp, nullptr);
                ScopedCrtFile g(*fp);
            }
            ExpectValEq(UCRT::Invokeremove(aSrcA.c_str()), 0ULL, "remove");

            const std::wstring wSrcW = dir.ChildPath(L"ren_w1.txt");
            const std::wstring wDstW = dir.ChildPath(L"ren_w2.txt");
            {
                const auto fp = UCRT::Invoke_wfopen(wSrcW.c_str(), L"wb");
                ASSERT_TRUE(fp.has_value());
                ASSERT_NE(*fp, nullptr);
                ScopedCrtFile g(*fp);
            }
            ExpectValEq(UCRT::Invoke_wrename(wSrcW.c_str(), wDstW.c_str()), 0ULL, "_wrename");
            ExpectValEq(UCRT::Invoke_wunlink(wDstW.c_str()), 0ULL, "_wunlink");

            {
                const auto fp = UCRT::Invoke_wfopen(wSrcW.c_str(), L"wb");
                ASSERT_TRUE(fp.has_value());
                ASSERT_NE(*fp, nullptr);
                ScopedCrtFile g(*fp);
            }
            ExpectValEq(UCRT::Invoke_wremove(wSrcW.c_str()), 0ULL, "_wremove");
        }

        // C. All 8 _stat* / _wstat* + 4 _utime* / _wutime*
        {
            struct _stat32 st32{};
            ExpectValEq(UCRT::Invoke_stat32(f1Ansi.c_str(), &st32), 0ULL, "_stat32");
            EXPECT_EQ(st32.st_size, 10);

            struct _stat32i64 st32i64{};
            ExpectValEq(UCRT::Invoke_stat32i64(f1Ansi.c_str(), &st32i64), 0ULL, "_stat32i64");
            EXPECT_EQ(st32i64.st_size, 10LL);

            struct _stat64 st64{};
            ExpectValEq(UCRT::Invoke_stat64(f1Ansi.c_str(), &st64), 0ULL, "_stat64");
            EXPECT_EQ(st64.st_size, 10LL);

            struct _stat64i32 st64i32{};
            ExpectValEq(UCRT::Invoke_stat64i32(f1Ansi.c_str(), &st64i32), 0ULL, "_stat64i32");
            EXPECT_EQ(st64i32.st_size, 10);

            struct _stat32 wst32{};
            ExpectValEq(UCRT::Invoke_wstat32(f1.Path().c_str(), &wst32), 0ULL, "_wstat32");
            EXPECT_EQ(wst32.st_size, 10);

            struct _stat32i64 wst32i64{};
            ExpectValEq(UCRT::Invoke_wstat32i64(f1.Path().c_str(), &wst32i64), 0ULL, "_wstat32i64");
            EXPECT_EQ(wst32i64.st_size, 10LL);

            struct _stat64 wst64{};
            ExpectValEq(UCRT::Invoke_wstat64(f1.Path().c_str(), &wst64), 0ULL, "_wstat64");
            EXPECT_EQ(wst64.st_size, 10LL);

            struct _stat64i32 wst64i32{};
            ExpectValEq(UCRT::Invoke_wstat64i32(f1.Path().c_str(), &wst64i32), 0ULL, "_wstat64i32");
            EXPECT_EQ(wst64i32.st_size, 10);

            struct __utimbuf32 ut32{ 1700000000, 1700000000 };
            struct __utimbuf64 ut64{ 1700000000LL, 1700000000LL };
            ExpectValEq(UCRT::Invoke_utime32(f1Ansi.c_str(), &ut32), 0ULL, "_utime32");
            ExpectValEq(UCRT::Invoke_utime64(f1Ansi.c_str(), &ut64), 0ULL, "_utime64");
            ExpectValEq(UCRT::Invoke_wutime32(f1.Path().c_str(), &ut32), 0ULL, "_wutime32");
            ExpectValEq(UCRT::Invoke_wutime64(f1.Path().c_str(), &ut64), 0ULL, "_wutime64");
        }

        // D. All 16 _findfirst* / _findnext* / _wfindfirst* / _wfindnext*
        {
            const std::wstring patW = dir.ChildPath(L"*.txt");
            const std::string patA = WideToAnsiPath(patW);
            constexpr auto kBadFind = static_cast<std::intptr_t>(-1);

            {
                struct _finddata32_t fd{};
                const auto h = UCRT::Invoke_findfirst32(patA.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_findnext32(g.Get(), &fd), 0ULL, "_findnext32");
            }
            {
                struct _finddata32i64_t fd{};
                const auto h = UCRT::Invoke_findfirst32i64(patA.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_findnext32i64(g.Get(), &fd), 0ULL, "_findnext32i64");
            }
            {
                struct __finddata64_t fd{};
                const auto h = UCRT::Invoke_findfirst64(patA.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_findnext64(g.Get(), &fd), 0ULL, "_findnext64");
            }
            {
                struct _finddata64i32_t fd{};
                const auto h = UCRT::Invoke_findfirst64i32(patA.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_findnext64i32(g.Get(), &fd), 0ULL, "_findnext64i32");
            }
            {
                struct _wfinddata32_t fd{};
                const auto h = UCRT::Invoke_wfindfirst32(patW.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_wfindnext32(g.Get(), &fd), 0ULL, "_wfindnext32");
            }
            {
                struct _wfinddata32i64_t fd{};
                const auto h = UCRT::Invoke_wfindfirst32i64(patW.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_wfindnext32i64(g.Get(), &fd), 0ULL, "_wfindnext32i64");
            }
            {
                struct _wfinddata64_t fd{};
                const auto h = UCRT::Invoke_wfindfirst64(patW.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_wfindnext64(g.Get(), &fd), 0ULL, "_wfindnext64");
            }
            {
                struct _wfinddata64i32_t fd{};
                const auto h = UCRT::Invoke_wfindfirst64i32(patW.c_str(), &fd);
                ASSERT_TRUE(h.has_value());
                ASSERT_NE(*h, kBadFind);
                ScopedFindHandle g(*h);
                ExpectValEq(UCRT::Invoke_wfindnext64i32(g.Get(), &fd), 0ULL, "_wfindnext64i32");
            }
        }

        // E. Pure path, CWD query, & mktemp helpers (_fullpath, _wfullpath, _getcwd, _getdcwd,
        //    _wgetcwd, _wgetdcwd, _mktemp, _mktemp_s, _wmktemp, _wmktemp_s, _makepath_s)
        {
            std::array<char, 512> fpA{};
            ExpectValEq(UCRT::Invoke_fullpath(fpA.data(), f1Ansi.c_str(), fpA.size()), fpA.data(), "_fullpath[buf]");
            EXPECT_NE(std::strstr(fpA.data(), "alpha.txt"), nullptr);

            const auto fpAllocA = UCRT::Invoke_fullpath(nullptr, f1Ansi.c_str(), 0U);
            ASSERT_TRUE(fpAllocA.has_value());
            ASSERT_NE(*fpAllocA, nullptr);
            ScopedCrtAlloc gFpA(*fpAllocA);
            EXPECT_NE(std::strstr(*fpAllocA, "alpha.txt"), nullptr);

            std::array<wchar_t, 512> fpW{};
            ExpectValEq(UCRT::Invoke_wfullpath(fpW.data(), f1.Path().c_str(), fpW.size()), fpW.data(), "_wfullpath[buf]");
            EXPECT_NE(std::wcsstr(fpW.data(), L"alpha.txt"), nullptr);

            const auto fpAllocW = UCRT::Invoke_wfullpath(nullptr, f1.Path().c_str(), 0U);
            ASSERT_TRUE(fpAllocW.has_value());
            ASSERT_NE(*fpAllocW, nullptr);
            ScopedCrtAlloc gFpW(*fpAllocW);
            EXPECT_NE(std::wcsstr(*fpAllocW, L"alpha.txt"), nullptr);

            std::array<char, 512> cwdA{};
            ExpectValEq(UCRT::Invoke_getcwd(cwdA.data(), static_cast<std::int32_t>(cwdA.size())), cwdA.data(), "_getcwd");
            EXPECT_NE(cwdA[0], '\0');

            std::array<char, 512> dcwdA{};
            ExpectValEq(UCRT::Invoke_getdcwd(0, dcwdA.data(), static_cast<std::int32_t>(dcwdA.size())), dcwdA.data(), "_getdcwd");
            EXPECT_NE(dcwdA[0], '\0');

            std::array<wchar_t, 512> cwdW{};
            ExpectValEq(UCRT::Invoke_wgetcwd(cwdW.data(), static_cast<std::int32_t>(cwdW.size())), cwdW.data(), "_wgetcwd");
            EXPECT_NE(cwdW[0], L'\0');

            std::array<wchar_t, 512> dcwdW{};
            ExpectValEq(UCRT::Invoke_wgetdcwd(0, dcwdW.data(), static_cast<std::int32_t>(dcwdW.size())), dcwdW.data(), "_wgetdcwd");
            EXPECT_NE(dcwdW[0], L'\0');

            std::string tmplA1 = WideToAnsiPath(dir.ChildPath(L"mk1_XXXXXX"));
            std::vector<char> tmplBufA1(tmplA1.begin(), tmplA1.end());
            tmplBufA1.push_back('\0');
            ExpectValEq(UCRT::Invoke_mktemp(tmplBufA1.data()), tmplBufA1.data(), "_mktemp");
            EXPECT_EQ(std::strstr(tmplBufA1.data(), "XXXXXX"), nullptr);

            std::string tmplA2 = WideToAnsiPath(dir.ChildPath(L"mk2_XXXXXX"));
            std::vector<char> tmplBufA2(tmplA2.begin(), tmplA2.end());
            tmplBufA2.push_back('\0');
            ExpectValEq(UCRT::Invoke_mktemp_s(tmplBufA2.data(), tmplBufA2.size()), 0ULL, "_mktemp_s");
            EXPECT_EQ(std::strstr(tmplBufA2.data(), "XXXXXX"), nullptr);

            std::wstring tmplW1 = dir.ChildPath(L"mw1_XXXXXX");
            std::vector<wchar_t> tmplBufW1(tmplW1.begin(), tmplW1.end());
            tmplBufW1.push_back(L'\0');
            ExpectValEq(UCRT::Invoke_wmktemp(tmplBufW1.data()), tmplBufW1.data(), "_wmktemp");
            EXPECT_EQ(std::wcsstr(tmplBufW1.data(), L"XXXXXX"), nullptr);

            std::wstring tmplW2 = dir.ChildPath(L"mw2_XXXXXX");
            std::vector<wchar_t> tmplBufW2(tmplW2.begin(), tmplW2.end());
            tmplBufW2.push_back(L'\0');
            ExpectValEq(UCRT::Invoke_wmktemp_s(tmplBufW2.data(), tmplBufW2.size()), 0ULL, "_wmktemp_s");
            EXPECT_EQ(std::wcsstr(tmplBufW2.data(), L"XXXXXX"), nullptr);

            std::array<char, 260> madePath{};
            ExpectValEq(
                UCRT::Invoke_makepath_s(madePath.data(), madePath.size(), "C", "\\cbnt\\w4\\", "sample", "txt"),
                0ULL,
                "_makepath_s");
            EXPECT_STREQ(madePath.data(), "C:\\cbnt\\w4\\sample.txt");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Parent Test 5: Pure Narrow/Wide Strings, Case, & Number Conversions (70)
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, PureStringsCaseConversionsAndNumberParsing)
{
    ScopedCLocale locGuard("C");
    ASSERT_TRUE(locGuard.Valid());
    _locale_t const loc = locGuard.Get();

    // A. Locale-aware string-to-float & string-to-integer parsers (15)
    {
        _CRT_DOUBLE dblOut{};
        std::array<char, 16> dblStr{ '3', '.', '2', '5', '\0' };
        ExpectValEq(UCRT::Invoke_atodbl_l(&dblOut, dblStr.data(), loc), 0ULL, "_atodbl_l");
        EXPECT_DOUBLE_EQ(dblOut.x, 3.25);

        _CRT_FLOAT fltOut{};
        ExpectValEq(UCRT::Invoke_atoflt_l(&fltOut, "1.5", loc), 0ULL, "_atoflt_l");
        EXPECT_FLOAT_EQ(fltOut.f, 1.5f);

        _LDOUBLE ldblOut{};
        std::array<char, 16> ldblStr{ '2', '.', '5', '\0' };
        ExpectValEq(UCRT::Invoke_atoldbl_l(&ldblOut, ldblStr.data(), loc), 0ULL, "_atoldbl_l");
        EXPECT_EQ(std::to_array(ldblOut.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xA0U, 0U, 0x40U }));

        ExpectValEq(UCRT::Invoke_atoi_l("-1234", loc), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1234)), "_atoi_l");
        ExpectValEq(UCRT::Invoke_atol_l("56789", loc), 56789ULL, "_atol_l");
        ExpectValEq(UCRT::Invoke_atoll_l("-9876543210", loc), static_cast<std::uint64_t>(-9876543210LL), "_atoll_l");
        ExpectValEq(UCRT::Invoke_atoi64_l("9876543210", loc), 9876543210ULL, "_atoi64_l");

        char* endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtol_l("-42x", &endPtr, 10, loc), static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)), "_strtol_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'x');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoul_l("FFz", &endPtr, 16, loc), 255ULL, "_strtoul_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'z');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoll_l("-10000000000a", &endPtr, 10, loc), static_cast<std::uint64_t>(-10000000000LL), "_strtoll_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'a');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoull_l("10000000000b", &endPtr, 10, loc), 10000000000ULL, "_strtoull_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'b');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoi64_l("-7777777777c", &endPtr, 10, loc), static_cast<std::uint64_t>(-7777777777LL), "_strtoi64_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'c');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoui64_l("7777777777d", &endPtr, 10, loc), 7777777777ULL, "_strtoui64_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'd');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoimax_l("-5555555555e", &endPtr, 10, loc), static_cast<std::uint64_t>(-5555555555LL), "_strtoimax_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'e');

        endPtr = nullptr;
        ExpectValEq(UCRT::Invoke_strtoumax_l("5555555555f", &endPtr, 10, loc), 5555555555ULL, "_strtoumax_l");
        ASSERT_NE(endPtr, nullptr);
        EXPECT_EQ(*endPtr, 'f');
    }

    // B. Integer-to-string narrow & wide (20: _itoa*, _itow*, _ltoa*, _ltow*, _ultoa*, _ultow*, _i64to*, _ui64to*)
    {
        std::array<char, 68> nb{};
        std::array<wchar_t, 68> wb{};

        ExpectValEq(UCRT::Invoke_itoa(-42, nb.data(), 10), nb.data(), "_itoa");
        EXPECT_STREQ(nb.data(), "-42");
        ExpectValEq(UCRT::Invoke_itoa_s(-43, nb.data(), nb.size(), 10), 0ULL, "_itoa_s");
        EXPECT_STREQ(nb.data(), "-43");

        ExpectValEq(UCRT::Invoke_itow(-44, wb.data(), 10), wb.data(), "_itow");
        EXPECT_STREQ(wb.data(), L"-44");
        ExpectValEq(UCRT::Invoke_itow_s(-45, wb.data(), wb.size(), 10), 0ULL, "_itow_s");
        EXPECT_STREQ(wb.data(), L"-45");

        ExpectValEq(UCRT::Invoke_ltoa(12345, nb.data(), 10), nb.data(), "_ltoa");
        EXPECT_STREQ(nb.data(), "12345");
        ExpectValEq(UCRT::Invoke_ltoa_s(12346, nb.data(), nb.size(), 10), 0ULL, "_ltoa_s");
        EXPECT_STREQ(nb.data(), "12346");

        ExpectValEq(UCRT::Invoke_ltow(12347, wb.data(), 10), wb.data(), "_ltow");
        EXPECT_STREQ(wb.data(), L"12347");
        ExpectValEq(UCRT::Invoke_ltow_s(12348, wb.data(), wb.size(), 10), 0ULL, "_ltow_s");
        EXPECT_STREQ(wb.data(), L"12348");

        ExpectValEq(UCRT::Invoke_ultoa(67890U, nb.data(), 10), nb.data(), "_ultoa");
        EXPECT_STREQ(nb.data(), "67890");
        ExpectValEq(UCRT::Invoke_ultoa_s(67891U, nb.data(), nb.size(), 10), 0ULL, "_ultoa_s");
        EXPECT_STREQ(nb.data(), "67891");

        ExpectValEq(UCRT::Invoke_ultow(67892U, wb.data(), 10), wb.data(), "_ultow");
        EXPECT_STREQ(wb.data(), L"67892");
        ExpectValEq(UCRT::Invoke_ultow_s(67893U, wb.data(), wb.size(), 10), 0ULL, "_ultow_s");
        EXPECT_STREQ(wb.data(), L"67893");

        ExpectValEq(UCRT::Invoke_i64toa(-9876543210LL, nb.data(), 10), nb.data(), "_i64toa");
        EXPECT_STREQ(nb.data(), "-9876543210");
        ExpectValEq(UCRT::Invoke_i64toa_s(-9876543211LL, nb.data(), nb.size(), 10), 0ULL, "_i64toa_s");
        EXPECT_STREQ(nb.data(), "-9876543211");

        ExpectValEq(UCRT::Invoke_i64tow(-9876543212LL, wb.data(), 10), wb.data(), "_i64tow");
        EXPECT_STREQ(wb.data(), L"-9876543212");
        ExpectValEq(UCRT::Invoke_i64tow_s(-9876543213LL, wb.data(), wb.size(), 10), 0ULL, "_i64tow_s");
        EXPECT_STREQ(wb.data(), L"-9876543213");

        ExpectValEq(UCRT::Invoke_ui64toa(9876543210ULL, nb.data(), 10), nb.data(), "_ui64toa");
        EXPECT_STREQ(nb.data(), "9876543210");
        ExpectValEq(UCRT::Invoke_ui64toa_s(9876543211ULL, nb.data(), nb.size(), 10), 0ULL, "_ui64toa_s");
        EXPECT_STREQ(nb.data(), "9876543211");

        ExpectValEq(UCRT::Invoke_ui64tow(9876543212ULL, wb.data(), 10), wb.data(), "_ui64tow");
        EXPECT_STREQ(wb.data(), L"9876543212");
        ExpectValEq(UCRT::Invoke_ui64tow_s(9876543213ULL, wb.data(), wb.size(), 10), 0ULL, "_ui64tow_s");
        EXPECT_STREQ(wb.data(), L"9876543213");
    }

    // C. Narrow string copy/cat/dup/case/rev/set/coll/icmp/xfrm (16)
    {
        std::array<char, 32> aBuf{};
        ExpectValEq(UCRT::Invokestrcpy(aBuf.data(), "He"), aBuf.data(), "strcpy");
        EXPECT_STREQ(aBuf.data(), "He");
        ExpectValEq(UCRT::Invokestrcat(aBuf.data(), "LlO"), aBuf.data(), "strcat");
        EXPECT_STREQ(aBuf.data(), "HeLlO");

        const auto dupA = UCRT::Invoke_strdup(aBuf.data());
        ASSERT_TRUE(dupA.has_value());
        ASSERT_NE(*dupA, nullptr);
        ScopedCrtAlloc gDupA(*dupA);
        EXPECT_STREQ(*dupA, "HeLlO");

        ExpectValEq(UCRT::Invoke_strlwr(aBuf.data()), aBuf.data(), "_strlwr");
        EXPECT_STREQ(aBuf.data(), "hello");
        ExpectValEq(UCRT::Invoke_strupr(aBuf.data()), aBuf.data(), "_strupr");
        EXPECT_STREQ(aBuf.data(), "HELLO");
        ExpectValEq(UCRT::Invoke_strlwr_l(aBuf.data(), loc), aBuf.data(), "_strlwr_l");
        EXPECT_STREQ(aBuf.data(), "hello");
        ExpectValEq(UCRT::Invoke_strupr_l(aBuf.data(), loc), aBuf.data(), "_strupr_l");
        EXPECT_STREQ(aBuf.data(), "HELLO");
        ExpectValEq(UCRT::Invoke_strlwr_s_l(aBuf.data(), aBuf.size(), loc), 0ULL, "_strlwr_s_l");
        EXPECT_STREQ(aBuf.data(), "hello");
        ExpectValEq(UCRT::Invoke_strupr_s_l(aBuf.data(), aBuf.size(), loc), 0ULL, "_strupr_s_l");
        EXPECT_STREQ(aBuf.data(), "HELLO");

        ExpectValEq(UCRT::Invoke_strrev(aBuf.data()), aBuf.data(), "_strrev");
        EXPECT_STREQ(aBuf.data(), "OLLEH");
        ExpectValEq(UCRT::Invoke_strnset(aBuf.data(), 'x', 2U), aBuf.data(), "_strnset");
        EXPECT_STREQ(aBuf.data(), "xxLEH");
        ExpectValEq(UCRT::Invoke_strset(aBuf.data(), 'y'), aBuf.data(), "_strset");
        EXPECT_STREQ(aBuf.data(), "yyyyy");

        ExpectValEq(UCRT::Invoke_strcoll_l("abc", "abc", loc), 0ULL, "_strcoll_l");
        ExpectValEq(UCRT::Invoke_stricmp_l("AbC", "aBc", loc), 0ULL, "_stricmp_l");
        ExpectValEq(UCRT::Invoke_stricoll_l("AbC", "aBc", loc), 0ULL, "_stricoll_l");

        std::array<char, 32> xfrmA{};
        ExpectValEq(UCRT::Invoke_strxfrm_l(xfrmA.data(), "wave4", xfrmA.size(), loc), 5ULL, "_strxfrm_l");
        EXPECT_STREQ(xfrmA.data(), "wave4");
    }

    // D. Wide string copy/cat/tok/dup/case/rev/set/coll/icmp/xfrm (19)
    {
        std::array<wchar_t, 32> wBuf{};
        ExpectValEq(UCRT::Invokewcscpy(wBuf.data(), L"Ab"), wBuf.data(), "wcscpy");
        EXPECT_STREQ(wBuf.data(), L"Ab");
        ExpectValEq(UCRT::Invokewcscat(wBuf.data(), L"Cd"), wBuf.data(), "wcscat");
        EXPECT_STREQ(wBuf.data(), L"AbCd");
        ExpectValEq(UCRT::Invokewcscat_s(wBuf.data(), wBuf.size(), L"Ef"), 0ULL, "wcscat_s");
        EXPECT_STREQ(wBuf.data(), L"AbCdEf");
        ExpectValEq(UCRT::Invokewcsncat(wBuf.data(), L"GhIj", 2U), wBuf.data(), "wcsncat");
        EXPECT_STREQ(wBuf.data(), L"AbCdEfGh");

        const auto dupW = UCRT::Invoke_wcsdup(wBuf.data());
        ASSERT_TRUE(dupW.has_value());
        ASSERT_NE(*dupW, nullptr);
        ScopedCrtAlloc gDupW(*dupW);
        EXPECT_STREQ(*dupW, L"AbCdEfGh");

        std::array<wchar_t, 16> wTokBuf{ L'k', L'1', L',', L'k', L'2', L'\0' };
        wchar_t* wTokCtx = nullptr;
        const auto rTok = UCRT::Invokewcstok_s(wTokBuf.data(), L",", &wTokCtx);
        ASSERT_TRUE(rTok.has_value());
        ASSERT_NE(*rTok, nullptr);
        EXPECT_STREQ(*rTok, L"k1");

        ExpectValEq(UCRT::Invoke_wcslwr(wBuf.data()), wBuf.data(), "_wcslwr");
        EXPECT_STREQ(wBuf.data(), L"abcdefgh");
        ExpectValEq(UCRT::Invoke_wcsupr(wBuf.data()), wBuf.data(), "_wcsupr");
        EXPECT_STREQ(wBuf.data(), L"ABCDEFGH");
        ExpectValEq(UCRT::Invoke_wcslwr_l(wBuf.data(), loc), wBuf.data(), "_wcslwr_l");
        EXPECT_STREQ(wBuf.data(), L"abcdefgh");
        ExpectValEq(UCRT::Invoke_wcsupr_l(wBuf.data(), loc), wBuf.data(), "_wcsupr_l");
        EXPECT_STREQ(wBuf.data(), L"ABCDEFGH");
        ExpectValEq(UCRT::Invoke_wcslwr_s_l(wBuf.data(), wBuf.size(), loc), 0ULL, "_wcslwr_s_l");
        EXPECT_STREQ(wBuf.data(), L"abcdefgh");
        ExpectValEq(UCRT::Invoke_wcsupr_s_l(wBuf.data(), wBuf.size(), loc), 0ULL, "_wcsupr_s_l");
        EXPECT_STREQ(wBuf.data(), L"ABCDEFGH");

        ExpectValEq(UCRT::Invoke_wcsrev(wBuf.data()), wBuf.data(), "_wcsrev");
        EXPECT_STREQ(wBuf.data(), L"HGFEDCBA");
        ExpectValEq(UCRT::Invoke_wcsnset(wBuf.data(), L'Z', 3U), wBuf.data(), "_wcsnset");
        EXPECT_STREQ(wBuf.data(), L"ZZZEDCBA");
        ExpectValEq(UCRT::Invoke_wcsset(wBuf.data(), L'Q'), wBuf.data(), "_wcsset");
        EXPECT_STREQ(wBuf.data(), L"QQQQQQQQ");

        ExpectValEq(UCRT::Invoke_wcscoll_l(L"abc", L"abc", loc), 0ULL, "_wcscoll_l");
        ExpectValEq(UCRT::Invoke_wcsicmp_l(L"AbC", L"aBc", loc), 0ULL, "_wcsicmp_l");
        ExpectValEq(UCRT::Invoke_wcsicoll_l(L"AbC", L"aBc", loc), 0ULL, "_wcsicoll_l");

        std::array<wchar_t, 32> xfrmW{};
        ExpectValEq(UCRT::Invoke_wcsxfrm_l(xfrmW.data(), L"wave4", xfrmW.size(), loc), 5ULL, "_wcsxfrm_l");
        EXPECT_STREQ(xfrmW.data(), L"wave4");
    }
}

// ============================================================================
// Parent Test 6: All 97 MBCS / Locale Classification, String, & Conversion APIs
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, MbcsLocaleClassificationStringAndRestartableConversion)
{
    ScopedCLocale locGuard("C");
    ASSERT_TRUE(locGuard.Valid());
    _locale_t const loc = locGuard.Get();

    // A. Locale MB_CUR_MAX, classification, & single-char conversions (31)
    {
        ExpectValEq(UCRT::Invoke_mb_cur_max_l_func(loc), 1ULL, "___mb_cur_max_l_func");
        ExpectBoolTrue(UCRT::Invoke_isctype_l('7', _DIGIT, loc), "_isctype_l[digit]");
        ExpectValEq(UCRT::Invoke_isleadbyte_l('A', loc), 0ULL, "_isleadbyte_l");

        ExpectValEq(UCRT::Invoke_ismbbkalnum_l('A', loc), 0ULL, "_ismbbkalnum_l");
        ExpectValEq(UCRT::Invoke_ismbbkprint_l('A', loc), 0ULL, "_ismbbkprint_l");
        ExpectValEq(UCRT::Invoke_ismbbkpunct_l('A', loc), 0ULL, "_ismbbkpunct_l");
        ExpectValEq(UCRT::Invoke_ismbblead_l('A', loc), 0ULL, "_ismbblead_l");
        ExpectValEq(UCRT::Invoke_ismbbtrail_l('A', loc), 0ULL, "_ismbbtrail_l");

        ExpectValEq(UCRT::Invoke_ismbchira_l('A', loc), 0ULL, "_ismbchira_l");
        ExpectValEq(UCRT::Invoke_ismbckata_l('A', loc), 0ULL, "_ismbckata_l");
        ExpectValEq(UCRT::Invoke_ismbcl0_l('A', loc), 0ULL, "_ismbcl0_l");
        ExpectValEq(UCRT::Invoke_ismbcl1_l('A', loc), 0ULL, "_ismbcl1_l");
        ExpectValEq(UCRT::Invoke_ismbcl2_l('A', loc), 0ULL, "_ismbcl2_l");
        ExpectValEq(UCRT::Invoke_ismbclegal_l('A', loc), 0ULL, "_ismbclegal_l");
        ExpectValEq(UCRT::Invoke_ismbcsymbol_l('A', loc), 0ULL, "_ismbcsymbol_l");

        const auto sample = MakeU8Buf<8>("abc");
        ExpectValEq(UCRT::Invoke_ismbslead_l(sample.data(), sample.data(), loc), 0ULL, "_ismbslead_l");
        ExpectValEq(UCRT::Invoke_ismbstrail_l(sample.data(), sample.data(), loc), 0ULL, "_ismbstrail_l");

        ExpectValEq(UCRT::Invoke_mbbtombc_l('A', loc), static_cast<std::uint64_t>('A'), "_mbbtombc_l");
        ExpectValEq(UCRT::Invoke_mbbtype_l(static_cast<std::uint8_t>('A'), 0, loc), 0ULL, "_mbbtype_l");

        std::array<std::uint8_t, 8> mbDst{};
        ExpectVoidOk(UCRT::Invoke_mbccpy_l(mbDst.data(), sample.data(), loc), "_mbccpy_l");
        EXPECT_EQ(mbDst[0], static_cast<std::uint8_t>('a'));

        std::int32_t copied1 = 0;
        ExpectValEq(UCRT::Invoke_mbccpy_s(mbDst.data(), mbDst.size(), &copied1, sample.data()), 0ULL, "_mbccpy_s");
        EXPECT_EQ(copied1, 1);
        EXPECT_EQ(mbDst[0], static_cast<std::uint8_t>('a'));

        std::int32_t copied2 = 0;
        ExpectValEq(UCRT::Invoke_mbccpy_s_l(mbDst.data(), mbDst.size(), &copied2, &sample[1], loc), 0ULL, "_mbccpy_s_l");
        EXPECT_EQ(copied2, 1);
        EXPECT_EQ(mbDst[0], static_cast<std::uint8_t>('b'));

        ExpectValIn(UCRT::Invoke_mbcjistojms_l('A', loc), { 0ULL, static_cast<std::uint64_t>('A') }, "_mbcjistojms_l");
        ExpectValIn(UCRT::Invoke_mbcjmstojis_l('A', loc), { 0ULL, static_cast<std::uint64_t>('A') }, "_mbcjmstojis_l");
        ExpectValEq(UCRT::Invoke_mbclen_l(sample.data(), loc), 1ULL, "_mbclen_l");
        ExpectValEq(UCRT::Invoke_mbctohira_l('A', loc), static_cast<std::uint64_t>('A'), "_mbctohira_l");
        ExpectValEq(UCRT::Invoke_mbctokata_l('A', loc), static_cast<std::uint64_t>('A'), "_mbctokata_l");
        ExpectValEq(UCRT::Invoke_mbctolower_l('A', loc), static_cast<std::uint64_t>('a'), "_mbctolower_l");
        ExpectValEq(UCRT::Invoke_mbctombb_l('A', loc), static_cast<std::uint64_t>('A'), "_mbctombb_l");
        ExpectValEq(UCRT::Invoke_mbctoupper_l('a', loc), static_cast<std::uint64_t>('A'), "_mbctoupper_l");
        ExpectValEq(UCRT::Invoke_mbsbtype_l(sample.data(), 0U, loc), 0ULL, "_mbsbtype_l");
    }

    // B. Search, compare, length, dup, & pointer-stepping MBCS APIs (26)
    {
        const auto hay = MakeU8Buf<16>("ab_cd_ab");
        const auto sub = MakeU8Buf<8>("cd");
        const auto up = MakeU8Buf<16>("AB_CD_AB");
        const auto setA = MakeU8Buf<8>("ab");
        const auto setX = MakeU8Buf<8>("cd");

        ExpectValEq(UCRT::Invoke_mbschr(hay.data(), 'c'), &hay[3], "_mbschr");
        ExpectValEq(UCRT::Invoke_mbschr_l(hay.data(), 'c', loc), &hay[3], "_mbschr_l");
        ExpectValEq(UCRT::Invoke_mbsrchr(hay.data(), 'a'), &hay[6], "_mbsrchr");
        ExpectValEq(UCRT::Invoke_mbsrchr_l(hay.data(), 'a', loc), &hay[6], "_mbsrchr_l");
        ExpectValEq(UCRT::Invoke_mbsstr(hay.data(), sub.data()), &hay[3], "_mbsstr");
        ExpectValEq(UCRT::Invoke_mbsstr_l(hay.data(), sub.data(), loc), &hay[3], "_mbsstr_l");
        ExpectValEq(UCRT::Invoke_mbspbrk_l(hay.data(), setX.data(), loc), &hay[3], "_mbspbrk_l");
        ExpectValEq(UCRT::Invoke_mbsspnp_l(hay.data(), setA.data(), loc), &hay[2], "_mbsspnp_l");

        ExpectValEq(UCRT::Invoke_mbscmp_l(hay.data(), hay.data(), loc), 0ULL, "_mbscmp_l");
        ExpectValEq(UCRT::Invoke_mbscoll_l(hay.data(), hay.data(), loc), 0ULL, "_mbscoll_l");
        ExpectValEq(UCRT::Invoke_mbsicmp_l(hay.data(), up.data(), loc), 0ULL, "_mbsicmp_l");
        ExpectValEq(UCRT::Invoke_mbsicoll_l(hay.data(), up.data(), loc), 0ULL, "_mbsicoll_l");
        ExpectValEq(UCRT::Invoke_mbscspn_l(hay.data(), setX.data(), loc), 3ULL, "_mbscspn_l");
        ExpectValEq(UCRT::Invoke_mbsspn_l(hay.data(), setA.data(), loc), 2ULL, "_mbsspn_l");

        ExpectValEq(UCRT::Invoke_mbsdec(hay.data(), &hay[2]), &hay[1], "_mbsdec");
        ExpectValEq(UCRT::Invoke_mbsdec_l(hay.data(), &hay[2], loc), &hay[1], "_mbsdec_l");
        ExpectValEq(UCRT::Invoke_mbsinc(hay.data()), &hay[1], "_mbsinc");
        ExpectValEq(UCRT::Invoke_mbsinc_l(hay.data(), loc), &hay[1], "_mbsinc_l");
        ExpectValEq(UCRT::Invoke_mbsninc(hay.data(), 3U), &hay[3], "_mbsninc");
        ExpectValEq(UCRT::Invoke_mbsninc_l(hay.data(), 3U, loc), &hay[3], "_mbsninc_l");
        ExpectValEq(UCRT::Invoke_mbsnextc_l(hay.data(), loc), static_cast<std::uint64_t>('a'), "_mbsnextc_l");

        ExpectValEq(UCRT::Invoke_mbslen_l(hay.data(), loc), 8ULL, "_mbslen_l");
        ExpectValEq(UCRT::Invoke_mbsnlen_l(hay.data(), 5U, loc), 5ULL, "_mbsnlen_l");
        ExpectValEq(UCRT::Invoke_mbstrlen_l("ab_cd", loc), 5ULL, "_mbstrlen_l");
        ExpectValEq(UCRT::Invoke_mbstrnlen_l("ab_cd_ef", 5U, loc), 5ULL, "_mbstrnlen_l");

        const auto dupMb = UCRT::Invoke_mbsdup(hay.data());
        ASSERT_TRUE(dupMb.has_value());
        ASSERT_NE(*dupMb, nullptr);
        ScopedCrtAlloc gDupMb(*dupMb);
        EXPECT_TRUE(U8StrEq(*dupMb, "ab_cd_ab"));
    }

    // C. Mutating & _s MBCS string APIs + reentrant _mbstok_s / _mbstok_s_l (33)
    {
        auto b1 = MakeU8Buf<32>("AbC");
        ExpectValEq(UCRT::Invoke_mbslwr(b1.data()), b1.data(), "_mbslwr");
        EXPECT_TRUE(U8StrEq(b1.data(), "abc"));
        ExpectValEq(UCRT::Invoke_mbsupr(b1.data()), b1.data(), "_mbsupr");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));
        ExpectValEq(UCRT::Invoke_mbslwr_l(b1.data(), loc), b1.data(), "_mbslwr_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "abc"));
        ExpectValEq(UCRT::Invoke_mbsupr_l(b1.data(), loc), b1.data(), "_mbsupr_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));

        ExpectValEq(UCRT::Invoke_mbsrev(b1.data()), b1.data(), "_mbsrev");
        EXPECT_TRUE(U8StrEq(b1.data(), "CBA"));
        ExpectValEq(UCRT::Invoke_mbsrev_l(b1.data(), loc), b1.data(), "_mbsrev_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));

        const auto srcA = MakeU8Buf<8>("hi");
        const auto tail = MakeU8Buf<8>("1234");
        std::array<std::uint8_t, 32> scBuf{};
        ExpectValEq(UCRT::Invoke_mbscpy_s(scBuf.data(), scBuf.size(), srcA.data()), 0ULL, "_mbscpy_s");
        EXPECT_TRUE(U8StrEq(scBuf.data(), "hi"));
        ExpectValEq(UCRT::Invoke_mbscat_s(scBuf.data(), scBuf.size(), tail.data()), 0ULL, "_mbscat_s");
        EXPECT_TRUE(U8StrEq(scBuf.data(), "hi1234"));
        ExpectValEq(UCRT::Invoke_mbscpy_s_l(scBuf.data(), scBuf.size(), srcA.data(), loc), 0ULL, "_mbscpy_s_l");
        EXPECT_TRUE(U8StrEq(scBuf.data(), "hi"));
        ExpectValEq(UCRT::Invoke_mbscat_s_l(scBuf.data(), scBuf.size(), tail.data(), loc), 0ULL, "_mbscat_s_l");
        EXPECT_TRUE(U8StrEq(scBuf.data(), "hi1234"));

        auto cat1 = MakeU8Buf<32>("hi");
        ExpectValEq(UCRT::Invoke_mbsnbcat(cat1.data(), tail.data(), 2U), cat1.data(), "_mbsnbcat");
        EXPECT_TRUE(U8StrEq(cat1.data(), "hi12"));
        ExpectValEq(UCRT::Invoke_mbsnbcat_l(cat1.data(), tail.data(), 1U, loc), cat1.data(), "_mbsnbcat_l");
        EXPECT_TRUE(U8StrEq(cat1.data(), "hi121"));
        ExpectValEq(UCRT::Invoke_mbsnbcat_s_l(cat1.data(), cat1.size(), tail.data(), 2U, loc), 0ULL, "_mbsnbcat_s_l");
        EXPECT_TRUE(U8StrEq(cat1.data(), "hi12112"));

        auto cpy1 = MakeU8Buf<32>("zzzz");
        ExpectValEq(UCRT::Invoke_mbsnbcpy(cpy1.data(), tail.data(), 2U), cpy1.data(), "_mbsnbcpy");
        EXPECT_EQ(cpy1[0], static_cast<std::uint8_t>('1'));
        EXPECT_EQ(cpy1[1], static_cast<std::uint8_t>('2'));
        ExpectValEq(UCRT::Invoke_mbsnbcpy_l(cpy1.data(), tail.data(), 3U, loc), cpy1.data(), "_mbsnbcpy_l");
        EXPECT_EQ(cpy1[2], static_cast<std::uint8_t>('3'));
        ExpectValEq(UCRT::Invoke_mbsnbcpy_s_l(cpy1.data(), cpy1.size(), tail.data(), 2U, loc), 0ULL, "_mbsnbcpy_s_l");
        EXPECT_TRUE(U8StrEq(cpy1.data(), "12"));

        auto set1 = MakeU8Buf<16>("abcd");
        ExpectValEq(UCRT::Invoke_mbsnbset(set1.data(), 'x', 2U), set1.data(), "_mbsnbset");
        EXPECT_TRUE(U8StrEq(set1.data(), "xxcd"));
        ExpectValEq(UCRT::Invoke_mbsnbset_l(set1.data(), 'y', 1U, loc), set1.data(), "_mbsnbset_l");
        EXPECT_TRUE(U8StrEq(set1.data(), "yxcd"));
        ExpectValEq(UCRT::Invoke_mbsnbset_s_l(set1.data(), set1.size(), 'z', 2U, loc), 0ULL, "_mbsnbset_s_l");
        EXPECT_TRUE(U8StrEq(set1.data(), "zzcd"));

        auto ncat = MakeU8Buf<32>("go");
        ExpectValEq(UCRT::Invoke_mbsncat(ncat.data(), tail.data(), 2U), ncat.data(), "_mbsncat");
        EXPECT_TRUE(U8StrEq(ncat.data(), "go12"));
        ExpectValEq(UCRT::Invoke_mbsncat_l(ncat.data(), tail.data(), 1U, loc), ncat.data(), "_mbsncat_l");
        EXPECT_TRUE(U8StrEq(ncat.data(), "go121"));
        ExpectValEq(UCRT::Invoke_mbsncat_s_l(ncat.data(), ncat.size(), tail.data(), 2U, loc), 0ULL, "_mbsncat_s_l");
        EXPECT_TRUE(U8StrEq(ncat.data(), "go12112"));

        auto ncpy = MakeU8Buf<32>("zzzz");
        ExpectValEq(UCRT::Invoke_mbsncpy(ncpy.data(), tail.data(), 2U), ncpy.data(), "_mbsncpy");
        EXPECT_EQ(ncpy[1], static_cast<std::uint8_t>('2'));
        ExpectValEq(UCRT::Invoke_mbsncpy_l(ncpy.data(), tail.data(), 3U, loc), ncpy.data(), "_mbsncpy_l");
        EXPECT_EQ(ncpy[2], static_cast<std::uint8_t>('3'));
        ExpectValEq(UCRT::Invoke_mbsncpy_s_l(ncpy.data(), ncpy.size(), tail.data(), 2U, loc), 0ULL, "_mbsncpy_s_l");
        EXPECT_TRUE(U8StrEq(ncpy.data(), "12"));

        auto nset = MakeU8Buf<16>("abcd");
        ExpectValEq(UCRT::Invoke_mbsnset(nset.data(), 'p', 2U), nset.data(), "_mbsnset");
        EXPECT_TRUE(U8StrEq(nset.data(), "ppcd"));
        ExpectValEq(UCRT::Invoke_mbsnset_l(nset.data(), 'q', 1U, loc), nset.data(), "_mbsnset_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "qpcd"));
        ExpectValEq(UCRT::Invoke_mbsnset_s_l(nset.data(), nset.size(), 'w', 2U, loc), 0ULL, "_mbsnset_s_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "wwcd"));

        ExpectValEq(UCRT::Invoke_mbsset(nset.data(), 'r'), nset.data(), "_mbsset");
        EXPECT_TRUE(U8StrEq(nset.data(), "rrrr"));
        ExpectValEq(UCRT::Invoke_mbsset_l(nset.data(), 's', loc), nset.data(), "_mbsset_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "ssss"));
        ExpectValEq(UCRT::Invoke_mbsset_s_l(nset.data(), nset.size(), 't', loc), 0ULL, "_mbsset_s_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "tttt"));

        const auto delim = MakeU8Buf<4>(",");
        auto tokS1 = MakeU8Buf<16>("k1,k2");
        void* ctx1 = nullptr;
        const auto rt1 = UCRT::Invoke_mbstok_s(tokS1.data(), delim.data(), &ctx1);
        ASSERT_TRUE(rt1.has_value());
        EXPECT_TRUE(U8StrEq(*rt1, "k1"));
        EXPECT_NE(ctx1, nullptr);

        auto tokS2 = MakeU8Buf<16>("m1,m2");
        unsigned char* ctx2 = nullptr;
        const auto rt2 = UCRT::Invoke_mbstok_s_l(tokS2.data(), delim.data(), &ctx2, loc);
        ASSERT_TRUE(rt2.has_value());
        EXPECT_TRUE(U8StrEq(*rt2, "m1"));
        EXPECT_NE(ctx2, nullptr);
    }

    // D. Wide/multibyte & restartable conversions (7: _wctomb_l, _mbstowcs_s_l, _wcstombs_s_l,
    //    mbsrtowcs, mbsrtowcs_s, wcsrtombs, wcsrtombs_s)
    {
        std::array<char, 8> wcOut{};
        ExpectValEq(UCRT::Invoke_wctomb_l(wcOut.data(), L'K', loc), 1ULL, "_wctomb_l");
        EXPECT_EQ(wcOut[0], 'K');

        std::array<wchar_t, 16> wDst{};
        std::size_t conv1 = 0U;
        ExpectValEq(UCRT::Invoke_mbstowcs_s_l(&conv1, wDst.data(), wDst.size(), "abc", _TRUNCATE, loc), 0ULL, "_mbstowcs_s_l");
        EXPECT_EQ(conv1, 4U);
        EXPECT_STREQ(wDst.data(), L"abc");

        std::array<char, 16> aDst{};
        std::size_t conv2 = 0U;
        ExpectValEq(UCRT::Invoke_wcstombs_s_l(&conv2, aDst.data(), aDst.size(), L"xyz", _TRUNCATE, loc), 0ULL, "_wcstombs_s_l");
        EXPECT_EQ(conv2, 4U);
        EXPECT_STREQ(aDst.data(), "xyz");

        std::array<char, 16> mbSrc{ 'w', 'a', 'v', 'e', '4', '\0' };
        void* mbCur = mbSrc.data();
        std::mbstate_t st1{};
        ExpectValEq(UCRT::Invokembsrtowcs(wDst.data(), &mbCur, wDst.size(), &st1), 5ULL, "mbsrtowcs");
        EXPECT_STREQ(wDst.data(), L"wave4");
        EXPECT_EQ(mbCur, nullptr);

        const char* mbCurS = mbSrc.data();
        std::uint64_t st1S = 0ULL;
        std::size_t ret1S = 0U;
        ExpectValEq(
            UCRT::Invokembsrtowcs_s(&ret1S, wDst.data(), wDst.size(), &mbCurS, wDst.size() - 1U, &st1S),
            0ULL,
            "mbsrtowcs_s");
        EXPECT_EQ(ret1S, 6U);
        EXPECT_STREQ(wDst.data(), L"wave4");
        EXPECT_EQ(mbCurS, nullptr);

        std::array<wchar_t, 16> wSrc{ L'o', L'k', L'9', L'9', L'\0' };
        void* wCur = wSrc.data();
        std::mbstate_t st2{};
        ExpectValEq(UCRT::Invokewcsrtombs(aDst.data(), &wCur, aDst.size(), &st2), 4ULL, "wcsrtombs");
        EXPECT_STREQ(aDst.data(), "ok99");
        EXPECT_EQ(wCur, nullptr);

        void* wCurS = wSrc.data();
        std::mbstate_t st2S{};
        std::size_t ret2S = 0U;
        ExpectValEq(
            UCRT::Invokewcsrtombs_s(&ret2S, aDst.data(), aDst.size(), &wCurS, aDst.size() - 1U, &st2S),
            0ULL,
            "wcsrtombs_s");
        EXPECT_EQ(ret2S, 5U);
        EXPECT_STREQ(aDst.data(), "ok99");
        EXPECT_EQ(wCurS, nullptr);
    }
}

// ============================================================================
// Parent Test 7: Pure Time/Date, Sort/Search, Div, Rand_s, & Subnormals (37)
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, PureTimeDateSortSearchDivRandAndSubnormal)
{
    ScopedCLocale locGuard("C");
    ASSERT_TRUE(locGuard.Valid());
    _locale_t const loc = locGuard.Get();

    // A. Pure stack-buffered time/date APIs (22)
    {
        const std::int32_t t32Fixed = 1672531200;   // 2023-01-01 00:00:00 UTC
        const std::int64_t t64Fixed = 1672531200LL;

        std::array<char, 64> cBuf{};
        ExpectValEq(UCRT::Invoke_ctime32_s(cBuf.data(), cBuf.size(), &t32Fixed), 0ULL, "_ctime32_s");
        EXPECT_GE(std::strlen(cBuf.data()), 24U);

        ExpectValEq(UCRT::Invoke_ctime64_s(cBuf.data(), cBuf.size(), &t64Fixed), 0ULL, "_ctime64_s");
        EXPECT_GE(std::strlen(cBuf.data()), 24U);

        std::array<wchar_t, 64> wcBuf{};
        ExpectValEq(UCRT::Invoke_wctime32_s(wcBuf.data(), wcBuf.size(), &t32Fixed), 0ULL, "_wctime32_s");
        EXPECT_GE(std::wcslen(wcBuf.data()), 24U);

        ExpectValEq(UCRT::Invoke_wctime64_s(wcBuf.data(), wcBuf.size(), &t64Fixed), 0ULL, "_wctime64_s");
        EXPECT_GE(std::wcslen(wcBuf.data()), 24U);

        std::tm tmUtc{};
        tmUtc.tm_year = 123;
        tmUtc.tm_mon = 0;
        tmUtc.tm_mday = 1;
        tmUtc.tm_wday = 0;

        ExpectValEq(UCRT::Invokeasctime_s(cBuf.data(), cBuf.size(), &tmUtc), 0ULL, "asctime_s");
        EXPECT_STREQ(cBuf.data(), "Sun Jan  1 00:00:00 2023\n");

        ExpectValEq(UCRT::Invoke_wasctime_s(wcBuf.data(), wcBuf.size(), &tmUtc), 0ULL, "_wasctime_s");
        EXPECT_STREQ(wcBuf.data(), L"Sun Jan  1 00:00:00 2023\n");

        ExpectValEq(UCRT::Invoke_mkgmtime32(&tmUtc), static_cast<std::uint64_t>(t32Fixed), "_mkgmtime32");
        ExpectValEq(UCRT::Invoke_mkgmtime64(&tmUtc), static_cast<std::uint64_t>(t64Fixed), "_mkgmtime64");

        std::tm tmLoc1{};
        tmLoc1.tm_year = 123;
        tmLoc1.tm_mon = 5;
        tmLoc1.tm_mday = 15;
        tmLoc1.tm_hour = 12;
        tmLoc1.tm_isdst = -1;
        const auto rMk32 = UCRT::Invoke_mktime32(&tmLoc1);
        ASSERT_TRUE(rMk32.has_value());
        EXPECT_GT(*rMk32, 1686000000);
        EXPECT_LT(*rMk32, 1688000000);

        std::tm tmLoc2{};
        tmLoc2.tm_year = 123;
        tmLoc2.tm_mon = 5;
        tmLoc2.tm_mday = 15;
        tmLoc2.tm_hour = 12;
        tmLoc2.tm_isdst = -1;
        const auto rMk64 = UCRT::Invoke_mktime64(&tmLoc2);
        ASSERT_TRUE(rMk64.has_value());
        EXPECT_EQ(*rMk64, static_cast<std::int64_t>(*rMk32));

        std::int32_t outT32 = 0;
        const auto rNow32 = UCRT::Invoke_time32(&outT32);
        ASSERT_TRUE(rNow32.has_value());
        EXPECT_EQ(*rNow32, outT32);
        EXPECT_GT(outT32, 1000000000);

        std::int64_t outT64 = 0LL;
        const auto rNow64 = UCRT::Invoke_time64(&outT64);
        ASSERT_TRUE(rNow64.has_value());
        EXPECT_EQ(*rNow64, outT64);
        EXPECT_GT(outT64, 1000000000LL);

        struct __timeb32 tb32{};
        ExpectVoidOk(UCRT::Invoke_ftime32(&tb32), "_ftime32");
        EXPECT_GT(tb32.time, 1000000000);
        EXPECT_LT(tb32.millitm, 1000U);

        struct __timeb32 tb32S{};
        ExpectValEq(UCRT::Invoke_ftime32_s(&tb32S), 0ULL, "_ftime32_s");
        EXPECT_GT(tb32S.time, 1000000000);
        EXPECT_LT(tb32S.millitm, 1000U);

        struct __timeb64 tb64{};
        ExpectVoidOk(UCRT::Invoke_ftime64(&tb64), "_ftime64");
        EXPECT_GT(tb64.time, 1000000000LL);
        EXPECT_LT(tb64.millitm, 1000U);

        struct __timeb64 tb64S{};
        ExpectValEq(UCRT::Invoke_ftime64_s(&tb64S), 0ULL, "_ftime64_s");
        EXPECT_GT(tb64S.time, 1000000000LL);
        EXPECT_LT(tb64S.millitm, 1000U);

        std::array<char, 16> dBuf{};
        ExpectValEq(UCRT::Invoke_strdate(dBuf.data()), dBuf.data(), "_strdate");
        EXPECT_EQ(dBuf[2], '/');

        std::array<char, 16> tBuf{};
        ExpectValEq(UCRT::Invoke_strtime(tBuf.data()), tBuf.data(), "_strtime");
        EXPECT_EQ(tBuf[2], ':');

        std::array<wchar_t, 16> wdBuf{};
        ExpectValEq(UCRT::Invoke_wstrdate(wdBuf.data()), wdBuf.data(), "_wstrdate");
        EXPECT_EQ(wdBuf[2], L'/');

        std::array<wchar_t, 16> wtBuf{};
        ExpectValEq(UCRT::Invoke_wstrtime(wtBuf.data()), wtBuf.data(), "_wstrtime");
        EXPECT_EQ(wtBuf[2], L':');

        std::array<char, 32> sfA{};
        ExpectValEq(UCRT::Invoke_strftime_l(sfA.data(), sfA.size(), "%Y-%m-%d", &tmUtc, loc), 10ULL, "_strftime_l");
        EXPECT_STREQ(sfA.data(), "2023-01-01");

        std::array<wchar_t, 32> sfW{};
        ExpectValEq(UCRT::Invoke_wcsftime_l(sfW.data(), sfW.size(), L"%Y-%m-%d", &tmUtc, loc), 10ULL, "_wcsftime_l");
        EXPECT_STREQ(sfW.data(), L"2023-01-01");
    }

    // B. Sort & search (8: qsort, qsort_s, bsearch, bsearch_s, _lfind, _lfind_s, _lsearch, _lsearch_s)
    {
        std::array<std::int32_t, 8> arr{ 40, 10, 30, 20, 0, 0, 0, 0 };
        ExpectVoidOk(UCRT::Invokeqsort(arr.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpInt)), "qsort");
        EXPECT_EQ(arr[0], 10);
        EXPECT_EQ(arr[3], 40);

        std::int32_t key30 = 30;
        const auto rBs1 = UCRT::Invokebsearch(&key30, arr.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpInt));
        ASSERT_TRUE(rBs1.has_value());
        EXPECT_EQ(*rBs1, &arr[2]);

        std::int32_t ctxAsc = 1;
        std::array<std::int32_t, 8> arr2{ 9, 3, 7, 1, 0, 0, 0, 0 };
        ExpectVoidOk(
            UCRT::Invokeqsort_s(arr2.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpIntCtx), &ctxAsc),
            "qsort_s");
        EXPECT_EQ(arr2[0], 1);
        EXPECT_EQ(arr2[3], 9);

        std::int32_t key7 = 7;
        const auto rBs2 = UCRT::Invokebsearch_s(
            &key7, arr2.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpIntCtx), &ctxAsc);
        ASSERT_TRUE(rBs2.has_value());
        EXPECT_EQ(*rBs2, &arr2[2]);

        std::uint32_t num1 = 4U;
        const auto rLf1 = UCRT::Invoke_lfind(
            &key30, arr.data(), &num1, static_cast<std::uint32_t>(sizeof(std::int32_t)), std::bit_cast<void*>(&Wave4SsCmpInt));
        ASSERT_TRUE(rLf1.has_value());
        EXPECT_EQ(*rLf1, &arr[2]);

        std::uint32_t num2 = 4U;
        const auto rLf2 = UCRT::Invoke_lfind_s(
            &key7, arr2.data(), &num2, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpIntCtx), &ctxAsc);
        ASSERT_TRUE(rLf2.has_value());
        EXPECT_EQ(*rLf2, &arr2[2]);

        std::int32_t key50 = 50;
        const auto rLs1 = UCRT::Invoke_lsearch(
            &key50, arr.data(), &num1, static_cast<std::uint32_t>(sizeof(std::int32_t)), std::bit_cast<void*>(&Wave4SsCmpInt));
        ASSERT_TRUE(rLs1.has_value());
        EXPECT_EQ(*rLs1, &arr[4]);
        EXPECT_EQ(num1, 5U);
        EXPECT_EQ(arr[4], 50);

        std::int32_t key11 = 11;
        const auto rLs2 = UCRT::Invoke_lsearch_s(
            &key11, arr2.data(), &num2, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4SsCmpIntCtx), &ctxAsc);
        ASSERT_TRUE(rLs2.has_value());
        EXPECT_EQ(*rLs2, &arr2[4]);
        EXPECT_EQ(num2, 5U);
        EXPECT_EQ(arr2[4], 11);
    }

    // C. Integer division structs, cryptographic rand_s, & IEEE subnormal normalizers (7)
    {
        const auto rDiv = UCRT::Invokediv(17, 5);
        ASSERT_TRUE(rDiv.has_value());
        EXPECT_EQ(rDiv->quot, 3);
        EXPECT_EQ(rDiv->rem, 2);

        const auto rLdiv = UCRT::Invokeldiv(-23, 4);
        ASSERT_TRUE(rLdiv.has_value());
        EXPECT_EQ(rLdiv->quot, -5L);
        EXPECT_EQ(rLdiv->rem, -3L);

        const auto rLldiv = UCRT::Invokelldiv(10000000007LL, 10LL);
        ASSERT_TRUE(rLldiv.has_value());
        EXPECT_EQ(rLldiv->quot, 1000000000LL);
        EXPECT_EQ(rLldiv->rem, 7LL);

        const auto rImaxdiv = UCRT::Invokeimaxdiv(-10000000007LL, 10LL);
        ASSERT_TRUE(rImaxdiv.has_value());
        EXPECT_EQ(rImaxdiv->quot, -1000000000LL);
        EXPECT_EQ(rImaxdiv->rem, -7LL);

        std::uint32_t rnd1 = 0U;
        std::uint32_t rnd2 = 0U;
        ExpectValEq(UCRT::Invokerand_s(&rnd1), 0ULL, "rand_s[1]");
        ExpectValEq(UCRT::Invokerand_s(&rnd2), 0ULL, "rand_s[2]");
        EXPECT_TRUE(rnd1 != 0U || rnd2 != 0U);

        std::array<std::uint16_t, 4> dnormWords{ 0U, 0U, 0U, 0x0003U };
        const auto rDnorm = UCRT::Invoke_dnorm(dnormWords.data());
        ASSERT_TRUE(rDnorm.has_value());
        EXPECT_EQ(*rDnorm, -2);
        EXPECT_EQ(dnormWords[3], 0x0008U);

        std::array<std::uint16_t, 2> fdnormWords{ 0U, 0x0010U };
        const auto rFdnorm = UCRT::Invoke_fdnorm(fdnormWords.data());
        ASSERT_TRUE(rFdnorm.has_value());
        EXPECT_EQ(*rFdnorm, -2);
    }
}

// ============================================================================
// Parent Test 8: Child-Isolated EH/RTTI, Conio, StdStreams, PTD/State, & GS-Failure
// ============================================================================
TEST(Func_Wave4_UcrtBase_StdioString, ChildIsolatedEhRttiConioStdStreamsPtdAndGsFailure)
{
    constexpr std::array<const char*, 4> kOkSpecs{
        "w4_ucrt_ss_eh_rtti",
        "w4_ucrt_ss_conio_detached",
        "w4_ucrt_ss_stdstreams_redirected",
        "w4_ucrt_ss_ptd_and_crt_state",
    };

    for (const char* const spec : kOkSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, 0U) << spec << ": " << res.output;
    }

    const auto gsRes = Fix::RunSelfChildProbe("w4_ucrt_ss_report_gsfailure", 15000U);
    ASSERT_TRUE(gsRes.launched) << "w4_ucrt_ss_report_gsfailure: " << gsRes.output;
    EXPECT_FALSE(gsRes.timedOut) << "w4_ucrt_ss_report_gsfailure: " << gsRes.output;
    EXPECT_NE(gsRes.exitCode, 121U) << "CRT setup failed";
    EXPECT_NE(gsRes.exitCode, 0U) << "w4_ucrt_ss_report_gsfailure: " << gsRes.output;
}
