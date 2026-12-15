#pragma once

#include <cstddef>
#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/filters.hpp"

namespace lab06 {

class OrderCreator {
public:
    OrderCreator() = default;
    virtual ~OrderCreator() = default;

    OrderCreator(const OrderCreator&) = delete;
    OrderCreator& operator=(const OrderCreator&) = delete;

    virtual std::string label() const = 0;
    virtual std::unique_ptr<Order> createFromStream(int id, int client_id, int product_id,
                                                    int quantity, double unit_price,
                                                    const std::string& category,
                                                    std::istream& is,
                                                    std::ostream& os) const = 0;
};

class RegularOrderCreator final : public OrderCreator {
public:
    std::string label() const override;
    std::unique_ptr<Order> createFromStream(int id, int client_id, int product_id,
                                            int quantity, double unit_price,
                                            const std::string& category,
                                            std::istream& is,
                                            std::ostream& os) const override;
};

class DiscountOrderCreator final : public OrderCreator {
public:
    std::string label() const override;
    std::unique_ptr<Order> createFromStream(int id, int client_id, int product_id,
                                            int quantity, double unit_price,
                                            const std::string& category,
                                            std::istream& is,
                                            std::ostream& os) const override;
};

class OrderRegistry final {
private:
    std::vector<std::unique_ptr<OrderCreator>> creators_;

public:
    void addCreator(std::unique_ptr<OrderCreator> creator);
    std::size_t count() const;
    const OrderCreator* at(std::size_t index) const;
};

class OrderFilterCreator {
public:
    OrderFilterCreator() = default;
    virtual ~OrderFilterCreator() = default;

    OrderFilterCreator(const OrderFilterCreator&) = delete;
    OrderFilterCreator& operator=(const OrderFilterCreator&) = delete;

    virtual std::string label() const = 0;
    virtual std::unique_ptr<OrderFilter> createFromStream(std::istream& is,
                                                          std::ostream& os) const = 0;
};

class DiscountFilterCreator final : public OrderFilterCreator {
public:
    std::string label() const override;
    std::unique_ptr<OrderFilter> createFromStream(std::istream& is,
                                                  std::ostream& os) const override;
};

class CategoryFilterCreator final : public OrderFilterCreator {
public:
    std::string label() const override;
    std::unique_ptr<OrderFilter> createFromStream(std::istream& is,
                                                  std::ostream& os) const override;
};

class FilterRegistry final {
private:
    std::vector<std::unique_ptr<OrderFilterCreator>> creators_;

public:
    void addCreator(std::unique_ptr<OrderFilterCreator> creator);
    std::size_t count() const;
    const OrderFilterCreator* at(std::size_t index) const;
};

}
