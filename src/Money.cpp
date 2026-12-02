#include "Money.h"
#include <stdexcept>

Money::Money(int hryvnias, int cents) {
    if (cents < -99 || cents > 99 || (hryvnias < 0 && cents > 0)
        || (hryvnias > 0 && cents < 0)) {
        throw std::invalid_argument("Invalid currency components");
    }
    cents_ = 100LL * hryvnias + cents;
}

Money Money::fromCents(long long value) {
    Money result;
    result.cents_ = value;
    return result;
}
