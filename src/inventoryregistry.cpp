#include "inventoryregistry.h"

#include <limits>
#include <stdexcept>
#include <utility>

void InventoryRegistry::add(std::unique_ptr<InventoryItem> item) {
    if (!item || item->restorationCostCents() < 0 || item->maxUsers() < 1) {
        throw std::invalid_argument("invalid inventory item");
    }
    items_.push_back(std::move(item));
}

void InventoryRegistry::print(std::ostream& out) const {
    for (const auto& item : items_) {
        printItem(out, *item);
    }
}

std::int64_t InventoryRegistry::totalRestorationCostCents() const {
    std::int64_t total = 0;
    for (const auto& item : items_) {
        const auto cost = item->restorationCostCents();
        if (cost > std::numeric_limits<std::int64_t>::max() - total) {
            throw std::overflow_error("total restoration cost overflow");
        }
        total += cost;
    }
    return total;
}

const InventoryItem* InventoryRegistry::mostUsers() const {
    const InventoryItem* best = nullptr;
    for (const auto& item : items_) {
        if (!best || item->maxUsers() > best->maxUsers()) {
            best = item.get();
        }
    }
    return best;
}

std::vector<std::string> InventoryRegistry::filterDescriptions(
    const std::function<bool(const InventoryItem&)>& predicate) const {
    if (!predicate) {
        throw std::invalid_argument("empty inventory predicate");
    }
    std::vector<std::string> result;
    for (const auto& item : items_) {
        if (predicate(*item)) {
            result.push_back(item->describe());
        }
    }
    return result;
}

InventoryRegistry InventoryRegistry::clone() const {
    InventoryRegistry result;
    for (const auto& item : items_) {
        // Сирий результат clone негайно переходить під unique_ptr.
        result.add(std::unique_ptr<InventoryItem>{item->clone()});
    }
    return result;
}
