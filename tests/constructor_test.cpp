#include "film.h"
#include "viewer.h"
#include "lifetime.h"

#include <gtest/gtest.h>
#include <stdexcept>
#include <type_traits>

static_assert(std::is_constructible_v<Film, std::string>);
static_assert(!std::is_convertible_v<std::string, Film>);
static_assert(!std::is_convertible_v<std::string, Viewer>);

TEST(Construction, FilmTitleDelegates) {
    Film f{"Arrival"};
    EXPECT_TRUE(f.isValid());
    EXPECT_EQ(f.title(), "Arrival");
    EXPECT_EQ(f.year(), Film::kMinYear);
    EXPECT_THROW(Film{""}, std::invalid_argument);
}

TEST(Construction, FullFilmKeepsAllValues) {
    Film f("Arrival", "Villeneuve", 2016, 116, 3, 1);
    EXPECT_TRUE(f.isValid());
    EXPECT_EQ(f.title(), "Arrival");
    EXPECT_EQ(f.director(), "Villeneuve");
    EXPECT_EQ(f.year(), 2016);
    EXPECT_EQ(f.durationMinutes(), 116);
    EXPECT_EQ(f.totalLicenses(), 3);
    EXPECT_EQ(f.availableLicenses(), 1);
}

TEST(Construction, InvalidFilmThrowsBeforeRegistration) {
    const int initial = lifetime::live;
    EXPECT_THROW(Film("", "V", 2016, 116, 0, 0), std::invalid_argument);
    EXPECT_THROW(Film("A", "", 2016, 116, 0, 0), std::invalid_argument);
    EXPECT_THROW(Film("A", "V", 10, 116, 0, 0), std::out_of_range);
    EXPECT_THROW(Film("A", "V", 2016, 0, 0, 0), std::out_of_range);
    EXPECT_THROW(Film("A", "V", 2016, 116, 1, 2), std::out_of_range);
    EXPECT_EQ(lifetime::live, initial);
}

TEST(Construction, CopiesHaveIndependentLifetimes) {
    const int initial = lifetime::live;
    {
        Film a{"Arrival"};
        Film b{a};
        auto id = b.recordId();
        EXPECT_NE(a.recordId(), id);
        a.setTitle("Dune");
        EXPECT_EQ(b.title(), "Arrival");
        b = a;
        EXPECT_EQ(b.recordId(), id);
        EXPECT_EQ(b.title(), "Dune");
        EXPECT_EQ(lifetime::live, initial + 2);
    }
    EXPECT_EQ(lifetime::live, initial);
}

TEST(Construction, ViewerSubscription) {
    Viewer guest;
    Viewer named{"Olena"};
    Viewer active{"Ivan", 30};
    Viewer copy{active};
    EXPECT_EQ(guest.name(), "Guest");
    EXPECT_FALSE(named.hasSubscription());
    EXPECT_TRUE(active.hasSubscription());
    EXPECT_EQ(copy.subscriptionDays(), 30);
    EXPECT_THROW(Viewer{""}, std::invalid_argument);
    EXPECT_THROW(Viewer("Olena", -1), std::out_of_range);
    EXPECT_THROW(Viewer("Olena", 367), std::out_of_range);
}
