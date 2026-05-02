#include <iostream>
#include <limits>
#include <string>
#include "InventoryManager.h"

/* ------------------------------------------------------------------ */
/* Input helpers with re-ask on invalid input */

static int readPositiveInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) return val;
        std::cout << "  [!] Must be a positive integer. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static int readNonNegInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) return val;
        std::cout << "  [!] Must be 0 or more. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static float readNonNegFloat(const std::string &prompt) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0.0f) return val;
        std::cout << "  [!] Must be 0 or more. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string readNonEmptyString(const std::string &prompt) {
    std::string val;
    while (true) {
        std::cout << prompt;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, val);
        if (!val.empty()) return val;
        std::cout << "  [!] Name must not be empty. Try again.\n";
    }
}

/* ------------------------------------------------------------------ */
static void printMenu() {
    std::cout << "\n===== Hybrid Inventory Manager =====\n"
              << "  1. Add Item\n"
              << "  2. View Item\n"
              << "  3. Update Item\n"
              << "  4. Delete Item\n"
              << "  5. List All\n"
              << "  6. Exit\n"
              << "====================================\n"
              << "Choice: ";
}

/* ------------------------------------------------------------------ */
int main() {
    InventoryManager mgr;
    int choice;

    std::cout << "Welcome to the Hybrid Inventory Manager!\n";

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  [!] Invalid choice.\n";
            continue;
        }

        switch (choice) {

        /* ---- ADD ---- */
        case 1: {
            int id       = readPositiveInt("  Enter ID       : ");
            std::string name = readNonEmptyString("  Enter Name     : ");
            int qty      = readNonNegInt("  Enter Quantity : ");
            float price  = readNonNegFloat("  Enter Price    : ");

            if (mgr.addItem(id, name, qty, price))
                std::cout << "  [OK] Item added.\n";
            else
                std::cout << "  [ERR] Add failed (duplicate ID or file error).\n";
            break;
        }

        /* ---- VIEW ---- */
        case 2: {
            int id = readPositiveInt("  Enter ID: ");
            if (!mgr.viewItem(id))
                std::cout << "  [ERR] Item not found or deleted.\n";
            break;
        }

        /* ---- UPDATE ---- */
        case 3: {
            int id       = readPositiveInt("  Enter ID to update : ");
            std::string name = readNonEmptyString("  New Name           : ");
            int qty      = readNonNegInt("  New Quantity       : ");
            float price  = readNonNegFloat("  New Price          : ");

            if (mgr.updateItem(id, name, qty, price))
                std::cout << "  [OK] Item updated.\n";
            else
                std::cout << "  [ERR] Update failed (item not found or deleted).\n";
            break;
        }

        /* ---- DELETE ---- */
        case 4: {
            int id = readPositiveInt("  Enter ID to delete: ");
            if (mgr.deleteItem(id))
                std::cout << "  [OK] Item deleted (soft).\n";
            else
                std::cout << "  [ERR] Delete failed (item not found or already deleted).\n";
            break;
        }

        /* ---- LIST ---- */
        case 5: {
            std::cout << "  Sort by: (1) ID  (2) Name -> ";
            int s;
            SortOrder order = SortOrder::BY_ID;
            if (std::cin >> s && s == 2) order = SortOrder::BY_NAME;
            mgr.listAll(order);
            break;
        }

        /* ---- EXIT ---- */
        case 6:
            std::cout << "Goodbye!\n";
            return 0;

        default:
            std::cout << "  [!] Invalid choice. Enter 1-6.\n";
        }
    }
}
