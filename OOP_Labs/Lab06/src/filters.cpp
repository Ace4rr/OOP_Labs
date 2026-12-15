#include "lab06/filters.hpp"

namespace lab06 {

DiscountFilter::DiscountFilter(double min_discount) : min_discount_(min_discount) {
    if (min_discount_ < 0.0) {
        min_discount_ = 0.0;
    }
}

bool DiscountFilter::matches(const Order& order) const {
    return order.discountPercent() >= min_discount_;
}

CategoryFilter::CategoryFilter(const std::string& category) : category_(category) {}

bool CategoryFilter::matches(const Order& order) const {
    return order.category() == category_;
}

}
