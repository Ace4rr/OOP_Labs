#include "lab06/services.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

namespace lab06 {

StoreCommandService::StoreCommandService(IStoreRepository& repo) : repo_(repo) {}

bool StoreCommandService::addProduct(const Product& product) {
    return repo_.addProduct(product);
}

bool StoreCommandService::addClient(const Client& client) {
    return repo_.addClient(client);
}

bool StoreCommandService::createOrder(std::unique_ptr<Order> order) {
    if (order == nullptr) {
        return false;
    }
    if (repo_.findClient(order->clientId()) == nullptr) {
        return false;
    }
    if (repo_.findProduct(order->productId()) == nullptr) {
        return false;
    }
    return repo_.addOrder(std::move(order));
}

bool StoreCommandService::updateOrderQuantity(int order_id, int new_quantity) {
    if (new_quantity <= 0) {
        return false;
    }
    Order* order = repo_.findOrderMutable(order_id);
    if (order == nullptr) {
        return false;
    }
    order->setQuantity(new_quantity);
    return true;
}

bool StoreCommandService::deleteOrder(int order_id) {
    return repo_.removeOrder(order_id);
}

std::size_t StoreCommandService::deleteOrdersByFilter(const OrderFilter& filter) {
    return repo_.removeOrdersIf(filter);
}

StoreQueryService::StoreQueryService(const IStoreRepository& repo) : repo_(repo) {}

const Product* StoreQueryService::findProduct(int id) const {
    return repo_.findProduct(id);
}

const Client* StoreQueryService::findClient(int id) const {
    return repo_.findClient(id);
}

const Order* StoreQueryService::findOrder(int id) const {
    return repo_.findOrder(id);
}

std::vector<const Order*> StoreQueryService::allOrders() const {
    const std::vector<std::unique_ptr<Order>>& items = repo_.orders();
    std::vector<const Order*> result;
    result.reserve(items.size());
    std::for_each(items.begin(), items.end(),
                  [&result](const std::unique_ptr<Order>& item) { result.push_back(item.get()); });
    return result;
}

const std::map<int, Product>& StoreQueryService::allProducts() const {
    return repo_.products();
}

const std::map<int, Client>& StoreQueryService::allClients() const {
    return repo_.clients();
}

const std::set<std::string>& StoreQueryService::allCategories() const {
    return repo_.categories();
}

std::vector<const Order*> StoreQueryService::selectOrders(const OrderFilter& filter) const {
    const std::vector<std::unique_ptr<Order>>& items = repo_.orders();
    std::vector<const Order*> result;
    std::for_each(items.begin(), items.end(),
                  [&filter, &result](const std::unique_ptr<Order>& item) {
                      if (filter.matches(*item)) {
                          result.push_back(item.get());
                      }
                  });
    return result;
}

std::size_t StoreQueryService::countOrders(const OrderFilter& filter) const {
    const std::vector<std::unique_ptr<Order>>& items = repo_.orders();
    return static_cast<std::size_t>(std::count_if(
        items.begin(), items.end(),
        [&filter](const std::unique_ptr<Order>& item) { return filter.matches(*item); }));
}

double StoreQueryService::totalRevenue() const {
    const std::vector<std::unique_ptr<Order>>& items = repo_.orders();
    return std::accumulate(items.begin(), items.end(), 0.0,
                           [](double acc, const std::unique_ptr<Order>& item) {
                               return acc + item->finalPrice();
                           });
}

double StoreQueryService::averageOrderPrice() const {
    const std::vector<std::unique_ptr<Order>>& items = repo_.orders();
    if (items.empty()) {
        return 0.0;
    }
    return totalRevenue() / static_cast<double>(items.size());
}

std::vector<const Order*> StoreQueryService::topNOrders(std::size_t n) const {
    std::vector<const Order*> sorted = allOrders();
    std::sort(sorted.begin(), sorted.end(), [](const Order* a, const Order* b) {
        return a->finalPrice() > b->finalPrice();
    });
    if (n < sorted.size()) {
        sorted.resize(n);
    }
    return sorted;
}

}
