#include "teamequipment.h"
#include "validation.h"

#include <limits>
#include <stdexcept>
#include <utility>

TeamEquipment::TeamEquipment(std::string name, int users,
                               std::int64_t sharedCostCents,
                               std::int64_t perUserCostCents)
    : name_(std::move(name)), users_(users),
      sharedCostCents_(sharedCostCents), perUserCostCents_(perUserCostCents) {
    validateName(name_);
    if (users_ < 2 || sharedCostCents_ < 0 || perUserCostCents_ < 0) {
        throw std::out_of_range("invalid team equipment parameters");
    }
    const auto max = std::numeric_limits<std::int64_t>::max();
    if (perUserCostCents_ > (max - sharedCostCents_) / users_) {
        throw std::overflow_error("team restoration cost overflow");
    }
}

std::string TeamEquipment::describe() const {
    return "Командне: " + name_;
}
std::int64_t TeamEquipment::restorationCostCents() const {
    return sharedCostCents_ + perUserCostCents_ * users_;
}
int TeamEquipment::maxUsers() const {
    return users_;
}
TeamEquipment* TeamEquipment::clone() const {
    return new TeamEquipment(*this);
}
void TeamEquipment::rename(std::string name) {
    validateName(name);
    name_ = std::move(name);
}
