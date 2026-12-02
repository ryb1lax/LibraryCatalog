#pragma once

#include <iostream>
#include <string>

// Обидва класи ведуть один журнал і рахують усі живі об’єкти.
namespace lifetime {
inline int live = 0;

inline void created(const char* type, const std::string& name) {
    std::clog << "ctor " << type << ' ' << name << " live=" << ++live << '\n';
}

inline void destroyed(const char* type, const std::string& name) {
    std::clog << "dtor " << type << ' ' << name << " live=" << --live << '\n';
}
}
