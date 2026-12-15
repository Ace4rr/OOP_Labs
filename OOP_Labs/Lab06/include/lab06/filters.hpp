#pragma once

#include <string>

#include "lab06/entities.hpp"

namespace lab06 {

class OrderFilter {
public:
    OrderFilter() = default;
    virtual ~OrderFilter() = default;

    OrderFilter(const OrderFilter&) = delete;
    OrderFilter& operator=(const OrderFilter&) = delete;

    virtual bool matches(const Order& order) const = 0;
};

class DiscountFilter final : public OrderFilter {
private:
    double min_discount_{0.0};

public:
    explicit DiscountFilter(double min_discount);

    bool matches(const Order& order) const override;
};

class CategoryFilter final : public OrderFilter {
private:
    std::string category_;

public:
    explicit CategoryFilter(const std::string& category);

    bool matches(const Order& order) const override;
};

}
