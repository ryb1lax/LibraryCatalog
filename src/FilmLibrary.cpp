#include "FilmLibrary.h"
#include "MediaTypes.h"
#include <iomanip>
#include <istream>
#include <ostream>
#include <utility>

void FilmLibrary::add(std::unique_ptr<LibraryItem> item) {
    if (!item) throw std::invalid_argument("Empty media item");
    items_.push_back(std::move(item));
}

void FilmLibrary::add(const Film& film) {
    add(std::make_unique<Film>(film));
}

std::vector<const LibraryItem*> FilmLibrary::byYear(int year) const {
    std::vector<const LibraryItem*> found;
    for (const auto& item : items_)
        if (item->year() == year) found.push_back(item.get());
    return found;
}

std::vector<Film> FilmLibrary::films() const {
    std::vector<Film> result;
    for (const auto& item : items_)
        if (auto film = dynamic_cast<const Film*>(item.get())) result.push_back(*film);
    return result;
}

std::ostream& FilmLibrary::save(std::ostream& out) const {
    out << std::to_string(size()) << '\n';
    for (const auto& item : items_) {
        if (auto f = dynamic_cast<const Film*>(item.get())) out << *f;
        else if (auto s = dynamic_cast<const DocumentarySeries*>(item.get()))
            out << "series " << std::quoted(s->title()) << ' ' << std::to_string(s->year())
                << ' ' << std::to_string(s->episodeCount());
        else if (auto a = dynamic_cast<const Animation*>(item.get()))
            out << "animation " << std::quoted(a->title()) << ' ' << std::to_string(a->year())
                << ' ' << std::quoted(a->technique());
        else { out.setstate(std::ios::failbit); break; }
        out << '\n';
    }
    return out;
}

std::istream& FilmLibrary::load(std::istream& in) {
    long long count;
    if (!(in >> count)) return in;
    if (count < 0) { in.setstate(std::ios::failbit); return in; }
    FilmLibrary restored;
    for (long long i = 0; i < count; ++i) {
        in >> std::ws;
        if (in.peek() == '"') { // Формат художнього фільму з ЛР5.
            auto film = std::make_unique<Film>();
            if (!(in >> *film)) return in;
            restored.add(std::move(film));
            continue;
        }
        std::string kind, title;
        int year;
        if (!(in >> kind >> std::quoted(title) >> year)) return in;
        try {
            if (kind == "series") {
                int episodes;
                if (!(in >> episodes)) return in;
                restored.add(std::make_unique<DocumentarySeries>(title, year, episodes));
            } else if (kind == "animation") {
                std::string technique;
                if (!(in >> std::quoted(technique))) return in;
                restored.add(std::make_unique<Animation>(title, year, technique));
            } else { in.setstate(std::ios::failbit); return in; }
        } catch (const std::logic_error&) {
            in.setstate(std::ios::failbit);
            return in;
        }
    }
    items_.swap(restored.items_);
    return in;
}
