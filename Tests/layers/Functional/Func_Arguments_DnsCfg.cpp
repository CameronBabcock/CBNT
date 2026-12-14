/// @file Func_Arguments_DnsCfg.cpp
/// @brief Local DNS allocations and read-only device configuration handles.
#include <gtest/gtest.h>
#include <type_traits>
#include "Layers/DnsApiExports.h"
#include "Layers/CfgMgr32Exports.h"
#include <cfgmgr32.h>
#include <rpc.h>
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string_view>
#include <vector>

namespace
{
namespace DNS = CbNt::Layers::DnsApi;
namespace CM = CbNt::Layers::CfgMgr32;

static_assert(std::is_same_v<CM::TFnCM_Get_First_Log_Conf, decltype(&::CM_Get_First_Log_Conf)>);
static_assert(std::is_same_v<CM::TFnCM_Get_First_Log_Conf_Ex, decltype(&::CM_Get_First_Log_Conf_Ex)>);
static_assert(std::is_same_v<CM::TFnCM_Get_Next_Log_Conf, decltype(&::CM_Get_Next_Log_Conf)>);
static_assert(std::is_same_v<CM::TFnCM_Get_Next_Log_Conf_Ex, decltype(&::CM_Get_Next_Log_Conf_Ex)>);
static_assert(std::is_same_v<CM::TFnCM_Free_Log_Conf_Handle, decltype(&::CM_Free_Log_Conf_Handle)>);

struct FreeName
{
    void operator()(wchar_t* name) const noexcept
    {
        if (!DNS::InvokeDnsFreeProxyName(name)) ADD_FAILURE() << "DnsFreeProxyName was unavailable";
    }
};

TEST(Func_Arguments_DnsCfg, ProxyNamesUseTheDnsAllocator)
{
    DNS::InvokeDnsFreeProxyName(nullptr).value();
    for (const auto name : { std::wstring_view{ L"localhost" }, std::wstring_view{ L"local.invalid" } })
    {
        const auto bytes = (1U + name.size()) * sizeof(wchar_t);
        const bool zeroed = name == L"localhost";
        auto* const storage = zeroed ? DNS::InvokeDnsApiAllocZero(bytes).value() : DNS::InvokeDnsApiAlloc(bytes).value();
        std::unique_ptr<wchar_t, FreeName> owner{ static_cast<wchar_t*>(storage) };
        ASSERT_NE(owner, nullptr);
        if (zeroed)
        {
            EXPECT_TRUE(std::all_of(owner.get(), owner.get() + name.size() + 1U, [](wchar_t c) { return c == 0; }));
        }
        std::memcpy(owner.get(), name.data(), bytes);
        EXPECT_EQ(std::wstring_view{ owner.get() }, name);
        owner.reset();
        EXPECT_NE(::HeapValidate(::GetProcessHeap(), 0U, nullptr), FALSE);
    }
}

struct Context
{
    HANDLE handle{};
    Context() = default;
    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;
    ~Context() noexcept
    {
        if (handle != nullptr && !DNS::InvokeDnsReleaseContextHandle(handle))
            ADD_FAILURE() << "DnsReleaseContextHandle was unavailable";
    }
};

TEST(Func_Arguments_DnsCfg, LocalContextCopiesDoNotRequireAnUpdate)
{
    // Only copy test strings. There is no password, name lookup or update.
    unsigned char userA[] = "cbnt-test";
    wchar_t userW[] = L"cbnt-test";
    SEC_WINNT_AUTH_IDENTITY_A ansi{};
    ansi.Flags = SEC_WINNT_AUTH_IDENTITY_ANSI;
    ansi.User = userA;
    ansi.UserLength = 9;
    SEC_WINNT_AUTH_IDENTITY_W wide{};
    wide.Flags = SEC_WINNT_AUTH_IDENTITY_UNICODE;
    wide.User = std::bit_cast<unsigned short*>(&userW[0]);
    wide.UserLength = 9;
    Context a;
    Context w;
    ASSERT_EQ(DNS::InvokeDnsAcquireContextHandle_A(FALSE, &ansi, &a.handle).value(), ERROR_SUCCESS);
    ASSERT_NE(a.handle, nullptr);
    ASSERT_EQ(DNS::InvokeDnsAcquireContextHandle_W(TRUE, &wide, &w.handle).value(), ERROR_SUCCESS);
    ASSERT_NE(w.handle, nullptr);
    EXPECT_NE(a.handle, w.handle);
    EXPECT_EQ(DNS::InvokeDnsAcquireContextHandle_A(FALSE, nullptr, nullptr).value(), ERROR_INVALID_PARAMETER);
    EXPECT_EQ(DNS::InvokeDnsAcquireContextHandle_W(TRUE, nullptr, nullptr).value(), ERROR_INVALID_PARAMETER);
}

TEST(Func_Arguments_DnsCfg, RejectInvalidLogConfiguration)
{
    EXPECT_EQ(CM::InvokeCM_Free_Log_Conf_Handle(0U).value(), CR_INVALID_LOG_CONF);
    std::uint32_t invalid = 0x12345678U;
    EXPECT_EQ(CM::InvokeCM_Free_Log_Conf_Handle(std::bit_cast<std::uintptr_t>(&invalid)).value(), CR_INVALID_LOG_CONF);
    EXPECT_EQ(invalid, 0x12345678U);
}

TEST(Func_Arguments_DnsCfg, ReleaseReadOnlyLogConfigurations)
{
    constexpr std::uint32_t present = CM_GETIDLIST_FILTER_PRESENT;
    std::uint32_t length{};
    ASSERT_EQ(CM::InvokeCM_Get_Device_ID_List_SizeW(&length, nullptr, present).value(), CR_SUCCESS);
    ASSERT_GT(length, 1U);
    std::vector<wchar_t> ids(length);
    ASSERT_EQ(CM::InvokeCM_Get_Device_ID_ListW(nullptr, ids.data(), length, present).value(), CR_SUCCESS);
    ASSERT_EQ(ids.back(), L'\0');
    unsigned verified{};
    for (auto* id = ids.data(); id < ids.data() + ids.size() && *id && verified < 2U;
         id += std::char_traits<wchar_t>::length(id) + 1U)
    {
        std::uint32_t instance{};
        ASSERT_EQ(CM::InvokeCM_Locate_DevNodeW(&instance, id, CM_LOCATE_DEVNODE_NORMAL).value(), CR_SUCCESS);
        for (const auto type : { ALLOC_LOG_CONF, BOOT_LOG_CONF, BASIC_LOG_CONF })
        {
            LOG_CONF config{ 1U };
            const auto status = CM::InvokeCM_Get_First_Log_Conf(&config, instance, type).value();
#if defined(_M_IX86)
            // Windows 8 and later require a native process for hardware resource queries.
            ASSERT_EQ(status, CR_CALL_NOT_IMPLEMENTED);
            EXPECT_EQ(config, 0U);
#else
            if (status == CR_NO_MORE_LOG_CONF) continue;
            ASSERT_EQ(status, CR_SUCCESS);
            ASSERT_NE(config, 0U);
            EXPECT_EQ(CM::InvokeCM_Free_Log_Conf_Handle(config).value(), CR_SUCCESS);
#endif
            if (++verified == 2U) break;
        }
    }
    EXPECT_EQ(verified, 2U);
}
} // namespace
