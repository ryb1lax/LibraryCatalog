#pragma once

#include <iosfwd>

// Сума зберігається в копійках, тому арифметика є точною.
class Money {
public:
    Money() = default;
    Money(int hryvnias, int cents);
    static Money fromCents(long long value);
    long long totalCents() const { return cents_; }
    long long hryvnias() const { return cents_ / 100; }
    int cents() const { return static_cast<int>(cents_ % 100); }

    Money& operator+=(const Money& rhs);
    Money& operator-=(const Money& rhs);
    Money& operator*=(int factor);
    Money operator-() const;

private:
    long long cents_ = 0;
};

// Бінарні оператори приймають обидва операнди явно.
Money operator+(Money lhs, const Money& rhs);
Money operator-(Money lhs, const Money& rhs);
Money operator*(Money value, int factor);
Money operator*(int factor, Money value);
bool operator==(const Money& a, const Money& b);
bool operator!=(const Money& a, const Money& b);
bool operator<(const Money& a, const Money& b);
bool operator>(const Money& a, const Money& b);
bool operator<=(const Money& a, const Money& b);
bool operator>=(const Money& a, const Money& b);
std::ostream& operator<<(std::ostream& out, const Money& value);
std::istream& operator>>(std::istream& in, Money& value);
