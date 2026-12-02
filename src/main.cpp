#include "Money.h"
#include <iostream>

int main() {
    Money a(12, 50), b(3, 25);
    std::cout << a.hryvnias() << '.' << a.cents() << ' '
              << b.hryvnias() << '.' << b.cents() << '\n';
}
