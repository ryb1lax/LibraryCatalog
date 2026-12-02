#include "viewer.h"
#include "film.h"
#include "lifetime.h"

#include <stdexcept>
#include <utility>

Viewer::Viewer() : Viewer("Guest") {}

Viewer::Viewer(std::string name) : Viewer(std::move(name), 0) {}

Viewer::Viewer(std::string name, int days)
    : name_(std::move(name)), days_(days) {
    if (!Film::isValidText(name_)) {
        throw std::invalid_argument("Invalid viewer name");
    }
    if (days_ < 0 || days_ > 366) {
        throw std::out_of_range("Invalid subscription duration");
    }
    lifetime::created("Viewer", name_);
}

Viewer::Viewer(const Viewer& other) : Viewer(other.name_, other.days_) {}

Viewer::~Viewer() {
    lifetime::destroyed("Viewer", name_);
}
