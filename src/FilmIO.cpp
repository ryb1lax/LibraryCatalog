#include "film.h"

#include <iomanip>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>

// Числа форматуємо десятковими незалежно від прапорців потоку.
std::ostream& operator<<(std::ostream& out, const Film& film) {
    out << std::quoted(film.title()) << ' ' << std::quoted(film.director())
        << ' ' << std::to_string(film.year())
        << ' ' << std::to_string(film.durationMinutes())
        << ' ' << std::to_string(film.totalLicenses())
        << ' ' << std::to_string(film.availableLicenses())
        << ' ' << film.dailyRate() << ' ' << std::to_string(film.actors().size());
    for (std::size_t i = 0; i < film.actors().size(); ++i) {
        out << ' ' << std::quoted(film.actors().at(i));
    }
    return out;
}

std::istream& operator>>(std::istream& in, Film& film) {
    std::string title, director;
    int year, minutes, total, available;
    long long actorCount;
    Money rate;
    if (!(in >> std::quoted(title) >> std::quoted(director) >> year >> minutes
             >> total >> available >> rate >> actorCount)) return in;
    if (actorCount < 0 || rate < Money{}) {
        in.setstate(std::ios::failbit);
        return in;
    }

    // Оригінал оновлюємо тільки після всіх перевірок та читання акторів.
    try {
        Film candidate(title, director, year, minutes, total, available);
        candidate.setDailyRate(rate);
        for (long long i = 0; i < actorCount; ++i) {
            std::string actor;
            if (!(in >> std::quoted(actor))) return in;
            candidate.addActor(std::move(actor));
        }
        film = std::move(candidate);
    } catch (const std::invalid_argument&) {
        in.setstate(std::ios::failbit);
    } catch (const std::out_of_range&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}

void Film::writeRecord(std::ostream& out) const { out << *this; }
