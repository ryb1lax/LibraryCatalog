#pragma once
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

// Власник суцільного сховища: сконструйовані лише перші size_ елементів.
template<class T>
class Catalog {
    static_assert(std::is_copy_constructible_v<T> || std::is_move_constructible_v<T>,
                  "Catalog<T> requires a copy-constructible or move-constructible T");
    using Alloc = std::allocator<T>;
    using Traits = std::allocator_traits<Alloc>;
public:
    using value_type = T;
    using iterator = T*;
    using const_iterator = const T*;

    Catalog() = default;

    ~Catalog() {
        std::destroy_n(data_, size_);
        if (data_) alloc_.deallocate(data_, capacity_);
    }

    Catalog(const Catalog& other) : Catalog(other.capacity_) {
        static_assert(std::is_copy_constructible_v<T>, "Copying Catalog requires copyable T");
        for (const T& value : other) append(value);
    }

    Catalog& operator=(const Catalog& other) {
        if (this != &other) {
            Catalog copy(other);
            swap(copy);
        }
        return *this;
    }

    Catalog(Catalog&& other) noexcept { swap(other); }

    Catalog& operator=(Catalog&& other) noexcept {
        if (this != &other) {
            Catalog incoming(std::move(other));
            swap(incoming);
        }
        return *this;
    }

    // Параметр за значенням захищає add(at(i)) під час зміни адреси масиву.
    void add(T value) {
        if (size_ < capacity_) {
            append(std::move_if_noexcept(value));
            return;
        }
        const auto limit = Traits::max_size(alloc_);
        if (capacity_ == limit) throw std::length_error("Catalog capacity exceeded");
        const auto next = capacity_ == 0 ? std::size_t{4} :
                          (capacity_ > limit / 2 ? limit : capacity_ * 2);
        Catalog grown(next);
        for (T& element : *this) grown.append(std::move_if_noexcept(element));
        grown.append(std::move_if_noexcept(value));
        swap(grown);
    }

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    T& at(std::size_t i) {
        if (i >= size_) throw std::out_of_range("Catalog index");
        return data_[i];
    }
    const T& at(std::size_t i) const {
        if (i >= size_) throw std::out_of_range("Catalog index");
        return data_[i];
    }

    iterator begin() noexcept { return data_; }
    const_iterator begin() const noexcept { return data_; }
    iterator end() noexcept { return size_ ? data_ + size_ : data_; }
    const_iterator end() const noexcept { return size_ ? data_ + size_ : data_; }

private:
    // Виділення пам’яті не вимагає конструктора T за замовчуванням.
    explicit Catalog(std::size_t capacity)
        : data_(capacity ? alloc_.allocate(capacity) : nullptr), capacity_(capacity) {}

    template<class U>
    void append(U&& value) {
        Traits::construct(alloc_, data_ + size_, std::forward<U>(value));
        ++size_;
    }

    void swap(Catalog& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    Alloc alloc_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
