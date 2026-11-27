#include "inventoryitem.h"

#include <ostream>
#include <stdexcept>

std::string formatCost(std::int64_t cents) {
    if (cents < 0) {
        throw std::invalid_argument("negative cost");
    }
    return std::to_string(cents / 100) + "." +
           (cents % 100 < 10 ? "0" : "") + std::to_string(cents % 100);
}

void printItem(std::ostream& out, const InventoryItem& item) {
    out << item.describe() << " | відновлення: "
        << formatCost(item.restorationCostCents()) << " EUR"
        << " | користувачів: " << item.maxUsers() << '\n';
}
