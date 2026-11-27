#pragma once

#include "inventoryitem.h"
#include <cstdint>
#include <string>

// Командний комплект: users >= 2, обидві складові ціни невід'ємні.
// shared + perUser * users має вміщуватися у std::int64_t.
class TeamEquipment final : public InventoryItem {
public:
    TeamEquipment(std::string name, int users, std::int64_t sharedCostCents,
                  std::int64_t perUserCostCents);
    std::string describe() const override;
    std::int64_t restorationCostCents() const override;
    int maxUsers() const override;
    TeamEquipment* clone() const override; // Коваріантне повернення.
    const std::string& name() const { return name_; }
    void rename(std::string name);
private:
    std::string name_;
    int users_;
    std::int64_t sharedCostCents_;
    std::int64_t perUserCostCents_;
};
