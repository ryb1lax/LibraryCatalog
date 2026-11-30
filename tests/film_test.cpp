#include <climits>
#include <string>
#include <type_traits>
#include <utility>

#include <gtest/gtest.h>

#include "film.h"

namespace {

// Створює коректний фільм. Конструкторів у класу ще немає, тому
// заповнюємо об’єкт публічними методами.
Film makeValidFilm() {
    Film f;
    f.setTitle("Тіні забутих предків");
    f.setDirector("Сергій Параджанов");
    f.setYear(1965);
    f.setDurationMinutes(97);
    f.addLicenses(3);
    return f;
}

// Приймає фільм за константним посиланням: компілюється лише тоді, коли
// всі методи читання оголошено з const.
std::string describe(const Film& f) {
    return f.title() + ", " + f.director() + ", " + std::to_string(f.year()) +
           ", " + std::to_string(f.durationMinutes()) + " хв, ліцензій " +
           std::to_string(f.availableLicenses()) + "/" +
           std::to_string(f.totalLicenses());
}

}  // namespace

// 1. Щойно створений об’єкт: усі поля мають визначені значення.
TEST(FilmTest, FreshFilmHasDefinedDefaults) {
    Film f;
    EXPECT_EQ(f.title(), "");
    EXPECT_EQ(f.director(), "");
    EXPECT_EQ(f.year(), Film::kMinYear);
    EXPECT_EQ(f.durationMinutes(), Film::kMinDurationMinutes);
    EXPECT_EQ(f.totalLicenses(), 0);
    EXPECT_EQ(f.availableLicenses(), 0);
    EXPECT_FALSE(f.isAvailable());
    // Назва й режисер порожні, тому інваріант ще не виконується.
    EXPECT_FALSE(f.isValid());
}

// 2. Успішна зміна полів: методи повертають true, значення записано.
TEST(FilmTest, SettersAcceptValidValues) {
    Film f;
    EXPECT_TRUE(f.setTitle("Тіні забутих предків"));
    EXPECT_TRUE(f.setDirector("Сергій Параджанов"));
    EXPECT_TRUE(f.setYear(1965));
    EXPECT_TRUE(f.setDurationMinutes(97));
    EXPECT_EQ(f.title(), "Тіні забутих предків");
    EXPECT_EQ(f.director(), "Сергій Параджанов");
    EXPECT_EQ(f.year(), 1965);
    EXPECT_EQ(f.durationMinutes(), 97);
    EXPECT_TRUE(f.isValid());
}

// 3. Відхилення некоректного року: false, і стан не змінюється.
TEST(FilmTest, RejectedYearKeepsState) {
    Film f = makeValidFilm();
    EXPECT_FALSE(f.setYear(-5));
    EXPECT_FALSE(f.setYear(Film::kMinYear - 1));
    EXPECT_FALSE(f.setYear(Film::kMaxYear + 1));
    EXPECT_EQ(f.year(), 1965);
    EXPECT_TRUE(f.isValid());
    // Межі діапазону допустимі.
    EXPECT_TRUE(f.setYear(Film::kMinYear));
    EXPECT_TRUE(f.setYear(Film::kMaxYear));
}

// 4. Відхилення некоректних назви й режисера.
TEST(FilmTest, RejectedTextKeepsState) {
    Film f = makeValidFilm();
    EXPECT_FALSE(f.setTitle(""));
    EXPECT_FALSE(f.setTitle(" Назва з пробілом на початку"));
    EXPECT_FALSE(f.setTitle("Назва з пробілом в кінці "));
    EXPECT_FALSE(f.setTitle(std::string(Film::kMaxTextLength + 1, 'a')));
    EXPECT_FALSE(f.setDirector("   "));
    EXPECT_EQ(f.title(), "Тіні забутих предків");
    EXPECT_EQ(f.director(), "Сергій Параджанов");
    EXPECT_TRUE(f.isValid());
}

// 5. Відхилення некоректної тривалості та перевірка меж.
TEST(FilmTest, RejectedDurationKeepsState) {
    Film f = makeValidFilm();
    EXPECT_FALSE(f.setDurationMinutes(0));
    EXPECT_FALSE(f.setDurationMinutes(-10));
    EXPECT_FALSE(f.setDurationMinutes(Film::kMaxDurationMinutes + 1));
    EXPECT_EQ(f.durationMinutes(), 97);
    EXPECT_TRUE(f.setDurationMinutes(Film::kMinDurationMinutes));
    EXPECT_TRUE(f.setDurationMinutes(Film::kMaxDurationMinutes));
}

// 6. addLicenses збільшує обидва лічильники разом.
TEST(FilmTest, AddLicensesIncreasesBothCounters) {
    Film f;
    EXPECT_TRUE(f.addLicenses(5));
    EXPECT_EQ(f.totalLicenses(), 5);
    EXPECT_EQ(f.availableLicenses(), 5);
    EXPECT_EQ(f.licensesInUse(), 0);
    // Нульова й від’ємна кількість відхиляються без змін.
    EXPECT_FALSE(f.addLicenses(0));
    EXPECT_FALSE(f.addLicenses(-3));
    EXPECT_EQ(f.totalLicenses(), 5);
    EXPECT_EQ(f.availableLicenses(), 5);
}

// 7. Верхня межа кількості ліцензій і захист від переповнення int.
TEST(FilmTest, AddLicensesRespectsUpperLimit) {
    Film f = makeValidFilm();  // уже має 3 ліцензії
    EXPECT_TRUE(f.addLicenses(Film::kMaxLicenses - 3));
    EXPECT_EQ(f.totalLicenses(), Film::kMaxLicenses);
    EXPECT_FALSE(f.addLicenses(1));
    EXPECT_FALSE(f.addLicenses(INT_MAX));
    EXPECT_EQ(f.totalLicenses(), Film::kMaxLicenses);
    EXPECT_TRUE(f.isValid());
}

// 8. Видача останньої вільної ліцензії.
TEST(FilmTest, LendLastLicense) {
    Film f;
    f.setTitle("Кобзар");
    f.setDirector("Невідомий режисер");
    f.addLicenses(1);
    EXPECT_TRUE(f.isAvailable());
    EXPECT_TRUE(f.lendLicense());
    EXPECT_EQ(f.availableLicenses(), 0);
    EXPECT_EQ(f.licensesInUse(), 1);
    EXPECT_FALSE(f.isAvailable());
    EXPECT_TRUE(f.isValid());
}

// 9. Спроба видати ліцензію, якої немає.
TEST(FilmTest, LendWhenNoLicensesIsRejected) {
    Film f = makeValidFilm();
    EXPECT_TRUE(f.lendLicense());
    EXPECT_TRUE(f.lendLicense());
    EXPECT_TRUE(f.lendLicense());
    // Усі три видано: четверта спроба має бути відхилена.
    EXPECT_FALSE(f.lendLicense());
    EXPECT_EQ(f.availableLicenses(), 0);
    EXPECT_EQ(f.totalLicenses(), 3);
    EXPECT_TRUE(f.isValid());
}

// 10. Повернення понад наявну кількість відхиляється.
TEST(FilmTest, ReturnBeyondTotalIsRejected) {
    Film f = makeValidFilm();
    // Нічого не видавали, тому повертати нічого.
    EXPECT_FALSE(f.returnLicense());
    EXPECT_EQ(f.availableLicenses(), 3);
    // Після видачі повернення вже можливе, але лише одне.
    EXPECT_TRUE(f.lendLicense());
    EXPECT_TRUE(f.returnLicense());
    EXPECT_FALSE(f.returnLicense());
    EXPECT_EQ(f.availableLicenses(), 3);
    EXPECT_TRUE(f.isValid());
}

// 11. licensesInUse обчислюється, а не зберігається.
TEST(FilmTest, LicensesInUseIsComputed) {
    Film f = makeValidFilm();
    EXPECT_EQ(f.licensesInUse(), 0);
    f.lendLicense();
    f.lendLicense();
    EXPECT_EQ(f.licensesInUse(), 2);
    f.returnLicense();
    EXPECT_EQ(f.licensesInUse(), 1);
    f.addLicenses(2);
    EXPECT_EQ(f.licensesInUse(), 1);
    EXPECT_EQ(f.totalLicenses(), 5);
}

// 12. Інваріант тримається після довільної послідовності викликів,
// у тому числі невдалих.
TEST(FilmTest, InvariantHoldsAfterMixedOperations) {
    Film f = makeValidFilm();
    f.lendLicense();
    EXPECT_TRUE(f.isValid());
    f.setYear(3000);        // відхилено
    EXPECT_TRUE(f.isValid());
    f.returnLicense();
    f.returnLicense();      // відхилено: усі вже вільні
    EXPECT_TRUE(f.isValid());
    f.addLicenses(10);
    f.addLicenses(-1);      // відхилено
    EXPECT_TRUE(f.isValid());
    f.lendLicense();
    f.setTitle("");         // відхилено
    EXPECT_TRUE(f.isValid());
    EXPECT_GE(f.availableLicenses(), 0);
    EXPECT_LE(f.availableLicenses(), f.totalLicenses());
}

// 13. Методи читання працюють на константному об’єкті.
TEST(FilmTest, ConstFilmCanBeRead) {
    const Film f = makeValidFilm();
    EXPECT_EQ(describe(f),
              "Тіні забутих предків, Сергій Параджанов, 1965, 97 хв, "
              "ліцензій 3/3");
}

// 14. Статичний метод перевірки формату тексту.
TEST(FilmTest, IsValidTextChecksFormat) {
    EXPECT_TRUE(Film::isValidText("Кобзар"));
    EXPECT_TRUE(Film::isValidText("Назва з пробілом всередині"));
    EXPECT_TRUE(Film::isValidText(std::string(Film::kMaxTextLength, 'a')));
    EXPECT_FALSE(Film::isValidText(""));
    EXPECT_FALSE(Film::isValidText(" "));
    EXPECT_FALSE(Film::isValidText(" a"));
    EXPECT_FALSE(Film::isValidText("a "));
    EXPECT_FALSE(Film::isValidText("\ta"));
    // Вертикальна табуляція \v і перевід сторінки \f теж пробільні.
    EXPECT_FALSE(Film::isValidText("\va"));
    EXPECT_FALSE(Film::isValidText("a\v"));
    EXPECT_FALSE(Film::isValidText("\fa"));
    EXPECT_FALSE(Film::isValidText("a\f"));
    // Усередині рядка такі символи не заборонені: перевіряємо лише краї.
    EXPECT_TRUE(Film::isValidText("a\vb"));
    EXPECT_FALSE(Film::isValidText(std::string(Film::kMaxTextLength + 1, 'a')));
}

// 15. Геттер рядка повертає саме const std::string&, а не посилання, через
// яке можна змінити поле. Перевірка виконується під час компіляції.
TEST(FilmTest, TitleGetterReturnsConstReference) {
    static_assert(
        std::is_same_v<decltype(std::declval<const Film&>().title()),
                       const std::string&>,
        "title() має повертати const std::string&");
    static_assert(
        std::is_same_v<decltype(std::declval<const Film&>().director()),
                       const std::string&>,
        "director() має повертати const std::string&");
    SUCCEED();
}
