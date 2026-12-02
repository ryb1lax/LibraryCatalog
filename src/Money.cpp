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

#include <limits>

namespace {
constexpr auto low = std::numeric_limits<long long>::min();
constexpr auto high = std::numeric_limits<long long>::max();

void overflow() { throw std::overflow_error("Money overflow"); }
}

Money& Money::operator+=(const Money& rhs) {
    const auto n = rhs.cents_;
    if ((n > 0 && cents_ > high - n) || (n < 0 && cents_ < low - n)) overflow();
    cents_ += n;
    return *this;
}

Money& Money::operator-=(const Money& rhs) {
    const auto n = rhs.cents_;
    if ((n > 0 && cents_ < low + n) || (n < 0 && cents_ > high + n)) overflow();
    cents_ -= n;
    return *this;
}

Money& Money::operator*=(int factor) {
    if (factor > 0 && (cents_ > high / factor || cents_ < low / factor)) overflow();
    if (factor == -1 && cents_ == low) overflow();
    if (factor < -1 && (cents_ < high / factor || cents_ > low / factor)) overflow();
    cents_ *= factor;
    return *this;
}

Money Money::operator-() const {
    return *this * -1;
}

Money operator+(Money lhs, const Money& rhs) {
    lhs += rhs;
    return lhs;
}

Money operator-(Money lhs, const Money& rhs) {
    lhs -= rhs;
    return lhs;
}

Money operator*(Money value, int factor) {
    value *= factor;
    return value;
}

Money operator*(int factor, Money value) {
    value *= factor;
    return value;
}

bool operator==(const Money& a, const Money& b) {
    return a.totalCents() == b.totalCents();
}

bool operator<(const Money& a, const Money& b) {
    return a.totalCents() < b.totalCents();
}

bool operator!=(const Money& a, const Money& b) {
    return !(a == b);
}

bool operator>(const Money& a, const Money& b) {
    return b < a;
}

bool operator<=(const Money& a, const Money& b) {
    return !(b < a);
}

bool operator>=(const Money& a, const Money& b) {
    return !(a < b);
}
