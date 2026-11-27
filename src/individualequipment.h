#pragma once

#include "inventoryitem.h"
#include <cstdint>
#include <string>

// Індивідуальне спорядження: один користувач, фіксована ціна відновлення.
class IndividualEquipment final : public InventoryItem {
public:
    IndividualEquipment(std::string name, std::int64_t costCents);
    std::string describe() const override;
    std::int64_t restorationCostCents() const override;
    int maxUsers() const override;
    IndividualEquipment* clone() const override; // Коваріантне повернення.
    const std::string& name() const { return name_; }
    void rename(std::string name);
private:
    std::string name_;
    std::int64_t costCents_;
};
