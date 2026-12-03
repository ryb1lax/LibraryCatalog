#include <iostream>
#include <string>

// Звичайний запуск використовує одну віртуальну базу.
// -DORDINARY показує дві бази; -DCHECK_AMBIGUITY перевіряє доступ.
#ifdef ORDINARY
#define SHARE_BASE
#else
#define SHARE_BASE virtual
#endif

struct Production {
    std::string title = "City Lights";
    Production() { std::cout << "Production ctor\n"; }
};
struct Streamable : SHARE_BASE Production {
    Streamable() { std::cout << "Streamable ctor\n"; }
};
struct Screenable : SHARE_BASE Production {
    Screenable() { std::cout << "Screenable ctor\n"; }
};
struct FestivalFilm : Streamable, Screenable {
    FestivalFilm() { std::cout << "FestivalFilm ctor\n"; }
};
int main() {
    FestivalFilm film;
    std::cout << "sizeof = " << sizeof film << '\n';
#if !defined(ORDINARY) || defined(CHECK_AMBIGUITY)
    Production* base = &film;
    std::cout << film.title << " | " << base->title << '\n';
#endif
}
