#pragma once
#include "film.h"
#include <vector>

class FilmLibrary {
public:
    void add(const Film& film);
    const std::vector<Film>& films() const { return films_; }
    std::ostream& save(std::ostream& out) const;
    std::istream& load(std::istream& in);

private:
    std::vector<Film> films_;
};
