#include "ActorList.h"
#include "ActorListV2.h"
#include "film.h"

#include <gtest/gtest.h>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

template<class List>
class CastTest : public ::testing::Test {};
using ListTypes = ::testing::Types<ActorList, ActorListV2>;
TYPED_TEST_SUITE(CastTest, ListTypes);

TYPED_TEST(CastTest, DeepCopy) {
    TypeParam a;
    a.add("Amy");
    TypeParam b(a);
    EXPECT_EQ(b.at(0), "Amy");
    EXPECT_NE(&b.at(0), &a.at(0));
}

TYPED_TEST(CastTest, IndependentChanges) {
    TypeParam a;
    a.add("Amy");
    auto b = a;
    a.at(0) = "Jeremy";
    b.add("Forest");
    EXPECT_EQ(b.at(0), "Amy");
    EXPECT_EQ(a.size(), 1u);
}

TYPED_TEST(CastTest, CopyAssignment) {
    TypeParam a, b, c;
    a.add("Amy");
    b = a;
    c.add("Previous");
    c = a;
    a.at(0) = "Jeremy";
    EXPECT_EQ(b.at(0), "Amy");
    EXPECT_EQ(c.at(0), "Amy");
    b = TypeParam{};
    EXPECT_EQ(b.size(), 0u);
}

TYPED_TEST(CastTest, SelfAssignment) {
    TypeParam a;
    a.add("Amy");
    const auto& same = a;
    a = same;
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a.at(0), "Amy");
}

TYPED_TEST(CastTest, MoveConstruction) {
    TypeParam a;
    a.add("Amy");
    TypeParam b(std::move(a));
    EXPECT_EQ(b.at(0), "Amy");
    EXPECT_EQ(a.size(), 0u);
    a.add("Jeremy");
    EXPECT_EQ(a.at(0), "Jeremy");
}

TYPED_TEST(CastTest, MoveAssignment) {
    TypeParam a, b;
    a.add("Amy");
    b.add("Previous");
    b = std::move(a);
    EXPECT_EQ(b.at(0), "Amy");
    EXPECT_EQ(a.size(), 0u);
}

TYPED_TEST(CastTest, CheckedAccessAndGrowth) {
    TypeParam a;
    EXPECT_THROW(a.at(0), std::out_of_range);
    a.add("Amy");
    a.add(a.at(0));
    EXPECT_EQ(std::as_const(a).at(1), "Amy");
    EXPECT_THROW(std::as_const(a).at(2), std::out_of_range);
}

TEST(ActorOwnership, CopyOutlivesSource) {
    ActorList outer;
    {
        ActorList inner(4);
        inner.add("Amy");
        outer = inner;
    }
    EXPECT_EQ(outer.at(0), "Amy");
}

TEST(ActorOwnership, FilmAndCatalog) {
    std::vector<Film> originals;
    originals.emplace_back("Arrival");
    originals.front().addActor("Amy");
    auto copied = originals;
    originals.front().addActor("Jeremy");
    EXPECT_EQ(copied.front().actors().size(), 1u);
    Film assigned;
    assigned = originals.front();
    EXPECT_EQ(assigned.actors().size(), 2u);
    Film moved(std::move(assigned));
    EXPECT_EQ(assigned.actors().size(), 0u);
    EXPECT_TRUE(assigned.isValid());
    assigned = std::move(moved);
    EXPECT_EQ(assigned.actors().at(1), "Jeremy");
    EXPECT_EQ(moved.actors().size(), 0u);
}

static_assert(std::is_nothrow_move_constructible_v<ActorList>);
static_assert(std::is_nothrow_move_assignable_v<ActorList>);
