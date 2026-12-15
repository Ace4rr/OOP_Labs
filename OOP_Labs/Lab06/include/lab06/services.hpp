#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/filters.hpp"
#include "lab06/repository.hpp"

namespace lab06 {

class StoreCommandService final {
private:
    IStoreRepository& repo_;

public:
    explicit StoreCommandService(IStoreRepository& repo);

    bool addProduct(const Product& product);
    bool addClient(const Client& client);
    bool createOrder(std::unique_ptr<Order> order);
    bool updateOrderQuantity(int order_id, int new_quantity);
    bool deleteOrder(int order_id);
    std::size_t deleteOrdersByFilter(const OrderFilter& filter);
};

class StoreQueryService final {
private:
    const IStoreRepository& repo_;

public:
    explicit StoreQueryService(const IStoreRepository& repo);

    const Product* findProduct(int id) const;
    const Client* findClient(int id) const;
    const Order* findOrder(int id) const;

    std::vector<const Order*> allOrders() const;
    const std::map<int, Product>& allProducts() const;
    const std::map<int, Client>& allClients() const;
    const std::set<std::string>& allCategories() const;

    std::vector<const Order*> selectOrders(const OrderFilter& filter) const;
    std::size_t countOrders(const OrderFilter& filter) const;
    double totalRevenue() const;
    double averageOrderPrice() const;
    std::vector<const Order*> topNOrders(std::size_t n) const;
};

}
