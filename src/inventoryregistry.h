#pragma once

#include "inventoryitem.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

class InventoryRegistry {
public:
    InventoryRegistry() = default;
    InventoryRegistry(const InventoryRegistry&) = delete;
    InventoryRegistry& operator=(const InventoryRegistry&) = delete;
    InventoryRegistry(InventoryRegistry&&) noexcept = default;
    InventoryRegistry& operator=(InventoryRegistry&&) noexcept = default;
    void add(std::unique_ptr<InventoryItem> item);
    std::size_t size() const { return items_.size(); }
    const InventoryItem& at(std::size_t index) const {
        return *items_.at(index);
    }
    void print(std::ostream& out) const;
    std::int64_t totalRestorationCostCents() const;
    const InventoryItem* mostUsers() const;
    std::vector<std::string> filterDescriptions(
        const std::function<bool(const InventoryItem&)>& predicate) const;
    InventoryRegistry clone() const;
    void clear() { items_.clear(); }
private:
    std::vector<std::unique_ptr<InventoryItem>> items_;
};
