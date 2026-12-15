#include "lab06/repository.hpp"

#include <algorithm>
#include <utility>

namespace lab06 {

bool InMemoryStoreRepository::addProduct(const Product& product) {
    if (products_.find(product.id()) != products_.end()) {
        return false;
    }
    products_.insert(std::make_pair(product.id(), product));
    categories_.insert(product.category());
    return true;
}

const Product* InMemoryStoreRepository::findProduct(int id) const {
    std::map<int, Product>::const_iterator it = products_.find(id);
    if (it == products_.end()) {
        return nullptr;
    }
    return &it->second;
}

const std::map<int, Product>& InMemoryStoreRepository::products() const {
    return products_;
}

bool InMemoryStoreRepository::addClient(const Client& client) {
    if (clients_.find(client.id()) != clients_.end()) {
        return false;
    }
    clients_.insert(std::make_pair(client.id(), client));
    return true;
}

const Client* InMemoryStoreRepository::findClient(int id) const {
    std::map<int, Client>::const_iterator it = clients_.find(id);
    if (it == clients_.end()) {
        return nullptr;
    }
    return &it->second;
}

const std::map<int, Client>& InMemoryStoreRepository::clients() const {
    return clients_;
}

const std::set<std::string>& InMemoryStoreRepository::categories() const {
    return categories_;
}

bool InMemoryStoreRepository::addOrder(std::unique_ptr<Order> order) {
    if (order == nullptr) {
        return false;
    }
    if (findOrder(order->id()) != nullptr) {
        return false;
    }
    orders_.push_back(std::move(order));
    return true;
}

Order* InMemoryStoreRepository::findOrderMutable(int id) {
    std::vector<std::unique_ptr<Order>>::iterator it = std::find_if(
        orders_.begin(), orders_.end(),
        [id](const std::unique_ptr<Order>& item) { return item->id() == id; });
    if (it == orders_.end()) {
        return nullptr;
    }
    return it->get();
}

const Order* InMemoryStoreRepository::findOrder(int id) const {
    std::vector<std::unique_ptr<Order>>::const_iterator it = std::find_if(
        orders_.begin(), orders_.end(),
        [id](const std::unique_ptr<Order>& item) { return item->id() == id; });
    if (it == orders_.end()) {
        return nullptr;
    }
    return it->get();
}

bool InMemoryStoreRepository::removeOrder(int id) {
    std::vector<std::unique_ptr<Order>>::iterator it = std::find_if(
        orders_.begin(), orders_.end(),
        [id](const std::unique_ptr<Order>& item) { return item->id() == id; });
    if (it == orders_.end()) {
        return false;
    }
    orders_.erase(it);
    return true;
}

std::size_t InMemoryStoreRepository::removeOrdersIf(const OrderFilter& filter) {
    std::size_t old_size = orders_.size();
    std::vector<std::unique_ptr<Order>>::iterator new_end = std::remove_if(
        orders_.begin(), orders_.end(),
        [&filter](const std::unique_ptr<Order>& item) { return filter.matches(*item); });
    orders_.erase(new_end, orders_.end());
    return old_size - orders_.size();
}

const std::vector<std::unique_ptr<Order>>& InMemoryStoreRepository::orders() const {
    return orders_;
}

}
