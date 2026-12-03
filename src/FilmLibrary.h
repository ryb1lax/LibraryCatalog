#pragma once
#include "film.h"
#include <memory>
#include <functional>
#include <vector>

class FilmLibrary {
public:
    void printCatalog(std::ostream& out) const;
    Money totalDailyRate() const;
    Money totalDailyFine() const;
    const LibraryItem* longestLoan() const;
    std::vector<std::string> filter(const std::function<bool(const LibraryItem&)>& predicate) const;
    void clear() { items_.clear(); }
    void add(std::unique_ptr<LibraryItem> item);
    void add(const Film& film);
    std::size_t size() const { return items_.size(); }
    const LibraryItem& at(std::size_t i) const { return *items_.at(i); }
    std::vector<const LibraryItem*> byYear(int year) const;
    // Сумісність із ЛР5: незалежна вибірка художніх фільмів.
    std::vector<Film> films() const;
    std::ostream& save(std::ostream& out) const;
    std::istream& load(std::istream& in);
private:
    std::vector<std::unique_ptr<LibraryItem>> items_;
};
