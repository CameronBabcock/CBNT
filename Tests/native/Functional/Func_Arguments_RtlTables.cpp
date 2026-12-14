/// @file Func_Arguments_RtlTables.cpp
/// @brief Verify the stored bytes, cursor identity and ownership of both RTL generic tables.
#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "TestFixtures.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

namespace
{
namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;
using Search = NT::RtlTableSearchResult;
using Order = NT::RtlGenericCompareResults;
using Flag = NT::NtBoolean;
static_assert(sizeof(NT::RtlAvlTable) == 104U && offsetof(NT::RtlAvlTable, tableContext) == 96U);
static_assert(sizeof(NT::RtlGenericTable) == 72U && offsetof(NT::RtlGenericTable, tableContext) == 64U);
static_assert(sizeof(Flag) == 1U);

struct Record final
{
    std::uint32_t key;
    std::uint32_t value;
    bool operator==(const Record&) const = default;
};
static_assert(sizeof(Record) == 8U && std::is_trivially_copyable_v<Record>);

struct Splay final
{
    using Table = NT::RtlGenericTable;
    static constexpr auto Initialize = &NT::InvokeRtlInitializeGenericTable;
    static constexpr auto Insert = &NT::InvokeRtlInsertElementGenericTable;
    static constexpr auto InsertFull = &NT::InvokeRtlInsertElementGenericTableFull;
    static constexpr auto Lookup = &NT::InvokeRtlLookupElementGenericTable;
    static constexpr auto LookupFull = &NT::InvokeRtlLookupElementGenericTableFull;
    static constexpr auto DeleteKey = &NT::InvokeRtlDeleteElementGenericTable;
    static constexpr auto IsEmpty = &NT::InvokeRtlIsGenericTableEmpty;
    static constexpr auto Count = &NT::InvokeRtlNumberGenericTableElements;
    static constexpr auto Get = &NT::InvokeRtlGetElementGenericTable;
    static constexpr auto Walk = &NT::InvokeRtlEnumerateGenericTable;
    static constexpr auto WalkCursor = &NT::InvokeRtlEnumerateGenericTableWithoutSplaying;
};

struct Avl final
{
    using Table = NT::RtlAvlTable;
    static constexpr auto Initialize = &NT::InvokeRtlInitializeGenericTableAvl;
    static constexpr auto Insert = &NT::InvokeRtlInsertElementGenericTableAvl;
    static constexpr auto InsertFull = &NT::InvokeRtlInsertElementGenericTableFullAvl;
    static constexpr auto Lookup = &NT::InvokeRtlLookupElementGenericTableAvl;
    static constexpr auto LookupFull = &NT::InvokeRtlLookupElementGenericTableFullAvl;
    static constexpr auto DeleteKey = &NT::InvokeRtlDeleteElementGenericTableAvl;
    static constexpr auto IsEmpty = &NT::InvokeRtlIsGenericTableEmptyAvl;
    static constexpr auto Count = &NT::InvokeRtlNumberGenericTableElementsAvl;
    static constexpr auto Get = &NT::InvokeRtlGetElementGenericTableAvl;
    static constexpr auto Walk = &NT::InvokeRtlEnumerateGenericTableAvl;
    static constexpr auto WalkCursor = &NT::InvokeRtlEnumerateGenericTableWithoutSplayingAvl;
};

template<class Operations>
struct Fixture final
{
    using Table = typename Operations::Table;
    Table table{};
    Fix::ScopedPrivateHeap heap{65536U, 0U};
    std::uint32_t allocations = 0U;
    std::uint32_t releases = 0U;
    std::uint32_t refusals = 0U;
    bool reject = false;
    bool descending = false;

    static Order NTAPI Compare(Table* owner, void* left, void* right) noexcept
    {
        const auto a = static_cast<Record*>(left)->key;
        const auto b = static_cast<Record*>(right)->key;
        const auto* const state = static_cast<Fixture*>(owner->tableContext);
        const bool before = state && state->descending ? a > b : a < b;
        return a == b ? Order::GenericEqual : (before ? Order::GenericLessThan : Order::GenericGreaterThan);
    }

    static void* NTAPI Allocate(Table* owner, std::int32_t bytes) noexcept
    {
        auto& state = *static_cast<Fixture*>(owner->tableContext);
        if (state.reject)
        {
            ++state.refusals;
            return nullptr;
        }
        if (bytes < static_cast<std::int32_t>(sizeof(Record))) return nullptr;
        void* const block = ::HeapAlloc(state.heap.Get(), HEAP_ZERO_MEMORY, static_cast<SIZE_T>(bytes));
        if (block != nullptr) ++state.allocations;
        return block;
    }

    static void NTAPI Release(Table* owner, void* block) noexcept
    {
        auto& state = *static_cast<Fixture*>(owner->tableContext);
        if (::HeapFree(state.heap.Get(), 0U, block) != FALSE) ++state.releases;
        else ADD_FAILURE() << "The table returned an unowned allocation";
    }

    Fixture()
    {
        Operations::Initialize(&table, &Compare, &Allocate, &Release, this).value();
        EXPECT_EQ(table.tableContext, this);
    }
    Fixture(const Fixture&) = delete;
    Fixture& operator=(const Fixture&) = delete;
    ~Fixture()
    {
        // If an assertion aborted the test, the private heap still owns all outstanding nodes.
        EXPECT_EQ(allocations, releases);
    }
};

template<class Ops>
void VerifyTable()
{
    using State = Fixture<Ops>;
    constexpr std::int32_t size = sizeof(Record);
    typename Ops::Table empty{};
    Ops::Initialize(&empty, &State::Compare, &State::Allocate, &State::Release, nullptr).value();
    EXPECT_EQ(empty.tableContext, nullptr);
    EXPECT_EQ(Ops::IsEmpty(&empty).value(), 1U);
    EXPECT_EQ(Ops::Count(&empty).value(), 0U);
    EXPECT_EQ(Ops::Get(&empty, 0U).value(), nullptr);
    EXPECT_EQ(Ops::Walk(&empty, 1U).value(), nullptr);
    void* cursor = nullptr;
    EXPECT_EQ(Ops::WalkCursor(&empty, &cursor).value(), nullptr);

    State state;
    ASSERT_TRUE(state.heap.Valid());
    auto* const table = &state.table;
    Record middle{20U, 0x55667788U}, first{10U, 3U}, last{30U, 5U}, missing{40U, 0U};
    const Record saved = middle;
    EXPECT_EQ(Ops::Lookup(table, &middle).value(), nullptr);
    EXPECT_EQ(Ops::DeleteKey(table, &middle).value(), 0U);
    void* node = nullptr;
    auto location = Search::FoundNode;
    EXPECT_EQ(Ops::LookupFull(table, &middle, &node, &location).value(), nullptr);
    ASSERT_EQ(location, Search::EmptyTree);
    Flag created = 0U;
    auto* const stored = static_cast<Record*>(Ops::InsertFull(table, &middle, size, &created, node, location).value());
    ASSERT_NE(stored, nullptr);
    EXPECT_NE(stored, &middle);
    EXPECT_EQ(*stored, saved);
    EXPECT_EQ(created, 1U);
    EXPECT_EQ(Ops::Count(table).value(), 1U);
    EXPECT_EQ(Ops::IsEmpty(table).value(), 0U);
    middle.value = 0xFFFFFFFFU;
    EXPECT_EQ(Ops::Lookup(table, &middle).value(), stored);
    EXPECT_EQ(Ops::Insert(table, &middle, size, &created).value(), stored);
    EXPECT_EQ(created, 0U);
    EXPECT_EQ(Ops::LookupFull(table, &middle, &node, &location).value(), stored);
    ASSERT_NE(node, nullptr);
    ASSERT_EQ(location, Search::FoundNode);
    EXPECT_EQ(Ops::InsertFull(table, &middle, size, nullptr, node, location).value(), stored);
    EXPECT_EQ(*stored, saved);
    EXPECT_EQ(state.allocations, 1U);

    state.reject = true;
    EXPECT_EQ(Ops::Insert(table, &last, size, nullptr).value(), nullptr);
    EXPECT_EQ(Ops::LookupFull(table, &last, &node, &location).value(), nullptr);
    ASSERT_EQ(location, Search::InsertAsRight);
    EXPECT_EQ(Ops::InsertFull(table, &last, size, &created, node, location).value(), nullptr);
    EXPECT_EQ(state.refusals, 2U);
    EXPECT_EQ(Ops::Count(table).value(), 1U);
    EXPECT_EQ(Ops::Lookup(table, &last).value(), nullptr);
    state.reject = false;

    ASSERT_EQ(Ops::LookupFull(table, &first, &node, &location).value(), nullptr);
    ASSERT_NE(node, nullptr);
    ASSERT_EQ(location, Search::InsertAsLeft);
    auto* const low = static_cast<Record*>(Ops::InsertFull(table, &first, size, nullptr, node, location).value());
    ASSERT_NE(low, nullptr);
    auto* const high = static_cast<Record*>(Ops::Insert(table, &last, size, &created).value());
    ASSERT_NE(high, nullptr);
    EXPECT_EQ(created, 1U);
    EXPECT_EQ(*low, first);
    EXPECT_EQ(*high, last);
    EXPECT_EQ(Ops::Count(table).value(), 3U);
    EXPECT_EQ(state.allocations, 3U);
    EXPECT_EQ(Ops::Get(table, 3U).value(), nullptr);
    EXPECT_EQ(Ops::Get(table, (std::numeric_limits<std::uint32_t>::max)()).value(), nullptr);
    constexpr bool avl = std::is_same_v<Ops, Avl>;
    EXPECT_EQ(Ops::Get(table, 0U).value(), avl ? low : stored);
    EXPECT_EQ(Ops::Get(table, 1U).value(), avl ? stored : low);
    EXPECT_EQ(Ops::Get(table, 2U).value(), high);

    EXPECT_EQ(Ops::Walk(table, 1U).value(), low);
    EXPECT_EQ(Ops::Walk(table, 0U).value(), stored);
    EXPECT_EQ(Ops::Walk(table, 0U).value(), high);
    EXPECT_EQ(Ops::Walk(table, 0U).value(), nullptr);
    EXPECT_EQ(Ops::Walk(table, 1U).value(), low);
    cursor = nullptr;
    void* secondCursor = nullptr;
    EXPECT_EQ(Ops::WalkCursor(table, &cursor).value(), low);
    ASSERT_NE(cursor, nullptr);
    EXPECT_EQ(Ops::WalkCursor(table, &cursor).value(), stored);
    EXPECT_EQ(Ops::WalkCursor(table, &secondCursor).value(), low);
    EXPECT_EQ(Ops::WalkCursor(table, &cursor).value(), high);
    EXPECT_EQ(Ops::WalkCursor(table, &cursor).value(), nullptr);
    EXPECT_EQ(Ops::WalkCursor(table, &secondCursor).value(), stored);
    EXPECT_EQ(Ops::Lookup(table, &missing).value(), nullptr);
    EXPECT_EQ(Ops::DeleteKey(table, &middle).value(), 1U);
    EXPECT_EQ(Ops::DeleteKey(table, &middle).value(), 0U);
    EXPECT_EQ(Ops::Count(table).value(), 2U);
    EXPECT_EQ(Ops::Get(table, 0U).value(), low);
    EXPECT_EQ(Ops::DeleteKey(table, &first).value(), 1U);
    EXPECT_EQ(Ops::DeleteKey(table, &last).value(), 1U);
    EXPECT_EQ(Ops::IsEmpty(table).value(), 1U);
    EXPECT_EQ(Ops::Count(table).value(), 0U);
    EXPECT_EQ(state.releases, 3U);
}

TEST(Func_Arguments_RtlTables, SplayRecordIdentityAndTraversal)
{
    VerifyTable<Splay>();
}

TEST(Func_Arguments_RtlTables, AvlRecordIdentityAndTraversal)
{
    VerifyTable<Avl>();
}

template<class Ops>
void VerifyIndexOrder(const bool descending)
{
    Fixture<Ops> state;
    ASSERT_TRUE(state.heap.Valid());
    state.descending = descending;
    auto* const table = &state.table;
    std::array<Record, 4> input{{ { 40U, 1U }, { 10U, 2U }, { 30U, 3U }, { 20U, 4U } }};
    std::array<void*, 4> addresses{};
    for (std::size_t i = 0; i < input.size(); ++i)
    {
        addresses[i] = Ops::Insert(table, &input[i], sizeof(Record), nullptr).value();
        ASSERT_NE(addresses[i], nullptr);
        EXPECT_EQ(*static_cast<Record*>(addresses[i]), input[i]);
    }
    // The observed AVL implementation traverses the comparator's ordering.
    // The splay table keeps a distinct insertion list.
    constexpr std::array<std::uint32_t, 4> sorted{1U, 3U, 2U, 0U};
    for (const auto index : { 3U, 0U, 2U, 1U, 2U, 3U, 0U })
    {
        const auto ordinal = std::is_same_v<Ops, Avl> ? sorted[descending ? 3U - index : index] : index;
        EXPECT_EQ(Ops::Get(table, index).value(), addresses[ordinal]);
    }
    for (auto& item : input) EXPECT_EQ(Ops::DeleteKey(table, &item).value(), 1U);
    EXPECT_EQ(state.releases, input.size());
}

TEST(Func_Arguments_RtlTables, CompareInsertionWithAscendingAndDescendingOrder)
{
    VerifyIndexOrder<Splay>(false);
    VerifyIndexOrder<Avl>(false);
    VerifyIndexOrder<Splay>(true);
    VerifyIndexOrder<Avl>(true);
}

struct MatchState
{
    std::uint32_t target;
    std::uint32_t visited{};
};

NT::NtStatus NTAPI Match(NT::RtlAvlTable*, void* data, void* context) noexcept
{
    auto& state = *static_cast<MatchState*>(context);
    ++state.visited;
    return static_cast<Record*>(data)->key == state.target ? 0 : static_cast<NT::NtStatus>(0xC0000272U);
}

TEST(Func_Arguments_RtlTables, AvlDirectoryCursorAndRemovalByNode)
{
    Fixture<Avl> state;
    ASSERT_TRUE(state.heap.Valid());
    auto* const table = &state.table;
    Record one{1U, 42U}, two{2U, 43U}, missing{3U, 44U};
    void* cursor = nullptr;
    std::uint32_t deletes = 0U;
    EXPECT_EQ(NT::InvokeRtlEnumerateGenericTableLikeADirectory(
        table, nullptr, nullptr, 0U, &cursor, &deletes, &one).value(), nullptr);
    auto* const a = Avl::Insert(table, &one, sizeof(Record), nullptr).value();
    auto* const b = Avl::Insert(table, &two, sizeof(Record), nullptr).value();
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(NT::InvokeRtlLookupFirstMatchingElementGenericTableAvl(table, &one, &cursor).value(), a);
    ASSERT_NE(cursor, nullptr);
    EXPECT_EQ(NT::InvokeRtlLookupFirstMatchingElementGenericTableAvl(table, &missing, &cursor).value(), nullptr);
    EXPECT_EQ(cursor, nullptr);
    EXPECT_EQ(NT::InvokeRtlEnumerateGenericTableLikeADirectory(
        table, nullptr, nullptr, 0U, &cursor, &deletes, &one).value(), a);
    ASSERT_NE(cursor, nullptr);
    EXPECT_EQ(NT::InvokeRtlEnumerateGenericTableLikeADirectory(
        table, nullptr, nullptr, 1U, &cursor, &deletes, &one).value(), b);
    EXPECT_EQ(NT::InvokeRtlEnumerateGenericTableLikeADirectory(
        table, nullptr, nullptr, 1U, &cursor, &deletes, &two).value(), nullptr);
    cursor = nullptr;
    MatchState match{2U};
    EXPECT_EQ(NT::InvokeRtlEnumerateGenericTableLikeADirectory(
        table, &Match, &match, 0U, &cursor, &deletes, &one).value(), b);
    EXPECT_EQ(match.visited, 2U);
    for (Record* item : { &one, &two })
    {
        void* node = nullptr;
        auto found = Search::EmptyTree;
        ASSERT_NE(Avl::LookupFull(table, item, &node, &found).value(), nullptr);
        ASSERT_EQ(found, Search::FoundNode);
        ASSERT_NE(node, nullptr);
        const auto previous = table->deleteCount;
        NT::InvokeRtlDeleteElementGenericTableAvlEx(table, node).value();
        EXPECT_EQ(table->deleteCount, previous + 1U);
        EXPECT_EQ(Avl::Lookup(table, item).value(), nullptr);
    }
    EXPECT_EQ(Avl::Count(table).value(), 0U);
    EXPECT_EQ(state.releases, 2U);
}
} // namespace
