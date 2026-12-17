#include "lab04/body_collection.hpp"
#include <utility>

namespace lab04 {

BodyCollection::~BodyCollection(){
    for (std::size_t i=0; i<size_; ++i){
        delete data_[i];
    }
    delete[] data_;
}
BodyCollection::BodyCollection(const BodyCollection& other)
    : data_(nullptr), size_(0), capacity_(0){
    if (other.size_==0) {
        return;
    }
    data_=new CelestialBody*[other.size_];
    capacity_=other.size_;
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i]->clone();
        ++size_;
    }
}

BodyCollection::BodyCollection(BodyCollection&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

void BodyCollection::swap(BodyCollection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

BodyCollection& BodyCollection::operator=(BodyCollection other) noexcept {
    swap(other);
    return *this;
}

void BodyCollection::grow() {
    std::size_t new_capacity = 0;
    if (capacity_ == 0) {
        new_capacity = 4;
    } else {
        new_capacity = capacity_ * 2;
    }

    CelestialBody** new_data = new CelestialBody*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void BodyCollection::add(CelestialBody* body) {
    if (body == nullptr) {
        return;
    }

    if (size_ == capacity_) {
        grow();
    }

    data_[size_] = body;
    ++size_;
}

std::size_t BodyCollection::size() const {
    return size_;
}

const CelestialBody* BodyCollection::at(std::size_t index) const {
    if (index >= size_) {
        return nullptr;
    }
    return data_[index];
}

CelestialBody* BodyCollection::at(std::size_t index) {
    if (index >= size_) {
        return nullptr;
    }
    return data_[index];
}

double BodyCollection::totalMetric() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        sum += data_[i]->metric();
    }
    return sum;
}
TypeCounts BodyCollection::countByType() const {
    TypeCounts counts{};
    for (std::size_t i = 0; i < size_; ++i) {
        const CelestialBody* current = data_[i];
        if (dynamic_cast<const Star*>(current) != nullptr) {
            ++counts.stars;
        } else if (dynamic_cast<const Planet*>(current) != nullptr) {
            ++counts.planets;
        } else if (dynamic_cast<const Moon*>(current) != nullptr) {
            ++counts.moons;
        }
    }
    return counts;
}
}