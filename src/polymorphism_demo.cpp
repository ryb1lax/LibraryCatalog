#include "FilmLibrary.h"
#include "MediaTypes.h"
#include <iostream>

int main() {
    Film film("Arrival", "Denis Villeneuve", 2016, 116, 3, 2);
    film.setDailyRate(Money(12, 50));
    DocumentarySeries season("Planet Earth II", 2016, 6, 50);
    std::cout << film.describe() << '\n' << season.describe() << '\n';
    printItem(film);
    printItem(season);

    FilmLibrary catalog;
    catalog.add(std::unique_ptr<LibraryItem>(film.clone()));
    catalog.add(std::unique_ptr<LibraryItem>(season.clone()));
    catalog.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion", 100));
    std::cout << "Catalog\n";
    catalog.printCatalog(std::cout);
    std::cout << "Rent per day: " << catalog.totalDailyRate()
              << "\nFine per day: " << catalog.totalDailyFine()
              << "\nLongest loan: " << catalog.longestLoan()->title() << '\n';
    for (const auto& description : catalog.filter([](const LibraryItem& item) {
        return item.viewingMinutes() >= 120;
    })) std::cout << "At least 120 min: " << description << '\n';
    catalog.clear();
    std::cout << "Items after clear: " << catalog.size() << '\n';
}
