#include "lab05/book.hpp"

#include <utility>

namespace lab05 {

int Book::alive_count_ = 0;

Book::Book() {
    ++alive_count_;
}

Book::Book(int year) : year_(year) {
    ++alive_count_;
}

Book::Book(const std::string& title, const std::string& author, int year, int pages)
    : title_(title), author_(author), year_(year), pages_(pages) {
    if (pages_ < 0) {
        pages_ = 0;
    }
    ++alive_count_;
}

Book::Book(const Book& other)
    : title_(other.title_),
      author_(other.author_),
      year_(other.year_),
      pages_(other.pages_) {
    ++alive_count_;
}

Book::Book(Book&& other) noexcept
    : title_(std::move(other.title_)),
      author_(std::move(other.author_)),
      year_(other.year_),
      pages_(other.pages_) {
    other.year_ = 0;
    other.pages_ = 0;
    ++alive_count_;
}

Book::~Book() {
    --alive_count_;
}

const std::string& Book::title() const {
    return title_;
}

const std::string& Book::author() const {
    return author_;
}

int Book::year() const {
    return year_;
}

int Book::pages() const {
    return pages_;
}

int Book::aliveCount() {
    return alive_count_;
}

bool Book::operator<(const Book& other) const {
    return year_ < other.year_;
}

bool Book::operator==(const Book& other) const {
    return year_ == other.year_;
}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    os << book.title() << ' ' << book.author() << ' ' << book.year() << ' ' << book.pages();
    return os;
}

}
