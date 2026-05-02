#include "InventoryManager.h"
#include "inventory.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cstring>

/* ------------------------------------------------------------------ */
bool InventoryManager::addItem(int id, const std::string &name,
                                int quantity, float price) {
    Item item;
    item.id = id;
    item.quantity = quantity;
    item.price = price;
    item.is_deleted = 0;

    /* Copy name safely */
    strncpy(item.name, name.c_str(), sizeof(item.name) - 1);
    item.name[sizeof(item.name) - 1] = '\0';

    return add_item(&item) == 1;
}

/* ------------------------------------------------------------------ */
bool InventoryManager::viewItem(int id) {
    Item out;
    if (get_item(id, &out) != 1) return false;

    std::cout << "\n+----------------------------------+\n";
    std::cout << "  ID       : " << out.id         << "\n";
    std::cout << "  Name     : " << out.name       << "\n";
    std::cout << "  Quantity : " << out.quantity   << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Price    : $" << out.price     << "\n";
    std::cout << "+----------------------------------+\n";
    return true;
}

/* ------------------------------------------------------------------ */
bool InventoryManager::updateItem(int id, const std::string &name,
                                   int quantity, float price) {
    Item updated;
    updated.id = id;
    updated.quantity = quantity;
    updated.price = price;
    updated.is_deleted = 0;

    strncpy(updated.name, name.c_str(), sizeof(updated.name) - 1);
    updated.name[sizeof(updated.name) - 1] = '\0';

    return update_item(id, &updated) == 1;
}

/* ------------------------------------------------------------------ */
bool InventoryManager::deleteItem(int id) {
    return delete_item(id) == 1;
}

/* ------------------------------------------------------------------ */
void InventoryManager::listAll(SortOrder order) {
    const int MAX = 1000;
    std::vector<Item> buf(MAX);

    int count = list_items(buf.data(), MAX);
    buf.resize(count);

    if (order == SortOrder::BY_NAME) {
        std::sort(buf.begin(), buf.end(), [](const Item &a, const Item &b) {
            return std::string(a.name) < std::string(b.name);
        });
    } else {
        std::sort(buf.begin(), buf.end(), [](const Item &a, const Item &b) {
            return a.id < b.id;
        });
    }

    if (buf.empty()) {
        std::cout << "  (no items found)\n";
        return;
    }

    std::cout << "\n"
              << std::left
              << std::setw(6)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(10) << "Qty"
              << "Price\n";
    std::cout << std::string(50, '-') << "\n";

    for (const auto &it : buf) {
        std::cout << std::setw(6)  << it.id
                  << std::setw(22) << it.name
                  << std::setw(10) << it.quantity
                  << std::fixed << std::setprecision(2)
                  << "$" << it.price << "\n";
    }
    std::cout << "\n";
}
