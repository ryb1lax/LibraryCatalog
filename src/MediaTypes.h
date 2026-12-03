#pragma once
#include "LibraryItem.h"
#include <stdexcept>
#include <utility>

// Серіал зберігає кількість епізодів; назва й рік належать базі.
class DocumentarySeries final : public LibraryItem {
public:
    DocumentarySeries(std::string title, int year, int episodes)
        : LibraryItem(std::move(title), year), episodes_(episodes) {
        if (episodes < 1) throw std::invalid_argument("Invalid episode count");
    }
    int episodeCount() const { return episodes_; }
    using LibraryItem::describe;
    std::string describe() const override {
        return LibraryItem::describe() + " | episodes: " + std::to_string(episodes_);
    }
private:
    int episodes_;
};

// Анімаційна стрічка має власну техніку анімації.
class Animation final : public LibraryItem {
public:
    Animation(std::string title, int year, std::string technique)
        : LibraryItem(std::move(title), year), technique_(std::move(technique)) {
        if (!isValidText(technique_)) throw std::invalid_argument("Invalid technique");
    }
    const std::string& technique() const { return technique_; }
    using LibraryItem::describe;
    std::string describe() const override {
        return LibraryItem::describe() + " | " + technique_;
    }
private:
    std::string technique_;
};
