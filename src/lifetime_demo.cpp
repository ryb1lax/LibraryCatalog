#include "film.h"
#include "viewer.h"

#include <iostream>
#include <memory>
#include <vector>

namespace {
Film globalFilm{"Global"};

void visitDesk() {
    static Viewer subscriber{"Olena", 30};
    std::clog << "desk: " << subscriber.name() << '\n';
}
}

int main() {
    std::clog << "begin main\n";
    Film local{"Local"};
    {
        Film inner{"Inner"};
    }
    visitDesk();
    visitDesk();
    auto restored = std::make_unique<Film>("Restored");
    auto owned = std::make_unique<Film>("Owned");
    std::vector<Film> catalog;
    catalog.reserve(1);
    catalog.emplace_back("InVector");
    std::clog << "end main\n";
}
