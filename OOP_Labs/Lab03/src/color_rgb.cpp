#include "lab03/color_rgb.hpp"

#include <iostream>

namespace lab03 {

ColorRGB::ColorRGB() = default;

ColorRGB::ColorRGB(int r, int g, int b) : r_(r), g_(g), b_(b) {}

int ColorRGB::r() const {
    return r_;
}

int ColorRGB::g() const {
    return g_;
}

int ColorRGB::b() const {
    return b_;
}

bool ColorRGB::is_valid() const {
    return r_ >= 0 && r_ <= 255 && g_ >= 0 && g_ <= 255 && b_ >= 0 && b_ <= 255;
}

bool ColorRGB::operator==(const ColorRGB& other) const {
    return r_ == other.r_ && g_ == other.g_ && b_ == other.b_;
}

bool ColorRGB::operator!=(const ColorRGB& other) const {
    return !(*this == other);
}

bool ColorRGB::operator<(const ColorRGB& other) const {
    if (r_ != other.r_) {
        return r_ < other.r_;
    }
    if (g_ != other.g_) {
        return g_ < other.g_;
    }
    return b_ < other.b_;
}

std::ostream& operator<<(std::ostream& os, const ColorRGB& color) {
    return os << '(' << color.r_ << ", " << color.g_ << ", " << color.b_ << ')';
}

}
