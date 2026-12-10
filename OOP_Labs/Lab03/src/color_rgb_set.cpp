#include "lab03/color_rgb_set.hpp"

#include <cstddef>
#include <iostream>
#include <utility>

namespace lab03 {

ColorRGBSet::ColorRGBSet() = default;

ColorRGBSet::ColorRGBSet(const ColorRGBSet& other)
    : data_(other.capacity_ > 0 ? new ColorRGB[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
}

ColorRGBSet::ColorRGBSet(ColorRGBSet&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

ColorRGBSet& ColorRGBSet::operator=(const ColorRGBSet& other) {
    if (this != &other) {
        ColorRGBSet tmp(other);
        swap(tmp);
    }
    return *this;
}

ColorRGBSet& ColorRGBSet::operator=(ColorRGBSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

ColorRGBSet::~ColorRGBSet() {
    delete[] data_;
}

void ColorRGBSet::swap(ColorRGBSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

std::size_t ColorRGBSet::find_position(const ColorRGB& color) const {
    std::size_t left = 0;
    std::size_t right = size_;

    while (left < right) {
        const std::size_t mid = left + (right - left) / 2;
        if (data_[mid] < color) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return left;
}

void ColorRGBSet::ensure_capacity(std::size_t required) {
    if (required <= capacity_) {
        return;
    }

    std::size_t new_cap = capacity_ == 0 ? 1 : capacity_;
    while (new_cap < required) {
        new_cap *= 2;
    }

    ColorRGB* new_data = new ColorRGB[new_cap];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = new_cap;
}

void ColorRGBSet::append_sorted(const ColorRGB& color) {
    ensure_capacity(size_ + 1);
    data_[size_] = color;
    ++size_;
}

bool ColorRGBSet::add(const ColorRGB& color) {
    if (!color.is_valid()) {
        return false;
    }

    const std::size_t pos = find_position(color);
    if (pos < size_ && data_[pos] == color) {
        return false;
    }

    ensure_capacity(size_ + 1);
    for (std::size_t i = size_; i > pos; --i) {
        data_[i] = data_[i - 1];
    }
    data_[pos] = color;
    ++size_;

    return true;
}

bool ColorRGBSet::remove(const ColorRGB& color) {
    if (!color.is_valid()) {
        return false;
    }

    const std::size_t pos = find_position(color);
    if (pos >= size_ || !(data_[pos] == color)) {
        return false;
    }

    for (std::size_t i = pos + 1; i < size_; ++i) {
        data_[i - 1] = data_[i];
    }
    --size_;

    return true;
}

bool ColorRGBSet::contains(const ColorRGB& color) const {
    if (!color.is_valid()) {
        return false;
    }

    const std::size_t pos = find_position(color);
    return pos < size_ && data_[pos] == color;
}

bool ColorRGBSet::operator()(const ColorRGB& color) const {
    return contains(color);
}

std::size_t ColorRGBSet::size() const {
    return size_;
}

bool ColorRGBSet::empty() const {
    return size_ == 0;
}

ColorRGBSet& ColorRGBSet::operator+=(const ColorRGB& color) {
    add(color);
    return *this;
}

ColorRGBSet& ColorRGBSet::operator-=(const ColorRGB& color) {
    remove(color);
    return *this;
}

ColorRGBSet ColorRGBSet::operator|(const ColorRGBSet& other) const {
    ColorRGBSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.append_sorted(data_[i]);
            ++i;
        } else if (other.data_[j] < data_[i]) {
            result.append_sorted(other.data_[j]);
            ++j;
        } else {
            result.append_sorted(data_[i]);
            ++i;
            ++j;
        }
    }

    while (i < size_) {
        result.append_sorted(data_[i]);
        ++i;
    }

    while (j < other.size_) {
        result.append_sorted(other.data_[j]);
        ++j;
    }

    return result;
}

ColorRGBSet ColorRGBSet::operator&(const ColorRGBSet& other) const {
    ColorRGBSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            result.append_sorted(data_[i]);
            ++i;
            ++j;
        }
    }

    return result;
}

ColorRGBSet ColorRGBSet::operator-(const ColorRGBSet& other) const {
    ColorRGBSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.append_sorted(data_[i]);
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }

    while (i < size_) {
        result.append_sorted(data_[i]);
        ++i;
    }

    return result;
}

ColorRGBSet ColorRGBSet::operator^(const ColorRGBSet& other) const {
    ColorRGBSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.append_sorted(data_[i]);
            ++i;
        } else if (other.data_[j] < data_[i]) {
            result.append_sorted(other.data_[j]);
            ++j;
        } else {
            ++i;
            ++j;
        }
    }

    while (i < size_) {
        result.append_sorted(data_[i]);
        ++i;
    }

    while (j < other.size_) {
        result.append_sorted(other.data_[j]);
        ++j;
    }

    return result;
}

bool ColorRGBSet::operator==(const ColorRGBSet& other) const {
    if (size_ != other.size_) {
        return false;
    }

    for (std::size_t i = 0; i < size_; ++i) {
        if (!(data_[i] == other.data_[i])) {
            return false;
        }
    }

    return true;
}

bool ColorRGBSet::operator!=(const ColorRGBSet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const ColorRGBSet& set) {
    if (set.empty()) {
        return os << "{}";
    }

    os << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i) {
        os << set.data_[i];
        if (i + 1 < set.size_) {
            os << ", ";
        }
    }
    os << " }";

    return os;
}

}
