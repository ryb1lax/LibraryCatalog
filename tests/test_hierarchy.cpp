#include "FilmLibrary.h"
#include "Loan.h"
#include "MediaTypes.h"
#include "viewer.h"
#include <gtest/gtest.h>
#include <sstream>
#include <type_traits>

static_assert(std::has_virtual_destructor_v<LibraryItem>);
static_assert(!std::is_base_of_v<LibraryItem, Loan>);
static_assert(!std::is_base_of_v<LibraryItem, Viewer>);

TEST(Hierarchy, CardAcceptsDerivedReferences) {
    Film film("Arrival");
    DocumentarySeries series("Earth", 2016, 6);
    testing::internal::CaptureStdout();
    printCard(film);
    printCard(series);
    const auto text = testing::internal::GetCapturedStdout();
    EXPECT_NE(text.find("Arrival"), std::string::npos);
    EXPECT_NE(text.find("Earth"), std::string::npos);
}

TEST(Hierarchy, BaseReceivesTitleAndYear) {
    DocumentarySeries series("Earth", 2016, 6);
    const LibraryItem& item = series;
    EXPECT_EQ(item.title(), "Earth");
    EXPECT_EQ(item.year(), 2016);
    EXPECT_GT(item.recordId(), 0u);
    EXPECT_EQ(series.episodeCount(), 6);
    EXPECT_THROW(DocumentarySeries("Earth", 2016, 0), std::invalid_argument);
}

TEST(Hierarchy, CollectionPreservesTypeAndOrder) {
    FilmLibrary library;
    library.add(std::make_unique<Film>("Arrival"));
    library.add(std::make_unique<DocumentarySeries>("Earth", 2016, 6));
    library.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion"));
    ASSERT_EQ(library.size(), 3u);
    EXPECT_NE(dynamic_cast<const Film*>(&library.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<const DocumentarySeries*>(&library.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<const Animation*>(&library.at(2)), nullptr);
}

TEST(Hierarchy, CatalogDestroysOwnedItems) {
    struct Counted : LibraryItem {
        explicit Counted(int& count) : LibraryItem("Item", 2000), destroyed(count) {}
        ~Counted() override { ++destroyed; }
        int& destroyed;
    };
    int destroyed = 0;
    {
        FilmLibrary library;
        library.add(std::make_unique<Counted>(destroyed));
        library.add(std::make_unique<Counted>(destroyed));
        EXPECT_EQ(destroyed, 0);
    }
    EXPECT_EQ(destroyed, 2);
}

TEST(Hierarchy, BothDescribeOverloadsAreVisible) {
    Film film("Arrival", "Villeneuve", 2016, 116, 3, 2);
    EXPECT_EQ(film.describe(), "Arrival (2016) | Villeneuve | 116 min");
    EXPECT_EQ(film.describe(10), "Arrival    | 2016");
}

TEST(Hierarchy, YearFilterIncludesDifferentTypes) {
    FilmLibrary library;
    library.add(std::make_unique<Film>("Arrival", "V", 2016, 116, 1, 1));
    library.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion"));
    library.add(std::make_unique<DocumentarySeries>("Earth", 2016, 6));
    const auto selected = library.byYear(2016);
    ASSERT_EQ(selected.size(), 2u);
    EXPECT_EQ(selected[0], &library.at(0));
    EXPECT_EQ(selected[1], &library.at(2));
}

TEST(Hierarchy, LoanRefersToExistingItem) {
    DocumentarySeries series("Earth", 2016, 6);
    Loan loan(12, series, "2026-12-02", "2026-12-09");
    EXPECT_EQ(&loan.item(), &series);
    EXPECT_EQ(loan.viewerId(), 12u);
    EXPECT_EQ(loan.issued(), "2026-12-02");
    EXPECT_EQ(loan.due(), "2026-12-09");
}

TEST(Hierarchy, MixedCatalogRoundTrip) {
    FilmLibrary a, b;
    a.add(std::make_unique<Film>("Arrival"));
    a.add(std::make_unique<DocumentarySeries>("Blue Planet", 2001, 8));
    a.add(std::make_unique<Animation>("Coraline", 2009, "stop motion"));
    std::stringstream data;
    ASSERT_TRUE(a.save(data));
    ASSERT_TRUE(b.load(data));
    ASSERT_EQ(b.size(), a.size());
    for (std::size_t i = 0; i < a.size(); ++i)
        EXPECT_EQ(a.at(i).describe(), b.at(i).describe());
    std::istringstream bad("1 series Bad 2000 0");
    EXPECT_FALSE(b.load(bad));
    EXPECT_EQ(b.size(), 3u);
}
