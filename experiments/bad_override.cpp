#include "inventoryitem.h"

class BadEquipment final : public InventoryItem {
public:
    std::string describe() override { return "missing const"; }
    std::int64_t restorationCostCents() const override { return 0; }
    int maxUsers() const override { return 1; }
    InventoryItem* clone() const override { return nullptr; }
};
int main() {} // describe без const не перевизначає метод інтерфейсу.
