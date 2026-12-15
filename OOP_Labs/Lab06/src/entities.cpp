#include "lab06/entities.hpp"

#include <sstream>

namespace lab06 {

Product::Product(int id, const std::string& name, const std::string& category, double price)
    : id_(id), name_(name), category_(category), price_(price) {
    if (price_ < 0.0) {
        price_ = 0.0;
    }
}

int Product::id() const {
    return id_;
}

const std::string& Product::name() const {
    return name_;
}

const std::string& Product::category() const {
    return category_;
}

double Product::price() const {
    return price_;
}

Client::Client(int id, const std::string& name) : id_(id), name_(name) {}

int Client::id() const {
    return id_;
}

const std::string& Client::name() const {
    return name_;
}

Order::Order(int id, int client_id, int product_id, int quantity, double unit_price,
             const std::string& category)
    : id_(id),
      client_id_(client_id),
      product_id_(product_id),
      quantity_(quantity),
      unit_price_(unit_price),
      category_(category) {
    if (quantity_ < 1) {
        quantity_ = 1;
    }
    if (unit_price_ < 0.0) {
        unit_price_ = 0.0;
    }
}

int Order::id() const {
    return id_;
}

int Order::clientId() const {
    return client_id_;
}

int Order::productId() const {
    return product_id_;
}

int Order::quantity() const {
    return quantity_;
}

double Order::unitPrice() const {
    return unit_price_;
}

const std::string& Order::category() const {
    return category_;
}

void Order::setQuantity(int new_quantity) {
    if (new_quantity > 0) {
        quantity_ = new_quantity;
    }
}

RegularOrder::RegularOrder(int id, int client_id, int product_id, int quantity, double unit_price,
                           const std::string& category)
    : Order(id, client_id, product_id, quantity, unit_price, category) {}

std::string RegularOrder::typeName() const {
    return "Обычный";
}

double RegularOrder::finalPrice() const {
    return unit_price_ * static_cast<double>(quantity_);
}

double RegularOrder::discountPercent() const {
    return 0.0;
}

std::string RegularOrder::describe() const {
    std::ostringstream oss;
    oss << "Заказ #" << id_ << " [" << typeName() << "] клиент=" << client_id_
        << " товар=" << product_id_ << " (" << category_ << ") кол-во=" << quantity_
        << " сумма=" << finalPrice();
    return oss.str();
}

DiscountOrder::DiscountOrder(int id, int client_id, int product_id, int quantity, double unit_price,
                             const std::string& category, double discount_percent)
    : Order(id, client_id, product_id, quantity, unit_price, category),
      discount_percent_(discount_percent) {
    if (discount_percent_ < 0.0) {
        discount_percent_ = 0.0;
    }
    if (discount_percent_ > 90.0) {
        discount_percent_ = 90.0;
    }
}

std::string DiscountOrder::typeName() const {
    return "Со скидкой";
}

double DiscountOrder::finalPrice() const {
    double factor = 1.0 - discount_percent_ / 100.0;
    return unit_price_ * static_cast<double>(quantity_) * factor;
}

double DiscountOrder::discountPercent() const {
    return discount_percent_;
}

std::string DiscountOrder::describe() const {
    std::ostringstream oss;
    oss << "Заказ #" << id_ << " [" << typeName() << " " << discount_percent_
        << "%] клиент=" << client_id_ << " товар=" << product_id_ << " (" << category_
        << ") кол-во=" << quantity_ << " сумма=" << finalPrice();
    return oss.str();
}

}
