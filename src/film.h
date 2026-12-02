#pragma once

#include "ActorList.h"
#include "Money.h"

#include <cstddef>
#include <string>

// Фільм у каталозі фільмотеки.
//
// Інваріант Film — твердження, яке істинне після завершення кожного
// публічного методу:
//  1. title_ — коректний текст: не порожній, без пробільних символів
//     на краях, не довший за 200 байтів;
//  2. director_ — коректний текст за тими самими правилами;
//  3. year_ лежить у діапазоні [1888, 2026];
//  4. durationMinutes_ лежить у діапазоні [1, 1000];
//  5. totalLicenses_ лежить у діапазоні [0, 100000];
//  6. 0 <= availableLicenses_ <= totalLicenses_ (зв’язок двох полів).
//
class Film {
public:
    Film();
    explicit Film(std::string title);
    Film(std::string title, std::string director, int year, int minutes,
         int total, int available);
    Film(const Film& other);
    Film& operator=(const Film& other);
    Film(Film&& other);
    Film& operator=(Film&& other);
    ~Film();

    Money dailyRate() const { return dailyRate_; }
    bool setDailyRate(Money rate);

    void addActor(std::string name);
    const ActorList& actors() const { return actors_; }

    // Внутрішній номер об’єкта зберігається до кінця його життя.
    unsigned long long recordId() const { return recordId_; }
    // ---- Межі допустимих значень (частина контракту класу) ----
    static constexpr int kMinYear = 1888;  // рік першого відзнятого фільму
    static constexpr int kMaxYear = 2026;
    static constexpr int kMinDurationMinutes = 1;
    static constexpr int kMaxDurationMinutes = 1000;
    static constexpr int kMaxLicenses = 100000;
    static constexpr std::size_t kMaxTextLength = 200;  // у байтах

    // ---- Статичний метод перевірки формату ----
    // Чи є рядок коректним текстом для назви або імені режисера:
    // не порожній, без пробільних символів на початку й в кінці,
    // не довший за kMaxTextLength байтів.
    static bool isValidText(const std::string& text);

    // ---- Методи читання (константні) ----
    const std::string& title() const { return title_; }
    const std::string& director() const { return director_; }
    int year() const { return year_; }
    int durationMinutes() const { return durationMinutes_; }
    int totalLicenses() const { return totalLicenses_; }
    int availableLicenses() const { return availableLicenses_; }

    // ---- Обчислювальні методи (нічого не зберігають) ----
    // Скільки ліцензій зараз використовується: total - available.
    int licensesInUse() const;
    // Чи є хоча б одна вільна ліцензія на перегляд.
    bool isAvailable() const;

    // ---- Змінювальні методи ----
    // Кожен повертає true, якщо зміну виконано, і false, якщо аргумент
    // некоректний або операція неможлива. Після false стан об’єкта
    // лишається таким, яким був до виклику.
    bool setTitle(const std::string& title);
    bool setDirector(const std::string& director);
    bool setYear(int year);
    bool setDurationMinutes(int minutes);

    // Пов’язані поля змінюємо тільки операціями предметної області:
    bool addLicenses(int count);  // купили count нових ліцензій
    bool lendLicense();           // видали одну ліцензію на перегляд
    bool returnLicense();         // ліцензію повернули

    // Публічна перевірка інваріанта (потрібна тестам).
    bool isValid() const { return checkInvariant(); }

private:
    // Перевіряє весь інваріант одразу: по одній умові на пункт,
    // у тому самому порядку, що й у коментарі над класом.
    bool checkInvariant() const;

    const unsigned long long recordId_;
    std::string title_;
    std::string director_;
    int year_ = kMinYear;
    int durationMinutes_ = kMinDurationMinutes;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;
    ActorList actors_;
    Money dailyRate_;
};

bool operator==(const Film& a, const Film& b);
bool operator!=(const Film& a, const Film& b);
bool operator<(const Film& a, const Film& b);
std::ostream& operator<<(std::ostream& out, const Film& film);
std::istream& operator>>(std::istream& in, Film& film);
