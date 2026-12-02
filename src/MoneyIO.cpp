#include "Money.h"
#include <charconv>
#include <istream>
#include <ostream>
#include <string>

// Формуємо десятковий запис окремо від налаштувань потоку.
std::ostream& operator<<(std::ostream& out, const Money& value) {
    std::string digits = std::to_string(value.totalCents());
    const bool negative = digits.front() == '-';
    if (negative) digits.erase(0, 1);
    if (digits.size() < 3) digits.insert(0, 3 - digits.size(), '0');
    digits.insert(digits.size() - 2, ".");
    if (negative) digits.insert(0, "-");
    return out << digits;
}

std::istream& operator>>(std::istream& in, Money& value) {
    std::string token;
    if (!(in >> token)) return in;
    const auto dot = token.find('.');
    const auto start = token.front() == '-' ? 1u : 0u;
    // Потрібні ціла частина й рівно дві цифри після крапки.
    if (dot == std::string::npos || dot <= start || token.size() - dot != 3
        || token.find_first_not_of("0123456789", dot + 1) != std::string::npos) {
        in.setstate(std::ios::failbit);
        return in;
    }
    token.erase(dot, 1);
    long long cents{};
    const char* end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, cents);
    if (result.ec != std::errc{} || result.ptr != end) {
        in.setstate(std::ios::failbit);
    } else {
        value = Money::fromCents(cents);
    }
    return in;
}
