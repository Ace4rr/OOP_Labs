#include "lab06/registries.hpp"

#include <limits>
#include <utility>

namespace lab06 {

std::string RegularOrderCreator::label() const {
    return "Обычный заказ";
}

std::unique_ptr<Order> RegularOrderCreator::createFromStream(int id, int client_id, int product_id,
                                                             int quantity, double unit_price,
                                                             const std::string& category,
                                                             std::istream&, std::ostream&) const {
    return std::make_unique<RegularOrder>(id, client_id, product_id, quantity, unit_price,
                                          category);
}

std::string DiscountOrderCreator::label() const {
    return "Заказ со скидкой";
}

std::unique_ptr<Order> DiscountOrderCreator::createFromStream(int id, int client_id, int product_id,
                                                              int quantity, double unit_price,
                                                              const std::string& category,
                                                              std::istream& is,
                                                              std::ostream& os) const {
    os << "Введите процент скидки (0..90): ";
    double discount = 0.0;
    if (!(is >> discount)) {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::unique_ptr<Order>();
    }
    return std::make_unique<DiscountOrder>(id, client_id, product_id, quantity, unit_price,
                                           category, discount);
}

void OrderRegistry::addCreator(std::unique_ptr<OrderCreator> creator) {
    if (creator != nullptr) {
        creators_.push_back(std::move(creator));
    }
}

std::size_t OrderRegistry::count() const {
    return creators_.size();
}

const OrderCreator* OrderRegistry::at(std::size_t index) const {
    if (index >= creators_.size()) {
        return nullptr;
    }
    return creators_[index].get();
}

std::string DiscountFilterCreator::label() const {
    return "По минимальной скидке (%)";
}

std::unique_ptr<OrderFilter> DiscountFilterCreator::createFromStream(std::istream& is,
                                                                     std::ostream& os) const {
    os << "Введите минимальный процент скидки: ";
    double min_discount = 0.0;
    if (!(is >> min_discount)) {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::unique_ptr<OrderFilter>();
    }
    return std::make_unique<DiscountFilter>(min_discount);
}

std::string CategoryFilterCreator::label() const {
    return "По категории товара";
}

std::unique_ptr<OrderFilter> CategoryFilterCreator::createFromStream(std::istream& is,
                                                                     std::ostream& os) const {
    os << "Введите категорию: ";
    std::string category;
    if (!(is >> category)) {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::unique_ptr<OrderFilter>();
    }
    return std::make_unique<CategoryFilter>(category);
}

void FilterRegistry::addCreator(std::unique_ptr<OrderFilterCreator> creator) {
    if (creator != nullptr) {
        creators_.push_back(std::move(creator));
    }
}

std::size_t FilterRegistry::count() const {
    return creators_.size();
}

const OrderFilterCreator* FilterRegistry::at(std::size_t index) const {
    if (index >= creators_.size()) {
        return nullptr;
    }
    return creators_[index].get();
}

}
