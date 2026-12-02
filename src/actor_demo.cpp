#include "ActorList.h"
#include "film.h"

#include <iostream>
#include <vector>

namespace {
struct FilmLibrary {
    std::vector<Film> films;
};

void printActors(ActorList list) {
    for (std::size_t i = 0; i < list.size(); ++i) {
        std::cout << list.at(i) << '\n';
    }
}
}

int main() {
    ActorList cast;
    cast.add("Amy Adams");
    cast.add("Jeremy Renner");
    printActors(cast);
    std::cout << "Self-assignment: " << cast.size() << " -> ";
    const auto& same = cast;
    cast = same;
    std::cout << cast.size() << '\n';

    FilmLibrary original;
    original.films.emplace_back("Arrival");
    original.films.at(0).addActor(cast.at(0));
    auto copy = original;
    original.films.at(0).addActor(cast.at(1));
    std::cout << "Original cast: " << original.films.at(0).actors().size()
              << ", copied cast: " << copy.films.at(0).actors().size() << '\n';

    ActorList::resetCounts();
    std::vector<ActorList> lists;
    for (int i = 0; i < 8; ++i) {
        lists.emplace_back();
    }
    std::cout << "8 lists: copies=" << ActorList::copies()
              << " moves=" << ActorList::moves() << '\n';
}
