#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>

// Чистий інтерфейс без полів. Контракт: вартість >= 0, користувачів >= 1.
class InventoryItem {
public:
    virtual ~InventoryItem() = default;
    virtual std::string describe() const = 0;
    virtual std::int64_t restorationCostCents() const = 0;
    virtual int maxUsers() const = 0;
    // Повертає новий незалежний об'єкт; викликач одразу бере володіння.
    virtual InventoryItem* clone() const = 0;
};

void printItem(std::ostream& out, const InventoryItem& item);
std::string formatCost(std::int64_t cents);
