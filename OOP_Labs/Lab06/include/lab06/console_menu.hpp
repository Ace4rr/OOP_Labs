#pragma once

#include <istream>
#include <ostream>

#include "lab06/registries.hpp"
#include "lab06/services.hpp"

namespace lab06 {

class ConsoleMenu final {
private:
    StoreCommandService& commands_;
    const StoreQueryService& queries_;
    const OrderRegistry& order_registry_;
    const FilterRegistry& filter_registry_;
    std::istream& is_;
    std::ostream& os_;

    void clearBadInput();
    bool readInt(const char* prompt, int& out);
    bool readDouble(const char* prompt, double& out);
    bool readWord(const char* prompt, std::string& out);

    void showAllTables();
    void handleAddProduct();
    void handleAddClient();
    void handleCreateOrder();
    void handleFindOrder();
    void handleUpdateOrder();
    void handleDeleteOrder();
    void handleSelectByFilter();
    void handleShowStats();
    void handleTopN();
    void handleDeleteByFilter();

public:
    ConsoleMenu(StoreCommandService& commands, const StoreQueryService& queries,
                const OrderRegistry& order_registry, const FilterRegistry& filter_registry,
                std::istream& is, std::ostream& os);

    void run();
};

}
