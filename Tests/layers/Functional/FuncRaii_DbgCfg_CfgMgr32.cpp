/// @file FuncRaii_DbgCfg_CfgMgr32.cpp
/// @brief Strongly-typed C++23 RAII functional coverage for read-only `cfgmgr32.dll` APIs:
///        Range-List interval algebra, local machine connection, live PnP root devnode tree,
///        two-phase buffer sizing for device/class/interface IDs and properties, read-only
///        registry keys, PnP notifications, LogConf/ResDes traversal, CMP queries, DevQuery,
///        and SwDevice boundaries.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/CfgMgr32Exports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{

namespace CM = CbNt::Layers::CfgMgr32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

constexpr std::uint32_t kCrSuccess = 0U;
constexpr std::uint32_t kCrBufferSmall = 0x1AU;
constexpr std::uint32_t kInvalidDevInst = 0xDEAD0001U;

void* BogusMachineHandle() noexcept
{
    return std::bit_cast<void*>(std::uintptr_t{ 0x0000BAD0U });
}

// ============================================================================
// RAII Wrappers (zero handle / range-list / notification / registry leaks)
// ============================================================================

class ScopedRangeList final
{
public:
    ScopedRangeList() noexcept
    {
        std::uintptr_t rl = 0U;
        const auto cr = CM::InvokeCM_Create_Range_List(&rl, 0U);
        if (cr.has_value() && *cr == kCrSuccess)
        {
            m_rlh = rl;
            m_valid = true;
        }
    }

    ScopedRangeList(const ScopedRangeList&) = delete;
    ScopedRangeList& operator=(const ScopedRangeList&) = delete;

    ~ScopedRangeList() noexcept
    {
        if (m_valid)
        {
            const auto cr = CM::InvokeCM_Free_Range_List(m_rlh, 0U);
            m_freeOk = cr.has_value() && (*cr == kCrSuccess);
        }
    }

    [[nodiscard]] bool Valid() const noexcept { return m_valid; }
    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_rlh; }

private:
    std::uintptr_t m_rlh{ 0U };
    bool m_valid{ false };
    bool m_freeOk{ true };
};

class ScopedCmMachine final
{
public:
    explicit ScopedCmMachine(bool useWide) noexcept
    {
        void* hMach = nullptr;
        const auto cr = useWide
            ? CM::InvokeCM_Connect_MachineW(nullptr, &hMach)
            : CM::InvokeCM_Connect_MachineA(nullptr, &hMach);
        if (cr.has_value() && *cr == kCrSuccess)
        {
            m_hMachine = hMach;
            m_connected = true;
        }
    }

    ScopedCmMachine(const ScopedCmMachine&) = delete;
    ScopedCmMachine& operator=(const ScopedCmMachine&) = delete;

    ~ScopedCmMachine() noexcept
    {
        if (m_hMachine != nullptr)
        {
            const auto cr = CM::InvokeCM_Disconnect_Machine(m_hMachine);
            m_discOk = cr.has_value() && (*cr == kCrSuccess);
        }
    }

    [[nodiscard]] bool Connected() const noexcept { return m_connected; }
    [[nodiscard]] void* Get() const noexcept { return m_hMachine; }

private:
    void* m_hMachine{ nullptr };
    bool m_connected{ false };
    bool m_discOk{ true };
};

class ScopedRegKey final
{
public:
    ScopedRegKey() noexcept = default;
    explicit ScopedRegKey(HKEY hKey) noexcept : m_hKey(hKey) {}

    ScopedRegKey(const ScopedRegKey&) = delete;
    ScopedRegKey& operator=(const ScopedRegKey&) = delete;

    ~ScopedRegKey() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_hKey != nullptr)
        {
            ::RegCloseKey(m_hKey);
            m_hKey = nullptr;
        }
    }

    [[nodiscard]] HKEY* Out() noexcept
    {
        Reset();
        return &m_hKey;
    }

    [[nodiscard]] HKEY Get() const noexcept { return m_hKey; }

private:
    HKEY m_hKey{ nullptr };
};

class ScopedCmNotification final
{
public:
    ScopedCmNotification() noexcept = default;
    ScopedCmNotification(const ScopedCmNotification&) = delete;
    ScopedCmNotification& operator=(const ScopedCmNotification&) = delete;

    ~ScopedCmNotification() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_handle != nullptr)
        {
            const auto cr = CM::InvokeCM_Unregister_Notification(m_handle);
            m_unregOk = cr.has_value() && (*cr == kCrSuccess);
            m_handle = nullptr;
        }
    }

    [[nodiscard]] void** Out() noexcept
    {
        Reset();
        return &m_handle;
    }

    [[nodiscard]] void* Get() const noexcept { return m_handle; }

private:
    void* m_handle{ nullptr };
    bool m_unregOk{ true };
};

// ============================================================================
// Portable POD Structs & Callbacks
// ============================================================================

struct LocalDevPropKey final
{
    GUID fmtid;
    std::uint32_t pid;
};

struct LocalDevPropCompKey final
{
    LocalDevPropKey key;
    std::uint32_t store;
    const wchar_t* pszLocaleName;
};

struct LocalDevObject final
{
    std::uint32_t objectType;
    const wchar_t* pszObjectId;
    std::uint32_t cPropertyCount;
    const void* pProperties;
};

struct LocalCmNotifyFilter final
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
    } u;
};
static_assert(sizeof(LocalCmNotifyFilter) == 416U);

struct DevQuerySyncState final
{
    HANDLE hDone{ nullptr };
    std::atomic<std::uint32_t> addCount{ 0U };
};

struct LocalDevQueryActionData final
{
    std::uint32_t action;
    union
    {
        std::uint32_t state;
        LocalDevObject deviceObject;
    } data;
};
#if defined(_WIN64)
static_assert(offsetof(LocalDevQueryActionData, data) == 8U);
#else
static_assert(offsetof(LocalDevQueryActionData, data) == 4U);
#endif

std::uint32_t CALLBACK DummyCmNotifyCallback(
    void* /*hNotify*/,
    void* /*ctx*/,
    std::uint32_t /*action*/,
    void* /*eventData*/,
    std::uint32_t /*eventDataSize*/)
{
    return 0U;
}

void WINAPI DevQuerySyncCallback(
    void* /*hDevQuery*/,
    void* pContext,
    const LocalDevQueryActionData* pActionData)
{
    auto* st = static_cast<DevQuerySyncState*>(pContext);
    if (st == nullptr || pActionData == nullptr)
    {
        return;
    }
    if (pActionData->action == 1U /*DevQueryResultAdd*/)
    {
        st->addCount.fetch_add(1U);
    }
    else if (pActionData->action == 0U /*DevQueryResultStateChange*/ && pActionData->data.state == 1U /*EnumCompleted*/)
    {
        if (st->hDone != nullptr)
        {
            ::SetEvent(st->hDone);
        }
    }
}

GUID BogusGuid() noexcept
{
    return GUID{ 0xDEAD0001U, 0xBEEFU, 0x4000U, { 0x80U, 0x00U, 0xCAU, 0xFEU, 0xBAU, 0xBEU, 0x00U, 0x01U } };
}

// ============================================================================
// Group A: LogConf / ResDes / Resource Conflict / Arbitrator / Detection / Power
// ============================================================================
int ChildRunCfgMgrLogConfConflictAndPowerBoundaries()
{
    Fix::ScopedRestrictedThreadToken restricted;
    ChildOutcomeTracker v;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[logconf]");

    void* hBogus = BogusMachineHandle();
    std::uintptr_t lcHandle = 0U;
    std::uintptr_t rdHandle = 0U;
    std::uintptr_t conflictHandle = 0U;
    std::uint32_t outU32 = 0U;
    std::int32_t outBool = 0;
    alignas(8) std::array<std::uint8_t, 128> resBuf{};
    GUID g1 = BogusGuid();
    GUID g2 = BogusGuid();
    GUID g3 = BogusGuid();

    // D0: CMP_Init_Detection / CMP_WaitServicesAvailable
    v.VerifyWin32Err(CM::InvokeCMP_Init_Detection(0x37), "CMP_Init_Detection[v1]");
    v.VerifyWin32Err(CM::InvokeCMP_Init_Detection(0x41), "CMP_Init_Detection[v2]");
    v.VerifyWin32Err(CM::InvokeCMP_WaitServicesAvailable(0x37U), "CMP_WaitServicesAvailable[v1]");
    v.VerifyWin32Err(CM::InvokeCMP_WaitServicesAvailable(0x41U), "CMP_WaitServicesAvailable[v2]");

    // D0: CM_Add_Empty_Log_Conf / _Ex
    v.VerifyWin32Err(CM::InvokeCM_Add_Empty_Log_Conf(&lcHandle, kInvalidDevInst, 0U, 0U), "CM_Add_Empty_Log_Conf[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Empty_Log_Conf(nullptr, 0U, 1U, 1U), "CM_Add_Empty_Log_Conf[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Empty_Log_Conf_Ex(&lcHandle, kInvalidDevInst, 0U, 0U, hBogus), "CM_Add_Empty_Log_Conf_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Empty_Log_Conf_Ex(nullptr, 0U, 1U, 1U, nullptr), "CM_Add_Empty_Log_Conf_Ex[null_f1]");

    // D0: CM_Free_Log_Conf / _Ex
    v.VerifyWin32Err(CM::InvokeCM_Free_Log_Conf(0U, 0U), "CM_Free_Log_Conf[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Log_Conf(0xBAD0U, 1U), "CM_Free_Log_Conf[bogus_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Log_Conf_Ex(0U, 0U, nullptr), "CM_Free_Log_Conf_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Log_Conf_Ex(0xBAD0U, 1U, hBogus), "CM_Free_Log_Conf_Ex[bogus_f1]");

    // D0: CM_Get_Log_Conf_Priority / _Ex
    v.VerifyWin32Err(CM::InvokeCM_Get_Log_Conf_Priority(0U, &outU32, 0U), "CM_Get_Log_Conf_Priority[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Log_Conf_Priority(0xBAD0U, nullptr, 1U), "CM_Get_Log_Conf_Priority[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Log_Conf_Priority_Ex(0U, &outU32, 0U, nullptr), "CM_Get_Log_Conf_Priority_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Log_Conf_Priority_Ex(0xBAD0U, nullptr, 1U, hBogus), "CM_Get_Log_Conf_Priority_Ex[bogus_f1]");

    // D0: CM_Get_Next_Log_Conf / _Ex (SDK types PLOG_CONF, LOG_CONF, ULONG, HMACHINE)
    LOG_CONF nextLc = 0U;
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Log_Conf(&nextLc, static_cast<LOG_CONF>(0U), 0UL), "CM_Get_Next_Log_Conf[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Log_Conf(nullptr, static_cast<LOG_CONF>(0xBAD0U), 1UL), "CM_Get_Next_Log_Conf[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Log_Conf_Ex(&nextLc, static_cast<LOG_CONF>(0U), 0UL, nullptr), "CM_Get_Next_Log_Conf_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Log_Conf_Ex(nullptr, static_cast<LOG_CONF>(0xBAD0U), 1UL, static_cast<HMACHINE>(hBogus)), "CM_Get_Next_Log_Conf_Ex[bogus_f1]");

    // D0: CM_Add_Res_Des / _Ex / Modify / Free / Free_Handle / Get_Next / Get_Data / Get_Data_Size
    v.VerifyWin32Err(CM::InvokeCM_Add_Res_Des(&rdHandle, 0U, 0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U), "CM_Add_Res_Des[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Res_Des(nullptr, 0xBAD0U, 1U, nullptr, 0U, 1U), "CM_Add_Res_Des[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Res_Des_Ex(&rdHandle, 0U, 0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U, hBogus), "CM_Add_Res_Des_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Res_Des_Ex(nullptr, 0xBAD0U, 1U, nullptr, 0U, 1U, nullptr), "CM_Add_Res_Des_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Modify_Res_Des(&rdHandle, 0U, 0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U), "CM_Modify_Res_Des[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Modify_Res_Des(nullptr, 0xBAD0U, 1U, nullptr, 0U, 1U), "CM_Modify_Res_Des[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Modify_Res_Des_Ex(&rdHandle, 0U, 0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U, hBogus), "CM_Modify_Res_Des_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Modify_Res_Des_Ex(nullptr, 0xBAD0U, 1U, nullptr, 0U, 1U, nullptr), "CM_Modify_Res_Des_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des(&rdHandle, 0U, 0U), "CM_Free_Res_Des[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des(nullptr, 0xBAD0U, 1U), "CM_Free_Res_Des[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des_Ex(&rdHandle, 0U, 0U, hBogus), "CM_Free_Res_Des_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des_Ex(nullptr, 0xBAD0U, 1U, nullptr), "CM_Free_Res_Des_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des_Handle(0U), "CM_Free_Res_Des_Handle[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Res_Des_Handle(0xBAD0U), "CM_Free_Res_Des_Handle[bogus]");

    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Res_Des(&rdHandle, 0U, 0U, &outU32, 0U), "CM_Get_Next_Res_Des[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Res_Des(nullptr, 0xBAD0U, 1U, nullptr, 1U), "CM_Get_Next_Res_Des[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Res_Des_Ex(&rdHandle, 0U, 0U, &outU32, 0U, hBogus), "CM_Get_Next_Res_Des_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Next_Res_Des_Ex(nullptr, 0xBAD0U, 1U, nullptr, 1U, nullptr), "CM_Get_Next_Res_Des_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data(0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U), "CM_Get_Res_Des_Data[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data(0xBAD0U, nullptr, 0U, 1U), "CM_Get_Res_Des_Data[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Ex(0U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U, hBogus), "CM_Get_Res_Des_Data_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Ex(0xBAD0U, nullptr, 0U, 1U, nullptr), "CM_Get_Res_Des_Data_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Size(&outU32, 0U, 0U), "CM_Get_Res_Des_Data_Size[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Size(nullptr, 0xBAD0U, 1U), "CM_Get_Res_Des_Data_Size[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Size_Ex(&outU32, 0U, 0U, hBogus), "CM_Get_Res_Des_Data_Size_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Res_Des_Data_Size_Ex(nullptr, 0xBAD0U, 1U, nullptr), "CM_Get_Res_Des_Data_Size_Ex[null_f1]");

    // D0: Resource conflict & Arbitrator APIs
    v.VerifyWin32Err(CM::InvokeCM_Detect_Resource_Conflict(kInvalidDevInst, 0U, resBuf.data(), 0U, &outBool, 0U), "CM_Detect_Resource_Conflict[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Detect_Resource_Conflict(0U, 1U, nullptr, 0U, nullptr, 1U), "CM_Detect_Resource_Conflict[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Detect_Resource_Conflict_Ex(kInvalidDevInst, 0U, resBuf.data(), 0U, &outBool, 0U, hBogus), "CM_Detect_Resource_Conflict_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Detect_Resource_Conflict_Ex(0U, 1U, nullptr, 0U, nullptr, 1U, nullptr), "CM_Detect_Resource_Conflict_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Query_Resource_Conflict_List(&conflictHandle, 0U, 1U, resBuf.data(), static_cast<std::uint32_t>(resBuf.size()), 0U, hBogus), "CM_Query_Resource_Conflict_List[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Resource_Conflict_List(nullptr, 0U, 0U, nullptr, 0U, 1U, nullptr), "CM_Query_Resource_Conflict_List[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_Count(0U, &outU32), "CM_Get_Resource_Conflict_Count[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_Count(0xBAD0U, nullptr), "CM_Get_Resource_Conflict_Count[null]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_DetailsA(0U, 0U, resBuf.data()), "CM_Get_Resource_Conflict_DetailsA[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_DetailsA(0xBAD0U, 1U, nullptr), "CM_Get_Resource_Conflict_DetailsA[null]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_DetailsW(0U, 0U, resBuf.data()), "CM_Get_Resource_Conflict_DetailsW[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Get_Resource_Conflict_DetailsW(0xBAD0U, 1U, nullptr), "CM_Get_Resource_Conflict_DetailsW[null]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Resource_Conflict_Handle(0U), "CM_Free_Resource_Conflict_Handle[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Free_Resource_Conflict_Handle(0xBAD0U), "CM_Free_Resource_Conflict_Handle[bogus]");

    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Data(nullptr, 0U, 0U, 0U, 0U), "CM_Query_Arbitrator_Free_Data[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Data(resBuf.data(), 1U, 1U, 1U, 1U), "CM_Query_Arbitrator_Free_Data[buf_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Data_Ex(nullptr, 0U, 0U, 0U, 0U, nullptr), "CM_Query_Arbitrator_Free_Data_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Data_Ex(resBuf.data(), 1U, 1U, 1U, 1U, hBogus), "CM_Query_Arbitrator_Free_Data_Ex[bogus_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Size(nullptr, 0U, 0U, 0U), "CM_Query_Arbitrator_Free_Size[null_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Size(&outU32, 1U, 1U, 1U), "CM_Query_Arbitrator_Free_Size[out_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Size_Ex(nullptr, 0U, 0U, 0U, nullptr), "CM_Query_Arbitrator_Free_Size_Ex[null_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Arbitrator_Free_Size_Ex(&outU32, 1U, 1U, 1U, hBogus), "CM_Query_Arbitrator_Free_Size_Ex[bogus_f1]");

    // D0 & D1: Retired PowerScheme / Detection / Eject_PC_Ex APIs (return CR_CALL_NOT_IMPLEMENTED / CR_INVALID_POINTER)
    v.VerifyWin32Err(CM::InvokeCM_Delete_PowerScheme(0U, 0U), "CM_Delete_PowerScheme[z0]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_PowerScheme(0x41U, 1U), "CM_Delete_PowerScheme[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Duplicate_PowerScheme(0U, 0U, 0U), "CM_Duplicate_PowerScheme[z0]");
    v.VerifyWin32Err(CM::InvokeCM_Duplicate_PowerScheme(static_cast<std::uintptr_t>(-1), 1U, 1U), "CM_Duplicate_PowerScheme[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Import_PowerScheme(0U, 0U, 0U), "CM_Import_PowerScheme[z0]");
    v.VerifyWin32Err(CM::InvokeCM_Import_PowerScheme(static_cast<std::uintptr_t>(-1), 1U, 1U), "CM_Import_PowerScheme[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_ActiveScheme(0x37U, 2U), "CM_Set_ActiveScheme[v1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_ActiveScheme(0x41U, 1U), "CM_Set_ActiveScheme[v2]");
    v.VerifyWin32Err(CM::InvokeCM_RestoreAll_DefaultPowerSchemes(1U), "CM_RestoreAll_DefaultPowerSchemes[f1]");
    v.VerifyWin32Err(CM::InvokeCM_RestoreAll_DefaultPowerSchemes(0xFFFFFFFFU), "CM_RestoreAll_DefaultPowerSchemes[fmax]");
    v.VerifyWin32Err(CM::InvokeCM_Restore_DefaultPowerScheme(1U, 1U), "CM_Restore_DefaultPowerScheme[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Restore_DefaultPowerScheme(0xFFFFFFFFU, 0xFFFFFFFFU), "CM_Restore_DefaultPowerScheme[fmax]");
    v.VerifyWin32Err(CM::InvokeCM_Write_UserPowerKey(&g1, &g2, &g3, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), 0U, 0U, 0U), "CM_Write_UserPowerKey[guids]");
    v.VerifyWin32Err(CM::InvokeCM_Write_UserPowerKey(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U, 0U), "CM_Write_UserPowerKey[null]");

    v.VerifyWin32Err(CM::InvokeCM_Run_Detection(1U), "CM_Run_Detection[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Run_Detection(0xFFFFFFFFU), "CM_Run_Detection[fmax]");
    v.VerifyWin32Err(CM::InvokeCM_Run_Detection_Ex(0U, hBogus), "CM_Run_Detection_Ex[f0]");
    v.VerifyWin32Err(CM::InvokeCM_Run_Detection_Ex(1U, hBogus), "CM_Run_Detection_Ex[f1]");

    v.VerifyWin32Err(CM::InvokeCM_Request_Eject_PC_Ex(nullptr), "CM_Request_Eject_PC_Ex[null]");
    v.VerifyWin32Err(CM::InvokeCM_Request_Eject_PC_Ex(hBogus), "CM_Request_Eject_PC_Ex[bogus]");

    return v.ExitCode();
}

// ============================================================================
// Group B: DevNode / SubTree / Interface / Registry / Property / Driver Mutators
// ============================================================================
int ChildRunCfgMgrDevNodeAndDriverMutatorBoundaries()
{
    Fix::ScopedRestrictedThreadToken restricted;
    ChildOutcomeTracker v;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[mutators]");

    void* hBogus = BogusMachineHandle();
    GUID gBad = BogusGuid();
    std::uint32_t devOut = 0U;
    std::uint32_t lenOut = 0U;
    std::uint32_t rebootFlag = 0U;
    std::uint32_t vetoType = 0U;
    std::array<char, 64> bufA{ 'C', 'B', 'N', 'T', '\0' };
    std::array<wchar_t, 64> bufW{ L'C', L'B', L'N', L'T', L'\0' };
    alignas(8) std::array<std::uint8_t, 64> propData{};

    // D0: CM_Add_IDA / W / _ExA / _ExW
    v.VerifyWin32Err(CM::InvokeCM_Add_IDA(kInvalidDevInst, bufA.data(), 0U), "CM_Add_IDA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_IDA(0U, nullptr, 1U), "CM_Add_IDA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Add_IDW(kInvalidDevInst, bufW.data(), 0U), "CM_Add_IDW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_IDW(0U, nullptr, 1U), "CM_Add_IDW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Add_ID_ExA(kInvalidDevInst, bufA.data(), 0U, hBogus), "CM_Add_ID_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_ID_ExA(0U, nullptr, 1U, nullptr), "CM_Add_ID_ExA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Add_ID_ExW(kInvalidDevInst, bufW.data(), 0U, hBogus), "CM_Add_ID_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Add_ID_ExW(0U, nullptr, 1U, nullptr), "CM_Add_ID_ExW[null_f1]");

    // D1: CM_Create_DevNode* / CM_Disable_DevNode* / CM_Enable_DevNode* / CM_Reenumerate_DevNode* / CM_Setup_DevNode* / CM_Uninstall_DevNode*
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNodeA(&devOut, bufA.data(), kInvalidDevInst, 0U), "CM_Create_DevNodeA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNodeA(nullptr, nullptr, 0U, 1U), "CM_Create_DevNodeA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNodeW(&devOut, bufW.data(), kInvalidDevInst, 0U), "CM_Create_DevNodeW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNodeW(nullptr, nullptr, 0U, 1U), "CM_Create_DevNodeW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNode_ExA(&devOut, bufA.data(), kInvalidDevInst, 0U, hBogus), "CM_Create_DevNode_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Create_DevNode_ExW(&devOut, bufW.data(), kInvalidDevInst, 0U, hBogus), "CM_Create_DevNode_ExW[bogus_f0]");

    v.VerifyWin32Err(CM::InvokeCM_Disable_DevNode(kInvalidDevInst, 0U), "CM_Disable_DevNode[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Disable_DevNode(0U, 1U), "CM_Disable_DevNode[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Disable_DevNode_Ex(kInvalidDevInst, 0U, hBogus), "CM_Disable_DevNode_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Enable_DevNode(kInvalidDevInst, 0U), "CM_Enable_DevNode[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Enable_DevNode(0U, 1U), "CM_Enable_DevNode[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Enable_DevNode_Ex(kInvalidDevInst, 0U, hBogus), "CM_Enable_DevNode_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Reenumerate_DevNode(kInvalidDevInst, 0U), "CM_Reenumerate_DevNode[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Reenumerate_DevNode(0U, 1U), "CM_Reenumerate_DevNode[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Reenumerate_DevNode_Ex(kInvalidDevInst, 0U, hBogus), "CM_Reenumerate_DevNode_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Setup_DevNode(0U, 0U), "CM_Setup_DevNode[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Setup_DevNode(kInvalidDevInst, 1U), "CM_Setup_DevNode[bogus_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Setup_DevNode_Ex(0U, 0U, hBogus), "CM_Setup_DevNode_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Uninstall_DevNode(0U, 0U), "CM_Uninstall_DevNode[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Uninstall_DevNode(1U, 1U), "CM_Uninstall_DevNode[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Uninstall_DevNode_Ex(0U, 0U, hBogus), "CM_Uninstall_DevNode_Ex[bogus_f0]");

    // D0: CM_Move_DevNode / _Ex, CM_Query_Remove_SubTree / _Ex, CM_Remove_SubTree / _Ex, CM_Query_And_Remove_SubTree*
    v.VerifyWin32Err(CM::InvokeCM_Move_DevNode(kInvalidDevInst, kInvalidDevInst, 0U), "CM_Move_DevNode[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Move_DevNode(0U, 0U, 1U), "CM_Move_DevNode[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Move_DevNode_Ex(kInvalidDevInst, kInvalidDevInst, 0U, hBogus), "CM_Move_DevNode_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Move_DevNode_Ex(0U, 0U, 1U, nullptr), "CM_Move_DevNode_Ex[zero_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Query_Remove_SubTree(0U, 0U), "CM_Query_Remove_SubTree[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Remove_SubTree(kInvalidDevInst, 1U), "CM_Query_Remove_SubTree[bogus_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Remove_SubTree_Ex(0U, 0U, nullptr), "CM_Query_Remove_SubTree_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_Remove_SubTree_Ex(kInvalidDevInst, 1U, hBogus), "CM_Query_Remove_SubTree_Ex[bogus_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Remove_SubTree(0U, 0U), "CM_Remove_SubTree[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Remove_SubTree(1U, 1U), "CM_Remove_SubTree[one_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Remove_SubTree_Ex(0U, 0U, nullptr), "CM_Remove_SubTree_Ex[zero_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Remove_SubTree_Ex(0U, 1U, hBogus), "CM_Remove_SubTree_Ex[bogus_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTreeA(kInvalidDevInst, &vetoType, bufA.data(), static_cast<std::uint32_t>(bufA.size()), 0U), "CM_Query_And_Remove_SubTreeA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTreeA(0U, nullptr, nullptr, 0U, 1U), "CM_Query_And_Remove_SubTreeA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTreeW(kInvalidDevInst, &vetoType, bufW.data(), static_cast<std::uint32_t>(bufW.size()), 0U), "CM_Query_And_Remove_SubTreeW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTreeW(0U, nullptr, nullptr, 0U, 1U), "CM_Query_And_Remove_SubTreeW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTree_ExA(kInvalidDevInst, &vetoType, bufA.data(), static_cast<std::uint32_t>(bufA.size()), 0U, hBogus), "CM_Query_And_Remove_SubTree_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTree_ExA(0U, nullptr, nullptr, 0U, 1U, nullptr), "CM_Query_And_Remove_SubTree_ExA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTree_ExW(kInvalidDevInst, &vetoType, bufW.data(), static_cast<std::uint32_t>(bufW.size()), 0U, hBogus), "CM_Query_And_Remove_SubTree_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Query_And_Remove_SubTree_ExW(0U, nullptr, nullptr, 0U, 1U, nullptr), "CM_Query_And_Remove_SubTree_ExW[null_f1]");

    // D1: CM_Request_Device_Eject*
    v.VerifyWin32Err(CM::InvokeCM_Request_Device_EjectA(0U, &vetoType, bufA.data(), static_cast<std::uint32_t>(bufA.size()), 0U), "CM_Request_Device_EjectA[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Request_Device_EjectW(0U, &vetoType, bufW.data(), static_cast<std::uint32_t>(bufW.size()), 0U), "CM_Request_Device_EjectW[zero]");
    v.VerifyWin32Err(CM::InvokeCM_Request_Device_Eject_ExA(0U, &vetoType, bufA.data(), static_cast<std::uint32_t>(bufA.size()), 0U, hBogus), "CM_Request_Device_Eject_ExA[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Request_Device_Eject_ExW(0U, &vetoType, bufW.data(), static_cast<std::uint32_t>(bufW.size()), 0U, hBogus), "CM_Request_Device_Eject_ExW[bogus]");

    // D0: CM_Register_Device_Driver / _Ex
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Driver(kInvalidDevInst, 0U), "CM_Register_Device_Driver[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Driver(0U, 1U), "CM_Register_Device_Driver[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Driver_Ex(kInvalidDevInst, 0U, hBogus), "CM_Register_Device_Driver_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Driver_Ex(kInvalidDevInst, 1U, nullptr), "CM_Register_Device_Driver_Ex[null_f1]");

    // D0: CM_Register_Device_Interface* / CM_Unregister_Device_Interface*
    lenOut = static_cast<std::uint32_t>(bufA.size());
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_InterfaceA(kInvalidDevInst, &gBad, "", bufA.data(), &lenOut, 0U), "CM_Register_Device_InterfaceA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_InterfaceA(kInvalidDevInst, nullptr, nullptr, nullptr, nullptr, 1U), "CM_Register_Device_InterfaceA[null_f1]");
    lenOut = static_cast<std::uint32_t>(bufW.size());
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_InterfaceW(kInvalidDevInst, &gBad, L"", bufW.data(), &lenOut, 0U), "CM_Register_Device_InterfaceW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_InterfaceW(kInvalidDevInst, nullptr, nullptr, nullptr, nullptr, 1U), "CM_Register_Device_InterfaceW[null_f1]");
    lenOut = static_cast<std::uint32_t>(bufA.size());
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Interface_ExA(kInvalidDevInst, &gBad, "", bufA.data(), &lenOut, 0U, hBogus), "CM_Register_Device_Interface_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Interface_ExA(kInvalidDevInst, nullptr, nullptr, nullptr, nullptr, 1U, nullptr), "CM_Register_Device_Interface_ExA[null_f1]");
    lenOut = static_cast<std::uint32_t>(bufW.size());
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Interface_ExW(kInvalidDevInst, &gBad, L"", bufW.data(), &lenOut, 0U, hBogus), "CM_Register_Device_Interface_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Register_Device_Interface_ExW(kInvalidDevInst, nullptr, nullptr, nullptr, nullptr, 1U, nullptr), "CM_Register_Device_Interface_ExW[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_InterfaceA(nullptr, 0U), "CM_Unregister_Device_InterfaceA[null_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_InterfaceA("CBNT_NO_IF", 1U), "CM_Unregister_Device_InterfaceA[bad_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_InterfaceW(nullptr, 0U), "CM_Unregister_Device_InterfaceW[null_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_InterfaceW(L"CBNT_NO_IF", 1U), "CM_Unregister_Device_InterfaceW[bad_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_Interface_ExA("CBNT_NO_IF", 0U, hBogus), "CM_Unregister_Device_Interface_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_Interface_ExA(nullptr, 1U, nullptr), "CM_Unregister_Device_Interface_ExA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_Interface_ExW(L"CBNT_NO_IF", 0U, hBogus), "CM_Unregister_Device_Interface_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Unregister_Device_Interface_ExW(nullptr, 1U, nullptr), "CM_Unregister_Device_Interface_ExW[null_f1]");

    // D0 & D1: Delete registry keys
    v.VerifyWin32Err(CM::InvokeCM_Delete_DevNode_Key(kInvalidDevInst, 0U, 0U), "CM_Delete_DevNode_Key[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_DevNode_Key(0U, 0U, 1U), "CM_Delete_DevNode_Key[zero_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_DevNode_Key_Ex(kInvalidDevInst, 0U, 0U, hBogus), "CM_Delete_DevNode_Key_Ex[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Class_Key(&gBad, 0U), "CM_Delete_Class_Key[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Class_Key(nullptr, 1U), "CM_Delete_Class_Key[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Class_Key_Ex(&gBad, 0U, hBogus), "CM_Delete_Class_Key_Ex[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Device_Interface_KeyA("CBNT_NO_IF", 0U), "CM_Delete_Device_Interface_KeyA[bad]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Device_Interface_KeyW(L"CBNT_NO_IF", 0U), "CM_Delete_Device_Interface_KeyW[bad]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Device_Interface_Key_ExA("CBNT_NO_IF", 0U, hBogus), "CM_Delete_Device_Interface_Key_ExA[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Device_Interface_Key_ExW(L"CBNT_NO_IF", 0U, hBogus), "CM_Delete_Device_Interface_Key_ExW[bogus]");

    // D0 & D1: Property / Problem / Registry Property / HW Profile setters
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_PropertyW(&gBad, nullptr, 0U, nullptr, 0U, 0U), "CM_Set_Class_PropertyW[null_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_PropertyW(&gBad, propData.data(), 0U, propData.data(), 0U, 1U), "CM_Set_Class_PropertyW[bad_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_Property_ExW(&gBad, nullptr, 0U, nullptr, 0U, 0U, hBogus), "CM_Set_Class_Property_ExW[bogus]");

    v.VerifyWin32Err(CM::InvokeCM_Set_Class_Registry_PropertyA(&gBad, 0U, propData.data(), static_cast<std::uint32_t>(propData.size()), 0U, hBogus), "CM_Set_Class_Registry_PropertyA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_Registry_PropertyA(&gBad, 1U, propData.data(), 16U, 1U, nullptr), "CM_Set_Class_Registry_PropertyA[bad_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_Registry_PropertyW(&gBad, 0U, propData.data(), static_cast<std::uint32_t>(propData.size()), 0U, hBogus), "CM_Set_Class_Registry_PropertyW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Class_Registry_PropertyW(&gBad, 1U, propData.data(), 16U, 1U, nullptr), "CM_Set_Class_Registry_PropertyW[bad_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Problem(kInvalidDevInst, 0U, 0U), "CM_Set_DevNode_Problem[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Problem(0x41U, 1U, 1U), "CM_Set_DevNode_Problem[bad_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Problem_Ex(kInvalidDevInst, 0U, 0U, hBogus), "CM_Set_DevNode_Problem_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Problem_Ex(kInvalidDevInst, 1U, 1U, nullptr), "CM_Set_DevNode_Problem_Ex[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_PropertyW(kInvalidDevInst, propData.data(), 0U, propData.data(), 0U, 0U), "CM_Set_DevNode_PropertyW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_PropertyW(kInvalidDevInst, nullptr, 0U, nullptr, 0U, 1U), "CM_Set_DevNode_PropertyW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Property_ExW(kInvalidDevInst, propData.data(), 0U, propData.data(), 0U, 0U, hBogus), "CM_Set_DevNode_Property_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Property_ExW(kInvalidDevInst, nullptr, 0U, nullptr, 0U, 1U, nullptr), "CM_Set_DevNode_Property_ExW[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_PropertyA(kInvalidDevInst, 0U, propData.data(), 0U, 0U), "CM_Set_DevNode_Registry_PropertyA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_PropertyA(kInvalidDevInst, 1U, nullptr, 0U, 1U), "CM_Set_DevNode_Registry_PropertyA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_PropertyW(kInvalidDevInst, 0U, propData.data(), 0U, 0U), "CM_Set_DevNode_Registry_PropertyW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_PropertyW(kInvalidDevInst, 1U, nullptr, 0U, 1U), "CM_Set_DevNode_Registry_PropertyW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_Property_ExA(kInvalidDevInst, 0U, propData.data(), 0U, 0U, hBogus), "CM_Set_DevNode_Registry_Property_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_Property_ExA(kInvalidDevInst, 1U, nullptr, 0U, 1U, nullptr), "CM_Set_DevNode_Registry_Property_ExA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_Property_ExW(kInvalidDevInst, 0U, propData.data(), 0U, 0U, hBogus), "CM_Set_DevNode_Registry_Property_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_DevNode_Registry_Property_ExW(kInvalidDevInst, 1U, nullptr, 0U, 1U, nullptr), "CM_Set_DevNode_Registry_Property_ExW[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_Device_Interface_PropertyW(L"CBNT_NO_IF", propData.data(), 0U, propData.data(), 16U, 0U), "CM_Set_Device_Interface_PropertyW[bad_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Device_Interface_PropertyW(L"CBNT_NO_IF", nullptr, 0U, nullptr, 0U, 1U), "CM_Set_Device_Interface_PropertyW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Device_Interface_Property_ExW(L"CBNT_NO_IF", propData.data(), 0U, propData.data(), 16U, 0U, hBogus), "CM_Set_Device_Interface_Property_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_Device_Interface_Property_ExW(L"CBNT_NO_IF", nullptr, 0U, nullptr, 0U, 1U, nullptr), "CM_Set_Device_Interface_Property_ExW[null_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof(1U, 1U), "CM_Set_HW_Prof[f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof(0xFFFFFFFFU, 0xFFFFFFFFU), "CM_Set_HW_Prof[fmax]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Ex(0U, 0U, hBogus), "CM_Set_HW_Prof_Ex[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Ex(1U, 1U, hBogus), "CM_Set_HW_Prof_Ex[bogus_f1]");

    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_FlagsA(bufA.data(), 0U, 0U, 0U), "CM_Set_HW_Prof_FlagsA[bad_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_FlagsA(nullptr, 0U, 0U, 1U), "CM_Set_HW_Prof_FlagsA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_FlagsW(bufW.data(), 0U, 0U, 0U), "CM_Set_HW_Prof_FlagsW[bad_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_FlagsW(nullptr, 0U, 0U, 1U), "CM_Set_HW_Prof_FlagsW[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Flags_ExA(bufA.data(), 0x41U, 0U, 0U, hBogus), "CM_Set_HW_Prof_Flags_ExA[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Flags_ExA(nullptr, 0U, 0U, 1U, hBogus), "CM_Set_HW_Prof_Flags_ExA[null_f1]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Flags_ExW(bufW.data(), 0x41U, 0U, 0U, hBogus), "CM_Set_HW_Prof_Flags_ExW[bogus_f0]");
    v.VerifyWin32Err(CM::InvokeCM_Set_HW_Prof_Flags_ExW(nullptr, 0U, 0U, 1U, hBogus), "CM_Set_HW_Prof_Flags_ExW[null_f1]");

    // D1: Driver Package & PnP State Export boundaries (zero driver store mutation)
    lenOut = static_cast<std::uint32_t>(bufW.size());
    v.VerifyWin32Err(CM::InvokeCM_Add_Driver_PackageW(L"", L"", 0U, nullptr, 0ULL, bufW.data(), &lenOut, &rebootFlag, 0U), "CM_Add_Driver_PackageW[empty]");
    v.VerifyWin32Err(CM::InvokeCM_Add_Driver_Package_ExW(L"", L"", 0U, nullptr, 0ULL, bufW.data(), &lenOut, &rebootFlag, 0U, hBogus), "CM_Add_Driver_Package_ExW[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Driver_PackageW(L"", nullptr, 0ULL, &rebootFlag, 0U), "CM_Delete_Driver_PackageW[empty]");
    v.VerifyWin32Err(CM::InvokeCM_Delete_Driver_Package_ExW(L"", nullptr, 0ULL, &rebootFlag, 0U, hBogus), "CM_Delete_Driver_Package_ExW[bogus]");
    v.VerifyWin32Err(CM::InvokeCM_Install_DriverW(nullptr, nullptr, nullptr, 0ULL, nullptr, 0U), "CM_Install_DriverW[null]");
    v.VerifyWin32Err(CM::InvokeCM_Uninstall_DriverW(nullptr, nullptr, nullptr, 0ULL, nullptr, 0U), "CM_Uninstall_DriverW[null]");
    v.VerifyWin32Err(CM::InvokeCM_Export_Pnp_StateW(L"", nullptr, 0U, 0ULL, nullptr, 0U), "CM_Export_Pnp_StateW[empty]");

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegCfgMgrLogConf(
    "raii_dbgcfg_cfgmgr_logconf_power",
    &ChildRunCfgMgrLogConfConflictAndPowerBoundaries);

const Fix::ChildSpecRegistrar kRegCfgMgrMutators(
    "raii_dbgcfg_cfgmgr_devnode_mutators",
    &ChildRunCfgMgrDevNodeAndDriverMutatorBoundaries);

} // namespace

// ============================================================================
// 1. Live Range-List Algebra, Machine Connections, Version & Status Helpers
// ============================================================================
TEST(Func_Raii_DbgCfg_CfgMgr32, RangeListAlgebraMachineAndHelpers)
{
    // Pure in-memory CM_*_Range_List interval algebra with RAII cleanup
    ScopedRangeList rlA;
    ScopedRangeList rlB;
    ScopedRangeList rlDup;
    ScopedRangeList rlMerged;
    ScopedRangeList rlInter;
    ScopedRangeList rlInv;
    ASSERT_TRUE(rlA.Valid());
    ASSERT_TRUE(rlB.Valid());
    ASSERT_TRUE(rlDup.Valid());
    ASSERT_TRUE(rlMerged.Valid());
    ASSERT_TRUE(rlInter.Valid());
    ASSERT_TRUE(rlInv.Valid());

    ExpectWin32Ok(CM::InvokeCM_Add_Range(0x1000ULL, 0x1FFFULL, rlA.Get(), 0U), "CM_Add_Range[A1]");
    ExpectWin32Ok(CM::InvokeCM_Add_Range(0x4000ULL, 0x4FFFULL, rlA.Get(), 0U), "CM_Add_Range[A2]");
    ExpectWin32Ok(CM::InvokeCM_Add_Range(0x1800ULL, 0x4800ULL, rlB.Get(), 0U), "CM_Add_Range[B1]");

    std::uint64_t foundStart = 0ULL;
    ExpectWin32Ok(CM::InvokeCM_Find_Range(&foundStart, 0x1000ULL, 0x1000U, ~0xFFFULL, 0x5000ULL, rlA.Get(), 0U), "CM_Find_Range[gap]");
    EXPECT_EQ(foundStart, 0x2000ULL);
    ExpectWin32Err(CM::InvokeCM_Find_Range(nullptr, 0ULL, 0U, 0ULL, 0ULL, 0U, 1U), "CM_Find_Range[null_f1]");

    std::uint64_t rStart = 0ULL;
    std::uint64_t rEnd = 0ULL;
    std::uintptr_t rElem = 0U;
    ExpectWin32Ok(CM::InvokeCM_First_Range(rlA.Get(), &rStart, &rEnd, &rElem, 0U), "CM_First_Range[live]");
    EXPECT_EQ(rStart, 0x1000ULL);
    EXPECT_EQ(rEnd, 0x1FFFULL);
    ExpectWin32Err(CM::InvokeCM_First_Range(0U, &rStart, &rEnd, &rElem, 1U), "CM_First_Range[bogus_f1]");

    ExpectWin32Ok(CM::InvokeCM_Next_Range(&rElem, &rStart, &rEnd, 0U), "CM_Next_Range[live]");
    EXPECT_EQ(rStart, 0x4000ULL);
    EXPECT_EQ(rEnd, 0x4FFFULL);
    ExpectWin32Err(CM::InvokeCM_Next_Range(nullptr, &rStart, &rEnd, 1U), "CM_Next_Range[null_f1]");

    ExpectWin32Ok(CM::InvokeCM_Dup_Range_List(rlA.Get(), rlDup.Get(), 0U), "CM_Dup_Range_List[live]");
    ExpectWin32Err(CM::InvokeCM_Dup_Range_List(0U, 0U, 1U), "CM_Dup_Range_List[bogus_f1]");

    ExpectWin32Ok(CM::InvokeCM_Merge_Range_List(rlA.Get(), rlB.Get(), rlMerged.Get(), 0U), "CM_Merge_Range_List[live]");
    ExpectWin32Err(CM::InvokeCM_Merge_Range_List(0U, 0U, 0U, 1U), "CM_Merge_Range_List[bogus_f1]");

    ExpectWin32Ok(CM::InvokeCM_Intersect_Range_List(rlA.Get(), rlB.Get(), rlInter.Get(), 0U), "CM_Intersect_Range_List[live]");
    ExpectWin32Err(CM::InvokeCM_Intersect_Range_List(0U, 0U, 0U, 1U), "CM_Intersect_Range_List[bogus_f1]");

    ExpectWin32Ok(CM::InvokeCM_Invert_Range_List(rlA.Get(), rlInv.Get(), 0x5FFFULL, 0U), "CM_Invert_Range_List[live]");
    ExpectWin32Err(CM::InvokeCM_Invert_Range_List(0U, 0U, 0ULL, 1U), "CM_Invert_Range_List[bogus_f1]");

    ExpectWin32Ok(CM::InvokeCM_Delete_Range(0x1000ULL, 0x1FFFULL, rlDup.Get(), 0U), "CM_Delete_Range[live]");
    ExpectWin32Err(CM::InvokeCM_Delete_Range(0ULL, 0ULL, 0U, 1U), "CM_Delete_Range[bogus_f1]");

    // Machine connect/disconnect (A & W) + version / global state / dock / error mapping
    ScopedCmMachine machA(false);
    ASSERT_TRUE(machA.Connected());
    ScopedCmMachine machW(true);
    ASSERT_TRUE(machW.Connected());

    void* dummyMach = nullptr;
    ExpectWin32Err(CM::InvokeCM_Connect_MachineA("\\\\cbnt-no-such-host-9999", &dummyMach), "CM_Connect_MachineA[bad_unc]");
    ExpectWin32Err(CM::InvokeCM_Connect_MachineW(L"\\\\cbnt-no-such-host-9999", &dummyMach), "CM_Connect_MachineW[bad_unc]");

    ExpectValNe(CM::InvokeCM_Get_Version_Ex(nullptr), 0U, "CM_Get_Version_Ex[local]");
    ExpectValEq(CM::InvokeCM_Get_Version_Ex(BogusMachineHandle()), 0U, "CM_Get_Version_Ex[bogus]");

    ExpectBoolTrue(CM::InvokeCM_Is_Version_Available(0x0400U), "CM_Is_Version_Available[v4]");
    ExpectBoolFalse(CM::InvokeCM_Is_Version_Available(0xFFFFU), "CM_Is_Version_Available[vFFFF]");
    ExpectBoolTrue(CM::InvokeCM_Is_Version_Available_Ex(0x0400U, nullptr), "CM_Is_Version_Available_Ex[v4]");
    ExpectBoolFalse(CM::InvokeCM_Is_Version_Available_Ex(0xFFFFU, BogusMachineHandle()), "CM_Is_Version_Available_Ex[bogus]");

    std::uint32_t gState = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Global_State(&gState, 0U), "CM_Get_Global_State[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Global_State(nullptr, 0U), "CM_Get_Global_State[null]");
    ExpectWin32Ok(CM::InvokeCM_Get_Global_State_Ex(&gState, 0U, nullptr), "CM_Get_Global_State_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Global_State_Ex(&gState, 0U, BogusMachineHandle()), "CM_Get_Global_State_Ex[bogus]");

    std::int32_t dockPresent = 0;
    ExpectWin32Ok(CM::InvokeCM_Is_Dock_Station_Present(&dockPresent), "CM_Is_Dock_Station_Present[live]");
    ExpectWin32Err(CM::InvokeCM_Is_Dock_Station_Present(nullptr), "CM_Is_Dock_Station_Present[null]");
    ExpectWin32Ok(CM::InvokeCM_Is_Dock_Station_Present_Ex(&dockPresent, nullptr), "CM_Is_Dock_Station_Present_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Is_Dock_Station_Present_Ex(&dockPresent, BogusMachineHandle()), "CM_Is_Dock_Station_Present_Ex[bogus]");

    ExpectValEq(CM::InvokeCM_MapCrToWin32Err(kCrSuccess, 999U), 0U, "CM_MapCrToWin32Err[success]");
    ExpectValNe(CM::InvokeCM_MapCrToWin32Err(0x5U /*CR_INVALID_DEVNODE*/, 999U), 0U, "CM_MapCrToWin32Err[err]");
    ExpectValEq(CM::InvokeCM_MapCrToSpErr(kCrSuccess, 999U), 0U, "CM_MapCrToSpErr[success]");
    ExpectValNe(CM::InvokeCM_MapCrToSpErr(0x5U, 999U), 0U, "CM_MapCrToSpErr[err]");

    // CMP read-only queries & notification boundary
    ExpectValEq(CM::InvokeCMP_WaitNoPendingInstallEvents(0U), 0U, "CMP_WaitNoPendingInstallEvents[zero]");
    std::uint32_t srvFlags = 0U;
    ExpectWin32Ok(CM::InvokeCMP_GetServerSideDeviceInstallFlags(&srvFlags, 0, 0U), "CMP_GetServerSideDeviceInstallFlags[live]");
    std::uint32_t blkLen = 0U;
    ExpectWin32Err(CM::InvokeCMP_GetBlockedDriverInfo(nullptr, &blkLen, 0U, nullptr), "CMP_GetBlockedDriverInfo[null_f0]");
    ExpectWin32Err(CM::InvokeCMP_GetBlockedDriverInfo(nullptr, &blkLen, 1U, BogusMachineHandle()), "CMP_GetBlockedDriverInfo[bogus_f1]");
    ExpectValEq(CM::InvokeCMP_RegisterServiceNotification(1U, 1U, 1U, 1U), 0, "CMP_RegisterServiceNotification[invalid]");
}

// ============================================================================
// 2. Live PnP Root DevNode Tree, Two-Phase Buffer Sizing, Classes & Interfaces
// ============================================================================
TEST(Func_Raii_DbgCfg_CfgMgr32, DevNodeTreeTwoPhaseSizingClassesAndInterfaces)
{
    void* hBogus = BogusMachineHandle();

    // Locate root devnode -> child -> parent -> sibling -> depth
    std::uint32_t rootDev = 0U;
    ExpectWin32Ok(CM::InvokeCM_Locate_DevNodeA(&rootDev, nullptr, 0U), "CM_Locate_DevNodeA[root]");
    ExpectWin32Err(CM::InvokeCM_Locate_DevNodeA(nullptr, nullptr, 1U), "CM_Locate_DevNodeA[null_f1]");
    ExpectWin32Ok(CM::InvokeCM_Locate_DevNode_ExA(&rootDev, nullptr, 0U, nullptr), "CM_Locate_DevNode_ExA[root]");
    ExpectWin32Err(CM::InvokeCM_Locate_DevNode_ExA(&rootDev, nullptr, 1U, hBogus), "CM_Locate_DevNode_ExA[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Locate_DevNode_ExW(&rootDev, nullptr, 0U, nullptr), "CM_Locate_DevNode_ExW[root]");
    ExpectWin32Err(CM::InvokeCM_Locate_DevNode_ExW(&rootDev, nullptr, 1U, hBogus), "CM_Locate_DevNode_ExW[bogus_f1]");

    std::uint32_t childDev = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Child(&childDev, rootDev, 0U), "CM_Get_Child[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Child(&childDev, kInvalidDevInst, 1U), "CM_Get_Child[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_Child_Ex(&childDev, rootDev, 0U, nullptr), "CM_Get_Child_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Child_Ex(&childDev, kInvalidDevInst, 1U, hBogus), "CM_Get_Child_Ex[bogus_f1]");

    std::uint32_t parentDev = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Parent(&parentDev, childDev, 0U), "CM_Get_Parent[live]");
    EXPECT_EQ(parentDev, rootDev);
    ExpectWin32Err(CM::InvokeCM_Get_Parent(&parentDev, kInvalidDevInst, 1U), "CM_Get_Parent[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_Parent_Ex(&parentDev, childDev, 0U, nullptr), "CM_Get_Parent_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Parent_Ex(&parentDev, kInvalidDevInst, 1U, hBogus), "CM_Get_Parent_Ex[bogus_f1]");

    std::uint32_t sibDev = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Sibling(&sibDev, childDev, 0U), "CM_Get_Sibling[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Sibling(&sibDev, kInvalidDevInst, 1U), "CM_Get_Sibling[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_Sibling_Ex(&sibDev, childDev, 0U, nullptr), "CM_Get_Sibling_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Sibling_Ex(&sibDev, kInvalidDevInst, 1U, hBogus), "CM_Get_Sibling_Ex[bogus_f1]");

    std::uint32_t depth = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Depth_Ex(&depth, childDev, 0U, nullptr), "CM_Get_Depth_Ex[live]");
    EXPECT_EQ(depth, 1U);
    ExpectWin32Err(CM::InvokeCM_Get_Depth_Ex(&depth, kInvalidDevInst, 1U, hBogus), "CM_Get_Depth_Ex[bogus_f1]");

    // Two-phase device ID sizing + fill (A / ExA / ExW)
    std::uint32_t idLen = 0U;
    std::uint32_t bogusIdLen = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_Size(&idLen, childDev, 0U), "CM_Get_Device_ID_Size[live]");
    ASSERT_GT(idLen, 0U);
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_Size(&bogusIdLen, kInvalidDevInst, 0U), "CM_Get_Device_ID_Size[bogus]");

    std::uint32_t idLenEx = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_Size_Ex(&idLenEx, childDev, 0U, nullptr), "CM_Get_Device_ID_Size_Ex[live]");
    EXPECT_EQ(idLenEx, idLen);
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_Size_Ex(&bogusIdLen, kInvalidDevInst, 0U, hBogus), "CM_Get_Device_ID_Size_Ex[bogus]");

    std::vector<char> devIdA(idLen + 2U, '\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_IDA(childDev, devIdA.data(), static_cast<std::uint32_t>(devIdA.size()), 0U), "CM_Get_Device_IDA[fill]");
    ASSERT_NE(devIdA[0], '\0');
    ExpectWin32Err(CM::InvokeCM_Get_Device_IDA(kInvalidDevInst, nullptr, 0U, 1U), "CM_Get_Device_IDA[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_ExA(childDev, devIdA.data(), static_cast<std::uint32_t>(devIdA.size()), 0U, nullptr), "CM_Get_Device_ID_ExA[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_ExA(kInvalidDevInst, nullptr, 0U, 1U, hBogus), "CM_Get_Device_ID_ExA[bogus_f1]");

    std::vector<wchar_t> devIdW(idLen + 2U, L'\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_ExW(childDev, devIdW.data(), static_cast<std::uint32_t>(devIdW.size()), 0U, nullptr), "CM_Get_Device_ID_ExW[fill]");
    ASSERT_NE(devIdW[0], L'\0');
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_ExW(kInvalidDevInst, nullptr, 0U, 1U, hBogus), "CM_Get_Device_ID_ExW[bogus_f1]");

    // Two-phase device ID list sizing + fill (A / ExA / ExW / CMP)
    std::uint32_t reqLen = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_List_SizeA(&reqLen, nullptr, 0U), "CM_Get_Device_ID_List_SizeA[live]");
    ASSERT_GT(reqLen, 0U);
    std::vector<char> listBufA(reqLen + 2U, '\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_ListA(nullptr, listBufA.data(), static_cast<std::uint32_t>(listBufA.size()), 0U), "CM_Get_Device_ID_ListA[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_ListA(nullptr, nullptr, 0U, 0xFFFFFFFFU), "CM_Get_Device_ID_ListA[bad_flag]");

    std::uint32_t reqLenExA = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_List_Size_ExA(&reqLenExA, nullptr, 0U, nullptr), "CM_Get_Device_ID_List_Size_ExA[live]");
    ASSERT_GT(reqLenExA, 0U);
    std::vector<char> listExA(reqLenExA + 2U, '\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_List_ExA(nullptr, listExA.data(), static_cast<std::uint32_t>(listExA.size()), 0U, nullptr), "CM_Get_Device_ID_List_ExA[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_List_ExA(nullptr, nullptr, 0U, 0xFFFFFFFFU, hBogus), "CM_Get_Device_ID_List_ExA[bogus]");

    std::uint32_t reqLenExW = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_List_Size_ExW(&reqLenExW, nullptr, 0U, nullptr), "CM_Get_Device_ID_List_Size_ExW[live]");
    ASSERT_GT(reqLenExW, 0U);
    std::vector<wchar_t> listExW(reqLenExW + 2U, L'\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_ID_List_ExW(nullptr, listExW.data(), static_cast<std::uint32_t>(listExW.size()), 0U, nullptr), "CM_Get_Device_ID_List_ExW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_ID_List_ExW(nullptr, nullptr, 0U, 0xFFFFFFFFU, hBogus), "CM_Get_Device_ID_List_ExW[bogus]");

    std::uint32_t cmpReqLen = 0U;
    ExpectWin32Ok(CM::InvokeCMP_Get_Device_ID_List_Size(&cmpReqLen, nullptr, 0), "CMP_Get_Device_ID_List_Size[live]");
    ASSERT_GT(cmpReqLen, 0U);
    std::vector<wchar_t> cmpListBuf(cmpReqLen + 2U, L'\0');
    ExpectWin32Ok(CM::InvokeCMP_Get_Device_ID_List(nullptr, cmpListBuf.data(), static_cast<std::uint32_t>(cmpListBuf.size()), 0), "CMP_Get_Device_ID_List[fill]");
    ExpectWin32Err(CM::InvokeCMP_Get_Device_ID_List(nullptr, nullptr, 0U, -1), "CMP_Get_Device_ID_List[bad_flag]");

    // Status + DevNode properties (two-phase query -> fill) + custom properties
    std::uint32_t devStatus = 0U;
    std::uint32_t devProblem = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Status(&devStatus, &devProblem, childDev, 0U), "CM_Get_DevNode_Status[live]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Status(&devStatus, &devProblem, kInvalidDevInst, 0U), "CM_Get_DevNode_Status[bogus]");
    ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Status_Ex(&devStatus, &devProblem, childDev, 0U, nullptr), "CM_Get_DevNode_Status_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Status_Ex(&devStatus, &devProblem, kInvalidDevInst, 0U, hBogus), "CM_Get_DevNode_Status_Ex[bogus]");

    // Find a devnode with CM_DRP_DEVICEDESC (1U) for genuine two-phase registry property fill
    std::uint32_t propDev = childDev;
    std::uint32_t curNode = childDev;
    for (std::uint32_t step = 0U; step < 32U; ++step)
    {
        std::uint32_t rt = 0U;
        std::uint32_t probeLen = 0U;
        const auto cr = CM::InvokeCM_Get_DevNode_Registry_PropertyW(curNode, 1U, &rt, nullptr, &probeLen, 0U);
        if (cr.has_value() && *cr == kCrBufferSmall && probeLen > 0U)
        {
            propDev = curNode;
            break;
        }
        std::uint32_t nextSib = 0U;
        if (CM::InvokeCM_Get_Sibling(&nextSib, curNode, 0U).value_or(1U) != kCrSuccess)
        {
            break;
        }
        curNode = nextSib;
    }

    std::uint32_t regType = 0U;
    std::uint32_t propBufLen = 0U;
    const auto rRegA = CM::InvokeCM_Get_DevNode_Registry_PropertyA(propDev, 1U, &regType, nullptr, &propBufLen, 0U);
    ASSERT_TRUE(rRegA.has_value());
    if (*rRegA == kCrBufferSmall && propBufLen > 0U)
    {
        std::vector<std::uint8_t> propBytes(propBufLen + 4U, 0U);
        std::uint32_t capA = static_cast<std::uint32_t>(propBytes.size());
        ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Registry_PropertyA(propDev, 1U, &regType, propBytes.data(), &capA, 0U), "CM_Get_DevNode_Registry_PropertyA[fill]");
        capA = static_cast<std::uint32_t>(propBytes.size());
        ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Registry_Property_ExA(propDev, 1U, &regType, propBytes.data(), &capA, 0U, nullptr), "CM_Get_DevNode_Registry_Property_ExA[fill]");
    }
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_PropertyA(kInvalidDevInst, 1U, &regType, nullptr, &propBufLen, 1U), "CM_Get_DevNode_Registry_PropertyA[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_Property_ExA(kInvalidDevInst, 1U, &regType, nullptr, &propBufLen, 1U, hBogus), "CM_Get_DevNode_Registry_Property_ExA[bogus_f1]");

    propBufLen = 0U;
    const auto rRegW = CM::InvokeCM_Get_DevNode_Registry_PropertyW(propDev, 1U, &regType, nullptr, &propBufLen, 0U);
    ASSERT_TRUE(rRegW.has_value());
    if (*rRegW == kCrBufferSmall && propBufLen > 0U)
    {
        std::vector<std::uint8_t> propBytesW(propBufLen + 4U, 0U);
        std::uint32_t capW = static_cast<std::uint32_t>(propBytesW.size());
        ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Registry_PropertyW(propDev, 1U, &regType, propBytesW.data(), &capW, 0U), "CM_Get_DevNode_Registry_PropertyW[fill]");
        capW = static_cast<std::uint32_t>(propBytesW.size());
        ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Registry_Property_ExW(propDev, 1U, &regType, propBytesW.data(), &capW, 0U, nullptr), "CM_Get_DevNode_Registry_Property_ExW[fill]");
    }
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_PropertyW(kInvalidDevInst, 1U, &regType, nullptr, &propBufLen, 1U), "CM_Get_DevNode_Registry_PropertyW[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Registry_Property_ExW(kInvalidDevInst, 1U, &regType, nullptr, &propBufLen, 1U, hBogus), "CM_Get_DevNode_Registry_Property_ExW[bogus_f1]");

    // Two-phase DevNode unified property query (DEVPKEY_Device_InstanceId)
    LocalDevPropKey instKey{};
    instKey.fmtid = { 0x78C34FC8U, 0x104AU, 0x4ACAU, { 0x9EU, 0xA4U, 0x52U, 0x4DU, 0x52U, 0x99U, 0x6EU, 0x57U } };
    instKey.pid = 256U;
    std::uint32_t devPropType = 0U;
    std::uint32_t devPropLen = 0U;
    ExpectValEq(CM::InvokeCM_Get_DevNode_Property_ExW(childDev, &instKey, &devPropType, nullptr, &devPropLen, 0U, nullptr), kCrBufferSmall, "CM_Get_DevNode_Property_ExW[size_query]");
    ASSERT_GT(devPropLen, 0U);
    std::vector<std::uint8_t> devPropBuf(devPropLen, 0U);
    std::uint32_t devPropCap = static_cast<std::uint32_t>(devPropBuf.size());
    ExpectWin32Ok(CM::InvokeCM_Get_DevNode_Property_ExW(childDev, &instKey, &devPropType, devPropBuf.data(), &devPropCap, 0U, nullptr), "CM_Get_DevNode_Property_ExW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Property_ExW(kInvalidDevInst, &instKey, &devPropType, nullptr, &devPropCap, 1U, hBogus), "CM_Get_DevNode_Property_ExW[bogus_f1]");

    // Custom property negative boundaries (nonexistent custom name + bogus devinst)
    propBufLen = 0U;
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyA(childDev, "CBNT_NO_PROP", &regType, nullptr, &propBufLen, 0U), "CM_Get_DevNode_Custom_PropertyA[missing_f0]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyA(kInvalidDevInst, "CBNT_NO_PROP", &regType, nullptr, &propBufLen, 1U), "CM_Get_DevNode_Custom_PropertyA[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyW(childDev, L"CBNT_NO_PROP", &regType, nullptr, &propBufLen, 0U), "CM_Get_DevNode_Custom_PropertyW[missing_f0]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_PropertyW(kInvalidDevInst, L"CBNT_NO_PROP", &regType, nullptr, &propBufLen, 1U), "CM_Get_DevNode_Custom_PropertyW[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExA(childDev, "CBNT_NO_PROP", &regType, nullptr, &propBufLen, 0U, nullptr), "CM_Get_DevNode_Custom_Property_ExA[missing_f0]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExA(kInvalidDevInst, "CBNT_NO_PROP", &regType, nullptr, &propBufLen, 1U, hBogus), "CM_Get_DevNode_Custom_Property_ExA[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExW(childDev, L"CBNT_NO_PROP", &regType, nullptr, &propBufLen, 0U, nullptr), "CM_Get_DevNode_Custom_Property_ExW[missing_f0]");
    ExpectWin32Err(CM::InvokeCM_Get_DevNode_Custom_Property_ExW(kInvalidDevInst, L"CBNT_NO_PROP", &regType, nullptr, &propBufLen, 1U, hBogus), "CM_Get_DevNode_Custom_Property_ExW[bogus_f1]");

    // Enumerators, Classes, Class Properties & Read-Only Keys
    std::array<char, 128> enumA{};
    std::uint32_t enumLenA = static_cast<std::uint32_t>(enumA.size());
    ExpectWin32Ok(CM::InvokeCM_Enumerate_EnumeratorsA(0U, enumA.data(), &enumLenA, 0U), "CM_Enumerate_EnumeratorsA[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_EnumeratorsA(0U, nullptr, nullptr, 1U), "CM_Enumerate_EnumeratorsA[null_f1]");
    enumLenA = static_cast<std::uint32_t>(enumA.size());
    ExpectWin32Ok(CM::InvokeCM_Enumerate_Enumerators_ExA(0U, enumA.data(), &enumLenA, 0U, nullptr), "CM_Enumerate_Enumerators_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_Enumerators_ExA(0U, nullptr, nullptr, 1U, hBogus), "CM_Enumerate_Enumerators_ExA[bogus_f1]");

    std::array<wchar_t, 128> enumW{};
    std::uint32_t enumLenW = static_cast<std::uint32_t>(enumW.size());
    ExpectWin32Ok(CM::InvokeCM_Enumerate_EnumeratorsW(0U, enumW.data(), &enumLenW, 0U), "CM_Enumerate_EnumeratorsW[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_EnumeratorsW(0U, nullptr, nullptr, 1U), "CM_Enumerate_EnumeratorsW[null_f1]");
    enumLenW = static_cast<std::uint32_t>(enumW.size());
    ExpectWin32Ok(CM::InvokeCM_Enumerate_Enumerators_ExW(0U, enumW.data(), &enumLenW, 0U, nullptr), "CM_Enumerate_Enumerators_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_Enumerators_ExW(0U, nullptr, nullptr, 1U, hBogus), "CM_Enumerate_Enumerators_ExW[bogus_f1]");

    GUID clsGuid{};
    ExpectWin32Ok(CM::InvokeCM_Enumerate_Classes(0U, &clsGuid, 0U), "CM_Enumerate_Classes[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_Classes(0U, nullptr, 1U), "CM_Enumerate_Classes[null_f1]");
    ExpectWin32Ok(CM::InvokeCM_Enumerate_Classes_Ex(0U, &clsGuid, 0U, nullptr), "CM_Enumerate_Classes_Ex[live]");
    ExpectWin32Err(CM::InvokeCM_Enumerate_Classes_Ex(0U, nullptr, 1U, hBogus), "CM_Enumerate_Classes_Ex[bogus_f1]");

    std::array<char, 128> clsNameA{};
    std::uint32_t clsLenA = static_cast<std::uint32_t>(clsNameA.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_NameA(&clsGuid, clsNameA.data(), &clsLenA, 0U), "CM_Get_Class_NameA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_NameA(nullptr, nullptr, nullptr, 1U), "CM_Get_Class_NameA[null_f1]");
    clsLenA = static_cast<std::uint32_t>(clsNameA.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Name_ExA(&clsGuid, clsNameA.data(), &clsLenA, 0U, nullptr), "CM_Get_Class_Name_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Name_ExA(nullptr, nullptr, nullptr, 1U, hBogus), "CM_Get_Class_Name_ExA[bogus_f1]");

    std::array<wchar_t, 128> clsNameW{};
    std::uint32_t clsLenW = static_cast<std::uint32_t>(clsNameW.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_NameW(&clsGuid, clsNameW.data(), &clsLenW, 0U), "CM_Get_Class_NameW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_NameW(nullptr, nullptr, nullptr, 1U), "CM_Get_Class_NameW[null_f1]");
    clsLenW = static_cast<std::uint32_t>(clsNameW.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Name_ExW(&clsGuid, clsNameW.data(), &clsLenW, 0U, nullptr), "CM_Get_Class_Name_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Name_ExW(nullptr, nullptr, nullptr, 1U, hBogus), "CM_Get_Class_Name_ExW[bogus_f1]");

    clsLenA = static_cast<std::uint32_t>(clsNameA.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Key_NameA(&clsGuid, clsNameA.data(), &clsLenA, 0U), "CM_Get_Class_Key_NameA[live]");
    std::uint32_t tinyLen = 1U;
    ExpectWin32Err(CM::InvokeCM_Get_Class_Key_NameA(&clsGuid, clsNameA.data(), &tinyLen, 0U), "CM_Get_Class_Key_NameA[tiny]");
    clsLenA = static_cast<std::uint32_t>(clsNameA.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Key_Name_ExA(&clsGuid, clsNameA.data(), &clsLenA, 0U, nullptr), "CM_Get_Class_Key_Name_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Key_Name_ExA(&clsGuid, clsNameA.data(), &tinyLen, 1U, hBogus), "CM_Get_Class_Key_Name_ExA[bogus_f1]");

    clsLenW = static_cast<std::uint32_t>(clsNameW.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Key_NameW(&clsGuid, clsNameW.data(), &clsLenW, 0U), "CM_Get_Class_Key_NameW[live]");
    tinyLen = 1U;
    ExpectWin32Err(CM::InvokeCM_Get_Class_Key_NameW(&clsGuid, clsNameW.data(), &tinyLen, 0U), "CM_Get_Class_Key_NameW[tiny]");
    clsLenW = static_cast<std::uint32_t>(clsNameW.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Key_Name_ExW(&clsGuid, clsNameW.data(), &clsLenW, 0U, nullptr), "CM_Get_Class_Key_Name_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Key_Name_ExW(&clsGuid, clsNameW.data(), &tinyLen, 1U, hBogus), "CM_Get_Class_Key_Name_ExW[bogus_f1]");

    // Select a class with unified properties for guaranteed two-phase sizing -> fill
    GUID propClsGuid = clsGuid;
    for (std::uint32_t ci = 0U; ci < 32U; ++ci)
    {
        GUID probeGuid{};
        if (CM::InvokeCM_Enumerate_Classes(ci, &probeGuid, 0U).value_or(1U) != kCrSuccess)
        {
            break;
        }
        std::uint32_t probeCnt = 0U;
        if (CM::InvokeCM_Get_Class_Property_Keys(&probeGuid, nullptr, &probeCnt, 0U).value_or(0U) == kCrBufferSmall && probeCnt > 0U)
        {
            propClsGuid = probeGuid;
            break;
        }
    }

    // Two-phase CM_Get_Class_Property_Keys -> CM_Get_Class_PropertyW / _ExW
    std::uint32_t cpkReqLen = 0U;
    ExpectValEq(CM::InvokeCM_Get_Class_Property_Keys(&propClsGuid, nullptr, &cpkReqLen, 0U), kCrBufferSmall, "CM_Get_Class_Property_Keys[size_query]");
    ASSERT_GT(cpkReqLen, 0U);
    std::vector<LocalDevPropKey> clsKeys(cpkReqLen);
    std::uint32_t cpkCap = static_cast<std::uint32_t>(clsKeys.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Property_Keys(&propClsGuid, clsKeys.data(), &cpkCap, 0U), "CM_Get_Class_Property_Keys[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Property_Keys(nullptr, nullptr, nullptr, 1U), "CM_Get_Class_Property_Keys[null_f1]");

    std::uint32_t cpType = 0U;
    std::uint32_t cpReqLen = 0U;
    ExpectValEq(CM::InvokeCM_Get_Class_PropertyW(&propClsGuid, &clsKeys[0], &cpType, nullptr, &cpReqLen, 0U), kCrBufferSmall, "CM_Get_Class_PropertyW[size_query]");
    ASSERT_GT(cpReqLen, 0U);
    std::vector<std::uint8_t> cpBuf(cpReqLen + 4U, 0U);
    std::uint32_t cpCap = static_cast<std::uint32_t>(cpBuf.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_PropertyW(&propClsGuid, &clsKeys[0], &cpType, cpBuf.data(), &cpCap, 0U), "CM_Get_Class_PropertyW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_PropertyW(nullptr, nullptr, nullptr, nullptr, nullptr, 1U), "CM_Get_Class_PropertyW[null_f1]");

    cpReqLen = 0U;
    ExpectValEq(CM::InvokeCM_Get_Class_Property_ExW(&propClsGuid, &clsKeys[0], &cpType, nullptr, &cpReqLen, 0U, nullptr), kCrBufferSmall, "CM_Get_Class_Property_ExW[size_query]");
    cpCap = static_cast<std::uint32_t>(cpBuf.size());
    ExpectWin32Ok(CM::InvokeCM_Get_Class_Property_ExW(&propClsGuid, &clsKeys[0], &cpType, cpBuf.data(), &cpCap, 0U, nullptr), "CM_Get_Class_Property_ExW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Property_ExW(nullptr, nullptr, nullptr, nullptr, nullptr, 1U, hBogus), "CM_Get_Class_Property_ExW[bogus_f1]");

    // Class registry property boundary (invalid property & bogus machine)
    std::uint32_t crpLen = 0U;
    ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyA(&clsGuid, 1U, &regType, nullptr, &crpLen, 0U, nullptr), "CM_Get_Class_Registry_PropertyA[invalid_prop]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyA(&clsGuid, 1U, &regType, nullptr, &crpLen, 1U, hBogus), "CM_Get_Class_Registry_PropertyA[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyW(&clsGuid, 1U, &regType, nullptr, &crpLen, 0U, nullptr), "CM_Get_Class_Registry_PropertyW[invalid_prop]");
    ExpectWin32Err(CM::InvokeCM_Get_Class_Registry_PropertyW(&clsGuid, 1U, &regType, nullptr, &crpLen, 1U, hBogus), "CM_Get_Class_Registry_PropertyW[bogus_f1]");

    // Read-only KEY_READ class & devnode keys wrapped in ScopedRegKey
    {
        ScopedRegKey hk;
        const auto crA = CM::InvokeCM_Open_Class_KeyA(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0U);
        ASSERT_TRUE(crA.has_value());
        EXPECT_TRUE(*crA == kCrSuccess || *crA == 0x2EU /*CR_NO_SUCH_REGISTRY_KEY*/);
        ExpectWin32Err(CM::InvokeCM_Open_Class_KeyA(nullptr, nullptr, KEY_READ, 1U, hk.Out(), 0xFFFFU), "CM_Open_Class_KeyA[null_badflag]");

        const auto crW = CM::InvokeCM_Open_Class_KeyW(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0U);
        ASSERT_TRUE(crW.has_value());
        EXPECT_TRUE(*crW == kCrSuccess || *crW == 0x2EU);
        ExpectWin32Err(CM::InvokeCM_Open_Class_KeyW(nullptr, nullptr, KEY_READ, 1U, hk.Out(), 0xFFFFU), "CM_Open_Class_KeyW[null_badflag]");

        const auto crExA = CM::InvokeCM_Open_Class_Key_ExA(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0U, nullptr);
        ASSERT_TRUE(crExA.has_value());
        EXPECT_TRUE(*crExA == kCrSuccess || *crExA == 0x2EU);
        ExpectWin32Err(CM::InvokeCM_Open_Class_Key_ExA(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0xFFFFU, hBogus), "CM_Open_Class_Key_ExA[bogus]");

        const auto crExW = CM::InvokeCM_Open_Class_Key_ExW(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0U, nullptr);
        ASSERT_TRUE(crExW.has_value());
        EXPECT_TRUE(*crExW == kCrSuccess || *crExW == 0x2EU);
        ExpectWin32Err(CM::InvokeCM_Open_Class_Key_ExW(&clsGuid, nullptr, KEY_READ, 1U, hk.Out(), 0xFFFFU, hBogus), "CM_Open_Class_Key_ExW[bogus]");

        ExpectWin32Err(CM::InvokeCM_Open_DevNode_Key(kInvalidDevInst, KEY_READ, 0U, 1U, hk.Out(), 1U), "CM_Open_DevNode_Key[bogus]");
        ExpectWin32Err(CM::InvokeCM_Open_DevNode_Key_Ex(kInvalidDevInst, KEY_READ, 0U, 1U, hk.Out(), 1U, hBogus), "CM_Open_DevNode_Key_Ex[bogus]");
    }

    // Device Interfaces (GUID_DEVINTERFACE_VOLUME): two-phase size query + fill + properties + alias + keys
    GUID volGuid = { 0x53F5630DU, 0xB6BFU, 0x11D0U, { 0x94U, 0xF2U, 0x00U, 0xA0U, 0xC9U, 0x1EU, 0xFBU, 0x8BU } };
    std::uint32_t ifLenA = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_SizeA(&ifLenA, &volGuid, nullptr, 0U), "CM_Get_Device_Interface_List_SizeA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_SizeA(nullptr, &volGuid, nullptr, 0xFFFFU), "CM_Get_Device_Interface_List_SizeA[null]");

    std::uint32_t ifLenExA = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_Size_ExA(&ifLenExA, &volGuid, nullptr, 0U, nullptr), "CM_Get_Device_Interface_List_Size_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_Size_ExA(&ifLenExA, &volGuid, nullptr, 0xFFFFU, hBogus), "CM_Get_Device_Interface_List_Size_ExA[bogus]");

    ASSERT_GT(ifLenA, 0U);
    std::vector<char> ifListA(ifLenA + 2U, '\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_ListA(&volGuid, nullptr, ifListA.data(), static_cast<std::uint32_t>(ifListA.size()), 0U), "CM_Get_Device_Interface_ListA[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_ListA(&volGuid, nullptr, nullptr, 0U, 0xFFFFU), "CM_Get_Device_Interface_ListA[bad_flag]");
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_ExA(&volGuid, nullptr, ifListA.data(), static_cast<std::uint32_t>(ifListA.size()), 0U, nullptr), "CM_Get_Device_Interface_List_ExA[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_ExA(&volGuid, nullptr, nullptr, 0U, 0xFFFFU, hBogus), "CM_Get_Device_Interface_List_ExA[bogus]");

    std::uint32_t ifLenW = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_SizeW(&ifLenW, &volGuid, nullptr, 0U), "CM_Get_Device_Interface_List_SizeW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_SizeW(nullptr, &volGuid, nullptr, 0xFFFFU), "CM_Get_Device_Interface_List_SizeW[null]");
    std::uint32_t ifLenExW = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_Size_ExW(&ifLenExW, &volGuid, nullptr, 0U, nullptr), "CM_Get_Device_Interface_List_Size_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_Size_ExW(&ifLenExW, &volGuid, nullptr, 0xFFFFU, hBogus), "CM_Get_Device_Interface_List_Size_ExW[bogus]");

    ASSERT_GT(ifLenW, 0U);
    std::vector<wchar_t> ifListW(ifLenW + 2U, L'\0');
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_ListW(&volGuid, nullptr, ifListW.data(), static_cast<std::uint32_t>(ifListW.size()), 0U), "CM_Get_Device_Interface_ListW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_ListW(&volGuid, nullptr, nullptr, 0U, 0xFFFFU), "CM_Get_Device_Interface_ListW[bad_flag]");
    ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_List_ExW(&volGuid, nullptr, ifListW.data(), static_cast<std::uint32_t>(ifListW.size()), 0U, nullptr), "CM_Get_Device_Interface_List_ExW[fill]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_List_ExW(&volGuid, nullptr, nullptr, 0U, 0xFFFFU, hBogus), "CM_Get_Device_Interface_List_ExW[bogus]");

    if (ifListA[0] != '\0')
    {
        std::array<char, 260> aliasA{};
        std::uint32_t aliasLenA = static_cast<std::uint32_t>(aliasA.size());
        ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_AliasA(ifListA.data(), &volGuid, aliasA.data(), &aliasLenA, 0U), "CM_Get_Device_Interface_AliasA[live]");
        aliasLenA = static_cast<std::uint32_t>(aliasA.size());
        ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_Alias_ExA(ifListA.data(), &volGuid, aliasA.data(), &aliasLenA, 0U, nullptr), "CM_Get_Device_Interface_Alias_ExA[live]");

        ScopedRegKey hkIfA;
        const auto crIfA = CM::InvokeCM_Open_Device_Interface_KeyA(ifListA.data(), KEY_READ, 1U, hkIfA.Out(), 0U);
        ASSERT_TRUE(crIfA.has_value());
        EXPECT_TRUE(*crIfA == kCrSuccess || *crIfA == 0x2EU);
        const auto crIfExA = CM::InvokeCM_Open_Device_Interface_Key_ExA(ifListA.data(), KEY_READ, 1U, hkIfA.Out(), 0U, nullptr);
        ASSERT_TRUE(crIfExA.has_value());
        EXPECT_TRUE(*crIfExA == kCrSuccess || *crIfExA == 0x2EU);
    }
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_AliasA(nullptr, &volGuid, nullptr, nullptr, 1U), "CM_Get_Device_Interface_AliasA[null_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Alias_ExA(nullptr, &volGuid, nullptr, nullptr, 1U, hBogus), "CM_Get_Device_Interface_Alias_ExA[bogus_f1]");
    {
        ScopedRegKey hkNull;
        ExpectWin32Err(CM::InvokeCM_Open_Device_Interface_KeyA(nullptr, KEY_READ, 1U, hkNull.Out(), 0U), "CM_Open_Device_Interface_KeyA[null]");
        ExpectWin32Err(CM::InvokeCM_Open_Device_Interface_Key_ExA(nullptr, KEY_READ, 1U, hkNull.Out(), 0U, hBogus), "CM_Open_Device_Interface_Key_ExA[bogus]");
    }

    if (ifListW[0] != L'\0')
    {
        std::array<wchar_t, 260> aliasW{};
        std::uint32_t aliasLenW = static_cast<std::uint32_t>(aliasW.size());
        ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_AliasW(ifListW.data(), &volGuid, aliasW.data(), &aliasLenW, 0U), "CM_Get_Device_Interface_AliasW[live]");
        aliasLenW = static_cast<std::uint32_t>(aliasW.size());
        ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_Alias_ExW(ifListW.data(), &volGuid, aliasW.data(), &aliasLenW, 0U, nullptr), "CM_Get_Device_Interface_Alias_ExW[live]");

        std::uint32_t ipkReqLen = 0U;
        const auto crKeys = CM::InvokeCM_Get_Device_Interface_Property_Keys_ExW(ifListW.data(), nullptr, &ipkReqLen, 0U, nullptr);
        ASSERT_TRUE(crKeys.has_value());
        if (*crKeys == kCrBufferSmall && ipkReqLen > 0U)
        {
            std::vector<LocalDevPropKey> ifKeys(ipkReqLen);
            std::uint32_t ipkCap = static_cast<std::uint32_t>(ifKeys.size());
            ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_Property_Keys_ExW(ifListW.data(), ifKeys.data(), &ipkCap, 0U, nullptr), "CM_Get_Device_Interface_Property_Keys_ExW[fill]");

            std::uint32_t ipt = 0U;
            std::uint32_t ipReqLen = 0U;
            if (CM::InvokeCM_Get_Device_Interface_PropertyW(ifListW.data(), &ifKeys[0], &ipt, nullptr, &ipReqLen, 0U).value_or(1U) == kCrBufferSmall && ipReqLen > 0U)
            {
                std::vector<std::uint8_t> ipBuf(ipReqLen + 4U, 0U);
                std::uint32_t ipCap = static_cast<std::uint32_t>(ipBuf.size());
                ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_PropertyW(ifListW.data(), &ifKeys[0], &ipt, ipBuf.data(), &ipCap, 0U), "CM_Get_Device_Interface_PropertyW[fill]");
                ipCap = static_cast<std::uint32_t>(ipBuf.size());
                ExpectWin32Ok(CM::InvokeCM_Get_Device_Interface_Property_ExW(ifListW.data(), &ifKeys[0], &ipt, ipBuf.data(), &ipCap, 0U, nullptr), "CM_Get_Device_Interface_Property_ExW[fill]");
            }
        }

        ScopedRegKey hkIfW;
        const auto crIfW = CM::InvokeCM_Open_Device_Interface_KeyW(ifListW.data(), KEY_READ, 1U, hkIfW.Out(), 0U);
        ASSERT_TRUE(crIfW.has_value());
        EXPECT_TRUE(*crIfW == kCrSuccess || *crIfW == 0x2EU);
        const auto crIfExW = CM::InvokeCM_Open_Device_Interface_Key_ExW(ifListW.data(), KEY_READ, 1U, hkIfW.Out(), 0U, nullptr);
        ASSERT_TRUE(crIfExW.has_value());
        EXPECT_TRUE(*crIfExW == kCrSuccess || *crIfExW == 0x2EU);
    }
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_AliasW(nullptr, &volGuid, nullptr, nullptr, 1U), "CM_Get_Device_Interface_AliasW[null_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Alias_ExW(nullptr, &volGuid, nullptr, nullptr, 1U, hBogus), "CM_Get_Device_Interface_Alias_ExW[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Property_Keys_ExW(nullptr, nullptr, nullptr, 1U, hBogus), "CM_Get_Device_Interface_Property_Keys_ExW[bogus_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_PropertyW(nullptr, nullptr, nullptr, nullptr, nullptr, 1U), "CM_Get_Device_Interface_PropertyW[null_f1]");
    ExpectWin32Err(CM::InvokeCM_Get_Device_Interface_Property_ExW(nullptr, nullptr, nullptr, nullptr, nullptr, 1U, hBogus), "CM_Get_Device_Interface_Property_ExW[bogus_f1]");
    {
        ScopedRegKey hkNullW;
        ExpectWin32Err(CM::InvokeCM_Open_Device_Interface_KeyW(nullptr, KEY_READ, 1U, hkNullW.Out(), 0U), "CM_Open_Device_Interface_KeyW[null]");
        ExpectWin32Err(CM::InvokeCM_Open_Device_Interface_Key_ExW(nullptr, KEY_READ, 1U, hkNullW.Out(), 0U, hBogus), "CM_Open_Device_Interface_Key_ExW[bogus]");
    }

    // Hardware profile info & flags
    std::uint32_t hwFlags = 0U;
    ExpectWin32Ok(CM::InvokeCM_Get_HW_Prof_FlagsA(devIdA.data(), 0U, &hwFlags, 0U), "CM_Get_HW_Prof_FlagsA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_HW_Prof_FlagsA(nullptr, 0U, nullptr, 1U), "CM_Get_HW_Prof_FlagsA[null_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_HW_Prof_Flags_ExA(devIdA.data(), 0U, &hwFlags, 0U, nullptr), "CM_Get_HW_Prof_Flags_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_HW_Prof_Flags_ExA(nullptr, 0U, nullptr, 1U, hBogus), "CM_Get_HW_Prof_Flags_ExA[bogus_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_HW_Prof_FlagsW(devIdW.data(), 0U, &hwFlags, 0U), "CM_Get_HW_Prof_FlagsW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_HW_Prof_FlagsW(nullptr, 0U, nullptr, 1U), "CM_Get_HW_Prof_FlagsW[null_f1]");
    ExpectWin32Ok(CM::InvokeCM_Get_HW_Prof_Flags_ExW(devIdW.data(), 0U, &hwFlags, 0U, nullptr), "CM_Get_HW_Prof_Flags_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_HW_Prof_Flags_ExW(nullptr, 0U, nullptr, 1U, hBogus), "CM_Get_HW_Prof_Flags_ExW[bogus_f1]");

    std::array<std::uint8_t, 256> hwProfBuf{};
    ExpectWin32Ok(CM::InvokeCM_Get_Hardware_Profile_InfoA(0U, hwProfBuf.data(), 0U), "CM_Get_Hardware_Profile_InfoA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Hardware_Profile_InfoA(0U, nullptr, 0U), "CM_Get_Hardware_Profile_InfoA[null]");
    ExpectWin32Ok(CM::InvokeCM_Get_Hardware_Profile_InfoW(0U, hwProfBuf.data(), 0U), "CM_Get_Hardware_Profile_InfoW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Hardware_Profile_InfoW(0U, nullptr, 0U), "CM_Get_Hardware_Profile_InfoW[null]");
    ExpectWin32Ok(CM::InvokeCM_Get_Hardware_Profile_Info_ExA(0U, hwProfBuf.data(), 0U, nullptr), "CM_Get_Hardware_Profile_Info_ExA[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Hardware_Profile_Info_ExA(0U, nullptr, 0U, hBogus), "CM_Get_Hardware_Profile_Info_ExA[bogus]");
    ExpectWin32Ok(CM::InvokeCM_Get_Hardware_Profile_Info_ExW(0U, hwProfBuf.data(), 0U, nullptr), "CM_Get_Hardware_Profile_Info_ExW[live]");
    ExpectWin32Err(CM::InvokeCM_Get_Hardware_Profile_Info_ExW(0U, nullptr, 0U, hBogus), "CM_Get_Hardware_Profile_Info_ExW[bogus]");

    // Live PnP notification registration + RAII unregister + CMP_Register_Notification boundary
    LocalCmNotifyFilter nflt{};
    nflt.cbSize = sizeof(nflt);
    nflt.flags = 0x00000001U /*CM_NOTIFY_FILTER_FLAG_ALL_INTERFACE_CLASSES*/;
    nflt.filterType = 0U /*CM_NOTIFY_FILTER_TYPE_DEVICEINTERFACE*/;
    {
        ScopedCmNotification notif;
        ExpectWin32Ok(CM::InvokeCM_Register_Notification(&nflt, nullptr, std::bit_cast<void*>(&DummyCmNotifyCallback), notif.Out()), "CM_Register_Notification[live]");
        ASSERT_NE(notif.Get(), nullptr);
        notif.Reset();
    }
    ExpectWin32Err(CM::InvokeCM_Register_Notification(&nflt, nullptr, std::bit_cast<void*>(&DummyCmNotifyCallback), nullptr), "CM_Register_Notification[null_out]");
    std::array<std::uint8_t, 64> bogusNotif{};
    ExpectWin32Err(CM::InvokeCM_Unregister_Notification(bogusNotif.data()), "CM_Unregister_Notification[bogus]");
    ExpectWin32Err(CM::InvokeCMP_Register_Notification(&nflt, 0U, std::bit_cast<void*>(&DummyCmNotifyCallback), L"", nullptr), "CMP_Register_Notification[null_out]");

    // Read-only LogConf / ResDes query boundary (safe on bogus handles + optional live traversal)
    LOG_CONF hLc = 0U;
    ExpectWin32Err(CM::InvokeCM_Get_First_Log_Conf_Ex(&hLc, kInvalidDevInst, 2U, nullptr), "CM_Get_First_Log_Conf_Ex[bogus_dev]");
    ExpectWin32Err(CM::InvokeCM_Get_First_Log_Conf_Ex(&hLc, rootDev, 2U, hBogus), "CM_Get_First_Log_Conf_Ex[bogus_mach]");
}

// ============================================================================
// 3. Live DevQuery Read-Only Sync/Async APIs + SwDevice Negative Boundaries
// ============================================================================
TEST(Func_Raii_DbgCfg_CfgMgr32, DevQueryReadOnlyAndSwDeviceBoundaries)
{
    constexpr std::uint32_t kDevObjectTypeDevice = 3U;

    LocalDevPropCompKey reqKey{};
    reqKey.key.fmtid = { 0x78C34FC8U, 0x104AU, 0x4ACAU, { 0x9EU, 0xA4U, 0x52U, 0x4DU, 0x52U, 0x99U, 0x6EU, 0x57U } };
    reqKey.key.pid = 256U;
    reqKey.store = 1U; // DEVPROP_STORE_SYSTEM

    // DevGetObjects + DevFindProperty + DevFreeObjects
    std::uint32_t objCnt = 0U;
    void* pObjs = nullptr;
    ExpectHrOk(CM::InvokeDevGetObjects(kDevObjectTypeDevice, 0U, 1U, &reqKey, 0U, nullptr, &objCnt, &pObjs), "DevGetObjects[live]");
    ASSERT_GT(objCnt, 0U);
    ASSERT_NE(pObjs, nullptr);
    const auto* objs = static_cast<const LocalDevObject*>(pObjs);
    ASSERT_NE(objs[0].pszObjectId, nullptr);
    const std::wstring firstDevId(objs[0].pszObjectId);

    if (objs[0].cPropertyCount > 0U && objs[0].pProperties != nullptr)
    {
        ExpectPtrNonNull(CM::InvokeDevFindProperty(&reqKey.key, 1U, nullptr, objs[0].cPropertyCount, objs[0].pProperties), "DevFindProperty[live]");
    }
    ExpectPtrNull(CM::InvokeDevFindProperty(&reqKey.key, 0U, L"", 0U, nullptr), "DevFindProperty[empty]");
    ExpectVoidOk(CM::InvokeDevFreeObjects(objCnt, pObjs), "DevFreeObjects[live]");
    ExpectHrErr(CM::InvokeDevGetObjects(0U, 0xFFFFFFFFU, 1U, &reqKey, 0U, nullptr, &objCnt, &pObjs), "DevGetObjects[bad_flags]");

    // DevGetObjectsEx
    std::uint32_t objCntEx = 0U;
    void* pObjsEx = nullptr;
    ExpectHrOk(CM::InvokeDevGetObjectsEx(kDevObjectTypeDevice, 0U, 1U, &reqKey, 0U, nullptr, 0U, nullptr, &objCntEx, &pObjsEx), "DevGetObjectsEx[live]");
    if (pObjsEx != nullptr)
    {
        ExpectVoidOk(CM::InvokeDevFreeObjects(objCntEx, pObjsEx), "DevFreeObjects[live_ex]");
    }
    ExpectHrErr(CM::InvokeDevGetObjectsEx(0U, 0xFFFFFFFFU, 1U, &reqKey, 0U, nullptr, 0U, nullptr, &objCntEx, &pObjsEx), "DevGetObjectsEx[bad_flags]");

    // DevGetObjectProperties / Ex + DevSetObjectProperties boundary
    std::uint32_t propCnt = 0U;
    void* pProps = nullptr;
    ExpectHrOk(CM::InvokeDevGetObjectProperties(kDevObjectTypeDevice, firstDevId.c_str(), 0U, 1U, &reqKey, &propCnt, &pProps), "DevGetObjectProperties[live]");
    if (pProps != nullptr)
    {
        ExpectVoidOk(CM::InvokeDevFreeObjectProperties(propCnt, pProps), "DevFreeObjectProperties[live]");
    }
    ExpectHrErr(CM::InvokeDevGetObjectProperties(0U, L"CBNT\\NO_OBJ", 0U, 0U, nullptr, &propCnt, &pProps), "DevGetObjectProperties[missing]");

    propCnt = 0U;
    pProps = nullptr;
    ExpectHrOk(CM::InvokeDevGetObjectPropertiesEx(kDevObjectTypeDevice, firstDevId.c_str(), 0U, 1U, &reqKey, 0U, nullptr, &propCnt, &pProps), "DevGetObjectPropertiesEx[live]");
    if (pProps != nullptr)
    {
        ExpectVoidOk(CM::InvokeDevFreeObjectProperties(propCnt, pProps), "DevFreeObjectProperties[live_ex]");
    }
    ExpectHrErr(CM::InvokeDevGetObjectPropertiesEx(0U, L"CBNT\\NO_OBJ", 0U, 0U, nullptr, 0U, nullptr, &propCnt, &pProps), "DevGetObjectPropertiesEx[missing]");

    ExpectHrErr(CM::InvokeDevSetObjectProperties(0U, L"CBNT\\NO_OBJ", 0U, nullptr), "DevSetObjectProperties[missing]");

    // Async DevCreateObjectQuery* live + negative boundaries
    std::wstring multiId = firstDevId;
    multiId.push_back(L'\0');
    multiId.push_back(L'\0');

    auto finishAsync = [](DevQuerySyncState& st, void* hQ)
    {
        if (hQ != nullptr)
        {
            EXPECT_EQ(::WaitForSingleObject(st.hDone, 5000U), WAIT_OBJECT_0);
            ExpectVoidOk(CM::InvokeDevCloseObjectQuery(hQ), "DevCloseObjectQuery[live]");
        }
        ::CloseHandle(st.hDone);
    };

    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        ExpectHrOk(CM::InvokeDevCreateObjectQueryEx(kDevObjectTypeDevice, 0U, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQuerySyncCallback), &st, &hQ), "DevCreateObjectQueryEx[live]");
        finishAsync(st, hQ);
    }
    ExpectHrErr(CM::InvokeDevCreateObjectQueryEx(0U, 1U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "DevCreateObjectQueryEx[null_f1]");

    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        ExpectHrOk(CM::InvokeDevCreateObjectQueryFromId(kDevObjectTypeDevice, firstDevId.c_str(), 0U, 1U, &reqKey, 0U, nullptr, std::bit_cast<void*>(&DevQuerySyncCallback), &st, &hQ), "DevCreateObjectQueryFromId[live]");
        finishAsync(st, hQ);
    }
    ExpectHrErr(CM::InvokeDevCreateObjectQueryFromId(0U, L"", 1U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "DevCreateObjectQueryFromId[null_f1]");

    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        ExpectHrOk(CM::InvokeDevCreateObjectQueryFromIdEx(kDevObjectTypeDevice, firstDevId.c_str(), 0U, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQuerySyncCallback), &st, &hQ), "DevCreateObjectQueryFromIdEx[live]");
        finishAsync(st, hQ);
    }
    ExpectHrErr(CM::InvokeDevCreateObjectQueryFromIdEx(0U, L"", 1U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "DevCreateObjectQueryFromIdEx[null_f1]");

    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        ExpectHrOk(CM::InvokeDevCreateObjectQueryFromIds(kDevObjectTypeDevice, multiId.c_str(), 0U, 1U, &reqKey, 0U, nullptr, std::bit_cast<void*>(&DevQuerySyncCallback), &st, &hQ), "DevCreateObjectQueryFromIds[live]");
        finishAsync(st, hQ);
    }
    ExpectHrErr(CM::InvokeDevCreateObjectQueryFromIds(0U, L"", 1U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "DevCreateObjectQueryFromIds[null_f1]");

    {
        DevQuerySyncState st{};
        st.hDone = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ASSERT_NE(st.hDone, nullptr);
        void* hQ = nullptr;
        ExpectHrOk(CM::InvokeDevCreateObjectQueryFromIdsEx(kDevObjectTypeDevice, multiId.c_str(), 0U, 1U, &reqKey, 0U, nullptr, 0U, nullptr, std::bit_cast<void*>(&DevQuerySyncCallback), &st, &hQ), "DevCreateObjectQueryFromIdsEx[live]");
        finishAsync(st, hQ);
    }
    ExpectHrErr(CM::InvokeDevCreateObjectQueryFromIdsEx(0U, L"", 1U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "DevCreateObjectQueryFromIdsEx[null_f1]");

    // SwDevice* invalid-handle / invalid-arg boundaries + SwMemFree(nullptr)
    alignas(8) std::array<std::uint8_t, 64> swScratch{};
    void* hSwOut = nullptr;
    void* swAttrPtr = nullptr;
    std::uint32_t swLifetime = 0U;
    wchar_t* swIfId = nullptr;
    GUID dummyGuid{};

    ExpectHrErr(CM::InvokeSwDeviceCreate(L"", L"", swScratch.data(), 0U, nullptr, nullptr, nullptr, &hSwOut), "SwDeviceCreate[empty_f0]");
    ExpectHrErr(CM::InvokeSwDeviceCreate(L"CBNT", L"HTREE\\ROOT\\0", swScratch.data(), 1U, swScratch.data(), nullptr, nullptr, &hSwOut), "SwDeviceCreate[bad_info_f1]");
    ExpectHrErr(CM::InvokeSwDeviceGetAttributes(&swAttrPtr, swScratch.data()), "SwDeviceGetAttributes[bogus]");
    ExpectHrErr(CM::InvokeSwDeviceGetLifetime(swScratch.data(), &swLifetime), "SwDeviceGetLifetime[bogus]");
    ExpectHrErr(CM::InvokeSwDeviceInterfacePropertySet(swScratch.data(), L"", 0U, nullptr), "SwDeviceInterfacePropertySet[bogus]");
    ExpectHrErr(CM::InvokeSwDeviceInterfaceRegister(swScratch.data(), &dummyGuid, L"", 0U, nullptr, 0, &swIfId), "SwDeviceInterfaceRegister[bogus_f0]");
    ExpectHrErr(CM::InvokeSwDeviceInterfaceRegister(swScratch.data(), &dummyGuid, L"ref", 1U, swScratch.data(), 1, &swIfId), "SwDeviceInterfaceRegister[bogus_f1]");
    ExpectHrErr(CM::InvokeSwDeviceInterfaceSetState(swScratch.data(), L"", 0), "SwDeviceInterfaceSetState[bogus]");
    ExpectHrErr(CM::InvokeSwDevicePropertySet(swScratch.data(), 0U, nullptr), "SwDevicePropertySet[bogus]");
    ExpectHrErr(CM::InvokeSwDeviceSetAttributes(&swAttrPtr, 1), "SwDeviceSetAttributes[bogus]");
    ExpectHrErr(CM::InvokeSwDeviceSetLifetime(swScratch.data(), 1U), "SwDeviceSetLifetime[bogus]");
    ExpectVoidOk(CM::InvokeSwMemFree(nullptr), "SwMemFree[null]");
}

// ============================================================================
// 4. Low-IL Child-Isolated LogConf, Conflict, Power, DevNode & Driver Mutators
// ============================================================================
TEST(Func_Raii_DbgCfg_CfgMgr32, ChildIsolatedLogConfConflictAndPowerBoundaries)
{
    const auto res = Fix::RunSelfChildProbe("raii_dbgcfg_cfgmgr_logconf_power", 15000U);
    ASSERT_TRUE(res.launched) << "launchErr=" << res.launchError;
    ASSERT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Raii_DbgCfg_CfgMgr32, ChildIsolatedDevNodeAndDriverMutatorBoundaries)
{
    const auto res = Fix::RunSelfChildProbe("raii_dbgcfg_cfgmgr_devnode_mutators", 15000U);
    ASSERT_TRUE(res.launched) << "launchErr=" << res.launchError;
    ASSERT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}
