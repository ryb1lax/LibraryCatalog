#pragma once
#include "LibraryItem.h"
#include <stdexcept>
#include <utility>

// Серіал зберігає кількість епізодів; назва й рік належать базі.
class DocumentarySeries final : public LibraryItem {
public:
    DocumentarySeries(std::string title, int year, int episodes, int episodeMinutes = 45)
        : LibraryItem(std::move(title), year), episodes_(episodes), episodeMinutes_(episodeMinutes) {
        if (episodes < 1 || episodeMinutes < 1) throw std::invalid_argument("Invalid episode count");
    }
    // Сезон орендують цілком. Добова ціна залежить від кількості серій.
    long long viewingMinutes() const override { return 1LL * episodes_ * episodeMinutes_; }
    Money dailyRate() const override { return Money(2, 0) * episodes_; }
    int loanDays() const override { return 7; }
    Money dailyFine() const override { return Money(0, 50) * episodes_; }
    [[nodiscard]] DocumentarySeries* clone() const override { return new DocumentarySeries(*this); }
    void writeRecord(std::ostream& out) const override;
    int episodeCount() const { return episodes_; }
    using LibraryItem::describe;
    std::string describe() const override {
        return LibraryItem::describe() + " | episodes: " + std::to_string(episodes_);
    }
private:
    int episodes_;
    int episodeMinutes_;
};

// Анімаційна стрічка має власну техніку анімації.
class Animation final : public LibraryItem {
public:
    Animation(std::string title, int year, std::string technique, int minutes = 90)
        : LibraryItem(std::move(title), year), technique_(std::move(technique)), minutes_(minutes) {
        if (minutes < 1 || !isValidText(technique_)) throw std::invalid_argument("Invalid technique");
    }
    long long viewingMinutes() const override { return minutes_; }
    int loanDays() const override { return 2; }
    Money dailyRate() const override { return Money(8, 0); }
    Money dailyFine() const override { return Money(1, 0); }
    [[nodiscard]] Animation* clone() const override { return new Animation(*this); }
    void writeRecord(std::ostream& out) const override;
    const std::string& technique() const { return technique_; }
    using LibraryItem::describe;
    std::string describe() const override {
        return LibraryItem::describe() + " | " + technique_;
    }
private:
    std::string technique_;
    int minutes_;
};
