#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class ActorListV2 {
public:
    void add(std::string name) { items_.push_back(std::move(name)); }
    std::string& at(std::size_t i) { return items_.at(i); }
    const std::string& at(std::size_t i) const { return items_.at(i); }
    std::size_t size() const { return items_.size(); }

private:
    std::vector<std::string> items_;
};
