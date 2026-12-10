#pragma once

#include <cstddef>
#include <iostream>

#include "lab03/color_rgb.hpp"

namespace lab03 {

class ColorRGBSet final {
    ColorRGB* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    std::size_t find_position(const ColorRGB& color) const;
    void ensure_capacity(std::size_t required);
    void append_sorted(const ColorRGB& color);

public:
    ColorRGBSet();
    ColorRGBSet(const ColorRGBSet& other);
    ColorRGBSet(ColorRGBSet&& other) noexcept;
    ColorRGBSet& operator=(const ColorRGBSet& other);
    ColorRGBSet& operator=(ColorRGBSet&& other) noexcept;
    ~ColorRGBSet();

    void swap(ColorRGBSet& other) noexcept;

    bool add(const ColorRGB& color);
    bool remove(const ColorRGB& color);
    bool contains(const ColorRGB& color) const;
    bool operator()(const ColorRGB& color) const;

    std::size_t size() const;
    bool empty() const;

    ColorRGBSet& operator+=(const ColorRGB& color);
    ColorRGBSet& operator-=(const ColorRGB& color);

    ColorRGBSet operator|(const ColorRGBSet& other) const;
    ColorRGBSet operator&(const ColorRGBSet& other) const;
    ColorRGBSet operator-(const ColorRGBSet& other) const;
    ColorRGBSet operator^(const ColorRGBSet& other) const;

    bool operator==(const ColorRGBSet& other) const;
    bool operator!=(const ColorRGBSet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const ColorRGBSet& set);
};

}
