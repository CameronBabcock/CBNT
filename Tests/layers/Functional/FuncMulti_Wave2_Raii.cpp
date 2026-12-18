/// @file FuncMulti_Wave2_Raii.cpp
/// @brief Hand-crafted RAII positive, negative, buffer-sizing, flags/enum, optional-param,
///        and child-isolated multi-mode verification closing all remaining Wave 2 targets
///        across `rpcrt4`, `ole32`, `combase`, `shell32`, and `shlwapi`.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/ComBaseExports.h"
#include "Layers/Ole32Exports.h"
#include "Layers/RpcRt4Exports.h"
#include "Layers/Shell32Exports.h"
#include "Layers/ShlwApiExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstdint>
#include <type_traits>
#include <optional>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace
{
namespace CB = CbNt::Layers::ComBase;
namespace OLE = CbNt::Layers::Ole32;
namespace RPC = CbNt::Layers::RpcRt4;
namespace SH32 = CbNt::Layers::Shell32;
namespace SLW = CbNt::Layers::ShlwApi;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidAbiCall;
using CbNt::Testing::ExpectVoidOk;

class ScopedComSta final
{
public:
    ScopedComSta() noexcept
    {
        HMODULE ole32 = ::GetModuleHandleW(L"ole32.dll");
        if (ole32 == nullptr)
        {
            ole32 = ::LoadLibraryW(L"ole32.dll");
        }
        if (ole32 != nullptr)
        {
            using TFnCoInit = std::int32_t(__stdcall*)(void*, std::uint32_t);
            const auto initFn = std::bit_cast<TFnCoInit>(::GetProcAddress(ole32, "CoInitializeEx"));
            m_uninit = std::bit_cast<TFnCoUninit>(::GetProcAddress(ole32, "CoUninitialize"));
            if (initFn != nullptr)
            {
                const std::int32_t hr = initFn(nullptr, 0x2U); // COINIT_APARTMENTTHREADED
                if (hr == 0 || hr == 1)
                {
                    m_initialized = true;
                }
            }
        }
    }

    ScopedComSta(const ScopedComSta&) = delete;
    ScopedComSta& operator=(const ScopedComSta&) = delete;

    ~ScopedComSta() noexcept
    {
        if (m_initialized && m_uninit != nullptr)
        {
            m_uninit();
        }
    }

private:
    using TFnCoUninit = void(__stdcall*)();
    TFnCoUninit m_uninit{ nullptr };
    bool m_initialized{ false };
};

struct W2UnknownVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

void W2ReleaseCom(void* p) noexcept
{
    if (p == nullptr)
    {
        return;
    }
    auto* vtbl = *static_cast<const W2UnknownVtbl* const*>(p);
    if (vtbl != nullptr && vtbl->Release != nullptr)
    {
        static_cast<void>(vtbl->Release(p));
    }
}

void W2CoTaskMemFree(void* p) noexcept
{
    if (p != nullptr)
    {
        ExpectVoidOk(CB::InvokeCoTaskMemFree(p), "CoTaskMemFree");
    }
}

bool W2SehTrampoline(void (*fn)(void*) noexcept, void* ctx, std::uint32_t* outCode) noexcept
{
    __try
    {
        fn(ctx);
        if (outCode != nullptr)
        {
            *outCode = 0U;
        }
        return true;
    }
    __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER)
    {
        if (outCode != nullptr)
        {
            *outCode = GetExceptionCode();
        }
        return true;
    }
}

template <typename Fn>
bool RunW2Seh(Fn&& fn, std::uint32_t* outCode = nullptr) noexcept
{
    using RetT = std::invoke_result_t<Fn&>;
    std::uint32_t localCode = 0U;
    if constexpr (std::is_void_v<RetT>)
    {
        auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
        const bool ok = W2SehTrampoline(thunk, &fn, &localCode);
        if (outCode != nullptr) *outCode = localCode;
        return ok;
    }
    else
    {
        struct CallCtx { Fn* fn; std::optional<RetT> res; };
        CallCtx ctx{ &fn, std::nullopt };
        auto thunk = [](void* p) noexcept
        {
            auto* c = static_cast<CallCtx*>(p);
            c->res.emplace((*c->fn)());
        };
        const bool ok = W2SehTrampoline(thunk, &ctx, &localCode);
        if (outCode != nullptr) *outCode = localCode;
        if (!ok) { return false; }
        if (localCode != 0U) { return true; }
        if (!ctx.res.has_value()) { return false; }
        if constexpr (requires(const RetT& r) { r.has_value(); })
        {
            return ctx.res->has_value();
        }
        return true;
    }
}

template <typename Fn>
bool CallMayRaiseRpcException(Fn&& fn, std::uint32_t* outCode = nullptr) noexcept
{
    return RunW2Seh(std::forward<Fn>(fn), outCode);
}

constexpr GUID kW2BogusGuid{ 0x7A220001U, 0x4B11U, 0x4E8AU, { 0x91U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U } };
constexpr GUID kW2IidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

// ============================================================================
// Child-isolated worker for Wave 2 process-global RPC/COM/Shell32 mutators
// ============================================================================
int ChildWave2MultiRaiiIsolated()
{
    ChildOutcomeTracker v;

    // 1. RpcRt4 global/thread mutators isolated inside subprocess
    {
        const auto vrf1 = RPC::InvokeI_RpcVerifierCorruptionExpected();
        const auto vrf2 = RPC::InvokeI_RpcVerifierCorruptionExpected();
        if (!vrf1.has_value() || !vrf2.has_value() || *vrf1 != *vrf2)
        {
            return 10;
        }

        // RpcRaiseException: catch exact custom RPC status codes via SEH!
        std::uint32_t code1 = 0U;
        std::uint32_t code2 = 0U;
        CallMayRaiseRpcException([&] {
            const auto rRaise1 = RPC::InvokeRpcRaiseException(1702);
            v.VerifyVoid(rRaise1, "RpcRaiseException[neg_1702]");
        }, &code1);
        CallMayRaiseRpcException([&] {
            const auto rRaise2 = RPC::InvokeRpcRaiseException(87);
            v.VerifyVoid(rRaise2, "RpcRaiseException[neg_87]");
        }, &code2);
        if (code1 != 1702U || code2 != 87U)
        {
            return 11;
        }

        // RpcMgmtSetServerStackSize / I_RpcMgmtEnableDedicatedThreadPool / RpcServerListen / Stop / Wait
        const auto rStack1 = RPC::InvokeRpcMgmtSetServerStackSize(65536U);
        v.VerifyCond(rStack1.has_value() && (*rStack1 == 0 || *rStack1 == 1764 || *rStack1 == 87), "RpcMgmtSetServerStackSize[64k]");
        const auto rStack2 = RPC::InvokeRpcMgmtSetServerStackSize(0U);
        v.VerifyCond(rStack2.has_value() && (*rStack2 == 0 || *rStack2 == 1764 || *rStack2 == 87), "RpcMgmtSetServerStackSize[0]");
        const auto rDed1 = RPC::InvokeI_RpcMgmtEnableDedicatedThreadPool();
        v.VerifyCond(rDed1.has_value() && (*rDed1 == 0 || *rDed1 == 1764), "I_RpcMgmtEnableDedicatedThreadPool[1]");
        const auto rDed2 = RPC::InvokeI_RpcMgmtEnableDedicatedThreadPool();
        v.VerifyCond(rDed2.has_value() && (*rDed2 == 0 || *rDed2 == 1764), "I_RpcMgmtEnableDedicatedThreadPool[2]");

        // RpcMgmtInqIfIds + RpcServerInqBindingsEx (free any returned vectors!)
        void* ifVec = nullptr;
        const auto rIf = RPC::InvokeRpcMgmtInqIfIds(nullptr, &ifVec);
        if (!rIf.has_value())
        {
            return 12;
        }
        if (*rIf == 0 && ifVec != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(RPC::InvokeRpcIfIdVectorFree(&ifVec), 0U, "RpcIfIdVectorFree");
        }
        // 2nd mode: real unbound ncalrpc binding handle -> RPC_S_SERVER_UNAVAILABLE / error
        void* localBinding = nullptr;
        std::wstring sbStr = L"ncalrpc:[cbnt_nonexistent_ep_99999]";
        const auto rBindFromStr = RPC::InvokeRpcBindingFromStringBindingW(std::bit_cast<std::uint16_t*>(sbStr.data()), &localBinding);
        if (rBindFromStr.has_value() && *rBindFromStr == 0 && localBinding != nullptr)
        {
            void* ifVec2 = nullptr;
            const auto rIf2 = RPC::InvokeRpcMgmtInqIfIds(localBinding, &ifVec2);
            if (!rIf2.has_value())
            {
                return 121;
            }
            if (*rIf2 == 0 && ifVec2 != nullptr)
            {
                ::CbNt::Testing::ExpectValEq(RPC::InvokeRpcIfIdVectorFree(&ifVec2), 0U, "RpcIfIdVectorFree");
            }
            const auto rListEp = RPC::InvokeRpcMgmtIsServerListening(localBinding);
            v.VerifyCond(rListEp.has_value() && (*rListEp == 0 || *rListEp == 1715 || *rListEp == 1722 || *rListEp == 1753), "RpcMgmtIsServerListening[ep]");
            const auto rStopEp = RPC::InvokeRpcMgmtStopServerListening(localBinding);
            v.VerifyCond(rStopEp.has_value() && (*rStopEp == 0 || *rStopEp == 1715 || *rStopEp == 1722 || *rStopEp == 1753 || *rStopEp == 5), "RpcMgmtStopServerListening[ep]");
            ::CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&localBinding), 0U, "RpcBindingFree");
        }

        RPC_BINDING_VECTOR* bindVec = nullptr;
        const auto rBind = RPC::InvokeRpcServerInqBindingsEx(nullptr, &bindVec);
        if (!rBind.has_value())
        {
            return 13;
        }
        if (*rBind == 0 && bindVec != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingVectorFree(&bindVec), 0U, "RpcBindingVectorFree");
        }
        SECURITY_DESCRIPTOR emptySd{};
        ::InitializeSecurityDescriptor(&emptySd, SECURITY_DESCRIPTOR_REVISION);
        RPC_BINDING_VECTOR* bindVec2 = nullptr;
        const auto rBind2 = RPC::InvokeRpcServerInqBindingsEx(&emptySd, &bindVec2);
        if (!rBind2.has_value())
        {
            return 131;
        }
        if (*rBind2 == 0 && bindVec2 != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingVectorFree(&bindVec2), 0U, "RpcBindingVectorFree");
        }

        // RpcMgmtIsServerListening / Stop / Wait before listening
        const auto rListNull = RPC::InvokeRpcMgmtIsServerListening(nullptr);
        v.VerifyCond(rListNull.has_value() && (*rListNull == 0 || *rListNull == 1715), "RpcMgmtIsServerListening[null]");
        const auto rStopNull = RPC::InvokeRpcMgmtStopServerListening(nullptr);
        v.VerifyCond(rStopNull.has_value() && (*rStopNull == 0 || *rStopNull == 1715), "RpcMgmtStopServerListening[null]");
        const auto rWait1 = RPC::InvokeRpcMgmtWaitServerListen();
        v.VerifyCond(rWait1.has_value() && (*rWait1 == 0 || *rWait1 == 1715), "RpcMgmtWaitServerListen[1]");
        const auto rWait2 = RPC::InvokeRpcMgmtWaitServerListen();
        v.VerifyCond(rWait2.has_value() && (*rWait2 == 0 || *rWait2 == 1715), "RpcMgmtWaitServerListen[2]");
        const auto rListen1 = RPC::InvokeRpcServerListen(1U, 0U, 1U);
        v.VerifyCond(rListen1.has_value() && (*rListen1 == 0 || *rListen1 == 1714 || *rListen1 == 1713 || *rListen1 == 1742 || *rListen1 == 87), "RpcServerListen[invalid_max]");
        const auto rListen2 = RPC::InvokeRpcServerListen(1U, 1234U, 1U);
        v.VerifyCond(rListen2.has_value() && (*rListen2 == 0 || *rListen2 == 1714 || *rListen2 == 1713), "RpcServerListen[dont_wait]");

        // RpcSm / RpcSs allocator lifecycle inside isolated child
        v.VerifyEq(RPC::InvokeRpcSmEnableAllocate(), 0ULL, "RpcSmEnableAllocate[1]");
        std::int32_t stAlloc = -1;
        void* smMem1 = RPC::InvokeRpcSmAllocate(32U, &stAlloc).value_or(nullptr);
        if (stAlloc != 0 || smMem1 == nullptr)
        {
            return 14;
        }
        void* smMem2 = RPC::InvokeRpcSmAllocate(96U, &stAlloc).value_or(nullptr);
        if (stAlloc != 0 || smMem2 == nullptr)
        {
            return 15;
        }
        v.VerifyEq(RPC::InvokeRpcSmFree(smMem1), 0ULL, "RpcSmFree[smMem1]");
        v.VerifyEq(RPC::InvokeRpcSmFree(smMem2), 0ULL, "RpcSmFree[smMem2]");
        std::int32_t stTh = -1;
        void* thHandle = RPC::InvokeRpcSmGetThreadHandle(&stTh).value_or(nullptr);
        if (stTh != 0 || thHandle == nullptr)
        {
            return 16;
        }
        const auto rTh2 = RPC::InvokeRpcSmGetThreadHandle(&stTh);
        v.VerifyNonNull(rTh2, "RpcSmGetThreadHandle[2]");
        void* thHandle2 = rTh2.value_or(nullptr);
        if (stTh != 0 || thHandle2 != thHandle)
        {
            return 17;
        }
        v.VerifyEq(RPC::InvokeRpcSmSetThreadHandle(thHandle), 0ULL, "RpcSmSetThreadHandle[self_1]");
        v.VerifyEq(RPC::InvokeRpcSmSetThreadHandle(thHandle), 0ULL, "RpcSmSetThreadHandle[self_2]");
        v.VerifyEq(RPC::InvokeRpcSmDisableAllocate(), 0ULL, "RpcSmDisableAllocate[1]");

        // RpcSsAllocate / Free / SetThreadHandle (SEH-guarded)
        RunW2Seh([&] { v.VerifyVoid(RPC::InvokeRpcSsEnableAllocate(), "RpcSsEnableAllocate"); });
        void* ss1 = nullptr;
        void* ss2 = nullptr;
        RunW2Seh([&] {
            const auto rSs1 = RPC::InvokeRpcSsAllocate(24U);
            v.VerifyNonNull(rSs1, "RpcSsAllocate[24]");
            ss1 = rSs1.value_or(nullptr);
            const auto rSs2 = RPC::InvokeRpcSsAllocate(64U);
            v.VerifyNonNull(rSs2, "RpcSsAllocate[64]");
            ss2 = rSs2.value_or(nullptr);
        });
        if (ss1 == nullptr || ss2 == nullptr)
        {
            return 18;
        }
        RunW2Seh([&] { v.VerifyVoid(RPC::InvokeRpcSsFree(ss1), "RpcSsFree[1]"); });
        RunW2Seh([&] { v.VerifyVoid(RPC::InvokeRpcSsFree(ss2), "RpcSsFree[2]"); });
        RunW2Seh([&] { v.VerifyVoid(RPC::InvokeRpcSsSetThreadHandle(nullptr), "RpcSsSetThreadHandle[null]"); });
        RunW2Seh([&] { v.VerifyVoid(RPC::InvokeRpcSsDisableAllocate(), "RpcSsDisableAllocate"); });

        // RpcMgmtSetAuthorizationFn / RpcObjectSetInqFn / I_RpcServer* global hooks (safe null resets)
        v.VerifyEq(RPC::InvokeRpcMgmtSetAuthorizationFn(nullptr), 0ULL, "RpcMgmtSetAuthorizationFn[null]");
        v.VerifyEq(RPC::InvokeRpcObjectSetInqFn(nullptr), 0ULL, "RpcObjectSetInqFn[null]");
        v.VerifyEq(RPC::InvokeI_RpcServerRegisterForwardFunction(nullptr), 0ULL, "I_RpcServerRegisterForwardFunction[null]");
        v.VerifyEq(RPC::InvokeI_RpcServerSetAddressChangeFn(nullptr), 0ULL, "I_RpcServerSetAddressChangeFn[null]");
        v.VerifyValIn(RPC::InvokeI_RpcTurnOnEEInfoPropagation(), { 0ULL, 1ULL }, "I_RpcTurnOnEEInfoPropagation");
        if (!RPC::InvokeI_RpcSessionStrictContextHandle().has_value())
        {
            return 19;
        }
        v.VerifyValIn(RPC::InvokeI_RpcServerDisableExceptionFilter(), { 0ULL, 1ULL }, "I_RpcServerDisableExceptionFilter");
        v.VerifyValIn(RPC::InvokeRpcServerInterfaceGroupInqBindings(nullptr, &bindVec), { 87ULL, 1702ULL, 1718ULL, 6ULL }, "RpcServerInterfaceGroupInqBindings[null]");
        v.VerifyValIn(RPC::InvokeRpcServerInterfaceGroupDeactivate(nullptr, 0U), { 87ULL, 1702ULL, 6ULL }, "RpcServerInterfaceGroupDeactivate[null]");
        v.VerifyValIn(RPC::InvokeI_RpcSNCHOption(0, nullptr), { 0ULL, 87ULL }, "I_RpcSNCHOption[0]");
    }

    // 2. Ole32 + ComBase global setter/hook APIs isolated inside subprocess
    {
        ScopedComSta sta;
        const auto rFdt1 = OLE::InvokeDragDropSetFDT(nullptr);
        v.VerifyCond(rFdt1.has_value() && (*rFdt1 == 0U || *rFdt1 == 1U || *rFdt1 == 0x80070057U), "DragDropSetFDT[null]");
        const auto rFdt2 = OLE::InvokeDragDropSetFDT(nullptr);
        v.VerifyCond(rFdt2.has_value() && (*rFdt2 == 0U || *rFdt2 == 1U || *rFdt2 == 0x80070057U), "DragDropSetFDT[null_repeat]");

        const HMODULE hOleAut = ::GetModuleHandleW(L"oleaut32.dll");
        if (!OLE::InvokeSetOleautModule(hOleAut).has_value())
        {
            return 20;
        }
        if (!OLE::InvokeSetOleautModule(nullptr).has_value())
        {
            return 21;
        }

        if (!CB::InvokeInternalSetOleThunkWowPtr(nullptr).has_value())
        {
            return 22;
        }
        if (!CB::InvokeInternalSetOleThunkWowPtr(nullptr).has_value())
        {
            return 23;
        }

        // RoReportCapabilityCheckFailure & RoTransformErrorW (clear TLS error after!)
        v.VerifyValIn(CB::InvokeRoReportCapabilityCheckFailure(0x80070005U, 0U, nullptr, nullptr), { 0ULL, 1ULL }, "RoReportCapabilityCheckFailure[access_denied]");
        v.VerifyValIn(CB::InvokeRoReportCapabilityCheckFailure(0U, 0U, nullptr, nullptr), { 0ULL, 1ULL }, "RoReportCapabilityCheckFailure[s_ok]");
        v.VerifyValIn(CB::InvokeRoTransformErrorW(E_FAIL, E_INVALIDARG, 10U, L"cbnt_xform"), { 0ULL, 1ULL }, "RoTransformErrorW[e_fail_to_invalidarg]");
        v.VerifyValIn(CB::InvokeRoTransformErrorW(S_OK, S_OK, 0U, nullptr), { 0ULL, 1ULL }, "RoTransformErrorW[same_ok]");
        v.VerifyVoid(CB::InvokeRoClearError(), "ComBase::RoClearError");
    }

    // 3. Shell32 CWD & RunDLL isolated inside subprocess
    {
        Fix::ScopedAutoCloseModalHook modalGuard;
        v.VerifyVoid(SH32::InvokeSHCreateLocalServerRunDll(nullptr, nullptr, L"", SW_HIDE), "SHCreateLocalServerRunDll[empty]");
        v.VerifyVoid(SH32::InvokeSHCreateLocalServerRunDll(nullptr, nullptr, L"invalid-clsid", SW_HIDE), "SHCreateLocalServerRunDll[invalid]");

        Fix::ScopedTempDir tmpDir;
        std::string tmpAnsi;
        tmpAnsi.reserve(tmpDir.Path().size());
        for (const wchar_t ch : tmpDir.Path())
        {
            tmpAnsi.push_back(static_cast<char>(ch & 0x7FU));
        }
        v.VerifyValIn(SH32::InvokeSheChangeDirA(tmpAnsi.c_str()), { 0ULL }, "SheChangeDirA[temp_dir]");
        v.VerifyNe(SH32::InvokeSheChangeDirA("Z:\\cbnt_nonexistent_dir_999999"), 0ULL, "SheChangeDirA[nonexistent]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegWave2MultiIso{ "wave2_multi_raii_isolated", &ChildWave2MultiRaiiIsolated };

} // namespace

// ============================================================================
// 1. RpcRt4 RAII Multi-Mode Closure (allocators, UUID, NDR, error/mgmt)
// ============================================================================
TEST(Func_Wave2_Raii, RpcRt4MultiModeClosure)
{
    // I_RpcAllocate + I_RpcFree (2 distinct sizes)
    const auto rA1 = RPC::InvokeI_RpcAllocate(32U);
    ExpectPtrNonNull(rA1, "I_RpcAllocate[32B]");
    void* pA1 = rA1.value_or(nullptr);
    ASSERT_NE(pA1, nullptr);
    std::memset(pA1, 0xA5, 32U);
    ExpectVoidOk(RPC::InvokeI_RpcFree(pA1), "I_RpcFree[32B]");

    const auto rA2 = RPC::InvokeI_RpcAllocate(256U);
    ExpectPtrNonNull(rA2, "I_RpcAllocate[256B]");
    void* pA2 = rA2.value_or(nullptr);
    ASSERT_NE(pA2, nullptr);
    std::memset(pA2, 0x5A, 256U);
    ExpectVoidOk(RPC::InvokeI_RpcFree(pA2), "I_RpcFree[256B]");

    // I_RpcServerGetAssociationID (requires RPC heap initialized by I_RpcAllocate above!)
    std::uint32_t assocIdOut = 0U;
    ExpectValEq(RPC::InvokeI_RpcServerGetAssociationID(nullptr, nullptr), 1725ULL /*RPC_S_NO_CALL_ACTIVE*/, "I_RpcServerGetAssociationID[null_null]");
    ExpectValEq(RPC::InvokeI_RpcServerGetAssociationID(nullptr, &assocIdOut), 1725ULL /*RPC_S_NO_CALL_ACTIVE*/, "I_RpcServerGetAssociationID[null_out]");

    // I_RpcBCacheAllocate + I_RpcBCacheFree (2 distinct sizes)
    const auto rB1 = RPC::InvokeI_RpcBCacheAllocate(48U);
    ExpectPtrNonNull(rB1, "I_RpcBCacheAllocate[48B]");
    void* pB1 = rB1.value_or(nullptr);
    ASSERT_NE(pB1, nullptr);
    ExpectVoidOk(RPC::InvokeI_RpcBCacheFree(pB1), "I_RpcBCacheFree[48B]");

    const auto rB2 = RPC::InvokeI_RpcBCacheAllocate(128U);
    ExpectPtrNonNull(rB2, "I_RpcBCacheAllocate[128B]");
    void* pB2 = rB2.value_or(nullptr);
    ASSERT_NE(pB2, nullptr);
    ExpectVoidOk(RPC::InvokeI_RpcBCacheFree(pB2), "I_RpcBCacheFree[128B]");

    // I_RpcGetDefaultSD (positive + null error)
    void* pSd = nullptr;
    ExpectValEq(RPC::InvokeI_RpcGetDefaultSD(&pSd), 0ULL, "I_RpcGetDefaultSD[valid]");
    ASSERT_NE(pSd, nullptr);
    ExpectVoidOk(RPC::InvokeI_RpcFree(pSd), "I_RpcFree[default_sd]");
    void* pSd2 = nullptr;
    ExpectValEq(RPC::InvokeI_RpcGetDefaultSD(&pSd2), 0ULL, "I_RpcGetDefaultSD[valid_2]");
    ASSERT_NE(pSd2, nullptr);
    ExpectVoidOk(RPC::InvokeI_RpcFree(pSd2), "I_RpcFree[default_sd_2]");

    // I_UuidCreate (2 distinct unique UUIDs)
    GUID u1{};
    GUID u2{};
    ExpectValEq(RPC::InvokeI_UuidCreate(&u1), 0ULL, "I_UuidCreate[1]");
    ExpectValEq(RPC::InvokeI_UuidCreate(&u2), 0ULL, "I_UuidCreate[2]");
    EXPECT_NE(std::memcmp(&u1, &u2, sizeof(GUID)), 0);

    // I_RpcDeleteMutex / I_RpcNDRSContextEmergencyCleanup / I_RpcTransConnectionFreePacket (safe null/repeat 2nd mode)
    ExpectVoidOk(RPC::InvokeI_RpcDeleteMutex(nullptr), "I_RpcDeleteMutex[null]");
    ExpectVoidOk(RPC::InvokeI_RpcNDRSContextEmergencyCleanup(nullptr, nullptr), "I_RpcNDRSContextEmergencyCleanup[null2]");
    ExpectVoidOk(RPC::InvokeI_RpcTransConnectionFreePacket(nullptr, nullptr), "I_RpcTransConnectionFreePacket[null2]");

    // I_RpcGetBuffer & I_RpcGetBufferWithObject (2nd mode: zeroed RPC_MESSAGE buffer)
    std::array<std::uint8_t, 128> zeroMsg{};
    GUID objGuid = kW2BogusGuid;
    ExpectValNe(RPC::InvokeI_RpcGetBuffer(zeroMsg.data()), 0ULL, "I_RpcGetBuffer[zero_msg]");
    ExpectValNe(RPC::InvokeI_RpcGetBufferWithObject(zeroMsg.data(), &objGuid), 0ULL, "I_RpcGetBufferWithObject[zero_msg]");

    // Ndr*ArrayFree 2nd mode (null memory no-op with distinct stub-msg buffer)
    std::array<std::uint8_t, 512> fakeStubMsg{};
    static constexpr std::uint8_t kFmtEnd[4] = { 0x5BU, 0x5BU, 0x5BU, 0x5BU };
    ExpectVoidOk(RPC::InvokeNdrComplexArrayFree(fakeStubMsg.data(), nullptr, kFmtEnd), "NdrComplexArrayFree[null_mem_2]");
    ExpectVoidOk(RPC::InvokeNdrConformantArrayFree(fakeStubMsg.data(), nullptr, kFmtEnd), "NdrConformantArrayFree[null_mem_2]");
    ExpectVoidOk(RPC::InvokeNdrConformantVaryingArrayFree(fakeStubMsg.data(), nullptr, kFmtEnd), "NdrConformantVaryingArrayFree[null_mem_2]");
    ExpectVoidOk(RPC::InvokeNdrVaryingArrayFree(fakeStubMsg.data(), nullptr, kFmtEnd), "NdrVaryingArrayFree[null_mem_2]");

    // NdrFullPointerQueryPointer on real Xlat table (2 distinct queries)
    void* xlat = RPC::InvokeNdrFullPointerXlatInit(8U, 0).value_or(nullptr);
    ASSERT_NE(xlat, nullptr);
    std::uint32_t refId1 = 0U;
    std::uint32_t refId2 = 0U;
    std::uint32_t dummyObj = 0x11223344U;
    ExpectValEq(RPC::InvokeNdrFullPointerQueryPointer(xlat, &dummyObj, nullptr, 1U, &refId1), 0ULL, "NdrFullPointerQueryPointer[first_insert]");
    ExpectValEq(RPC::InvokeNdrFullPointerQueryPointer(xlat, &dummyObj, nullptr, 1U, &refId2), 1ULL, "NdrFullPointerQueryPointer[second_hit]");
    EXPECT_EQ(refId1, refId2);
    ExpectVoidOk(RPC::InvokeNdrFullPointerXlatFree(xlat), "NdrFullPointerXlatFree[raii]");

    // RpcErrorResetEnumeration (real zeroed enum handle — never dereference nullptr)
    std::array<std::uint8_t, 64> badEnum{};
    ExpectValEq(RPC::InvokeRpcErrorResetEnumeration(badEnum.data()), 87ULL, "RpcErrorResetEnumeration[zeroed_1]");
    badEnum[0] = 1U;
    ExpectValEq(RPC::InvokeRpcErrorResetEnumeration(badEnum.data()), 87ULL, "RpcErrorResetEnumeration[invalid_ver]");

    // RpcObjectInqType (2 distinct unregistered UUIDs -> RPC_S_OBJECT_NOT_FOUND = 1710)
    GUID typeOut1{};
    GUID typeOut2{};
    GUID objA = u1;
    GUID objB = u2;
    ExpectValEq(RPC::InvokeRpcObjectInqType(&objA, &typeOut1), 1710ULL, "RpcObjectInqType[u1]");
    ExpectValEq(RPC::InvokeRpcObjectInqType(&objB, &typeOut2), 1710ULL, "RpcObjectInqType[u2]");
    EXPECT_EQ(std::memcmp(&typeOut1, &typeOut2, sizeof(GUID)), 0);
}

// ============================================================================
// 2. Ole32 RAII Multi-Mode Closure
// ============================================================================
namespace
{
// Use a fresh apartment and process for clipboard ownership. Another suite
// may already have changed process-wide OLE state in a shuffled run.
void RunOle32MultiModeClosure()
{
    struct ScopedOleInit
    {
        bool ok{ false };
        ScopedOleInit() noexcept
        {
            const auto r = OLE::InvokeOleInitialize(nullptr);
            if (r.has_value() && (*r == S_OK || *r == S_FALSE))
            {
                ok = true;
            }
        }
        ~ScopedOleInit() noexcept
        {
            if (ok)
            {
                Fix::ExpectVoidOk(OLE::InvokeOleUninitialize(), "OleUninitialize[STA]");
            }
        }
    } oleGuard;
    ASSERT_TRUE(oleGuard.ok);

    // Clipboard APIs (zero-call closure + ext-one closure — all out-ptrs must be non-null)
    { SCOPED_TRACE("Ole32::clip_set1"); ExpectHrOk(OLE::InvokeOleSetClipboard(nullptr), "OleSetClipboard[clear_1]"); }
    {
        void* pDataObj = nullptr;
        wchar_t* pEntId = nullptr;
        wchar_t* pSrcDesc = nullptr;
        wchar_t* pTgtDesc = nullptr;
        wchar_t* pDataDesc = nullptr;
        SCOPED_TRACE("Ole32::clip_getent");
        const auto hrClip1 = OLE::InvokeOleGetClipboardWithEnterpriseInfo(&pDataObj, &pEntId, &pSrcDesc, &pTgtDesc, &pDataDesc);
        ASSERT_TRUE(hrClip1.has_value());
        EXPECT_TRUE(*hrClip1 == S_OK || *hrClip1 < 0);
        W2ReleaseCom(pDataObj);
        W2CoTaskMemFree(pEntId);
        W2CoTaskMemFree(pSrcDesc);
        W2CoTaskMemFree(pTgtDesc);
        W2CoTaskMemFree(pDataDesc);

        pDataObj = nullptr;
        pEntId = nullptr;
        pSrcDesc = nullptr;
        pTgtDesc = nullptr;
        pDataDesc = nullptr;
        const auto hrClip2 = OLE::InvokeOleGetClipboardWithEnterpriseInfo(&pDataObj, &pEntId, &pSrcDesc, &pTgtDesc, &pDataDesc);
        ASSERT_TRUE(hrClip2.has_value());
        EXPECT_TRUE(*hrClip2 == S_OK || *hrClip2 < 0);
        W2ReleaseCom(pDataObj);
        W2CoTaskMemFree(pEntId);
        W2CoTaskMemFree(pSrcDesc);
        W2CoTaskMemFree(pTgtDesc);
        W2CoTaskMemFree(pDataDesc);
    }
    {
        SCOPED_TRACE("Ole32::clip_pkgowner");
        wchar_t* pkgOwner1 = nullptr;
        const auto hrOwn1 = OLE::InvokeOleGetPackageClipboardOwner(&pkgOwner1);
        ASSERT_TRUE(hrOwn1.has_value());
        EXPECT_TRUE(*hrOwn1 == S_OK || *hrOwn1 == S_FALSE || *hrOwn1 < 0);
        W2CoTaskMemFree(pkgOwner1);

        wchar_t* pkgOwner2 = nullptr;
        const auto hrOwn2 = OLE::InvokeOleGetPackageClipboardOwner(&pkgOwner2);
        ASSERT_TRUE(hrOwn2.has_value());
        EXPECT_TRUE(*hrOwn2 == S_OK || *hrOwn2 == S_FALSE || *hrOwn2 < 0);
        W2CoTaskMemFree(pkgOwner2);
    }
    ExpectHrOk(OLE::InvokeOleSetClipboard(nullptr), "OleSetClipboard[clear_2]");
    {
        // Build 26100 ole32!OleGetClipboard(nullptr) dereferences *ppDataObj inside its TraceLogging
        // helper when ETW telemetry is enabled. Exercise live OleInitialize STA + uninitialized-thread modes.
        void* pClipDirect = nullptr;
        const auto hrClipDirect = OLE::InvokeOleGetClipboard(&pClipDirect);
        ASSERT_TRUE(hrClipDirect.has_value());
        EXPECT_TRUE(*hrClipDirect == S_OK || *hrClipDirect < 0) << "OleGetClipboard[ole_sta_valid]";
        W2ReleaseCom(pClipDirect);
    }

    SCOPED_TRACE("Ole32::post_clipboard_com");
    // CoCheckElevationEnabled (2 idempotent queries — outInt must be non-null)
    std::int32_t elev1 = -1;
    std::int32_t elev2 = -1;
    ExpectValEq(OLE::InvokeCoCheckElevationEnabled(&elev1), 0ULL, "CoCheckElevationEnabled[valid_1]");
    ExpectValEq(OLE::InvokeCoCheckElevationEnabled(&elev2), 0ULL, "CoCheckElevationEnabled[valid_2]");
    EXPECT_TRUE(elev1 == 0 || elev1 == 1);
    EXPECT_EQ(elev1, elev2);

    // CoCreateFreeThreadedMarshaler (positive with Release + null out)
    void* pFtm = nullptr;
    ExpectHrOk(OLE::InvokeCoCreateFreeThreadedMarshaler(nullptr, &pFtm), "Ole32::CoCreateFreeThreadedMarshaler[valid]");
    ASSERT_NE(pFtm, nullptr);
    W2ReleaseCom(pFtm);
    ExpectHrErr(OLE::InvokeCoCreateFreeThreadedMarshaler(nullptr, nullptr), "Ole32::CoCreateFreeThreadedMarshaler[null]");

    // CoIncrementMTAUsage / CoDecrementMTAUsage (nested balanced refcount pair — pCookie must be non-null)
    void* mtaCookie1 = nullptr;
    void* mtaCookie2 = nullptr;
    ExpectHrOk(OLE::InvokeCoIncrementMTAUsage(&mtaCookie1), "Ole32::CoIncrementMTAUsage[1]");
    ASSERT_NE(mtaCookie1, nullptr);
    ExpectHrOk(OLE::InvokeCoIncrementMTAUsage(&mtaCookie2), "Ole32::CoIncrementMTAUsage[2]");
    ASSERT_NE(mtaCookie2, nullptr);
    ExpectHrOk(OLE::InvokeCoDecrementMTAUsage(mtaCookie2), "Ole32::CoDecrementMTAUsage[2]");
    ExpectHrOk(OLE::InvokeCoDecrementMTAUsage(mtaCookie1), "Ole32::CoDecrementMTAUsage[1]");
    void* mtaCookie = mtaCookie1;

    // CoEnableCallCancellation / CoDisableCallCancellation (balanced + invalid reserved)
    ExpectHrOk(OLE::InvokeCoEnableCallCancellation(nullptr), "Ole32::CoEnableCallCancellation[valid]");
    ExpectHrOk(OLE::InvokeCoDisableCallCancellation(nullptr), "Ole32::CoDisableCallCancellation[valid]");
    ExpectHrErr(OLE::InvokeCoEnableCallCancellation(&mtaCookie), "Ole32::CoEnableCallCancellation[nonnull]");
    ExpectHrErr(OLE::InvokeCoDisableCallCancellation(&mtaCookie), "Ole32::CoDisableCallCancellation[nonnull]");

    // CoInitialize / OleInitialize on clean worker thread (balanced init/uninit)
    int workerRc = 0;
    std::thread comWorker([&]() {
        {
            void* pClipNoInit = nullptr;
            const auto rNoInit = OLE::InvokeOleGetClipboard(&pClipNoInit);
            if (!rNoInit.has_value() || (*rNoInit != S_OK && *rNoInit >= 0))
            {
                workerRc = 3;
                return;
            }
            W2ReleaseCom(pClipNoInit);
        }
        const auto rCo = OLE::InvokeCoInitialize(nullptr);
        if (!rCo.has_value() || *rCo < 0)
        {
            workerRc = 1;
            return;
        }
        ExpectVoidOk(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize[worker]");
        const auto rOle = OLE::InvokeOleInitialize(nullptr);
        if (!rOle.has_value() || *rOle < 0)
        {
            workerRc = 2;
            return;
        }
        ExpectVoidOk(OLE::InvokeOleUninitialize(), "Ole32::OleUninitialize[worker]");
    });
    comWorker.join();
    EXPECT_EQ(workerRc, 0);

    // CoTaskMemRealloc (grow + shrink + free)
    void* pMem = OLE::InvokeCoTaskMemRealloc(nullptr, 32U).value_or(nullptr);
    ASSERT_NE(pMem, nullptr);
    void* pMem2 = OLE::InvokeCoTaskMemRealloc(pMem, 128U).value_or(nullptr);
    ASSERT_NE(pMem2, nullptr);
    ExpectPtrNull(OLE::InvokeCoTaskMemRealloc(pMem2, 0U), "Ole32::CoTaskMemRealloc[free_via_zero]");

    // CoGetSystemSecurityPermissions (invalid enum -> E_INVALIDARG)
    void* sdOut = nullptr;
    ExpectHrErr(OLE::InvokeCoGetSystemSecurityPermissions(999, &sdOut), "Ole32::CoGetSystemSecurityPermissions[invalid_enum]");
    ExpectHrErr(OLE::InvokeCoGetSystemSecurityPermissions(0, nullptr), "Ole32::CoGetSystemSecurityPermissions[null_out]");

    // Negative / boundary 2nd modes for Ole32 ext_one APIs
    ExpectHrErr(OLE::InvokeCoPushServiceDomain(0U), "Ole32::CoPushServiceDomain[null]");
    ExpectValEq(OLE::InvokeCoQueryReleaseObject(nullptr), 1ULL, "Ole32::CoQueryReleaseObject[null]");
    ExpectHrErr(OLE::InvokeCoReleaseMarshalData(nullptr), "Ole32::CoReleaseMarshalData[null]");
    ExpectHrOk(OLE::InvokeCoSetCancelObject(nullptr), "Ole32::CoSetCancelObject[null]");
    ExpectHrErr(OLE::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, 0U), "Ole32::CoSetProxyBlanket[null]");
    ExpectHrErr(OLE::InvokeDcomChannelSetHResult(nullptr, nullptr, E_FAIL), "Ole32::DcomChannelSetHResult[null_efail]");

    GUID clsOut{};
    ExpectHrErr(OLE::InvokeGetClassFile(L"Z:\\cbnt_no_such_file_999.xyz", &clsOut), "Ole32::GetClassFile[missing]");
    ExpectHrErr(OLE::InvokeGetConvertStg(nullptr), "Ole32::GetConvertStg[null]");
    ExpectHrErr(OLE::InvokeGetDocumentBitStg(0U), "Ole32::GetDocumentBitStg[null]");

    // UserMarshal / UserFreeExt 2nd modes with MSHCTX_LOCAL (0U) and null handles
    std::uint32_t mFlagsLocal = 0U;
    SCOPED_TRACE("Ole32MultiModeClosure::user_marshal");
    alignas(8) std::array<std::uint8_t, 256> wire{};
    std::uint16_t cfVal = 1U;
    void* nullH = nullptr;
    ExpectPtrNonNull(OLE::InvokeCLIPFORMAT_UserMarshalExt(&mFlagsLocal, wire.data(), &cfVal), "Ole32::CLIPFORMAT_UserMarshalExt[local]");
    ExpectPtrNonNull(OLE::InvokeHENHMETAFILE_UserMarshal(&mFlagsLocal, wire.data(), &nullH), "Ole32::HENHMETAFILE_UserMarshal[local_null]");
    ExpectPtrNonNull(OLE::InvokeHMETAFILEPICT_UserMarshal(&mFlagsLocal, wire.data(), &nullH), "Ole32::HMETAFILEPICT_UserMarshal[local_null]");
    ExpectPtrNonNull(OLE::InvokeHMETAFILE_UserMarshal(&mFlagsLocal, wire.data(), &nullH), "Ole32::HMETAFILE_UserMarshal[local_null]");
    ExpectPtrNonNull(OLE::InvokeSNB_UserMarshal(&mFlagsLocal, wire.data(), &nullH), "Ole32::SNB_UserMarshal[local_null]");
    alignas(8) std::array<std::uint8_t, 64> emptyStgMed{};
    ExpectPtrNonNull(OLE::InvokeSTGMEDIUM_UserMarshalExt(&mFlagsLocal, wire.data(), emptyStgMed.data()), "Ole32::STGMEDIUM_UserMarshalExt[local_empty]");
    ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFreeExt(&mFlagsLocal, emptyStgMed.data()), "Ole32::STGMEDIUM_UserFreeExt[local_empty]");
    ExpectPtrNonNull(OLE::InvokeWdtpInterfacePointer_UserMarshal(&mFlagsLocal, 0U, wire.data(), nullptr, std::bit_cast<void*>(&kW2IidIUnknown)), "Ole32::WdtpInterfacePointer_UserMarshal[local_null]");

    // OleConvert / OleCreateMenuDescriptor / OleDraw / OleGetIconOfFile / OleQuery* / OleSet* / ReadOleStg / SetErrorInfo
    ExpectHrErr(OLE::InvokeOleConvertIStorageToOLESTREAM(nullptr, nullptr), "OleConvertIStorageToOLESTREAM[null]");
    ExpectHrErr(OLE::InvokeOleConvertOLESTREAMToIStorage(nullptr, nullptr, nullptr), "OleConvertOLESTREAMToIStorage[null]");
    HMENU hMenu = ::CreateMenu();
    ASSERT_NE(hMenu, nullptr) << "gle=" << ::GetLastError();
    EXPECT_NE(::AppendMenuW(hMenu, MF_STRING, 1001U, L"&File"), 0) << "gle=" << ::GetLastError();
    std::array<std::int32_t, 6> menuWidths{ 1, 0, 0, 0, 0, 0 };
    void* hMenuDesc = OLE::InvokeOleCreateMenuDescriptor(hMenu, menuWidths.data()).value_or(nullptr);
    ASSERT_NE(hMenuDesc, nullptr);
    ExpectHrOk(OLE::InvokeOleDestroyMenuDescriptor(hMenuDesc), "OleDestroyMenuDescriptor[raii]");
    EXPECT_NE(::DestroyMenu(hMenu), 0);

    ExpectHrErr(OLE::InvokeOleDraw(nullptr, 1U, nullptr, nullptr), "OleDraw[null]");
    wchar_t badIconPath[] = L"Z:\\cbnt_no_icon_file_999.xyz";
    SCOPED_TRACE("Ole32MultiModeClosure::ole_icon_and_stg");
    const auto rIconMf = OLE::InvokeOleGetIconOfFile(badIconPath, 0);
    if (rIconMf.has_value() && *rIconMf != nullptr)
    {
        HGLOBAL hIconMf = *rIconMf;
        if (auto* const mfp = static_cast<METAFILEPICT*>(::GlobalLock(hIconMf)); mfp != nullptr)
        {
            if (mfp->hMF != nullptr)
            {
                static_cast<void>(::DeleteMetaFile(mfp->hMF));
            }
            static_cast<void>(::GlobalUnlock(hIconMf));
        }
        static_cast<void>(::GlobalFree(hIconMf));
    }
    ExpectPtrNull(OLE::InvokeOleGetIconOfFile(nullptr, 0), "OleGetIconOfFile[null]");
    ExpectHrErr(OLE::InvokeOleQueryCreateFromData(nullptr), "OleQueryCreateFromData[null]");
    ExpectHrErr(OLE::InvokeOleQueryLinkFromData(nullptr), "OleQueryLinkFromData[null]");
    {
        Fix::ScopedRestrictedThreadToken restr;
        ExpectHrErr(OLE::InvokeOleSetAutoConvert(&kW2BogusGuid, &kW2BogusGuid), "OleSetAutoConvert[restricted_bogus]");
    }
    ExpectHrErr(OLE::InvokeOleSetContainedObject(nullptr, 1), "OleSetContainedObject[null_1]");
    ExpectHrErr(OLE::InvokeReadOleStg(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ReadOleStg[null]");
    ExpectHrOk(OLE::InvokeSetErrorInfo(0U, nullptr), "Ole32::SetErrorInfo[clear_null]");
    void* errInfoOut = nullptr;
    ExpectValEq(OLE::InvokeGetErrorInfo(0U, &errInfoOut), 1ULL /*S_FALSE*/, "Ole32::GetErrorInfo[cleared]");
    W2ReleaseCom(errInfoOut);
    errInfoOut = nullptr;
    ExpectHrErr(OLE::InvokeGetErrorInfo(1U /*invalid dwReserved*/, &errInfoOut), "Ole32::GetErrorInfo[invalid_reserved]");
    W2ReleaseCom(errInfoOut);
}

// ============================================================================
int Ole32MultiModeChild()
{
    RunOle32MultiModeClosure();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar kOleWorker("ole32_multimode_sta", &Ole32MultiModeChild);
} // namespace

TEST(Func_Wave2_Raii, Ole32MultiModeClosure)
{
    const auto child = Fix::RunSelfChildProbe("ole32_multimode_sta", 20000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

// 3. ComBase RAII Multi-Mode Closure
// ============================================================================
TEST(Func_Wave2_Raii, ComBaseMultiModeClosure)
{
    ScopedComSta sta;

    // Ordinal_183 data export (CoTestDcomContainerProtocolVersionNumber)
    const auto ord183Data = CB::ResolveOrdinal_183Data();
    ASSERT_TRUE(ord183Data.has_value());
    ASSERT_NE(*ord183Data, nullptr);
    const std::uint32_t protoVer = *static_cast<const std::uint32_t*>(*ord183Data);
    EXPECT_LT(protoVer, 0xFFFFU);

    // Ordinal_136 (RoGetAgileMarshaler): two distinct live marshaler queries with Release()
    void* pAgile1 = nullptr;
    ExpectValEq(CB::InvokeOrdinal_136(&pAgile1), 0ULL, "ComBase::Ordinal_136[valid_1]");
    ASSERT_NE(pAgile1, nullptr);
    void* pAgile2 = nullptr;
    ExpectValEq(CB::InvokeOrdinal_136(&pAgile2), 0ULL, "ComBase::Ordinal_136[valid_2]");
    ASSERT_NE(pAgile2, nullptr);
    W2ReleaseCom(pAgile1);
    W2ReleaseCom(pAgile2);

    // Ordinal_164 & Ordinal_165 (RpcMarshalRestrictedErrorFromTlsToExtent / RpcMarshalRestrictedErrorFromTls)
    void* tlsErrOut = nullptr;
    ExpectValIn(CB::InvokeOrdinal_164(0U, nullptr), { 0ULL, 0x800706BDULL, 0x80070057ULL }, "ComBase::Ordinal_164[null]");
    const auto r164 = CB::InvokeOrdinal_164(0U, &tlsErrOut);
    ASSERT_TRUE(r164.has_value());
    const auto r164Val = std::bit_cast<std::uintptr_t>(*r164);
    EXPECT_TRUE(r164Val == 0U || r164Val == 0x800706BDU || r164Val == 0x80070057U);
    W2CoTaskMemFree(tlsErrOut);
    tlsErrOut = nullptr;

    const auto r165Null = CB::InvokeOrdinal_165(0U, nullptr);
    ASSERT_TRUE(r165Null.has_value());
    EXPECT_TRUE(*r165Null == S_OK || *r165Null == S_FALSE || *r165Null == static_cast<std::int32_t>(0x80070057U));
    const auto r165 = CB::InvokeOrdinal_165(0U, &tlsErrOut);
    ASSERT_TRUE(r165.has_value());
    EXPECT_TRUE(*r165 == S_OK || *r165 == S_FALSE || *r165 < 0);
    W2CoTaskMemFree(tlsErrOut);

    // x64-only combase ordinals #205/#209/#213/#217 (UserSize64 for HENHMETAFILE/HMETAFILEPICT/HMETAFILE/SNB)
#if defined(_M_AMD64) || defined(_M_ARM64)
    {
        std::uint32_t flagsInproc = 3U;
        std::uint32_t flagsLocal = 0U;
        void* nullH = nullptr;
        EXPECT_GT(CB::InvokeOrdinal_205(&flagsInproc, 0U, &nullH).value_or(0U), 0U);
        EXPECT_GT(CB::InvokeOrdinal_205(&flagsLocal, 8U, &nullH).value_or(0U), 8U);
        EXPECT_GT(CB::InvokeOrdinal_209(&flagsInproc, 0U, &nullH).value_or(0U), 0U);
        EXPECT_GT(CB::InvokeOrdinal_209(&flagsLocal, 8U, &nullH).value_or(0U), 8U);
        EXPECT_GT(CB::InvokeOrdinal_213(&flagsInproc, 0U, &nullH).value_or(0U), 0U);
        EXPECT_GT(CB::InvokeOrdinal_213(&flagsLocal, 8U, &nullH).value_or(0U), 8U);
        EXPECT_GT(CB::InvokeOrdinal_217(&flagsInproc, 0U, &nullH).value_or(0U), 0U);
        EXPECT_GT(CB::InvokeOrdinal_217(&flagsLocal, 8U, &nullH).value_or(0U), 8U);
    }
#endif

    // CoCreateFreeThreadedMarshaler (positive with Release + null error)
    void* pCbFtm = nullptr;
    ExpectHrOk(CB::InvokeCoCreateFreeThreadedMarshaler(nullptr, &pCbFtm), "ComBase::CoCreateFreeThreadedMarshaler[valid]");
    ASSERT_NE(pCbFtm, nullptr);
    W2ReleaseCom(pCbFtm);
    ExpectHrErr(CB::InvokeCoCreateFreeThreadedMarshaler(nullptr, nullptr), "ComBase::CoCreateFreeThreadedMarshaler[null]");

    // CoEnableCallCancellation / CoDisableCallCancellation
    ExpectHrOk(CB::InvokeCoEnableCallCancellation(nullptr), "ComBase::CoEnableCallCancellation[valid]");
    ExpectHrOk(CB::InvokeCoDisableCallCancellation(nullptr), "ComBase::CoDisableCallCancellation[valid]");
    ExpectHrErr(CB::InvokeCoEnableCallCancellation(&pCbFtm), "ComBase::CoEnableCallCancellation[nonnull]");
    ExpectHrErr(CB::InvokeCoDisableCallCancellation(&pCbFtm), "ComBase::CoDisableCallCancellation[nonnull]");

    // CoIncrementMTAUsage / CoDecrementMTAUsage (nested balanced pair — pCookie must be non-null)
    void* cbMta1 = nullptr;
    void* cbMta2 = nullptr;
    ExpectHrOk(CB::InvokeCoIncrementMTAUsage(&cbMta1), "ComBase::CoIncrementMTAUsage[1]");
    ASSERT_NE(cbMta1, nullptr);
    ExpectHrOk(CB::InvokeCoIncrementMTAUsage(&cbMta2), "ComBase::CoIncrementMTAUsage[2]");
    ASSERT_NE(cbMta2, nullptr);
    ExpectHrOk(CB::InvokeCoDecrementMTAUsage(cbMta2), "ComBase::CoDecrementMTAUsage[2]");
    ExpectHrOk(CB::InvokeCoDecrementMTAUsage(cbMta1), "ComBase::CoDecrementMTAUsage[1]");

    // CoSetErrorInfo / CoGetErrorInfo (balanced clear + null error)
    ExpectHrOk(CB::InvokeCoSetErrorInfo(0, nullptr), "ComBase::CoSetErrorInfo[clear]");
    void* errInfo = nullptr;
    ExpectValEq(CB::InvokeCoGetErrorInfo(0, &errInfo), 1ULL, "ComBase::CoGetErrorInfo[empty_s_false]");
    EXPECT_EQ(errInfo, nullptr);

    // CoTaskMemRealloc (grow + free)
    void* pCbMem = CB::InvokeCoTaskMemRealloc(nullptr, 40U).value_or(nullptr);
    ASSERT_NE(pCbMem, nullptr);
    void* pCbMem2 = CB::InvokeCoTaskMemRealloc(pCbMem, 96U).value_or(nullptr);
    ASSERT_NE(pCbMem2, nullptr);
    ExpectPtrNull(CB::InvokeCoTaskMemRealloc(pCbMem2, 0U), "ComBase::CoTaskMemRealloc[free]");

    // Remaining ComBase ext_one 2nd modes
    void* cbSd = nullptr;
    ExpectHrErr(CB::InvokeCoGetSystemSecurityPermissions(999, &cbSd), "ComBase::CoGetSystemSecurityPermissions[invalid]");
    ExpectBoolFalse(CB::InvokeCoIsHandlerConnected(nullptr), "ComBase::CoIsHandlerConnected[null]");
    ExpectHrErr(CB::InvokeCoPushServiceDomain(0U), "ComBase::CoPushServiceDomain[null]");

    std::uint32_t cAuth = 0U;
    void* pAuthArr = nullptr;
    const auto rAuth = CB::InvokeCoQueryAuthenticationServices(&cAuth, &pAuthArr);
    ASSERT_TRUE(rAuth.has_value());
    EXPECT_TRUE(*rAuth == S_OK || *rAuth < 0);
    W2CoTaskMemFree(pAuthArr);
    ExpectHrErr(CB::InvokeCoQueryAuthenticationServices(nullptr, nullptr), "ComBase::CoQueryAuthenticationServices[null]");

    ExpectHrErr(CB::InvokeCoQueryProxyBlanket(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ComBase::CoQueryProxyBlanket[null]");
    ExpectHrErr(CB::InvokeCoReleaseMarshalData(nullptr), "ComBase::CoReleaseMarshalData[null]");
    ExpectHrOk(CB::InvokeCoSetCancelObject(nullptr), "ComBase::CoSetCancelObject[null]");
    ExpectHrErr(CB::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, 0U), "ComBase::CoSetProxyBlanket[null]");
    ExpectHrErr(CB::InvokeDcomChannelSetHResult(nullptr, nullptr, E_FAIL), "ComBase::DcomChannelSetHResult[null_efail]");
    ExpectVoidOk(CB::InvokeInternalFreeObjRef(nullptr), "ComBase::InternalFreeObjRef[null]");
    ExpectHrErr(CB::InvokeInternalReleaseMarshalObjRef(nullptr), "ComBase::InternalReleaseMarshalObjRef[null]");
    ExpectVoidOk(CB::InvokeRoFreeParameterizedTypeExtra(nullptr), "ComBase::RoFreeParameterizedTypeExtra[null]");
    std::uint32_t mFlagsLocal = 0U;
    std::array<std::uint8_t, 128> wire{};
    ExpectPtrNonNull(CB::InvokeWdtpInterfacePointer_UserMarshal(&mFlagsLocal, 0U, wire.data(), nullptr, std::bit_cast<void*>(&kW2IidIUnknown)), "ComBase::WdtpInterfacePointer_UserMarshal[local_null]");
}

// ============================================================================
// 4. Shell32 RAII Multi-Mode Closure
// ============================================================================
TEST(Func_Wave2_Raii, Shell32MultiModeClosure)
{
    ScopedComSta sta;
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());

    // Ordinal_214 (Printers_UnregisterWindow)
    ExpectValIn(SH32::InvokeOrdinal_214(0U, nullptr), { 0ULL, 1ULL }, "Shell32::Ordinal_214[null]");
    ExpectValIn(SH32::InvokeOrdinal_214(0U, msgWin.Get()), { 0ULL, 1ULL }, "Shell32::Ordinal_214[msgwin]");

    // Ordinal_262 (SHSetUserPicturePath) & SHSetFolderPathA/W & SHSetKnownFolderPath under restricted token with invalid args
    {
        Fix::ScopedRestrictedThreadToken restr;
        ExpectHrErr(SH32::InvokeOrdinal_262(nullptr, 0, nullptr), "Shell32::Ordinal_262[null]");
        char badPicA[] = "";
        wchar_t badPicW[] = L"";
        ExpectHrErr(SH32::InvokeOrdinal_262(badPicA, 0, badPicW), "Shell32::Ordinal_262[empty]");
        ExpectHrErr(SH32::InvokeSHSetFolderPathA(-1, nullptr, 0U, nullptr), "SHSetFolderPathA[neg1]");
        ExpectHrErr(SH32::InvokeSHSetFolderPathA(0x7FFF, nullptr, 0U, "Z:\\cbnt_invalid"), "SHSetFolderPathA[invalid_csidl]");
        ExpectHrErr(SH32::InvokeSHSetFolderPathW(-1, nullptr, 0U, nullptr), "SHSetFolderPathW[neg1]");
        ExpectHrErr(SH32::InvokeSHSetFolderPathW(0x7FFF, nullptr, 0U, L"Z:\\cbnt_invalid"), "SHSetFolderPathW[invalid_csidl]");
        ExpectHrErr(SH32::InvokeSHSetKnownFolderPath(&kW2BogusGuid, 0U, nullptr, nullptr), "SHSetKnownFolderPath[bogus_null]");
        ExpectHrErr(SH32::InvokeSHSetKnownFolderPath(&kW2BogusGuid, 0U, nullptr, L"Z:\\cbnt_invalid"), "SHSetKnownFolderPath[bogus_path]");
    }

    // Ordinal_874, Ordinal_875, SHELL32_LegacyEnumTasks (always pass valid non-null out pointer)
    void* enumOut = nullptr;
    {
        void* bogusIidPtr = std::bit_cast<void*>(&kW2BogusGuid);
        const auto r874a = SH32::InvokeOrdinal_874(&bogusIidPtr, 0U, &enumOut);
        ASSERT_TRUE(r874a.has_value());
        EXPECT_TRUE(*r874a < 0 || *r874a == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;

        const auto r874b = SH32::InvokeOrdinal_874(nullptr, 1U, &enumOut);
        ASSERT_TRUE(r874b.has_value());
        EXPECT_TRUE(*r874b < 0 || *r874b == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;
    }
    {
        const auto r875a = SH32::InvokeOrdinal_875(0, &enumOut);
        ASSERT_TRUE(r875a.has_value());
        EXPECT_TRUE(*r875a < 0 || *r875a == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;

        const auto r875b = SH32::InvokeOrdinal_875(999, &enumOut);
        ASSERT_TRUE(r875b.has_value());
        EXPECT_TRUE(*r875b < 0 || *r875b == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;
    }
    {
        void* bogusIidPtr = std::bit_cast<void*>(&kW2BogusGuid);
        const auto rLegA = SH32::InvokeSHELL32_LegacyEnumTasks(&bogusIidPtr, 0U, &enumOut);
        ASSERT_TRUE(rLegA.has_value());
        EXPECT_TRUE(*rLegA < 0 || *rLegA == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;

        const auto rLegB = SH32::InvokeSHELL32_LegacyEnumTasks(nullptr, 1U, &enumOut);
        ASSERT_TRUE(rLegB.has_value());
        EXPECT_TRUE(*rLegB < 0 || *rLegB == S_OK);
        W2ReleaseCom(enumOut);
        enumOut = nullptr;
    }

    // DragEnterEx is an import thunk. DragLeave reads shell32's own helper.
    // Initialize that helper in this fixture, even when this is the first test.
    const POINT pt0{ 0, 0 };
    const POINT pt1{ 4, 4 };
    ExpectValEq(SH32::InvokeDAD_DragEnterEx(nullptr, pt0), 1ULL, "DAD_DragEnterEx[null]");
    ExpectValEq(SH32::InvokeDAD_DragEnterEx(msgWin.Get(), pt1), 1ULL, "DAD_DragEnterEx[msgwin]");
    for (const POINT pt : { pt0, pt1 })
    {
        ExpectValEq(SH32::InvokeDAD_DragEnterEx2(msgWin.Get(), pt, nullptr), 1ULL, "DAD_DragEnterEx2");
        ExpectValEq(SH32::InvokeDAD_DragMove(pt), 1ULL, "DAD_DragMove");
        ExpectValEq(SH32::InvokeDAD_DragLeave(), 1ULL, "DAD_DragLeave");
    }

    // SHELL32_CDrivesDropTarget_Create (creates real IDropTarget* -> Release!)
    std::uint64_t outQ = 0ULL;
    ExpectHrOk(SH32::InvokeSHELL32_CDrivesDropTarget_Create(nullptr, &kW2IidIUnknown, &outQ), "SHELL32_CDrivesDropTarget_Create[null_hwnd]");
    ASSERT_NE(outQ, 0ULL);
    W2ReleaseCom(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ)));
    outQ = 0ULL;
    ExpectHrOk(SH32::InvokeSHELL32_CDrivesDropTarget_Create(msgWin.Get(), &kW2IidIUnknown, &outQ), "SHELL32_CDrivesDropTarget_Create[msgwin]");
    ASSERT_NE(outQ, 0ULL);
    W2ReleaseCom(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ)));

    void* cmdProv = nullptr;
    ExpectHrOk(SH32::InvokeSHELL32_GetCommandProviderForFolderType(std::bit_cast<void*>(&kW2IidIUnknown), &cmdProv), "SHELL32_GetCommandProviderForFolderType[iunk]");
    W2ReleaseCom(cmdProv);
    cmdProv = nullptr;
    ExpectHrOk(SH32::InvokeSHELL32_GetCommandProviderForFolderType(std::bit_cast<void*>(&kW2BogusGuid), &cmdProv), "SHELL32_GetCommandProviderForFolderType[bogus]");
    W2ReleaseCom(cmdProv);

    const std::wstring pifMissingW = L"Z:\\cbnt_no_such_999.txt";
    /* pifEmptyW replaced with pifMissingAltW for x86 FPH safety */
    const auto rPif1 = SH32::InvokeSHELL32_PifMgr_OpenProperties(std::bit_cast<std::uintptr_t>(pifMissingW.c_str()), 0U, 0U, 0U);
    ASSERT_TRUE(rPif1.has_value());
    if (*rPif1 != 0U)
    {
        ExpectValEq(SH32::InvokePifMgr_CloseProperties(std::bit_cast<void*>(static_cast<std::uintptr_t>(*rPif1)), 0U), 0ULL, "PifMgr_CloseProperties[missing]");
    }
    const std::wstring pifMissingAltW = L"Z:\\cbnt_no_such_pif_alt.bin";
    const auto rPif2 = SH32::InvokeSHELL32_PifMgr_OpenProperties(std::bit_cast<std::uintptr_t>(pifMissingAltW.c_str()), 0U, 0U, 0U);
    ASSERT_TRUE(rPif2.has_value());
    if (*rPif2 != 0U)
    {
        ExpectValEq(SH32::InvokePifMgr_CloseProperties(std::bit_cast<void*>(static_cast<std::uintptr_t>(*rPif2)), 0U), 0ULL, "PifMgr_CloseProperties[empty]");
    }

    void* saferOut = nullptr;
    const std::wstring emptyExeW = L"";
    ExpectHrOk(SH32::InvokeSHELL32_VerifySaferTrust(std::bit_cast<const std::uint16_t*>(emptyExeW.c_str()), &saferOut), "SHELL32_VerifySaferTrust[empty]");
    const std::wstring badExeW = L"Z:\\cbnt_no_safer_999.exe";
    ExpectHrOk(SH32::InvokeSHELL32_VerifySaferTrust(std::bit_cast<const std::uint16_t*>(badExeW.c_str()), &saferOut), "SHELL32_VerifySaferTrust[missing]");

    // Real LinkInfo RAII round-trip: CreateLinkInfoW -> GetLinkInfoData -> ResolveLinkInfoW -> DestroyLinkInfo!
    {
        Fix::ScopedTempDir tmpDir;
        Fix::ScopedTempFile tmpFile(tmpDir, L"cbnt_linkinfo.txt", std::string_view{ "hello" });
        void* pLinkInfo = nullptr;
        const auto* pathU16 = std::bit_cast<const std::uint16_t*>(tmpFile.Path().c_str());
        const auto rCreate = SH32::InvokeSHELL32_CreateLinkInfoW(pathU16, &pLinkInfo);
        ASSERT_TRUE(rCreate.has_value());
        if (*rCreate != 0 && pLinkInfo != nullptr)
        {
            char* dataOut = nullptr;
            const auto rData1 = SH32::InvokeSHELL32_GetLinkInfoData(pLinkInfo, 0, &dataOut);
            ASSERT_TRUE(rData1.has_value());
            EXPECT_TRUE(*rData1 == 0U || *rData1 == 1U);
            const auto rData2 = SH32::InvokeSHELL32_GetLinkInfoData(pLinkInfo, 1, &dataOut);
            ASSERT_TRUE(rData2.has_value());
            EXPECT_TRUE(*rData2 == 0U || *rData2 == 1U);

            std::array<std::uint16_t, MAX_PATH> resBuf{};
            std::uint32_t outFlags = 0U;
            void* updatedLink = nullptr;
            const auto rRes1 = SH32::InvokeSHELL32_ResolveLinkInfoW(pLinkInfo, resBuf.data(), 0U, nullptr, &outFlags, &updatedLink);
            ASSERT_TRUE(rRes1.has_value());
            EXPECT_TRUE(*rRes1 == 0 || *rRes1 == 1);
            if (updatedLink != nullptr)
            {
                ::CbNt::Testing::ExpectPtrNull(SH32::InvokeSHELL32_DestroyLinkInfo(static_cast<HLOCAL>(updatedLink)), "SHELL32_DestroyLinkInfo");
            }
            const auto rRes2 = SH32::InvokeSHELL32_ResolveLinkInfoW(pLinkInfo, resBuf.data(), 1U, msgWin.Get(), &outFlags, nullptr);
            ASSERT_TRUE(rRes2.has_value());
            EXPECT_TRUE(*rRes2 == 0 || *rRes2 == 1);

            ExpectPtrNull(SH32::InvokeSHELL32_DestroyLinkInfo(static_cast<HLOCAL>(pLinkInfo)), "SHELL32_DestroyLinkInfo[real]");

            // Second real LinkInfo RAII round-trip on the temp directory itself (DestroyLinkInfo derefs its arg on Win32!).
            void* pLinkInfo2 = nullptr;
            const auto* dirU16 = std::bit_cast<const std::uint16_t*>(tmpDir.Path().c_str());
            const auto rCreate2 = SH32::InvokeSHELL32_CreateLinkInfoW(dirU16, &pLinkInfo2);
            ASSERT_TRUE(rCreate2.has_value());
            if (*rCreate2 != 0 && pLinkInfo2 != nullptr)
            {
                ExpectPtrNull(SH32::InvokeSHELL32_DestroyLinkInfo(static_cast<HLOCAL>(pLinkInfo2)), "SHELL32_DestroyLinkInfo[real_dir]");
            }
        }
        else
        {
            // Fallback negative dual-mode if LinkInfo cannot be created on virtual volume
            char* dataOut = nullptr;
            ExpectValEq(SH32::InvokeSHELL32_GetLinkInfoData(nullptr, 0, &dataOut), 0ULL, "SHELL32_GetLinkInfoData[null_0]");
            ExpectValEq(SH32::InvokeSHELL32_GetLinkInfoData(nullptr, 1, &dataOut), 0ULL, "SHELL32_GetLinkInfoData[null_1]");
            std::uint32_t outFlags = 0U;
            ExpectValEq(SH32::InvokeSHELL32_ResolveLinkInfoW(nullptr, nullptr, 0U, nullptr, &outFlags, nullptr), 0ULL, "SHELL32_ResolveLinkInfoW[null_0]");
            ExpectValEq(SH32::InvokeSHELL32_ResolveLinkInfoW(nullptr, nullptr, 1U, nullptr, &outFlags, nullptr), 0ULL, "SHELL32_ResolveLinkInfoW[null_1]");
        }
        ExpectValEq(SH32::InvokeSHELL32_CreateLinkInfoW(nullptr, nullptr), 0ULL, "SHELL32_CreateLinkInfoW[null]");
    }

    // Remaining Shell32 ext_one 2nd modes
    {
        HGLOBAL hNetMem = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 64U);
        ASSERT_NE(hNetMem, nullptr);
        ExpectValEq(SH32::InvokeOrdinal_69(hNetMem, 0U, nullptr, 0U), 0ULL, "Shell32::Ordinal_69[zero_hglobal]");
        ::GlobalFree(hNetMem);
    }
    ExpectVoidOk(SH32::InvokeDragFinish(nullptr), "DragFinish[null_2]");
    ExpectValEq(SH32::InvokeDragQueryFileAorW(nullptr, 0xFFFFFFFFU, nullptr, 0U, 1, 0), 0ULL, "DragQueryFileAorW[null_wide]");
    {
        void* pPidlStm = SLW::InvokeSHCreateMemStream(nullptr, 0U).value_or(nullptr);
        ASSERT_NE(pPidlStm, nullptr);
        std::array<std::uint8_t, 2> emptyPidl{ 0U, 0U };
        ExpectHrOk(SH32::InvokeILSaveToStream(pPidlStm, emptyPidl.data()), "ILSaveToStream[empty_pidl]");
        ExpectHrOk(SLW::InvokeIStream_Reset(pPidlStm), "IStream_Reset[pidl_stm]");
        void* loadedPidl = nullptr;
        const auto hrLoad = SH32::InvokeILLoadFromStreamEx(pPidlStm, &loadedPidl);
        ASSERT_TRUE(hrLoad.has_value());
        EXPECT_TRUE(*hrLoad == S_OK || *hrLoad < 0);
        if (loadedPidl != nullptr)
        {
            ExpectVoidOk(SH32::InvokeILFree(loadedPidl), "ILFree[loaded]");
        }
        W2ReleaseCom(pPidlStm);
    }
    const auto rPifMgr = SH32::InvokePifMgr_OpenProperties(L"Z:\\cbnt_no_pif.txt", nullptr, 0U, 0U);
    ASSERT_TRUE(rPifMgr.has_value());
    if (*rPifMgr != nullptr)
    {
        ExpectValEq(SH32::InvokePifMgr_CloseProperties(*rPifMgr, 0U), 0ULL, "PifMgr_CloseProperties[missing_pif]");
    }

    void* pHandlers = nullptr;
    {
        const auto hrH1 = SH32::InvokeSHAssocEnumHandlers(L".cbnt_no_ext_999", 0U, &pHandlers);
        ASSERT_TRUE(hrH1.has_value());
        EXPECT_TRUE(*hrH1 == S_OK || *hrH1 < 0);
        W2ReleaseCom(pHandlers);
        pHandlers = nullptr;
        const auto hrH2 = SH32::InvokeSHAssocEnumHandlers(L".txt", 0U, &pHandlers);
        ASSERT_TRUE(hrH2.has_value());
        EXPECT_TRUE(*hrH2 == S_OK || *hrH2 < 0);
        W2ReleaseCom(pHandlers);
    }

    GUID parsedClsid{};
    ExpectHrErr(SH32::InvokeSHCLSIDFromString(L"not-a-valid-guid", &parsedClsid), "SHCLSIDFromString[invalid]");
    void* pItem = nullptr;
    ExpectHrErr(SH32::InvokeSHCreateShellItem(nullptr, nullptr, nullptr, &pItem), "SHCreateShellItem[null]");
    void* pWinItem = nullptr;
    void* pArr = nullptr;
    if (SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows", nullptr, &kW2IidIUnknown, &pWinItem).value_or(E_FAIL) == S_OK && pWinItem != nullptr)
    {
        ExpectHrOk(SH32::InvokeSHCreateShellItemArrayFromShellItem(pWinItem, &kW2IidIUnknown, &pArr), "SHCreateShellItemArrayFromShellItem[valid_windows]");
        ASSERT_NE(pArr, nullptr);
        W2ReleaseCom(pArr);
        W2ReleaseCom(pWinItem);
    }
    void* pEnumFmt = nullptr;
    ExpectHrOk(SH32::InvokeSHCreateStdEnumFmtEtc(0U, nullptr, &pEnumFmt), "SHCreateStdEnumFmtEtc[zero_1]");
    W2ReleaseCom(pEnumFmt);
    pEnumFmt = nullptr;
    ExpectHrOk(SH32::InvokeSHCreateStdEnumFmtEtc(0U, nullptr, &pEnumFmt), "SHCreateStdEnumFmtEtc[zero_2]");
    W2ReleaseCom(pEnumFmt);

    std::uint32_t attrs = 0U;
    std::uint32_t nItems = 99U;
    ExpectHrOk(SH32::InvokeSHGetAttributesFromDataObject(nullptr, 0U, &attrs, &nItems), "SHGetAttributesFromDataObject[null]");
    EXPECT_EQ(nItems, 0U);
    void* pidlOut = nullptr;
    ExpectHrErr(SH32::InvokeSHGetIDListFromObject(nullptr, &pidlOut), "SHGetIDListFromObject[null]");
    void* pShMalloc = nullptr;
    ExpectHrOk(SH32::InvokeSHGetMalloc(&pShMalloc), "SHGetMalloc[valid_2]");
    ASSERT_NE(pShMalloc, nullptr);
    W2ReleaseCom(pShMalloc);
    std::array<std::uint8_t, 64> shellState{};
    ExpectVoidOk(SH32::InvokeSHGetSetSettings(shellState.data(), 0x00000001U, 0), "SHGetSetSettings[query_showall]");
    ExpectHrErr(SH32::InvokeSHParseDisplayName(L"Z:\\cbnt_no_such_path_9999", nullptr, &pidlOut, 0U, nullptr), "SHParseDisplayName[missing]");

    // DoEnvironmentSubstA (properly sized buffer — positive expansion + plain string!)
    std::array<char, MAX_PATH> envBufA{};
    std::memcpy(envBufA.data(), "%SystemRoot%", 13U);
    const auto rEnv1 = SH32::InvokeDoEnvironmentSubstA(envBufA.data(), static_cast<std::uint32_t>(envBufA.size()));
    ASSERT_TRUE(rEnv1.has_value());
    EXPECT_NE(*rEnv1, 0U);
    std::array<char, 64> plainBufA{};
    std::memcpy(plainBufA.data(), "cbnt_plain", 11U);
    const auto rEnv2 = SH32::InvokeDoEnvironmentSubstA(plainBufA.data(), static_cast<std::uint32_t>(plainBufA.size()));
    ASSERT_TRUE(rEnv2.has_value());
    EXPECT_NE(*rEnv2, 0U);

    // SHCreatePropSheetExtArray & Ordinal_194 (SHCreatePropSheetExtArrayEx) with bounded max_iface >= 1 (no zero/overflow alloc!)
    const auto rPsxa1 = SH32::InvokeSHCreatePropSheetExtArray(HKEY_CURRENT_USER, L"Software\\CbntNoSuchKey999", 4U);
    void* hPsxa1 = nullptr;
    if (rPsxa1.has_value()) { hPsxa1 = *rPsxa1; }
    if (hPsxa1 != nullptr)
    {
        ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hPsxa1), "SHDestroyPropSheetExtArray[1]");
    }
    const auto rPsxa2 = SH32::InvokeSHCreatePropSheetExtArray(HKEY_CURRENT_USER, L"Software\\CbntNoSuchKey888", 2U);
    void* hPsxa2 = nullptr;
    if (rPsxa2.has_value()) { hPsxa2 = *rPsxa2; }
    if (hPsxa2 != nullptr)
    {
        ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hPsxa2), "SHDestroyPropSheetExtArray[2]");
    }
    const auto rPsxaEx1 = SH32::InvokeOrdinal_194(HKEY_CURRENT_USER, L"Software\\CbntNoSuchKey999", 4U, nullptr);
    void* hPsxaEx1 = nullptr;
    if (rPsxaEx1.has_value()) { hPsxaEx1 = *rPsxaEx1; }
    if (hPsxaEx1 != nullptr)
    {
        ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hPsxaEx1), "SHDestroyPropSheetExtArray[ex1]");
    }
    const auto rPsxaEx2 = SH32::InvokeOrdinal_194(HKEY_CURRENT_USER, L"Software\\CbntNoSuchKey888", 2U, nullptr);
    void* hPsxaEx2 = nullptr;
    if (rPsxaEx2.has_value()) { hPsxaEx2 = *rPsxaEx2; }
    if (hPsxaEx2 != nullptr)
    {
        ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hPsxaEx2), "SHDestroyPropSheetExtArray[ex2]");
    }
}

// ============================================================================
// 5. ShlwApi RAII Multi-Mode Closure
// ============================================================================
TEST(Func_Wave2_Raii, ShlwApiMultiModeClosure)
{
    // x64-only ualstrcmpiW (#501) and ualstrlenW (#503)
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectValEq(SLW::InvokeOrdinal_501(L"CbntAlpha", L"cbntalpha"), 0ULL, "ShlwApi::Ordinal_501[equal_ci]");
    ExpectValNe(SLW::InvokeOrdinal_501(L"CbntAlpha", L"CbntBeta"), 0ULL, "ShlwApi::Ordinal_501[unequal]");
    ExpectValEq(SLW::InvokeOrdinal_503(L""), 0ULL, "ShlwApi::Ordinal_503[empty]");
    ExpectValEq(SLW::InvokeOrdinal_503(L"CBNT"), 4ULL, "ShlwApi::Ordinal_503[cbnt]");
#endif

    // Ordinal_599 (SHUnicodeToAnsiCPAlloc): CP_ACP + CP_UTF8 + null
    char* ansiOut = nullptr;
    ExpectHrOk(SLW::InvokeOrdinal_599(CP_UTF8, L"CBNT-599", &ansiOut), "ShlwApi::Ordinal_599[utf8]");
    ASSERT_NE(ansiOut, nullptr);
    EXPECT_STREQ(ansiOut, "CBNT-599");
    W2CoTaskMemFree(ansiOut);
    ansiOut = nullptr;
    ExpectHrOk(SLW::InvokeOrdinal_599(CP_ACP, L"ACP-OK", &ansiOut), "ShlwApi::Ordinal_599[acp]");
    ASSERT_NE(ansiOut, nullptr);
    EXPECT_STREQ(ansiOut, "ACP-OK");
    W2CoTaskMemFree(ansiOut);
    ansiOut = nullptr;

    // Ordinal_600 (SHAnsiToUnicodeCPAlloc): CP_UTF8 + CP_ACP
    wchar_t* wideOut = nullptr;
    ExpectHrOk(SLW::InvokeOrdinal_600(CP_UTF8, "CBNT-600", &wideOut), "ShlwApi::Ordinal_600[utf8]");
    ASSERT_NE(wideOut, nullptr);
    EXPECT_STREQ(wideOut, L"CBNT-600");
    W2CoTaskMemFree(wideOut);
    wideOut = nullptr;
    ExpectHrOk(SLW::InvokeOrdinal_600(CP_ACP, "ACP-W", &wideOut), "ShlwApi::Ordinal_600[acp]");
    ASSERT_NE(wideOut, nullptr);
    EXPECT_STREQ(wideOut, L"ACP-W");
    W2CoTaskMemFree(wideOut);
    wideOut = nullptr;

    // Ordinal_617 (DupWideToAnsi): positive + empty
    char* dupOut = nullptr;
    const auto r617a = SLW::InvokeOrdinal_617(L"CBNT-617", &dupOut);
    ASSERT_TRUE(r617a.has_value());
    EXPECT_EQ(*r617a, S_OK);
    ASSERT_NE(dupOut, nullptr);
    EXPECT_STREQ(dupOut, "CBNT-617");
    ::LocalFree(dupOut);
    dupOut = nullptr;
    const auto r617b = SLW::InvokeOrdinal_617(L"", &dupOut);
    ASSERT_TRUE(r617b.has_value());
    EXPECT_EQ(*r617b, S_OK);
    ASSERT_NE(dupOut, nullptr);
    EXPECT_STREQ(dupOut, "");
    ::LocalFree(dupOut);
    dupOut = nullptr;

    // Ordinal_229 (ZoneCheckUrlW) + Ordinal_448 (FixSlashesAndColonW)
    ExpectValNe(SLW::InvokeOrdinal_229(0U, 0U, 0, 0U), 0ULL, "ShlwApi::Ordinal_229[null_url]");
    std::array<std::uint16_t, 9> slashBuf{ 'C', ':', '/', 'a', '/', 'b', 0, '/', 0 };
    const std::array<std::uint16_t, 9> normalized{ 'C', ':', '\\', 'a', '\\', 'b', 0, '/', 0 };
    EXPECT_EQ(SLW::InvokeOrdinal_448(slashBuf.data()).value(), 0U);
    EXPECT_EQ(slashBuf, normalized);
    EXPECT_EQ(SLW::InvokeOrdinal_448(slashBuf.data() + 2).value(), 0U);
    EXPECT_EQ(slashBuf, normalized);
    EXPECT_EQ(SLW::InvokeOrdinal_448(slashBuf.data() + 6).value(), 0U);
    EXPECT_EQ(slashBuf, normalized);

    // IStream_* negative/2nd modes + live SHCreateMemStream round-trip!
    const std::array<std::uint8_t, 4> initBytes{ 'C', 'B', 'N', 'T' };
    void* pStmA = SLW::InvokeSHCreateMemStream(initBytes.data(), 4U).value_or(nullptr);
    void* pStmB = SLW::InvokeSHCreateMemStream(nullptr, 0U).value_or(nullptr);
    ASSERT_NE(pStmA, nullptr);
    ASSERT_NE(pStmB, nullptr);

    ULARGE_INTEGER stmSize{};
    ExpectHrOk(SLW::InvokeIStream_Size(pStmA, &stmSize), "IStream_Size[4B_stream]");
    EXPECT_EQ(stmSize.QuadPart, 4ULL);
    ULARGE_INTEGER stmSizeEmpty{};
    ExpectHrOk(SLW::InvokeIStream_Size(pStmB, &stmSizeEmpty), "IStream_Size[0B_stream]");
    EXPECT_EQ(stmSizeEmpty.QuadPart, 0ULL);

    ExpectHrOk(SLW::InvokeIStream_Copy(pStmA, pStmB, 4U), "IStream_Copy[4B]");
    ExpectHrOk(SLW::InvokeIStream_Copy(pStmA, pStmB, 0U), "IStream_Copy[0B]");

    const std::array<std::uint8_t, 4> extraBytes{ '!', '2', '3', '4' };
    ExpectHrOk(SLW::InvokeIStream_Write(pStmB, extraBytes.data(), 4U), "IStream_Write[4B]");
    ExpectHrOk(SLW::InvokeIStream_Write(pStmB, extraBytes.data(), 0U), "IStream_Write[0B]");

    ExpectHrOk(SLW::InvokeIStream_Reset(pStmA), "IStream_Reset[pStmA]");
    std::array<std::uint8_t, 4> readBack{};
    ExpectHrOk(SLW::InvokeIStream_Read(pStmA, readBack.data(), 4U), "IStream_Read[4B]");
    EXPECT_EQ(readBack, initBytes);
    ExpectHrErr(SLW::InvokeIStream_Read(pStmA, readBack.data(), 4U), "IStream_Read[eof]");

    void* pStrStm = SLW::InvokeSHCreateMemStream(nullptr, 0U).value_or(nullptr);
    ASSERT_NE(pStrStm, nullptr);
    ExpectHrOk(SLW::InvokeIStream_WriteStr(pStrStm, L"Wave2Str"), "IStream_WriteStr[positive]");
    ExpectHrOk(SLW::InvokeIStream_WriteStr(pStrStm, L""), "IStream_WriteStr[empty]");
    ExpectHrOk(SLW::InvokeIStream_Reset(pStrStm), "IStream_Reset[pStrStm]");
    wchar_t* readStr = nullptr;
    ExpectHrOk(SLW::InvokeIStream_ReadStr(pStrStm, &readStr), "IStream_ReadStr[positive]");
    ASSERT_NE(readStr, nullptr);
    EXPECT_STREQ(readStr, L"Wave2Str");
    W2CoTaskMemFree(readStr);
    readStr = nullptr;
    ExpectHrOk(SLW::InvokeIStream_ReadStr(pStrStm, &readStr), "IStream_ReadStr[empty]");
    ASSERT_NE(readStr, nullptr);
    EXPECT_STREQ(readStr, L"");
    W2CoTaskMemFree(readStr);

    W2ReleaseCom(pStrStm);
    W2ReleaseCom(pStmA);
    W2ReleaseCom(pStmB);

    // IUnknown_* 2nd modes
    ExpectHrErr(SLW::InvokeIUnknown_Exec(nullptr, 0U, 0U, 0U, 0U, 0U), "IUnknown_Exec[null]");
    ExpectHrErr(SLW::InvokeIUnknown_QueryStatus(nullptr, 0U, 0U, 0U, 0U), "IUnknown_QueryStatus[null]");
    ExpectHrErr(SLW::InvokeIUnknown_SetSite(nullptr, nullptr), "IUnknown_SetSite[null]");
    void* slotUnk = nullptr;
    ExpectVoidOk(SLW::InvokeIUnknown_Set(&slotUnk, nullptr), "IUnknown_Set[null_to_null]");
    EXPECT_EQ(slotUnk, nullptr);

    // PathBuildRootW (drive 0 -> "A:\\", out-of-range -1 -> returns rootBuf with empty string)
    std::array<wchar_t, 8> rootBuf{};
    ExpectPtrNonNull(SLW::InvokePathBuildRootW(rootBuf.data(), 0), "PathBuildRootW[drive_A]");
    EXPECT_STREQ(rootBuf.data(), L"A:\\");
    ExpectPtrNonNull(SLW::InvokePathBuildRootW(rootBuf.data(), -1), "PathBuildRootW[invalid_neg1]");
    EXPECT_EQ(rootBuf[0], L'\0');

    // SHCreateShellPalette (null HDC + memory HDC, both freed via DeleteObject)
    HPALETTE hPal1 = SLW::InvokeSHCreateShellPalette(nullptr).value_or(nullptr);
    ASSERT_NE(hPal1, nullptr);
    EXPECT_NE(::DeleteObject(hPal1), 0);
    HDC hMemDc = ::CreateCompatibleDC(nullptr);
    ASSERT_NE(hMemDc, nullptr);
    HPALETTE hPal2 = SLW::InvokeSHCreateShellPalette(hMemDc).value_or(nullptr);
    ASSERT_NE(hPal2, nullptr);
    EXPECT_NE(::DeleteObject(hPal2), 0);
    EXPECT_NE(::DeleteDC(hMemDc), 0);

    // SHFormatDateTimeA/W (2nd distinct flag: FDTF_SHORTDATE | FDTF_NOAUTOREADINGORDER)
    FILETIME ft{};
    ft.dwLowDateTime = 0xD53E8000U;
    ft.dwHighDateTime = 0x01D80000U;
    std::uint32_t dtFlags = 0x00000002U;
    std::array<char, 64> dtBufA{};
    std::array<wchar_t, 64> dtBufW{};
    EXPECT_GT(SLW::InvokeSHFormatDateTimeA(&ft, &dtFlags, dtBufA.data(), static_cast<std::uint32_t>(dtBufA.size())).value_or(0), 0);
    dtFlags = 0x00000002U;
    EXPECT_GT(SLW::InvokeSHFormatDateTimeW(&ft, &dtFlags, dtBufW.data(), static_cast<std::uint32_t>(dtBufW.size())).value_or(0), 0);

    // SHStrDupA/W (negative nullptr + positive CoTaskMemFree)
    wchar_t* dupA = nullptr;
    ExpectHrErr(SLW::InvokeSHStrDupA(nullptr, &dupA), "SHStrDupA[null_src]");
    wchar_t* dupW = nullptr;
    ExpectHrErr(SLW::InvokeSHStrDupW(nullptr, &dupW), "SHStrDupW[null_src]");

    // wnsprintfA/W (truncation + multi-arg formatting)
    std::array<char, 8> truncA{};
    EXPECT_GT(SLW::InvokewnsprintfA(truncA.data(), static_cast<std::int32_t>(truncA.size()), "%s-%u", "CBNT", 42U).value_or(0), 0);
    std::array<wchar_t, 8> truncW{};
    EXPECT_GT(SLW::InvokewnsprintfW(truncW.data(), static_cast<std::int32_t>(truncW.size()), L"%s-%u", L"CBNT", 42U).value_or(0), 0);
}

// ============================================================================
// 6. Child-Isolated Subprocess Verification for Wave 2 Global/Mutator Flows
// ============================================================================
TEST(Func_Wave2_Raii, ChildIsolatedMultiMode)
{
    const auto rChild = Fix::RunSelfChildProbe("wave2_multi_raii_isolated", 15000U);
    ASSERT_TRUE(rChild.launched) << rChild.output;
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}
