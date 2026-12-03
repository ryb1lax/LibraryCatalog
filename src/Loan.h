#pragma once
#include "LibraryItem.h"
#include <stdexcept>
#include <string>
#include <utility>

// Видача спостерігає за записом. Запис у каталозі має жити довше за видачу.
class Loan {
public:
    Loan(unsigned viewerId, const LibraryItem& item, std::string issued, std::string due)
        : viewerId_(viewerId), item_(item), issued_(std::move(issued)), due_(std::move(due)) {
        if (viewerId == 0 || issued_.empty() || due_.empty())
            throw std::invalid_argument("Incomplete loan");
    }
    unsigned viewerId() const { return viewerId_; }
    const LibraryItem& item() const { return item_; }
    const std::string& issued() const { return issued_; }
    const std::string& due() const { return due_; }
private:
    unsigned viewerId_;
    const LibraryItem& item_;
    std::string issued_, due_;
};
