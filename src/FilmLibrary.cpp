#include "FilmLibrary.h"

#include <istream>
#include <ostream>
#include <utility>

void FilmLibrary::add(const Film& film) {
    films_.push_back(film);
}

std::ostream& FilmLibrary::save(std::ostream& out) const {
    out << std::to_string(films_.size()) << '\n';
    for (const auto& film : films_) out << film << '\n';
    return out;
}

std::istream& FilmLibrary::load(std::istream& in) {
    long long count;
    if (!(in >> count)) return in;
    if (count < 0) {
        in.setstate(std::ios::failbit);
        return in;
    }
    std::vector<Film> restored;
    for (long long i = 0; i < count; ++i) {
        Film film;
        if (!(in >> film)) return in;
        restored.push_back(std::move(film));
    }
    films_.swap(restored);
    return in;
}
