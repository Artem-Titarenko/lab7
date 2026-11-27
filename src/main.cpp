#include "demoequipment.h"
#include "individualequipment.h"
#include "inventoryregistry.h"
#include "teamequipment.h"

#include <iostream>
#include <memory>

int main() {
    InventoryRegistry registry;
    registry.add(std::make_unique<IndividualEquipment>(
        "Тенісна ракетка", 3000));
    registry.add(std::make_unique<TeamEquipment>("Волейбольний комплект",
                                                12, 2000, 500));
    registry.add(std::make_unique<IndividualEquipment>("Скакалка", 1000));
    registry.print(std::cout);
    std::cout << "Разом: " << formatCost(registry.totalRestorationCostCents())
              << " EUR\n";
    if (const InventoryItem* best = registry.mostUsers()) {
        std::cout << "Найбільше користувачів: " << best->maxUsers() << '\n';
    }
    const auto filter = registry.filterDescriptions(
        [](const InventoryItem& item) { return item.maxUsers() >= 2; });
    std::cout << "Для кількох користувачів: " << filter.size() << '\n';
    std::unique_ptr<InventoryItem> copy{registry.at(0).clone()};
    std::cout << "Клон: " << copy->describe() << '\n';
    // Один новий виклик додавання; алгоритми колекції не змінюються.
    registry.add(std::make_unique<DemoEquipment>());
    std::cout << "Після додавання третього типу: "
              << formatCost(registry.totalRestorationCostCents())
              << " EUR; користувачів: " << registry.mostUsers()->maxUsers()
              << '\n';
    registry.clear();
    std::cout << "Після clear: " << registry.size() << '\n';
}
