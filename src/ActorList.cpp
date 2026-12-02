#include "ActorList.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

ActorList::ActorList(std::size_t capacity)
    : items_(capacity ? new std::string[capacity] : nullptr),
      capacity_(capacity) {}

ActorList::~ActorList() {
    delete[] items_;
}

ActorList::ActorList(const ActorList& other) : ActorList(other.capacity_) {
    // За винятку під час копіювання деструктор звільнить масив:
    // делегований конструктор уже завершився.
    if (other.size_ > 0) {
        std::copy_n(other.items_, other.size_, items_);
    }
    size_ = other.size_;
    ++copies_;
}

void swap(ActorList& a, ActorList& b) noexcept {
    using std::swap;
    swap(a.items_, b.items_);
    swap(a.size_, b.size_);
    swap(a.capacity_, b.capacity_);
}

ActorList& ActorList::operator=(const ActorList& other) {
    ActorList copy(other);
    swap(*this, copy);
    return *this;
}

ActorList::ActorList(ActorList&& other) noexcept {
    swap(*this, other);
    ++moves_;
}

ActorList& ActorList::operator=(ActorList&& other) noexcept {
    if (this != &other) {
        ActorList incoming(std::move(other));
        swap(*this, incoming);
    }
    return *this;
}

void ActorList::add(std::string name) {
    if (size_ == capacity_) {
        const auto maxCount = std::numeric_limits<std::size_t>::max()
                              / sizeof(std::string);
        if (capacity_ >= maxCount) {
            throw std::length_error("ActorList capacity exceeded");
        }
        const auto next = capacity_ == 0 ? 1 :
            (capacity_ > maxCount / 2 ? maxCount : capacity_ * 2);
        ActorList expanded(next);
        for (std::size_t i = 0; i < size_; ++i) {
            expanded.items_[i] = std::move(items_[i]);
        }
        expanded.size_ = size_;
        swap(*this, expanded);
    }
    items_[size_] = std::move(name);
    ++size_;
}

const std::string& ActorList::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("ActorList index out of range");
    }
    return items_[index];
}

std::string& ActorList::at(std::size_t index) {
    return const_cast<std::string&>(std::as_const(*this).at(index));
}

void ActorList::resetCounts() {
    copies_ = 0;
    moves_ = 0;
}
