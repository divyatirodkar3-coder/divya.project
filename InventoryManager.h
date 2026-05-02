#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include <string>
#include <vector>
#include "inventory.h"

enum class SortOrder { BY_ID, BY_NAME };

class InventoryManager {
public:
    bool addItem(int id, const std::string &name, int quantity, float price);
    bool viewItem(int id);
    bool updateItem(int id, const std::string &name, int quantity, float price);
    bool deleteItem(int id);
    void listAll(SortOrder order = SortOrder::BY_ID);
};

#endif /* INVENTORYMANAGER_H */
