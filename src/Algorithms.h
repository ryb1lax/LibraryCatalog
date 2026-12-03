#pragma once
#include "Catalog.h"
#include <algorithm>
#include <iterator>
#include <ostream>
#include <type_traits>
#include <utility>

// Повертає ітератор на перший збіг або end().
template<class C, class Predicate>
auto findIf(C& values, Predicate pred) {
    return std::find_if(std::begin(values), std::end(values), pred);
}

template<class C, class Predicate>
std::size_t countIf(const C& values, Predicate pred) {
    return std::count_if(std::begin(values), std::end(values), pred);
}

template<class T>
void printValue(std::ostream& out, const T& value) { out << value; }

// Повна спеціалізація для логічної відповіді українською.
template<>
inline void printValue<bool>(std::ostream& out, const bool& value) {
    out << (value ? "так" : "ні");
}

template<class C>
void printAll(const C& values, std::ostream& out) {
    if constexpr (std::is_arithmetic_v<typename C::value_type>) {
        bool first = true;
        for (const auto& value : values) {
            if (!first) out << ", ";
            printValue(out, value);
            first = false;
        }
        out << '\n';
    } else {
        for (const auto& value : values) {
            printValue(out, value);
            out << '\n';
        }
    }
}

template<class C, class Function>
auto transformTo(const C& values, Function map) {
    using Result = std::decay_t<decltype(map(*std::begin(values)))>;
    Catalog<Result> result;
    for (const auto& value : values) result.add(map(value));
    return result;
}

template<class C, class A, class Function>
A reduce(const C& values, A initial, Function combine) {
    for (const auto& value : values) initial = combine(std::move(initial), value);
    return initial;
}
