#include "FilmLibrary.h"
#include "MediaTypes.h"
#include "TestMedia.h"
#include <gtest/gtest.h>
#include <sstream>
#include <type_traits>
#include <typeinfo>

static_assert(std::is_abstract_v<LibraryItem>);
static_assert(std::has_virtual_destructor_v<LibraryItem>);
static_assert(std::is_same_v<decltype(std::declval<const Film&>().clone()), Film*>);

TEST(Polymorphism, PointerDispatch) {
    std::unique_ptr<LibraryItem> item = std::make_unique<DocumentarySeries>("Earth", 2016, 6, 50);
    EXPECT_EQ(item->viewingMinutes(), 300);
    EXPECT_EQ(item->dailyRate(), Money(12, 0));
    EXPECT_EQ(item->describe(), "Earth (2016) | episodes: 6");
}
TEST(Polymorphism, DifferentLoanPeriods) {
    Film film("Arrival");
    DocumentarySeries season("Earth", 2016, 6);
    EXPECT_EQ(film.loanDays(), 3);
    EXPECT_EQ(season.loanDays(), 7);
}
TEST(Polymorphism, TotalsForThreeItems) {
    FilmLibrary c;
    Film film("Arrival");
    film.setDailyRate(Money(12, 50));
    c.add(film);
    c.add(std::make_unique<DocumentarySeries>("Earth", 2016, 6));
    c.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion"));
    EXPECT_EQ(c.totalDailyRate(), Money(32, 50));
    EXPECT_EQ(c.totalDailyFine(), Money(16, 50));
    ASSERT_NE(c.longestLoan(), nullptr);
    EXPECT_EQ(c.longestLoan()->title(), "Earth");
}
TEST(Polymorphism, PredicateSelectsDescriptions) {
    FilmLibrary c;
    c.add(std::make_unique<DocumentarySeries>("Earth", 2016, 6, 50));
    c.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion", 100));
    EXPECT_EQ(c.filter([](const LibraryItem& item){ return item.viewingMinutes() >= 120; }),
              std::vector<std::string>{"Earth (2016) | episodes: 6"});
}
TEST(Polymorphism, CloneKeepsTypeAndOwnsCopy) {
    Film source("Arrival");
    source.addActor("Amy");
    const LibraryItem& base = source;
    std::unique_ptr<LibraryItem> clone(base.clone());
    EXPECT_TRUE(typeid(*clone) == typeid(source));
    EXPECT_NE(clone->recordId(), source.recordId());
    source.addActor("Jeremy");
    EXPECT_EQ(dynamic_cast<const Film&>(*clone).actors().size(), 1u);
}
TEST(Polymorphism, RepeatedClearDestroysEveryItem) {
    int destroyed = 0;
    {
        FilmLibrary c;
        for (int batch = 0; batch < 3; ++batch) {
            for (int i = 0; i < 20; ++i) c.add(std::make_unique<TestMedia>(destroyed));
            c.clear();
            EXPECT_EQ(destroyed, (batch+1)*20);
            EXPECT_EQ(c.size(), 0u);
        }
        c.add(std::make_unique<TestMedia>(destroyed));
    }
    EXPECT_EQ(destroyed, 61);
}
TEST(Polymorphism, NewTypeUsesExistingOperations) {
    int destroyed = 0;
    FilmLibrary c;
    EXPECT_EQ(c.longestLoan(), nullptr);
    c.add(std::make_unique<TestMedia>(destroyed));
    std::ostringstream out;
    c.printCatalog(out);
    EXPECT_NE(out.str().find("Trailer"), std::string::npos);
    EXPECT_EQ(c.totalDailyFine(), Money(0,25));
    EXPECT_EQ(c.totalDailyRate(), Money(1,0));
    EXPECT_EQ(c.longestLoan()->loanDays(), 10);
    EXPECT_EQ(c.filter([](const LibraryItem&){ return true; }).size(), 1u);
}
TEST(Polymorphism, DurationsSurviveSerialization) {
    FilmLibrary c, restored;
    c.add(std::make_unique<DocumentarySeries>("Earth", 2016, 4, 51));
    c.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion", 100));
    std::stringstream io;
    ASSERT_TRUE(c.save(io));
    ASSERT_TRUE(restored.load(io));
    EXPECT_EQ(restored.at(0).viewingMinutes(),204);
    EXPECT_EQ(restored.at(1).viewingMinutes(),100);
    std::istringstream previous("2 series Earth 2016 6 animation Coraline 2009 clay");
    ASSERT_TRUE(restored.load(previous));
    EXPECT_EQ(restored.at(0).viewingMinutes(),270);
    EXPECT_EQ(restored.at(1).viewingMinutes(),90);
}
