#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/filters.hpp"

namespace lab06 {

class IStoreRepository {
public:
    IStoreRepository() = default;
    virtual ~IStoreRepository() = default;

    IStoreRepository(const IStoreRepository&) = delete;
    IStoreRepository& operator=(const IStoreRepository&) = delete;

    virtual bool addProduct(const Product& product) = 0;
    virtual const Product* findProduct(int id) const = 0;
    virtual const std::map<int, Product>& products() const = 0;

    virtual bool addClient(const Client& client) = 0;
    virtual const Client* findClient(int id) const = 0;
    virtual const std::map<int, Client>& clients() const = 0;

    virtual const std::set<std::string>& categories() const = 0;

    virtual bool addOrder(std::unique_ptr<Order> order) = 0;
    virtual Order* findOrderMutable(int id) = 0;
    virtual const Order* findOrder(int id) const = 0;
    virtual bool removeOrder(int id) = 0;
    virtual std::size_t removeOrdersIf(const OrderFilter& filter) = 0;
    virtual const std::vector<std::unique_ptr<Order>>& orders() const = 0;
};

class InMemoryStoreRepository final : public IStoreRepository {
private:
    std::map<int, Product> products_;
    std::map<int, Client> clients_;
    std::vector<std::unique_ptr<Order>> orders_;
    std::set<std::string> categories_;

public:
    bool addProduct(const Product& product) override;
    const Product* findProduct(int id) const override;
    const std::map<int, Product>& products() const override;

    bool addClient(const Client& client) override;
    const Client* findClient(int id) const override;
    const std::map<int, Client>& clients() const override;

    const std::set<std::string>& categories() const override;

    bool addOrder(std::unique_ptr<Order> order) override;
    Order* findOrderMutable(int id) override;
    const Order* findOrder(int id) const override;
    bool removeOrder(int id) override;
    std::size_t removeOrdersIf(const OrderFilter& filter) override;
    const std::vector<std::unique_ptr<Order>>& orders() const override;
};

}
