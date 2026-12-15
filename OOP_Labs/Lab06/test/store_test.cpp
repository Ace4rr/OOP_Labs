#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/filters.hpp"
#include "lab06/registries.hpp"
#include "lab06/repository.hpp"
#include "lab06/services.hpp"

namespace lab06 {
namespace {

constexpr double kEps = 1e-6;

class WholesaleOrder final : public Order {
private:
    double bonus_discount_{0.0};

public:
    WholesaleOrder(int id, int client_id, int product_id, int quantity, double unit_price,
                   const std::string& category, double bonus_discount)
        : Order(id, client_id, product_id, quantity, unit_price, category),
          bonus_discount_(bonus_discount) {}

    std::string typeName() const override {
        return "Оптовый";
    }

    double finalPrice() const override {
        return unit_price_ * static_cast<double>(quantity_) * (1.0 - bonus_discount_ / 100.0);
    }

    double discountPercent() const override {
        return bonus_discount_;
    }

    std::string describe() const override {
        return "WholesaleOrder";
    }
};

class MinPriceFilter final : public OrderFilter {
private:
    double min_price_{0.0};

public:
    explicit MinPriceFilter(double min_price) : min_price_(min_price) {}

    bool matches(const Order& order) const override {
        return order.finalPrice() >= min_price_;
    }
};

TEST(StoreRepositoryTest, AddAndFindProductsClientsAndCategories) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);

    EXPECT_TRUE(cmd.addProduct(Product(1, "Phone", "Electronics", 20000.0)));
    EXPECT_FALSE(cmd.addProduct(Product(1, "Dup", "Electronics", 100.0)));
    EXPECT_TRUE(cmd.addClient(Client(10, "Alex")));
    EXPECT_FALSE(cmd.addClient(Client(10, "Dup")));

    const Product* p = qry.findProduct(1);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->name(), "Phone");
    EXPECT_NEAR(p->price(), 20000.0, kEps);

    const Client* c = qry.findClient(10);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->name(), "Alex");

    EXPECT_EQ(qry.allCategories().size(), 1);
    EXPECT_TRUE(qry.allCategories().count("Electronics") == 1);
}

TEST(OrderTest, RegularAndDiscountOrderFinalPrices) {
    RegularOrder reg(1, 1, 1, 3, 1000.0, "Food");
    DiscountOrder disc(2, 1, 1, 2, 1000.0, "Food", 25.0);

    EXPECT_NEAR(reg.finalPrice(), 3000.0, kEps);
    EXPECT_NEAR(reg.discountPercent(), 0.0, kEps);
    EXPECT_NEAR(disc.finalPrice(), 1500.0, kEps);
    EXPECT_NEAR(disc.discountPercent(), 25.0, kEps);
}

TEST(StoreCommandTest, RejectsInvalidOrDuplicateOrders) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    cmd.addProduct(Product(1, "Item", "Cat", 500.0));
    cmd.addClient(Client(1, "Ivan"));

    EXPECT_FALSE(cmd.createOrder(std::make_unique<RegularOrder>(10, 999, 1, 1, 500.0, "Cat")));
    EXPECT_FALSE(cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 999, 1, 500.0, "Cat")));
    EXPECT_TRUE(cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 1, 1, 500.0, "Cat")));
    EXPECT_FALSE(cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 1, 2, 500.0, "Cat")));
}

TEST(StoreQueryTest, FindOrderExistingAndMissing) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "Item", "Cat", 500.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 1, 2, 500.0, "Cat"));

    const Order* found = qry.findOrder(10);
    ASSERT_NE(found, nullptr);
    EXPECT_NEAR(found->finalPrice(), 1000.0, kEps);
    EXPECT_EQ(qry.findOrder(404), nullptr);
}

TEST(StoreCommandTest, UpdateOrderQuantity) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "Item", "Cat", 500.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 1, 1, 500.0, "Cat"));

    EXPECT_TRUE(cmd.updateOrderQuantity(10, 4));
    EXPECT_NEAR(qry.findOrder(10)->finalPrice(), 2000.0, kEps);
    EXPECT_FALSE(cmd.updateOrderQuantity(10, 0));
    EXPECT_FALSE(cmd.updateOrderQuantity(999, 2));
}

TEST(StoreCommandTest, DeleteOrderById) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "Item", "Cat", 500.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(10, 1, 1, 1, 500.0, "Cat"));

    EXPECT_TRUE(cmd.deleteOrder(10));
    EXPECT_EQ(qry.findOrder(10), nullptr);
    EXPECT_FALSE(cmd.deleteOrder(10));
}

TEST(StoreQueryTest, SelectAndCountByDiscountFilter) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<DiscountOrder>(2, 1, 1, 1, 1000.0, "Tech", 10.0));
    cmd.createOrder(std::make_unique<DiscountOrder>(3, 1, 1, 1, 1000.0, "Tech", 30.0));

    DiscountFilter filter(15.0);
    std::vector<const Order*> selected = qry.selectOrders(filter);
    EXPECT_EQ(qry.countOrders(filter), 1);
    ASSERT_EQ(selected.size(), 1);
    EXPECT_EQ(selected[0]->id(), 3);
}

TEST(StoreQueryTest, SelectAndCountByCategoryFilter) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addProduct(Product(2, "B", "Clothes", 500.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<DiscountOrder>(2, 1, 2, 1, 500.0, "Clothes", 10.0));
    cmd.createOrder(std::make_unique<RegularOrder>(3, 1, 2, 2, 500.0, "Clothes"));

    CategoryFilter filter("Clothes");
    EXPECT_EQ(qry.countOrders(filter), 2);
    std::vector<const Order*> selected = qry.selectOrders(filter);
    ASSERT_EQ(selected.size(), 2);
    EXPECT_EQ(selected[0]->id(), 2);
    EXPECT_EQ(selected[1]->id(), 3);
}

TEST(StoreQueryTest, RevenueAndAveragePrice) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);

    EXPECT_NEAR(qry.totalRevenue(), 0.0, kEps);
    EXPECT_NEAR(qry.averageOrderPrice(), 0.0, kEps);

    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<DiscountOrder>(2, 1, 1, 1, 1000.0, "Tech", 50.0));

    EXPECT_NEAR(qry.totalRevenue(), 1500.0, kEps);
    EXPECT_NEAR(qry.averageOrderPrice(), 750.0, kEps);
}

TEST(StoreQueryTest, TopNOrdersSortedDescending) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<RegularOrder>(2, 1, 1, 3, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<RegularOrder>(3, 1, 1, 2, 1000.0, "Tech"));

    std::vector<const Order*> top2 = qry.topNOrders(2);
    ASSERT_EQ(top2.size(), 2);
    EXPECT_EQ(top2[0]->id(), 2);
    EXPECT_EQ(top2[1]->id(), 3);

    EXPECT_EQ(qry.topNOrders(10).size(), 3);
    EXPECT_EQ(qry.topNOrders(0).size(), 0);
}

TEST(StoreCommandTest, DeleteOrdersByFilter) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addProduct(Product(2, "B", "Books", 500.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<RegularOrder>(2, 1, 2, 1, 500.0, "Books"));
    cmd.createOrder(std::make_unique<RegularOrder>(3, 1, 2, 2, 500.0, "Books"));

    CategoryFilter filter("Books");
    EXPECT_EQ(cmd.deleteOrdersByFilter(filter), 2);
    EXPECT_EQ(qry.allOrders().size(), 1);
    EXPECT_EQ(qry.allOrders()[0]->id(), 1);
}

TEST(ExtensibilityTest, NewOrderTypeWorksWithoutChangingServices) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addClient(Client(1, "Ivan"));

    EXPECT_TRUE(cmd.createOrder(std::make_unique<WholesaleOrder>(5, 1, 1, 10, 1000.0, "Tech", 15.0)));
    EXPECT_NEAR(qry.totalRevenue(), 8500.0, kEps);
    EXPECT_EQ(qry.topNOrders(1)[0]->typeName(), "Оптовый");
}

TEST(ExtensibilityTest, NewFilterTypeWorksWithoutChangingServices) {
    InMemoryStoreRepository repo;
    StoreCommandService cmd(repo);
    StoreQueryService qry(repo);
    cmd.addProduct(Product(1, "A", "Tech", 1000.0));
    cmd.addClient(Client(1, "Ivan"));
    cmd.createOrder(std::make_unique<RegularOrder>(1, 1, 1, 1, 1000.0, "Tech"));
    cmd.createOrder(std::make_unique<RegularOrder>(2, 1, 1, 5, 1000.0, "Tech"));

    MinPriceFilter filter(3000.0);
    EXPECT_EQ(qry.countOrders(filter), 1);
    EXPECT_EQ(qry.selectOrders(filter)[0]->id(), 2);
}

TEST(RegistryTest, OrderAndFilterRegistriesCreateFromStream) {
    OrderRegistry order_reg;
    order_reg.addCreator(std::make_unique<RegularOrderCreator>());
    order_reg.addCreator(std::make_unique<DiscountOrderCreator>());
    ASSERT_EQ(order_reg.count(), 2);

    std::istringstream disc_in("20\n");
    std::ostringstream dummy_out;
    std::unique_ptr<Order> order =
        order_reg.at(1)->createFromStream(7, 1, 1, 2, 500.0, "Tech", disc_in, dummy_out);
    ASSERT_NE(order, nullptr);
    EXPECT_NEAR(order->finalPrice(), 800.0, kEps);

    FilterRegistry filter_reg;
    filter_reg.addCreator(std::make_unique<CategoryFilterCreator>());
    std::istringstream cat_in("Tech\n");
    std::unique_ptr<OrderFilter> filter = filter_reg.at(0)->createFromStream(cat_in, dummy_out);
    ASSERT_NE(filter, nullptr);
    EXPECT_TRUE(filter->matches(*order));
}

}
}
