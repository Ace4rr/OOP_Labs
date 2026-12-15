#include "lab06/console_menu.hpp"

#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace lab06 {

ConsoleMenu::ConsoleMenu(StoreCommandService& commands, const StoreQueryService& queries,
                         const OrderRegistry& order_registry,
                         const FilterRegistry& filter_registry, std::istream& is,
                         std::ostream& os)
    : commands_(commands),
      queries_(queries),
      order_registry_(order_registry),
      filter_registry_(filter_registry),
      is_(is),
      os_(os) {}

void ConsoleMenu::clearBadInput() {
    is_.clear();
    is_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool ConsoleMenu::readInt(const char* prompt, int& out) {
    os_ << prompt;
    if (!(is_ >> out)) {
        if (!is_.eof()) {
            clearBadInput();
            os_ << "Неверный ввод числа\n";
        }
        return false;
    }
    return true;
}

bool ConsoleMenu::readDouble(const char* prompt, double& out) {
    os_ << prompt;
    if (!(is_ >> out)) {
        if (!is_.eof()) {
            clearBadInput();
            os_ << "Неверный ввод числа\n";
        }
        return false;
    }
    return true;
}

bool ConsoleMenu::readWord(const char* prompt, std::string& out) {
    os_ << prompt;
    if (!(is_ >> out)) {
        if (!is_.eof()) {
            clearBadInput();
        }
        return false;
    }
    return true;
}

void ConsoleMenu::showAllTables() {
    os_ << "\n--- Товары (" << queries_.allProducts().size() << ") ---\n";
    for (std::map<int, Product>::const_iterator it = queries_.allProducts().begin();
         it != queries_.allProducts().end(); ++it) {
        os_ << "ID=" << it->second.id() << " " << it->second.name()
            << " [" << it->second.category() << "] цена=" << it->second.price() << '\n';
    }

    os_ << "\n--- Клиенты (" << queries_.allClients().size() << ") ---\n";
    for (std::map<int, Client>::const_iterator it = queries_.allClients().begin();
         it != queries_.allClients().end(); ++it) {
        os_ << "ID=" << it->second.id() << " " << it->second.name() << '\n';
    }

    os_ << "\n--- Категории (" << queries_.allCategories().size() << ") ---\n";
    for (std::set<std::string>::const_iterator it = queries_.allCategories().begin();
         it != queries_.allCategories().end(); ++it) {
        os_ << *it << '\n';
    }

    std::vector<const Order*> orders = queries_.allOrders();
    os_ << "\n--- Заказы (" << orders.size() << ") ---\n";
    for (std::size_t i = 0; i < orders.size(); ++i) {
        os_ << orders[i]->describe() << '\n';
    }
}

void ConsoleMenu::handleAddProduct() {
    int id = 0;
    std::string name;
    std::string category;
    double price = 0.0;
    if (!readInt("ID товара: ", id) || !readWord("Название: ", name) ||
        !readWord("Категория: ", category) || !readDouble("Цена: ", price)) {
        return;
    }
    if (commands_.addProduct(Product(id, name, category, price))) {
        os_ << "Товар добавлен\n";
    } else {
        os_ << "Товар с таким ID уже существует\n";
    }
}

void ConsoleMenu::handleAddClient() {
    int id = 0;
    std::string name;
    if (!readInt("ID клиента: ", id) || !readWord("Имя клиента: ", name)) {
        return;
    }
    if (commands_.addClient(Client(id, name))) {
        os_ << "Клиент добавлен\n";
    } else {
        os_ << "Клиент с таким ID уже существует\n";
    }
}

void ConsoleMenu::handleCreateOrder() {
    if (order_registry_.count() == 0) {
        os_ << "Нет зарегистрированных видов заказа\n";
        return;
    }

    os_ << "Выберите вид заказа:\n";
    for (std::size_t i = 0; i < order_registry_.count(); ++i) {
        os_ << (i + 1) << ". " << order_registry_.at(i)->label() << '\n';
    }

    int type_choice = 0;
    if (!readInt("Вид: ", type_choice)) {
        return;
    }
    if (type_choice < 1 || static_cast<std::size_t>(type_choice) > order_registry_.count()) {
        os_ << "Неизвестный вид заказа\n";
        return;
    }

    int order_id = 0;
    int client_id = 0;
    int product_id = 0;
    int quantity = 0;
    if (!readInt("ID заказа: ", order_id) || !readInt("ID клиента: ", client_id) ||
        !readInt("ID товара: ", product_id) || !readInt("Количество: ", quantity)) {
        return;
    }

    const Product* product = queries_.findProduct(product_id);
    if (product == nullptr) {
        os_ << "Товар не найден\n";
        return;
    }

    const OrderCreator* creator = order_registry_.at(static_cast<std::size_t>(type_choice - 1));
    std::unique_ptr<Order> order =
        creator->createFromStream(order_id, client_id, product_id, quantity, product->price(),
                                  product->category(), is_, os_);
    if (order == nullptr) {
        os_ << "Ошибка создания заказа\n";
        return;
    }

    if (commands_.createOrder(std::move(order))) {
        os_ << "Заказ создан\n";
    } else {
        os_ << "Не удалось создать заказ (проверьте ID заказа и клиента)\n";
    }
}

void ConsoleMenu::handleFindOrder() {
    int id = 0;
    if (!readInt("ID заказа: ", id)) {
        return;
    }
    const Order* order = queries_.findOrder(id);
    if (order == nullptr) {
        os_ << "Заказ не найден\n";
    } else {
        os_ << order->describe() << '\n';
    }
}

void ConsoleMenu::handleUpdateOrder() {
    int id = 0;
    int qty = 0;
    if (!readInt("ID заказа: ", id) || !readInt("Новое количество: ", qty)) {
        return;
    }
    if (commands_.updateOrderQuantity(id, qty)) {
        os_ << "Количество обновлено\n";
    } else {
        os_ << "Не удалось обновить заказ\n";
    }
}

void ConsoleMenu::handleDeleteOrder() {
    int id = 0;
    if (!readInt("ID заказа: ", id)) {
        return;
    }
    if (commands_.deleteOrder(id)) {
        os_ << "Заказ удалён\n";
    } else {
        os_ << "Заказ не найден\n";
    }
}

void ConsoleMenu::handleSelectByFilter() {
    if (filter_registry_.count() == 0) {
        os_ << "Нет зарегистрированных критериев\n";
        return;
    }

    os_ << "Выберите критерий поиска:\n";
    for (std::size_t i = 0; i < filter_registry_.count(); ++i) {
        os_ << (i + 1) << ". " << filter_registry_.at(i)->label() << '\n';
    }

    int choice = 0;
    if (!readInt("Критерий: ", choice)) {
        return;
    }
    if (choice < 1 || static_cast<std::size_t>(choice) > filter_registry_.count()) {
        os_ << "Неизвестный критерий\n";
        return;
    }

    std::unique_ptr<OrderFilter> filter =
        filter_registry_.at(static_cast<std::size_t>(choice - 1))->createFromStream(is_, os_);
    if (filter == nullptr) {
        os_ << "Ошибка чтения параметров критерия\n";
        return;
    }

    std::vector<const Order*> found = queries_.selectOrders(*filter);
    std::size_t cnt = queries_.countOrders(*filter);
    os_ << "Найдено заказов: " << cnt << '\n';
    for (std::size_t i = 0; i < found.size(); ++i) {
        os_ << found[i]->describe() << '\n';
    }
}

void ConsoleMenu::handleShowStats() {
    os_ << "Общая сумма заказов: " << queries_.totalRevenue() << '\n';
    os_ << "Средняя стоимость заказа: " << queries_.averageOrderPrice() << '\n';
}

void ConsoleMenu::handleTopN() {
    int n = 0;
    if (!readInt("Сколько заказов вывести (N): ", n)) {
        return;
    }
    if (n <= 0) {
        os_ << "N должно быть положительным\n";
        return;
    }
    std::vector<const Order*> top = queries_.topNOrders(static_cast<std::size_t>(n));
    os_ << "Топ-" << top.size() << " заказов:\n";
    for (std::size_t i = 0; i < top.size(); ++i) {
        os_ << (i + 1) << ") " << top[i]->describe() << '\n';
    }
}

void ConsoleMenu::handleDeleteByFilter() {
    if (filter_registry_.count() == 0) {
        os_ << "Нет зарегистрированных критериев\n";
        return;
    }

    os_ << "Выберите критерий для удаления:\n";
    for (std::size_t i = 0; i < filter_registry_.count(); ++i) {
        os_ << (i + 1) << ". " << filter_registry_.at(i)->label() << '\n';
    }

    int choice = 0;
    if (!readInt("Критерий: ", choice)) {
        return;
    }
    if (choice < 1 || static_cast<std::size_t>(choice) > filter_registry_.count()) {
        os_ << "Неизвестный критерий\n";
        return;
    }

    std::unique_ptr<OrderFilter> filter =
        filter_registry_.at(static_cast<std::size_t>(choice - 1))->createFromStream(is_, os_);
    if (filter == nullptr) {
        os_ << "Ошибка чтения параметров критерия\n";
        return;
    }

    std::size_t removed = commands_.deleteOrdersByFilter(*filter);
    os_ << "Удалено заказов: " << removed << '\n';
}

void ConsoleMenu::run() {
    bool running = true;
    while (running) {
        os_ << "\n=== Магазин «Уценка» ===\n"
            << "1. Показать все таблицы\n"
            << "2. Добавить товар\n"
            << "3. Добавить клиента\n"
            << "4. Создать заказ\n"
            << "5. Найти заказ по ID\n"
            << "6. Изменить количество в заказе\n"
            << "7. Удалить заказ по ID\n"
            << "8. Поиск и подсчёт заказов по критерию\n"
            << "9. Сумма и средняя стоимость заказов\n"
            << "10. Топ-N самых дорогих заказов\n"
            << "11. Удалить заказы по критерию\n"
            << "0. Выход\n"
            << "Пункт: ";

        int choice = -1;
        if (!(is_ >> choice)) {
            if (is_.eof()) {
                break;
            }
            clearBadInput();
            os_ << "Введите номер пункта\n";
            continue;
        }

        switch (choice) {
            case 1:
                showAllTables();
                break;
            case 2:
                handleAddProduct();
                break;
            case 3:
                handleAddClient();
                break;
            case 4:
                handleCreateOrder();
                break;
            case 5:
                handleFindOrder();
                break;
            case 6:
                handleUpdateOrder();
                break;
            case 7:
                handleDeleteOrder();
                break;
            case 8:
                handleSelectByFilter();
                break;
            case 9:
                handleShowStats();
                break;
            case 10:
                handleTopN();
                break;
            case 11:
                handleDeleteByFilter();
                break;
            case 0:
                running = false;
                break;
            default:
                os_ << "Неизвестный пункт меню\n";
                break;
        }
    }
}

}
