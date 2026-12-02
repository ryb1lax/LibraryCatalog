#pragma once

#include <string>

// Ім’я має коректний текстовий формат, строк абонемента — від 0 до 366 днів.
class Viewer {
public:
    Viewer();
    explicit Viewer(std::string name);
    Viewer(std::string name, int days);
    Viewer(const Viewer& other);
    Viewer& operator=(const Viewer&) = default;
    ~Viewer();

    const std::string& name() const { return name_; }
    int subscriptionDays() const { return days_; }
    bool hasSubscription() const { return days_ > 0; }

private:
    std::string name_;
    int days_ = 0;
};
