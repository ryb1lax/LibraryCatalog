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

private:
    long long cents_ = 0;
};
