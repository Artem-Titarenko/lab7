#pragma once

#include "inventoryitem.h"

// Третя навчальна реалізація для перевірки розширюваності колекції.
class DemoEquipment final : public InventoryItem {
public:
    std::string describe() const override { return "Демо: великий комплект"; }
    std::int64_t restorationCostCents() const override { return 7000; }
    int maxUsers() const override { return 20; }
    DemoEquipment* clone() const override { return new DemoEquipment(*this); }
};
