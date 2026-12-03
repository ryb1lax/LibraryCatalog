#include "FilmLibrary.h"
#include "Loan.h"
#include "MediaTypes.h"
#include <iostream>

int main() {
    FilmLibrary catalog;
    catalog.add(std::make_unique<Film>("Arrival", "Denis Villeneuve", 2016, 116, 3, 2));
    catalog.add(std::make_unique<DocumentarySeries>("Planet Earth II", 2016, 6));
    catalog.add(std::make_unique<Animation>("Coraline", 2009, "stop-motion"));
    for (std::size_t i = 0; i < catalog.size(); ++i) {
        printCard(catalog.at(i));
        std::cout << catalog.at(i).describe() << '\n';
    }
    std::cout << "2016: " << catalog.byYear(2016).size() << '\n';
    Loan loan(12, catalog.at(1), "2026-12-02", "2026-12-09");
    std::cout << "Loan: " << loan.item().title() << " | " << loan.issued()
              << " -> " << loan.due() << '\n';
}
