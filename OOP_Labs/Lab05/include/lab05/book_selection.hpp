#pragma once

#include <cstddef>
#include <memory>
#include <ostream>

#include "lab05/book.hpp"

namespace lab05 {

class BookSelection final {
private:
    std::unique_ptr<std::weak_ptr<const Book>[]> data_;
    std::size_t size_{0};
    std::size_t capacity_{0};

    void grow();

public:
    BookSelection() = default;
    ~BookSelection() = default;

    BookSelection(const BookSelection& other);
    BookSelection(BookSelection&& other) noexcept;
    BookSelection& operator=(BookSelection other) noexcept;

    void swap(BookSelection& other) noexcept;

    void pushBack(std::weak_ptr<const Book> item);
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
    std::weak_ptr<const Book> at(std::size_t index) const;
    void print(std::ostream& os) const;
};

}
