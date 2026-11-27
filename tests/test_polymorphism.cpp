#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "demoequipment.h"
#include "individualequipment.h"
#include "inventoryregistry.h"
#include "teamequipment.h"

#include <cstdint>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

namespace {
InventoryRegistry makeRegistry() {
    InventoryRegistry result;
    result.add(std::make_unique<IndividualEquipment>("Ракетка", 3000));
    result.add(std::make_unique<TeamEquipment>("Комплект", 12, 2000, 500));
    result.add(std::make_unique<IndividualEquipment>("Скакалка", 1000));
    return result;
}

class ProbeItem final : public InventoryItem {
public:
    explicit ProbeItem(int& destroyed) : destroyed_(destroyed) {}
    ~ProbeItem() override { ++destroyed_; }
    std::string describe() const override { return "probe"; }
    std::int64_t restorationCostCents() const override { return 100; }
    int maxUsers() const override { return 1; }
    ProbeItem* clone() const override { return new ProbeItem(*this); }
private:
    int& destroyed_;
    std::vector<int> resource_ = std::vector<int>(16, 1);
};

class InvalidItem final : public InventoryItem {
public:
    InvalidItem(std::int64_t cost, int users) : cost_(cost), users_(users) {}
    std::string describe() const override { return "invalid contract"; }
    std::int64_t restorationCostCents() const override { return cost_; }
    int maxUsers() const override { return users_; }
    InvalidItem* clone() const override { return new InvalidItem(*this); }
private:
    std::int64_t cost_;
    int users_;
};
}

static_assert(std::is_abstract_v<InventoryItem>);
static_assert(std::has_virtual_destructor_v<InventoryItem>);
static_assert(!std::is_abstract_v<IndividualEquipment>);
static_assert(!std::is_abstract_v<TeamEquipment>);
static_assert(std::is_same_v<decltype(
              std::declval<const IndividualEquipment&>().clone()),
              IndividualEquipment*>);
static_assert(std::is_same_v<decltype(
              std::declval<const TeamEquipment&>().clone()), TeamEquipment*>);

TEST_CASE("case_01") {
    std::unique_ptr<InventoryItem> value =
        std::make_unique<IndividualEquipment>("Ракетка", 3000);
    CHECK(value->describe() == "Індивідуальне: Ракетка");
    CHECK(value->restorationCostCents() == 3000);
    CHECK(value->maxUsers() == 1);
}

TEST_CASE("case_02") {
    std::unique_ptr<InventoryItem> value =
        std::make_unique<TeamEquipment>("Комплект", 12, 2000, 500);
    CHECK(value->describe() == "Командне: Комплект");
    CHECK(value->restorationCostCents() == 8000);
    CHECK(value->maxUsers() == 12);
}

TEST_CASE("case_03") {
    const IndividualEquipment individual{"A", 100};
    const TeamEquipment team{"B", 2, 100, 50};
    const InventoryItem& a = individual;
    const InventoryItem& b = team;
    CHECK(a.describe() != b.describe());
    CHECK(a.maxUsers() != b.maxUsers());
    std::ostringstream out;
    printItem(out, a);
    printItem(out, b);
    CHECK(out.str().find("Індивідуальне: A") == 0);
    CHECK(out.str().find("Командне: B") != std::string::npos);
    CHECK(out.str().find("2.00 EUR") != std::string::npos);
}

TEST_CASE("case_04") {
    CHECK_THROWS_AS(IndividualEquipment("", 1), std::invalid_argument);
    CHECK_THROWS_AS(IndividualEquipment("   ", 1), std::invalid_argument);
    CHECK_THROWS_AS(IndividualEquipment("X\n", 1), std::invalid_argument);
    CHECK_THROWS_AS(IndividualEquipment("X", -1), std::out_of_range);
    IndividualEquipment value{"A", 0};
    CHECK_THROWS_AS(value.rename(""), std::invalid_argument);
    CHECK(value.name() == "A");
}

TEST_CASE("case_05") {
    CHECK_THROWS_AS(TeamEquipment("", 2, 1, 1), std::invalid_argument);
    CHECK_THROWS_AS(TeamEquipment("A", 1, 1, 1), std::out_of_range);
    CHECK_THROWS_AS(TeamEquipment("A", 0, 1, 1), std::out_of_range);
    CHECK_THROWS_AS(TeamEquipment("A", 2, -1, 1), std::out_of_range);
    CHECK_THROWS_AS(TeamEquipment("A", 2, 1, -1), std::out_of_range);
    TeamEquipment value{"A", 2, 0, 0};
    CHECK_THROWS_AS(value.rename("  "), std::invalid_argument);
    CHECK(value.name() == "A");
}

TEST_CASE("case_06") {
    const auto max = std::numeric_limits<std::int64_t>::max();
    CHECK_THROWS_AS(TeamEquipment("A", 2, max, 1), std::overflow_error);
    CHECK_THROWS_AS(TeamEquipment("A", 2, 0, max), std::overflow_error);
    const TeamEquipment boundary{"A", 2, 1, (max - 1) / 2};
    CHECK(boundary.restorationCostCents() == max);
}

TEST_CASE("case_07") {
    auto registry = makeRegistry();
    CHECK(registry.size() == 3);
    CHECK(registry.totalRestorationCostCents() == 12000);
    CHECK(registry.at(0).maxUsers() == 1);
    CHECK(registry.at(1).maxUsers() == 12);
    CHECK(registry.at(2).describe() == "Індивідуальне: Скакалка");
}

TEST_CASE("case_08") {
    auto registry = makeRegistry();
    const auto values = registry.filterDescriptions(
        [](const InventoryItem& item) { return item.maxUsers() >= 2; });
    REQUIRE(values.size() == 1);
    CHECK(values[0] == "Командне: Комплект");
}

TEST_CASE("case_09") {
    auto registry = makeRegistry();
    const auto values = registry.filterDescriptions(
        [](const InventoryItem& item) {
            return item.restorationCostCents() >= 3000;
        });
    REQUIRE(values.size() == 2);
    CHECK(values[0] == registry.at(0).describe());
    CHECK(values[1] == registry.at(1).describe());
}

TEST_CASE("case_10") {
    InventoryRegistry empty;
    CHECK(empty.mostUsers() == nullptr);
    auto registry = makeRegistry();
    REQUIRE(registry.mostUsers() != nullptr);
    CHECK(registry.mostUsers()->maxUsers() == 12);
    const auto* first = registry.mostUsers();
    registry.add(std::make_unique<TeamEquipment>("Такий самий", 12, 0, 0));
    CHECK(registry.mostUsers() == first);
}

TEST_CASE("case_11") {
    IndividualEquipment original{"Ракетка", 3000};
    const InventoryItem& base = original;
    std::unique_ptr<InventoryItem> copy{base.clone()};
    CHECK(typeid(*copy) == typeid(original));
    CHECK(copy.get() != &original);
    CHECK(copy->describe() == original.describe());
    original.rename("Змінена назва");
    CHECK(copy->describe() == "Індивідуальне: Ракетка");
    CHECK(copy->restorationCostCents() == 3000);
}

TEST_CASE("case_12") {
    TeamEquipment original{"Комплект", 12, 2000, 500};
    const InventoryItem& base = original;
    std::unique_ptr<InventoryItem> copy{base.clone()};
    CHECK(typeid(*copy) == typeid(original));
    CHECK(copy->maxUsers() == 12);
    CHECK(copy->restorationCostCents() == 8000);
    original.rename("Інший комплект");
    CHECK(copy->describe() == "Командне: Комплект");
}

TEST_CASE("case_13") {
    auto individual = std::make_unique<IndividualEquipment>("A", 100);
    auto* observed = individual.get();
    InventoryRegistry original;
    original.add(std::move(individual));
    original.add(std::make_unique<TeamEquipment>("B", 2, 0, 50));
    auto copy = original.clone();
    CHECK(copy.size() == 2);
    for (std::size_t i = 0; i < copy.size(); ++i) {
        CHECK(typeid(copy.at(i)) == typeid(original.at(i)));
        CHECK(&copy.at(i) != &original.at(i));
        CHECK(copy.at(i).describe() == original.at(i).describe());
    }
    observed->rename("Нова назва");
    CHECK(copy.at(0).describe() == "Індивідуальне: A");
}

TEST_CASE("case_14") {
    int destroyed = 0;
    {
        InventoryRegistry registry;
        registry.add(std::make_unique<ProbeItem>(destroyed));
        registry.add(std::make_unique<ProbeItem>(destroyed));
        CHECK(destroyed == 0);
    }
    CHECK(destroyed == 2);
}

TEST_CASE("case_15") {
    int destroyed = 0;
    InventoryRegistry registry;
    for (int round = 0; round < 5; ++round) {
        for (int i = 0; i < 20; ++i) {
            registry.add(std::make_unique<ProbeItem>(destroyed));
        }
        CHECK(registry.size() == 20);
        registry.clear();
        CHECK(registry.size() == 0);
        CHECK(registry.totalRestorationCostCents() == 0);
        CHECK(registry.mostUsers() == nullptr);
    }
    CHECK(destroyed == 100);
}

TEST_CASE("case_16") {
    auto registry = makeRegistry();
    registry.add(std::make_unique<DemoEquipment>());
    CHECK(registry.size() == 4);
    CHECK(registry.totalRestorationCostCents() == 19000);
    CHECK(registry.mostUsers()->maxUsers() == 20);
    CHECK(registry.filterDescriptions([](const InventoryItem& item) {
        return item.maxUsers() >= 2;
    }).size() == 2);
    std::ostringstream out;
    registry.print(out);
    CHECK(out.str().find("Демо: великий комплект") != std::string::npos);
}

TEST_CASE("case_17") {
    InventoryRegistry registry;
    CHECK_THROWS_AS(registry.add(nullptr), std::invalid_argument);
    CHECK(registry.size() == 0);
    CHECK_THROWS_AS(registry.at(0), std::out_of_range);
}

TEST_CASE("case_18") {
    InventoryRegistry registry;
    CHECK_THROWS_AS(registry.add(std::make_unique<InvalidItem>(-1, 1)),
                    std::invalid_argument);
    CHECK_THROWS_AS(registry.add(std::make_unique<InvalidItem>(1, 0)),
                    std::invalid_argument);
    CHECK(registry.size() == 0);
}

TEST_CASE("case_19") {
    InventoryRegistry registry;
    registry.add(std::make_unique<IndividualEquipment>(
        "A", std::numeric_limits<std::int64_t>::max()));
    registry.add(std::make_unique<IndividualEquipment>("B", 1));
    CHECK_THROWS_AS(registry.totalRestorationCostCents(), std::overflow_error);
    CHECK(registry.size() == 2);
}

TEST_CASE("case_20") {
    InventoryRegistry registry;
    CHECK(registry.filterDescriptions([](const InventoryItem&) {
        return true;
    }).empty());
    CHECK_THROWS_AS(registry.filterDescriptions({}), std::invalid_argument);
    auto copy = registry.clone();
    CHECK(copy.size() == 0);
}

TEST_CASE("case_21") {
    auto source = makeRegistry();
    const auto* first = &source.at(0);
    InventoryRegistry target{std::move(source)};
    CHECK(target.size() == 3);
    CHECK(&target.at(0) == first);
    CHECK(target.totalRestorationCostCents() == 12000);
}

TEST_CASE("case_22") {
    CHECK(formatCost(0) == "0.00");
    CHECK(formatCost(5) == "0.05");
    CHECK(formatCost(100) == "1.00");
    CHECK(formatCost(12000) == "120.00");
    CHECK_THROWS_AS(formatCost(-1), std::invalid_argument);
    const IndividualEquipment freeItem{"A", 0};
    const TeamEquipment freeTeam{"B", 2, 0, 0};
    CHECK(freeItem.restorationCostCents() == 0);
    CHECK(freeTeam.restorationCostCents() == 0);
}

TEST_CASE("case_23") {
    const IndividualEquipment individual{"A", 100};
    const TeamEquipment team{"B", 2, 0, 50};
    std::unique_ptr<IndividualEquipment> a{individual.clone()};
    std::unique_ptr<TeamEquipment> b{team.clone()};
    CHECK(a->name() == "A");
    CHECK(b->name() == "B");
    CHECK(b->maxUsers() == 2);
}

TEST_CASE("case_24") {
    auto registry = makeRegistry();
    CHECK_THROWS_AS(registry.filterDescriptions([](const InventoryItem&) {
        throw std::runtime_error("predicate failed");
        return true;
    }), std::runtime_error);
    CHECK(registry.size() == 3);
    CHECK(registry.totalRestorationCostCents() == 12000);
}
