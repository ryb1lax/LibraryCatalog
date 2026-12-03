#include "FilmLibrary.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>

TEST(Operators, CommutativeAddition) {
    Money a(5, 75), b(0, 50);
    EXPECT_EQ(a+b, b+a);
    EXPECT_EQ(a+b, Money(6, 25));
}

TEST(Operators, CompoundArithmetic) {
    Money a(2, 50), b(0, 25), copy = a;
    EXPECT_EQ(&(copy += b), &copy);
    EXPECT_EQ(copy, a+b);
    EXPECT_EQ(copy -= b, a);
    EXPECT_EQ(a-b, Money(2, 25));
    EXPECT_EQ(-a, Money(-2, -50));
    EXPECT_EQ(3*a, a*3);
    EXPECT_EQ(copy *= 3, Money(7, 50));
}

TEST(Operators, AllMoneyComparisons) {
    Money a(1, 25), b(1, 26);
    EXPECT_TRUE(a == a && a != b && a < b && b > a);
    EXPECT_TRUE(a <= a && a >= a && a <= b && b >= a);
    EXPECT_FALSE(b < a);
}

TEST(Operators, FilmEqualityAndStrictOrder) {
    Film a("A"), b(a), c("B");
    b.setDailyRate(Money(1, 50));
    EXPECT_TRUE(a == a && a == b && b == a);
    EXPECT_FALSE(a < b || b < a);
    EXPECT_TRUE(a != c && a < c && !(c < a));
}

TEST(Operators, SortAndSetUseSameKey) {
    Film a("B", "A", 2000, 90, 1, 1), b("A", "Z", 2000, 90, 1, 1);
    Film c(a), d("A", "A", 2000, 90, 1, 1);
    c.setYear(2001);
    std::vector<Film> films{b,c,a,d,a};
    std::sort(films.begin(), films.end());
    EXPECT_EQ(films, (std::vector<Film>{d,a,a,c,b}));
    EXPECT_EQ(std::set<Film>(films.begin(), films.end()).size(), 4u);
}

TEST(Operators, StreamFormatAndState) {
    std::ostringstream out;
    out << std::hex << std::setfill('*');
    const auto flags = out.flags();
    out << Money::fromCents(-5) << ' ' << Film("A B") << ' ' << 42;
    EXPECT_EQ(out.str(), "-0.05 \"A B\" \"Unknown\" 1888 1 0 0 0.00 0 2a");
    EXPECT_EQ(out.flags(), flags);
    EXPECT_EQ(out.fill(), '*');
}

TEST(Operators, ReadsValidAndRejectsMalformedMoney) {
    Money m;
    std::istringstream good("-0.05");
    EXPECT_TRUE(bool(good >> m));
    EXPECT_EQ(m.totalCents(), -5);
    for (const char* text : {"1.2", "1.xx", "1.001", "92233720368547758.08"}) {
        std::istringstream in(text);
        EXPECT_FALSE(bool(in >> m));
        EXPECT_EQ(m.totalCents(), -5);
    }
}

TEST(Operators, MoneyLimitsRoundTripAndOverflow) {
    const auto min = std::numeric_limits<long long>::min();
    const auto max = std::numeric_limits<long long>::max();
    for (auto value : {min, max}) {
        std::stringstream io;
        io << Money::fromCents(value);
        Money m;
        EXPECT_TRUE(bool(io >> m));
        EXPECT_EQ(m.totalCents(), value);
    }
    Money m = Money::fromCents(min);
    EXPECT_THROW(-m, std::overflow_error);
    EXPECT_THROW(m -= Money::fromCents(1), std::overflow_error);
    EXPECT_EQ(m.totalCents(), min);
    EXPECT_THROW(Money::fromCents(max) * 2, std::overflow_error);
    EXPECT_THROW(Money::fromCents(max) + Money(0, 1), std::overflow_error);
}

TEST(Operators, FailedFilmReadPreservesAllFields) {
    Film film("Original");
    for (const char* text : {"A B year", "A B 1500 100 2 1 1.00 0",
                            "A B 2000 100 2 1 -1.00 0", "A B 2000 100 2 1 1.00 1"}) {
        std::istringstream in(text);
        EXPECT_FALSE(bool(in >> film));
        EXPECT_EQ(film.title(), "Original");
        EXPECT_EQ(film.actors().size(), 0u);
    }
}

TEST(Operators, CatalogPreservesEveryStoredField) {
    Film f("A \"quote\"", "D Ray", 2010, 122, 3, 2);
    f.addActor("Amy Adams");
    f.setDailyRate(Money(14, 5));
    FilmLibrary catalog, restored;
    catalog.add(f);
    std::stringstream file;
    ASSERT_TRUE(bool(catalog.save(file)));
    ASSERT_TRUE(bool(restored.load(file)));
    ASSERT_EQ(catalog.films(), restored.films());
    const auto& copy = dynamic_cast<const Film&>(restored.at(0));
    EXPECT_EQ(copy.durationMinutes(), 122);
    EXPECT_EQ(copy.totalLicenses(), 3);
    EXPECT_EQ(copy.availableLicenses(), 2);
    EXPECT_EQ(copy.dailyRate(), Money(14, 5));
    ASSERT_EQ(copy.actors().size(), 1u);
    EXPECT_EQ(copy.actors().at(0), "Amy Adams");
    std::istringstream truncated("2\n\"A\" B 2000 100 2 1 1.00 0");
    EXPECT_FALSE(bool(restored.load(truncated)));
    EXPECT_EQ(restored.films(), catalog.films());
}
