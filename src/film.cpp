#include "film.h"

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
