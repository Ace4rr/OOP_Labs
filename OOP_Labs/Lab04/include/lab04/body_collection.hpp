#pragma once
#include <cstddef>
#include "lab04/celestial_body.hpp"

namespace lab04 {
struct TypeCounts final {
    std::size_t stars{0};
    std::size_t planets{0};
    std::size_t moons{0};
};

class BodyCollection final {
private:
    CelestialBody** data_{nullptr};
    std::size_t size_{0};
    std::size_t capacity_{0};
    void grow();
public:
    BodyCollection() = default;
    ~BodyCollection();
    BodyCollection(const BodyCollection& other);
    BodyCollection(BodyCollection&& other) noexcept;
    BodyCollection& operator=(BodyCollection other) noexcept;
    void swap(BodyCollection& other) noexcept;
    void add(CelestialBody* body);
    std::size_t size() const;
    const CelestialBody* at(std::size_t index) const;
    CelestialBody* at(std::size_t index);
    double totalMetric() const;
    TypeCounts countByType() const;
};
}