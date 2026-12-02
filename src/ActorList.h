#pragma once

#include <cstddef>
#include <string>

// ActorList одноосібно володіє масивом; size_ <= capacity_.
// За нульової місткості items_ дорівнює nullptr.
class ActorList {
public:
    ActorList() = default;
    explicit ActorList(std::size_t capacity);

    // Звільняє власний масив.
    ~ActorList();
    // Створює окремий масив із такими самими іменами.
    ActorList(const ActorList& other);
    // Спочатку готує копію, потім обмінює ресурси.
    ActorList& operator=(const ActorList& other);
    // Забирає масив і залишає джерело порожнім.
    ActorList(ActorList&& other) noexcept;
    // Замінює старий ресурс масивом джерела.
    ActorList& operator=(ActorList&& other) noexcept;

    void add(std::string name);
    std::string& at(std::size_t index);
    const std::string& at(std::size_t index) const;
    std::size_t size() const { return size_; }

    static std::size_t copies() { return copies_; }
    static std::size_t moves() { return moves_; }
    static void resetCounts();
    friend void swap(ActorList& a, ActorList& b) noexcept;

private:
    std::string* items_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    inline static std::size_t copies_ = 0;
    inline static std::size_t moves_ = 0;
};
