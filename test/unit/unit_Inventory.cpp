/**
 * @file unit_Inventory.cpp
 * @brief Implements the unit tests for Inventory.
 */

#include "unit_Inventory.h"

#include <cassert>
#include <stdexcept>
#include <vector>

#include "Batch.h"
#include "BatchStatus.h"
#include "Date.h"
#include "Inventory.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"


using namespace std;

static Batch makeBatch(int id) {
    return Batch(id, 1, 1, 10.0, 5.0, Date(1, 1, 2030), BatchStatus::AVAILABLE);
}

void UnitInventoryTests::unit_Inventory_constructor() {
    const Inventory defaultInventory{};
    assert(defaultInventory.pImpl_->batches.empty());

    const vector<Batch> none;
    const Inventory empty(none);
    assert(empty.pImpl_->batches.empty());

    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    const Inventory inventory(initial);
    assert(inventory.pImpl_->batches.size() == 2);
    assert(inventory.pImpl_->batches[0].getId() == 1);
    assert(inventory.pImpl_->batches[1].getId() == 2);

    // the inventory keeps its own copy of the list
    initial.push_back(makeBatch(3));
    assert(inventory.pImpl_->batches.size() == 2);
}

void UnitInventoryTests::unit_Inventory_copyConstructor() {
    Inventory original;
    original.pImpl_->batches = {makeBatch(1), makeBatch(2)};

    Inventory copied(original);
    assert(copied.pImpl_->batches.size() == 2);
    assert(copied.pImpl_->batches[0].getId() == 1);
    assert(copied.pImpl_->batches[1].getId() == 2);

    // the copy is independent from the original
    copied.pImpl_->batches.push_back(makeBatch(3));
    assert(original.pImpl_->batches.size() == 2);
    assert(copied.pImpl_->batches.size() == 3);
}

void UnitInventoryTests::unit_Inventory_operatorAssignment() {
    Inventory source;
    source.pImpl_->batches = {makeBatch(1), makeBatch(2)};

    Inventory assigned;
    assigned.pImpl_->batches.push_back(makeBatch(9));

    Inventory& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->batches.size() == 2);
    assert(assigned.pImpl_->batches[0].getId() == 1);
    assert(assigned.pImpl_->batches[1].getId() == 2);

    // self-assignment keeps the content
    Inventory& self = assigned;
    assigned = self;
    assert(assigned.pImpl_->batches.size() == 2);
    assert(assigned.pImpl_->batches[0].getId() == 1);
}

void UnitInventoryTests::unit_Inventory_destructor() {
    {
        Inventory inventory;
        inventory.pImpl_->batches.push_back(makeBatch(1));
    }

    Inventory* dynamic = new Inventory;
    dynamic->pImpl_->batches.push_back(makeBatch(1));
    delete dynamic;
}

void UnitInventoryTests::unit_Inventory_addBatch() {
    Inventory inventory;

    inventory.addBatch(makeBatch(1));
    assert(inventory.pImpl_->batches.size() == 1);
    assert(inventory.pImpl_->batches[0].getId() == 1);

    // insertion order is preserved
    inventory.addBatch(makeBatch(2));
    inventory.addBatch(makeBatch(3));
    assert(inventory.pImpl_->batches.size() == 3);
    assert(inventory.pImpl_->batches[1].getId() == 2);
    assert(inventory.pImpl_->batches[2].getId() == 3);

    // all fields of the batch are kept
    inventory.addBatch(Batch(7, 2, 3, 12.5, 8.75, Date(15, 6, 2031), BatchStatus::NEAR_EXPIRATION));
    const Batch& stored = inventory.pImpl_->batches.back();
    assert(stored.getId() == 7);
    assert(stored.getResourceId() == 2);
    assert(stored.getShipmentId() == 3);
    assert(stored.getQuantity() == 12.5);
    assert(stored.getPurchasePrice() == 8.75);
    assert(stored.getExpirationDate() == Date(15, 6, 2031));
    assert(stored.getStatus() == BatchStatus::NEAR_EXPIRATION);
}

void UnitInventoryTests::unit_Inventory_removeBatch() {
    Inventory inventory;
    inventory.pImpl_->batches = {makeBatch(1), makeBatch(2), makeBatch(3)};

    // invalid indexes keep the inventory unchanged
    assert(!inventory.removeBatch(-1));
    assert(!inventory.removeBatch(3));
    assert(!inventory.removeBatch(100));
    assert(inventory.pImpl_->batches.size() == 3);

    // removing from the middle keeps the order of the others
    assert(inventory.removeBatch(1));
    assert(inventory.pImpl_->batches.size() == 2);
    assert(inventory.pImpl_->batches[0].getId() == 1);
    assert(inventory.pImpl_->batches[1].getId() == 3);

    assert(inventory.removeBatch(0));
    assert(inventory.removeBatch(0));
    assert(inventory.pImpl_->batches.empty());

    // empty inventory
    assert(!inventory.removeBatch(0));
}

void UnitInventoryTests::unit_Inventory_getBatches() {
    Inventory inventory;
    inventory.pImpl_->batches = {makeBatch(1), makeBatch(2)};

    const vector<Batch>& constRef = inventory.getBatches();
    assert(&constRef == &inventory.pImpl_->batches);
    assert(constRef.size() == 2);
    assert(constRef[1].getId() == 2);
}

/** @copydoc UnitInventoryTests::unit_Inventory_bulkUpdatesAreAtomic */
void UnitInventoryTests::unit_Inventory_bulkUpdatesAreAtomic() {
    Inventory inventory(vector<Batch>{makeBatch(1), makeBatch(2)});
    inventory.addBatches(vector<Batch>{makeBatch(3)});
    assert(inventory.getBatchCount() == 3);

    Batch update = makeBatch(1);
    update.setStatus(BatchStatus::EXPIRED);
    Batch missing = makeBatch(99);
    missing.setStatus(BatchStatus::EXPIRED);

    bool threw = false;
    try {
        inventory.updateBatchStatuses(vector<Batch>{update, missing});
    } catch (const runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(inventory.getBatches()[0].getStatus() == BatchStatus::AVAILABLE);

    inventory.updateBatchStatuses(vector<Batch>{update});
    assert(inventory.getBatches()[0].getStatus() == BatchStatus::EXPIRED);
}

void UnitInventoryTests::unit_Inventory_getBatchCount() {
    Inventory inventory;
    assert(inventory.getBatchCount() == 0);

    inventory.pImpl_->batches.push_back(makeBatch(1));
    inventory.pImpl_->batches.push_back(makeBatch(2));
    assert(inventory.getBatchCount() == 2);

    inventory.pImpl_->batches.erase(inventory.pImpl_->batches.begin());
    assert(inventory.getBatchCount() == 1);

    inventory.pImpl_->batches.clear();
    assert(inventory.getBatchCount() == 0);
}

void UnitInventoryTests::unit_Inventory_isEmpty() {
    Inventory inventory;
    assert(inventory.isEmpty());

    inventory.pImpl_->batches.push_back(makeBatch(1));
    const Inventory& filled = inventory;
    assert(!filled.isEmpty());

    inventory.pImpl_->batches.clear();
    assert(inventory.isEmpty());
}

void UnitInventoryTests::unit_Inventory_clear() {
    Inventory inventory;
    inventory.pImpl_->batches = {makeBatch(1), makeBatch(2)};

    inventory.clear();
    assert(inventory.pImpl_->batches.empty());

    // clearing an empty inventory is harmless
    inventory.clear();
    assert(inventory.pImpl_->batches.empty());

}

void run_unit_test_Inventory() {
    UnitInventoryTests::unit_Inventory_constructor();
    UnitInventoryTests::unit_Inventory_copyConstructor();
    UnitInventoryTests::unit_Inventory_operatorAssignment();
    UnitInventoryTests::unit_Inventory_destructor();
    UnitInventoryTests::unit_Inventory_addBatch();
    UnitInventoryTests::unit_Inventory_removeBatch();
    UnitInventoryTests::unit_Inventory_getBatches();
    UnitInventoryTests::unit_Inventory_bulkUpdatesAreAtomic();
    UnitInventoryTests::unit_Inventory_getBatchCount();
    UnitInventoryTests::unit_Inventory_isEmpty();
    UnitInventoryTests::unit_Inventory_clear();
}
