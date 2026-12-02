#include "film.h"
#include "lifetime.h"

#include <stdexcept>
#include <utility>
#include <tuple>

namespace {
unsigned long long nextId = 0;
}

Film::Film() : Film("Untitled") {}

Film::Film(std::string title)
    : Film(std::move(title), "Unknown", kMinYear, kMinDurationMinutes, 0, 0) {}

Film::Film(std::string title, std::string director, int year, int minutes,
           int total, int available)
    : recordId_(++nextId), title_(std::move(title)),
      director_(std::move(director)), year_(year), durationMinutes_(minutes),
      totalLicenses_(total), availableLicenses_(available) {
    if (!isValidText(title_) || !isValidText(director_)) {
        throw std::invalid_argument("Invalid film title or director");
    }
    if (!checkInvariant()) {
        throw std::out_of_range("Film values outside the permitted range");
    }
    lifetime::created("Film", title_);
}

Film::Film(const Film& other)
    : Film(other.title_, other.director_, other.year_, other.durationMinutes_,
           other.totalLicenses_, other.availableLicenses_) {
    actors_ = other.actors_;
    dailyRate_ = other.dailyRate_;
}

Film& Film::operator=(const Film& other) {
    // Підготуємо копії перед зміною полів; номер об’єкта зберігається.
    std::string title = other.title_;
    std::string director = other.director_;
    actors_ = other.actors_;
    dailyRate_ = other.dailyRate_;
    title_.swap(title);
    director_.swap(director);
    year_ = other.year_;
    durationMinutes_ = other.durationMinutes_;
    totalLicenses_ = other.totalLicenses_;
    availableLicenses_ = other.availableLicenses_;
    return *this;
}

// Метадані копіюємо, щоб джерело залишалося коректним фільмом.
// Масив акторів передається новому власнику без копіювання.
Film::Film(Film&& other)
    : Film(other.title_, other.director_, other.year_, other.durationMinutes_,
           other.totalLicenses_, other.availableLicenses_) {
    actors_ = std::move(other.actors_);
    dailyRate_ = other.dailyRate_;
}

Film& Film::operator=(Film&& other) {
    if (this != &other) {
        std::string title = other.title_;
        std::string director = other.director_;
        title_.swap(title);
        director_.swap(director);
        year_ = other.year_;
        durationMinutes_ = other.durationMinutes_;
        totalLicenses_ = other.totalLicenses_;
        availableLicenses_ = other.availableLicenses_;
        actors_ = std::move(other.actors_);
        dailyRate_ = other.dailyRate_;
    }
    return *this;
}

void Film::addActor(std::string name) {
    actors_.add(std::move(name));
}

Film::~Film() {
    lifetime::destroyed("Film", title_);
}

// ---- Статичний метод перевірки формату ----

bool Film::isValidText(const std::string& text) {
    if (text.empty() || text.size() > kMaxTextLength) {
        return false;
    }
    // Пробільні символи на краях недопустимі: пробіл, \t, \r, \n, \v, \f
    // (рядок з самих пробілів теж відхиляється, бо перший символ — пробільний).
    const std::string whitespace = " \t\r\n\v\f";
    return whitespace.find(text.front()) == std::string::npos &&
           whitespace.find(text.back()) == std::string::npos;
}

// ---- Обчислювальні методи ----

int Film::licensesInUse() const {
    return totalLicenses_ - availableLicenses_;
}

bool Film::isAvailable() const {
    return availableLicenses_ > 0;
}

// ---- Змінювальні методи ----

bool Film::setTitle(const std::string& title) {
    if (!isValidText(title)) {
        return false;
    }
    title_ = title;
    return true;
}

bool Film::setDirector(const std::string& director) {
    if (!isValidText(director)) {
        return false;
    }
    director_ = director;
    return true;
}

bool Film::setYear(int year) {
    if (year < kMinYear || year > kMaxYear) {
        return false;
    }
    year_ = year;
    return true;
}

bool Film::setDurationMinutes(int minutes) {
    if (minutes < kMinDurationMinutes || minutes > kMaxDurationMinutes) {
        return false;
    }
    durationMinutes_ = minutes;
    return true;
}

bool Film::addLicenses(int count) {
    // Порівнюємо count з «вільним місцем» до межі, а не рахуємо суму,
    // щоб при великому count не виникло переповнення int.
    if (count <= 0 || count > kMaxLicenses - totalLicenses_) {
        return false;
    }
    totalLicenses_ += count;
    availableLicenses_ += count;  // нові ліцензії одразу вільні
    return true;
}

bool Film::lendLicense() {
    if (availableLicenses_ <= 0) {
        return false;  // вільних ліцензій немає
    }
    --availableLicenses_;
    return true;
}

bool Film::returnLicense() {
    if (availableLicenses_ >= totalLicenses_) {
        return false;  // усі ліцензії вже вільні, повертати нічого
    }
    ++availableLicenses_;
    return true;
}

// ---- Приватний допоміжний метод ----

bool Film::checkInvariant() const {
    return isValidText(title_) &&                                   // п. 1
           isValidText(director_) &&                                // п. 2
           year_ >= kMinYear && year_ <= kMaxYear &&                // п. 3
           durationMinutes_ >= kMinDurationMinutes &&               // п. 4
           durationMinutes_ <= kMaxDurationMinutes &&               // п. 4
           totalLicenses_ >= 0 && totalLicenses_ <= kMaxLicenses && // п. 5
           availableLicenses_ >= 0 &&                               // п. 6
           availableLicenses_ <= totalLicenses_;                    // п. 6
}

bool Film::setDailyRate(Money rate) {
    if (rate < Money{}) return false;
    dailyRate_ = rate;
    return true;
}

namespace {
auto filmKey(const Film& film) {
    // Рік зберігаємо за значенням, рядки належать самому фільму.
    return std::tuple_cat(std::tie(film.director(), film.title()),
                          std::make_tuple(film.year()));
}
}

bool operator==(const Film& a, const Film& b) {
    return filmKey(a) == filmKey(b);
}

bool operator!=(const Film& a, const Film& b) {
    return !(a == b);
}

bool operator<(const Film& a, const Film& b) {
    return filmKey(a) < filmKey(b);
}
