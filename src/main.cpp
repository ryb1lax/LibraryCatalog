#include "Algorithms.h"
#include "Loan.h"
#include "film.h"
#include <iostream>
#include <string>

int main() {
    Catalog<int> numbers;
    numbers.add(5);
    numbers.add(1);
    Catalog<std::string> genres;
    genres.add("Drama");
    genres.add("Sci-Fi");
    Catalog<Film> films;
    Film arrival("Arrival", "Denis Villeneuve", 2016, 116, 3, 2);
    Film dune("Dune", "Denis Villeneuve", 2021, 155, 2, 2);
    films.add(arrival);
    films.add(dune);
    Catalog<Loan> rentals;
    rentals.add(Loan(12, arrival, "2026-12-03", "2026-12-06"));
    rentals.add(Loan(19, dune, "2026-12-03", "2026-12-06"));
    std::cout << "Sizes (int, string, Film): " << numbers.size() << ' '
              << genres.size() << ' ' << films.size() << "\nRentals: " << rentals.size() << '\n';

    Catalog<int> growth;
    std::cout << "Capacity:";
    for (int i = 1; i <= 9; ++i) {
        growth.add(i);
        std::cout << ' ' << growth.capacity();
    }
    std::cout << '\n';
    numbers.add(4);
    std::sort(numbers.begin(), numbers.end());
    printAll(numbers, std::cout);
    auto even = [](int n){ return n % 2 == 0; };
    std::cout << "First even: " << *findIf(numbers, even)
              << "; count: " << countIf(numbers, even)
              << "; sum: " << reduce(numbers, 0, [](int sum, int n){ return sum+n; }) << '\n';
    printAll(transformTo(numbers, [](int n){ return n*n; }), std::cout);

    printAll(films, std::cout);
    auto longFilm = [](const Film& film){ return film.durationMinutes() >= 120; };
    std::cout << "First long film: " << findIf(films, longFilm)->title()
              << "; count: " << countIf(films, longFilm)
              << "; minutes: " << reduce(films, 0, [](int sum, const Film& f){
                    return sum + f.durationMinutes(); }) << '\n';
    printAll(transformTo(films, [](const Film& f){ return f.title(); }), std::cout);

    auto shortName = [](const std::string& s){ return s.size() < 6; };
    printAll(genres, std::cout);
    std::cout << "First short genre: " << *findIf(genres, shortName)
              << "; count: " << countIf(genres, shortName)
              << "; letters: " << reduce(genres, std::size_t{}, [](auto sum, const auto& s){
                    return sum + s.size(); }) << '\n';
    printAll(transformTo(genres, [](const auto& s){ return s.size(); }), std::cout);
    printAll(transformTo(rentals, [](const Loan& r){ return r.item().title(); }), std::cout);
    Catalog<bool> available;
    available.add(true);
    available.add(false);
    printAll(available, std::cout);
}
