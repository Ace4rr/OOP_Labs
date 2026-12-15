#include <iostream>
#include <memory>

#include "lab06/console_menu.hpp"
#include "lab06/entities.hpp"
#include "lab06/registries.hpp"
#include "lab06/repository.hpp"
#include "lab06/services.hpp"

int main() {
    lab06::InMemoryStoreRepository repo;
    lab06::StoreCommandService commands(repo);
    lab06::StoreQueryService queries(repo);

    commands.addProduct(lab06::Product(1, "Laptop", "Electronics", 50000.0));
    commands.addProduct(lab06::Product(2, "Mouse", "Electronics", 1500.0));
    commands.addProduct(lab06::Product(3, "Jacket", "Clothes", 6000.0));

    commands.addClient(lab06::Client(1, "Ivan"));
    commands.addClient(lab06::Client(2, "Anna"));

    commands.createOrder(
        std::make_unique<lab06::RegularOrder>(101, 1, 1, 1, 50000.0, "Electronics"));
    commands.createOrder(
        std::make_unique<lab06::DiscountOrder>(102, 2, 2, 2, 1500.0, "Electronics", 20.0));
    commands.createOrder(
        std::make_unique<lab06::DiscountOrder>(103, 1, 3, 1, 6000.0, "Clothes", 50.0));

    lab06::OrderRegistry order_registry;
    order_registry.addCreator(std::make_unique<lab06::RegularOrderCreator>());
    order_registry.addCreator(std::make_unique<lab06::DiscountOrderCreator>());

    lab06::FilterRegistry filter_registry;
    filter_registry.addCreator(std::make_unique<lab06::DiscountFilterCreator>());
    filter_registry.addCreator(std::make_unique<lab06::CategoryFilterCreator>());

    lab06::ConsoleMenu menu(commands, queries, order_registry, filter_registry, std::cin,
                            std::cout);
    menu.run();

    return 0;
}
