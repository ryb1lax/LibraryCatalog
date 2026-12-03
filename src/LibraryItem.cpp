#include "LibraryItem.h"
#include <atomic>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace { std::atomic<unsigned long long> nextId{0}; }

LibraryItem::LibraryItem(std::string title, int year)
    : id_(++nextId), title_(std::move(title)), year_(year) {
    if (!isValidText(title_)) throw std::invalid_argument("Invalid title");
    if (year < kMinYear || year > kMaxYear) throw std::out_of_range("Invalid year");
}

LibraryItem::LibraryItem(const LibraryItem& other)
    : LibraryItem(other.title_, other.year_) {}

LibraryItem& LibraryItem::operator=(const LibraryItem& other) {
    title_ = other.title_;
    year_ = other.year_;
    return *this;
}

bool LibraryItem::isValidText(const std::string& text) {
    constexpr auto spaces = " \t\r\n\v\f";
    return !text.empty() && text.size() <= kMaxTextLength &&
           text.find_first_not_of(spaces) == 0 &&
           text.find_last_not_of(spaces) == text.size() - 1;
}

bool LibraryItem::setTitle(const std::string& title) {
    if (!isValidText(title)) return false;
    title_ = title;
    return true;
}

bool LibraryItem::setYear(int year) {
    if (year < kMinYear || year > kMaxYear) return false;
    year_ = year;
    return true;
}

std::string LibraryItem::describe() const {
    return title_ + " (" + std::to_string(year_) + ")";
}

std::string LibraryItem::describe(int width) const {
    std::ostringstream out;
    out << std::left << std::setw(width) << title_ << " | " << year_;
    return out.str();
}

void printCard(const LibraryItem& item) {
    std::cout << '#' << item.recordId() << " | " << item.describe(20) << '\n';
}

void LibraryItem::writeRecord(std::ostream& out) const {
    out.setstate(std::ios::failbit);
}

void printItem(const LibraryItem& item, std::ostream& out) {
    out << item.describe() << " | " << item.viewingMinutes() << " min total"
        << " | days: " << item.loanDays() << " | UAH/day: " << item.dailyRate() << '\n';
}

void printItem(const LibraryItem& item) { printItem(item, std::cout); }
