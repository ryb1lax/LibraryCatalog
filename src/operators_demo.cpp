#include "FilmLibrary.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

int main() {
    const Money a(12, 50), b(3, 25);
    std::cout << "a = " << a << ", b = " << b << '\n'
              << "a+b = " << a+b << ", a-b = " << a-b << ", a*3 = " << a*3
              << ", 3*a = " << 3*a << ", -a = " << -a << '\n';

    Film arrival("Arrival", "Denis Villeneuve", 2016, 116, 3, 2);
    arrival.setDailyRate(a);
    arrival.addActor("Amy Adams");
    std::vector<Film> films{arrival, Film("Inception", "Christopher Nolan", 2010, 148, 1, 1),
        Film("Dune", "Denis Villeneuve", 2021, 155, 2, 2),
        Film("Spirited Away", "Hayao Miyazaki", 2001, 125, 1, 0), arrival};
    std::sort(films.begin(), films.end());
    FilmLibrary catalog;
    for (const auto& film : films) {
        catalog.add(film);
        std::cout << film << " — " << film.dailyRate() << '\n';
    }
    const std::set<Film> unique(films.begin(), films.end());
    std::cout << "Вектор: " << films.size() << ", множина: " << unique.size() << '\n';

    Film parsed;
    std::istringstream good("\"Arrival\" \"Denis Villeneuve\" 2016 116 3 2 12.50 0");
    if (!(good >> parsed)) return 1;
    std::istringstream bad("\"Other\" \"Director\" year 116 3 2 12.50 0");
    if (!(bad >> parsed)) std::cout << "Помилка формату. Збережено: " << parsed.title() << '\n';

    std::ofstream out("catalog.txt");
    if (!catalog.save(out)) return 1;
    out.close();
    if (!out) return 1;
    std::cout << "Записано у catalog.txt: " << catalog.films().size() << '\n';
    std::ifstream in("catalog.txt");
    FilmLibrary restored;
    if (!restored.load(in)) return 1;
    std::cout << "Прочитано з catalog.txt: " << restored.films().size() << '\n';
    const auto restoredFilms = restored.films();
    if (!std::equal(films.begin(), films.end(),
                    restoredFilms.begin(), restoredFilms.end())) return 1;
    std::cout << "Каталог відновлено без втрат\n";
}
