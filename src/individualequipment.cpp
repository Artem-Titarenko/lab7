#include "individualequipment.h"
#include "validation.h"

#include <stdexcept>
#include <utility>

IndividualEquipment::IndividualEquipment(std::string name,
                                           std::int64_t costCents)
    : name_(std::move(name)), costCents_(costCents) {
    validateName(name_);
    if (costCents_ < 0) {
        throw std::out_of_range("negative individual restoration cost");
    }
}

std::string IndividualEquipment::describe() const {
    return "Індивідуальне: " + name_;
}
std::int64_t IndividualEquipment::restorationCostCents() const {
    return costCents_;
}
int IndividualEquipment::maxUsers() const {
    return 1;
}
IndividualEquipment* IndividualEquipment::clone() const {
    return new IndividualEquipment(*this);
}
void IndividualEquipment::rename(std::string name) {
    validateName(name);
    name_ = std::move(name);
}
