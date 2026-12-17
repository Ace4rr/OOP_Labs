#pragma once

#include <ostream>
#include <string>

namespace lab05 {

class Book final {
private:
    std::string title_;
    std::string author_;
    int year_{0};
    int pages_{0};
    static int alive_count_;

public:
    Book();
    explicit Book(int year);
    Book(const std::string& title, const std::string& author, int year, int pages);
    Book(const Book& other);
    Book(Book&& other) noexcept;
    Book& operator=(const Book& other) = default;
    Book& operator=(Book&& other) noexcept = default;
    ~Book();

    const std::string& title() const;
    const std::string& author() const;
    int year() const;
    int pages() const;

    static int aliveCount();

    bool operator<(const Book& other) const;
    bool operator==(const Book& other) const;
};

std::ostream& operator<<(std::ostream& os, const Book& book);

}
