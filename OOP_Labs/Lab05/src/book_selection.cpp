#include "lab05/book_selection.hpp"

#include <utility>

namespace lab05 {

BookSelection::BookSelection(const BookSelection& other)
    : data_(nullptr), size_(0), capacity_(0) {
    if (other.size_ == 0) {
        return;
    }

    data_ = std::make_unique<std::weak_ptr<const Book>[]>(other.size_);
    capacity_ = other.size_;
    size_ = other.size_;

    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

BookSelection::BookSelection(BookSelection&& other) noexcept
    : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

void BookSelection::swap(BookSelection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

BookSelection& BookSelection::operator=(BookSelection other) noexcept {
    swap(other);
    return *this;
}

void BookSelection::grow() {
    std::size_t new_capacity = 0;
    if (capacity_ == 0) {
        new_capacity = 4;
    } else {
        new_capacity = capacity_ * 2;
    }

    std::unique_ptr<std::weak_ptr<const Book>[]> new_data =
        std::make_unique<std::weak_ptr<const Book>[]>(new_capacity);

    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    data_ = std::move(new_data);
    capacity_ = new_capacity;
}

void BookSelection::pushBack(std::weak_ptr<const Book> item) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = std::move(item);
    ++size_;
}

std::size_t BookSelection::size() const {
    return size_;
}

std::size_t BookSelection::capacity() const {
    return capacity_;
}

bool BookSelection::empty() const {
    return size_ == 0;
}

std::weak_ptr<const Book> BookSelection::at(std::size_t index) const {
    if (index >= size_) {
        return std::weak_ptr<const Book>();
    }
    return data_[index];
}

void BookSelection::print(std::ostream& os) const {
    os << size_ << " записей\n";
    for (std::size_t i = 0; i < size_; ++i) {
        std::shared_ptr<const Book> locked = data_[i].lock();
        if (locked != nullptr) {
            os << *locked << '\n';
        } else {
            os << "[expired]\n";
        }
    }
}

}
