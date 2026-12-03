#pragma once
#include "LibraryItem.h"

// Новий тип присутній тільки в тестах. Лічильник належить тесту.
class TestMedia final : public LibraryItem {
public:
    explicit TestMedia(int& destroyed) : LibraryItem("Trailer", 2000), destroyed_(destroyed) {}
    ~TestMedia() override { ++destroyed_; }
    std::string describe() const override { return "Trailer"; }
    long long viewingMinutes() const override { return 2; }
    int loanDays() const override { return 10; }
    Money dailyRate() const override { return Money(1, 0); }
    Money dailyFine() const override { return Money(0, 25); }
    TestMedia* clone() const override { return new TestMedia(*this); }
private:
    int& destroyed_;
};
