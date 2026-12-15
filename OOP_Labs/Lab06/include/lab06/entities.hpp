#pragma once

#include <string>

namespace lab06 {

class Product final {
private:
    int id_{0};
    std::string name_;
    std::string category_;
    double price_{0.0};

public:
    Product() = default;
    Product(int id, const std::string& name, const std::string& category, double price);

    int id() const;
    const std::string& name() const;
    const std::string& category() const;
    double price() const;
};

class Client final {
private:
    int id_{0};
    std::string name_;

public:
    Client() = default;
    Client(int id, const std::string& name);

    int id() const;
    const std::string& name() const;
};

class Order {
protected:
    int id_{0};
    int client_id_{0};
    int product_id_{0};
    int quantity_{1};
    double unit_price_{0.0};
    std::string category_;

public:
    Order(int id, int client_id, int product_id, int quantity, double unit_price,
          const std::string& category);
    virtual ~Order() = default;

    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    int id() const;
    int clientId() const;
    int productId() const;
    int quantity() const;
    double unitPrice() const;
    const std::string& category() const;

    void setQuantity(int new_quantity);

    virtual std::string typeName() const = 0;
    virtual double finalPrice() const = 0;
    virtual double discountPercent() const = 0;
    virtual std::string describe() const = 0;
};

class RegularOrder final : public Order {
public:
    RegularOrder(int id, int client_id, int product_id, int quantity, double unit_price,
                 const std::string& category);

    std::string typeName() const override;
    double finalPrice() const override;
    double discountPercent() const override;
    std::string describe() const override;
};

class DiscountOrder final : public Order {
private:
    double discount_percent_{0.0};

public:
    DiscountOrder(int id, int client_id, int product_id, int quantity, double unit_price,
                  const std::string& category, double discount_percent);

    std::string typeName() const override;
    double finalPrice() const override;
    double discountPercent() const override;
    std::string describe() const override;
};

}
