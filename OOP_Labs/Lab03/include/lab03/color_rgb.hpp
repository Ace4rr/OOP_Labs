#pragma once

#include <iostream>

namespace lab03 {

class ColorRGB final {
    int r_ = 0;
    int g_ = 0;
    int b_ = 0;

public:
    ColorRGB();
    ColorRGB(int r, int g, int b);

    int r() const;
    int g() const;
    int b() const;

    bool is_valid() const;

    bool operator==(const ColorRGB& other) const;
    bool operator!=(const ColorRGB& other) const;
    bool operator<(const ColorRGB& other) const;
    friend std::ostream& operator<<(std::ostream& os, const ColorRGB& color);
};

}
