#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

#include <limits>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template <typename Action>
void requireError(Action action, const char* expected) {
    try {
        action();
    } catch (const std::runtime_error& error) {
        if (error.what() == std::string(expected)) return;
        throw;
    }
    throw std::runtime_error(std::string("Expected error: ") + expected);
}

} // namespace

int main() {
    BurgerStore store;
    InMemoryInventoryRepository first(store), second(store);
    store.addResource(Resource::restore(7, "existing"));
    require(first.insertResource(Resource::create("new")) == 8, "The resource ID should follow the stored ID.");
    require(second.insertResource(Resource::create("other")) == 9, "Both adapters should share IDs.");
    requireError([&] { second.insertResource(Resource::create("new")); }, "Resource already exists.");
    require(second.getResources().size() == 3, "Duplicate insertion should leave the catalog intact.");

    store.addSupplier(Supplier::restore(4, "saved", "123", "contact", "terms", false));
    require(second.insertSupplier(Supplier::create("another", "456", "", "")) == 5,
            "The supplier ID should follow the stored ID.");
    requireError([&] { first.insertSupplier(Supplier::create("duplicate", "123", "", "")); },
                 "Supplier already exists.");
    auto supplier = first.findSupplier(4);
    require(supplier && !supplier->isActive(), "The restored supplier should stay inactive.");
    supplier->setName("changed");
    require(second.getSuppliers().front().name == "saved", "Mutating an owned copy changed the stored supplier.");

    const auto shipment = Shipment::create(4, Date(1, 1, 2030), {{7, 2.0}}, {{7, 3.5}});
    require(first.insertShipment(shipment) == 1 && second.insertShipment(shipment) == 2,
            "The adapters should share shipment IDs.");
    auto copy = second.findShipment(1);
    require(copy && copy->getUnitPurchasePrice(7) == 3.5, "The copy should retain the declared price.");
    copy->removeResource(7);
    require(first.getShipments().front().resources.size() == 1, "Mutating a copy changed the stored shipment.");

    BurgerStore copied(store);
    copied.searchResource(7)->setName("copied");
    require(store.searchResource(7)->getName() == "existing", "Mutating a copied store changed the original.");
    store.addResource(Resource::restore(std::numeric_limits<int>::max(), "limit"));
    requireError([&] { first.insertResource(Resource::create("overflow")); }, "No identifiers available.");
}
