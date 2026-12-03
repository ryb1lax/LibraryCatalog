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
        item->writeRecord(out);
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
            if (kind == "series" || kind == "season") {
                int episodes;
                if (!(in >> episodes)) return in;
                int minutes = 45;
                if (kind == "season" && !(in >> minutes)) return in;
                restored.add(std::make_unique<DocumentarySeries>(title, year, episodes, minutes));
            } else if (kind == "animation" || kind == "animated") {
                std::string technique;
                if (!(in >> std::quoted(technique))) return in;
                int minutes = 90;
                if (kind == "animated" && !(in >> minutes)) return in;
                restored.add(std::make_unique<Animation>(title, year, technique, minutes));
            } else { in.setstate(std::ios::failbit); return in; }
        } catch (const std::logic_error&) {
            in.setstate(std::ios::failbit);
            return in;
        }
    }
    items_.swap(restored.items_);
    return in;
}

void FilmLibrary::printCatalog(std::ostream& out) const {
    for (const auto& item : items_) printItem(*item, out);
}

Money FilmLibrary::totalDailyRate() const {
    Money sum;
    for (const auto& item : items_) sum += item->dailyRate();
    return sum;
}

Money FilmLibrary::totalDailyFine() const {
    Money sum;
    for (const auto& item : items_) sum += item->dailyFine();
    return sum;
}

const LibraryItem* FilmLibrary::longestLoan() const {
    const LibraryItem* best = nullptr;
    for (const auto& item : items_)
        if (!best || item->loanDays() > best->loanDays()) best = item.get();
    return best;
}

std::vector<std::string> FilmLibrary::filter(
        const std::function<bool(const LibraryItem&)>& predicate) const {
    std::vector<std::string> selected;
    for (const auto& item : items_)
        if (predicate(*item)) selected.push_back(item->describe());
    return selected;
}
