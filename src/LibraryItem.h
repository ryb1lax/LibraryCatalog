#pragma once
#include <iosfwd>
#include <string>

// Спільні дані будь-якого запису медіатеки.
class LibraryItem {
public:
    virtual ~LibraryItem() = default;
    unsigned long long recordId() const { return id_; }
    const std::string& title() const { return title_; }
    int year() const { return year_; }
    static constexpr int kMinYear = 1888, kMaxYear = 2026;
    static constexpr std::size_t kMaxTextLength = 200;
    static bool isValidText(const std::string& text);
    bool setTitle(const std::string& title);
    bool setYear(int year);
    virtual std::string describe() const;
    std::string describe(int width) const;

protected:
    LibraryItem(std::string title, int year);
    LibraryItem(const LibraryItem& other);
    LibraryItem& operator=(const LibraryItem& other);

private:
    const unsigned long long id_;
    std::string title_;
    int year_;
};

void printCard(const LibraryItem& item);
