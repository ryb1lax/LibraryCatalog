#include "Algorithms.h"
#include "film.h"
#include "Loan.h"
#include <gtest/gtest.h>
#include <sstream>

TEST(Templates, ThreeIndependentCatalogs) {
    Film film("Arrival");
    Catalog<Film> films;
    Catalog<std::string> genres;
    Catalog<Loan> rentals;
    films.add(film);
    genres.add("Drama");
    rentals.add(Loan(1, film, "2026-12-03","2026-12-06"));
    EXPECT_EQ(films.size(), 1u);
    EXPECT_EQ(genres.size(), 1u);
    EXPECT_EQ(rentals.size(), 1u);
    EXPECT_EQ(rentals.at(0).item().title(), films.at(0).title());
}
TEST(Templates, CapacityDoubles) {
    Catalog<int> c;
    for (int i=0; i<9; ++i) {
        c.add(i);
        EXPECT_EQ(c.capacity(), i<4 ? 4u : i<8 ? 8u : 16u);
    }
}
TEST(Templates, CopiesAreIndependent) {
    Catalog<std::string> a, b;
    a.add("Drama");
    auto copy=a;
    b=a;
    a.at(0)="Comedy";
    EXPECT_EQ(copy.at(0),"Drama");
    EXPECT_EQ(b.at(0),"Drama");
}
TEST(Templates, MovesLeaveSourceReusable) {
    Catalog<std::unique_ptr<int>> a, b;
    for (int i=0;i<6;++i) a.add(std::make_unique<int>(i));
    auto moved=std::move(a);
    EXPECT_TRUE(a.empty());
    b=std::move(moved);
    EXPECT_TRUE(moved.empty());
    a.add(std::make_unique<int>(7));
    EXPECT_EQ(*a.at(0),7);
    EXPECT_EQ(*b.at(5),5);
}
TEST(Templates, RangeLoopAndStdAlgorithms) {
    Catalog<int> c;
    for (int n : {5,1,4}) c.add(n);
    std::sort(c.begin(),c.end());
    int digits=0;
    for (int n : std::as_const(c)) digits=10*digits+n;
    EXPECT_EQ(digits,145);
    EXPECT_EQ(std::count_if(c.begin(),c.end(),[](int n){return n>2;}),2);
}
TEST(Templates, MissingValueAndBounds) {
    Catalog<int> c;
    EXPECT_THROW(c.at(5), std::out_of_range);
    c.add(1);
    EXPECT_EQ(findIf(c,[](int n){return n<0;}),c.end());
    EXPECT_THROW(std::as_const(c).at(1),std::out_of_range);
}
TEST(Templates, EmptyReduceKeepsInitial) {
    Catalog<int> c;
    EXPECT_EQ(reduce(c,42,[](int a,int b){return a+b;}),42);
}
TEST(Templates, SpecializedBooleanOutput) {
    Catalog<bool> flags;
    flags.add(true);
    flags.add(false);
    std::ostringstream out;
    printAll(flags,out);
    EXPECT_EQ(out.str(),"так, ні\n");
}
TEST(Templates, TransformAndCount) {
    Catalog<Film> films;
    films.add(Film("Arrival"));
    const auto names=transformTo(films,[](const Film& f){return f.title();});
    static_assert(std::is_same_v<decltype(names), const Catalog<std::string>>);
    EXPECT_EQ(names.at(0),"Arrival");
    EXPECT_EQ(countIf(names,[](const auto& s){return s.size()==7;}),1u);
}
TEST(Templates, AliasedElementSurvivesGrowth) {
    Catalog<std::string> c;
    for (int i=0;i<4;++i) c.add(std::to_string(i));
    c.add(c.at(2));
    EXPECT_EQ(c.at(4),"2");
}

namespace {
struct CheckedCopy {
    static inline int live=0;
    static inline int remaining=100;
    CheckedCopy(){++live;}
    CheckedCopy(const CheckedCopy&) {
        if (--remaining == 0) throw std::runtime_error("test copy");
        ++live;
    }
    ~CheckedCopy(){--live;}
};
}
TEST(Templates, FailedCopyReleasesPartialStorage) {
    CheckedCopy::remaining=100;
    {
        Catalog<CheckedCopy> a;
        for (int i=0;i<4;++i) a.add(CheckedCopy{});
        CheckedCopy::remaining=3;
        EXPECT_THROW({Catalog<CheckedCopy> b(a);},std::runtime_error);
        EXPECT_EQ(CheckedCopy::live,4);
        CheckedCopy::remaining=2;
        EXPECT_THROW(a.add(CheckedCopy{}),std::runtime_error);
        EXPECT_EQ(a.size(),4u);
        EXPECT_EQ(CheckedCopy::live,4);
    }
    EXPECT_EQ(CheckedCopy::live,0);
}
