#include <iostream>
#include <utility>

#include "lab03/color_rgb_set.hpp"

int main() {
    const lab03::ColorRGB red{255, 0, 0};
    const lab03::ColorRGB green{0, 255, 0};
    const lab03::ColorRGB blue{0, 0, 255};
    const lab03::ColorRGB white{255, 255, 255};

    lab03::ColorRGBSet a;
    a += red;
    a += blue;
    a += green;

    lab03::ColorRGBSet b;
    b += white;
    b += green;

    std::cout << "A = " << a << '\n';
    std::cout << "B = " << b << '\n';
    std::cout << "Red in A: " << a.contains(red) << '\n';
    std::cout << "Blue in A via operator(): " << a(blue) << '\n';
    std::cout << "Add red again: " << a.add(red) << '\n';

    const lab03::ColorRGBSet united = a | b;
    const lab03::ColorRGBSet common = a & b;
    const lab03::ColorRGBSet diff = a - b;
    const lab03::ColorRGBSet sym_diff = a ^ b;

    std::cout << "A | B = " << united << '\n';
    std::cout << "A & B = " << common << '\n';
    std::cout << "A - B = " << diff << '\n';
    std::cout << "A ^ B = " << sym_diff << '\n';
    std::cout << "A == B: " << (a == b) << ", A != B: " << (a != b) << '\n';

    lab03::ColorRGBSet copy(a);
    copy -= red;
    std::cout << "A after modifying copy = " << a << '\n';
    std::cout << "Copy after removing red = " << copy << '\n';

    lab03::ColorRGBSet moved(std::move(copy));
    std::cout << "Moved copy = " << moved << '\n';
    std::cout << "Source after move = " << copy << '\n';

    return 0;
}
