#include "unit_Inventory.h"

#include <cassert>
#include <vector>

#include "Batch.h"
#include "BatchStatus.h"
#include "Date.h"
#include "Inventory.h"

using namespace std;

static Batch makeBatch(int id) {
    return Batch(id, 1, 1, 10.0, 5.0, Date(1, 1, 2030), BatchStatus::AVAILABLE);
}

void UnitInventoryTests::unit_Inventory_constructor() {
    const vector<Batch> none;
    const Inventory empty(none);
    assert(empty.batches.empty());

    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    const Inventory inventory(initial);
    assert(inventory.batches.size() == 2);
    assert(inventory.batches[0].getId() == 1);
    assert(inventory.batches[1].getId() == 2);

    // the inventory keeps its own copy of the list
    initial.push_back(makeBatch(3));
    assert(inventory.batches.size() == 2);
}

void UnitInventoryTests::unit_Inventory_copyConstructor() {
    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    Inventory original(initial);

    Inventory copied(original);
    assert(copied.batches.size() == 2);
    assert(copied.batches[0].getId() == 1);
    assert(copied.batches[1].getId() == 2);

    // the copy is independent from the original
    copied.batches.push_back(makeBatch(3));
    assert(original.batches.size() == 2);
    assert(copied.batches.size() == 3);
}

void UnitInventoryTests::unit_Inventory_operatorAssignment() {
    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    const Inventory source(initial);

    const vector<Batch> one(1, makeBatch(9));
    Inventory assigned(one);

    Inventory& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.batches.size() == 2);
    assert(assigned.batches[0].getId() == 1);
    assert(assigned.batches[1].getId() == 2);

    // self-assignment keeps the content
    Inventory& self = assigned;
    assigned = self;
    assert(assigned.batches.size() == 2);
    assert(assigned.batches[0].getId() == 1);
}

void UnitInventoryTests::unit_Inventory_destructor() {
    {
        const vector<Batch> one(1, makeBatch(1));
        const Inventory inventory(one);
        (void)inventory;
    }

    const vector<Batch> one(1, makeBatch(1));
    Inventory* dynamic = new Inventory(one);
    delete dynamic;
}

void UnitInventoryTests::unit_Inventory_addBatch() {
    const vector<Batch> none;
    Inventory inventory(none);

    inventory.addBatch(makeBatch(1));
    assert(inventory.batches.size() == 1);
    assert(inventory.batches[0].getId() == 1);

    // insertion order is preserved
    inventory.addBatch(makeBatch(2));
    inventory.addBatch(makeBatch(3));
    assert(inventory.batches.size() == 3);
    assert(inventory.batches[1].getId() == 2);
    assert(inventory.batches[2].getId() == 3);

    // all fields of the batch are kept
    inventory.addBatch(Batch(7, 2, 3, 12.5, 8.75, Date(15, 6, 2031), BatchStatus::NEAR_EXPIRATION));
    const Batch& stored = inventory.batches.back();
    assert(stored.getId() == 7);
    assert(stored.getResourceId() == 2);
    assert(stored.getShipmentId() == 3);
    assert(stored.getQuantity() == 12.5);
    assert(stored.getPurchasePrice() == 8.75);
    assert(stored.getExpirationDate() == Date(15, 6, 2031));
    assert(stored.getStatus() == BatchStatus::NEAR_EXPIRATION);
}

void UnitInventoryTests::unit_Inventory_removeBatch() {
    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    initial.push_back(makeBatch(3));
    Inventory inventory(initial);

    // invalid indexes keep the inventory unchanged
    assert(!inventory.removeBatch(-1));
    assert(!inventory.removeBatch(3));
    assert(!inventory.removeBatch(100));
    assert(inventory.batches.size() == 3);

    // removing from the middle keeps the order of the others
    assert(inventory.removeBatch(1));
    assert(inventory.batches.size() == 2);
    assert(inventory.batches[0].getId() == 1);
    assert(inventory.batches[1].getId() == 3);

    assert(inventory.removeBatch(0));
    assert(inventory.removeBatch(0));
    assert(inventory.batches.empty());

    // empty inventory
    assert(!inventory.removeBatch(0));
}

void UnitInventoryTests::unit_Inventory_getBatches() {
    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    Inventory inventory(initial);

    // non-const: changes through the reference reach the inventory
    vector<Batch>& mutableRef = inventory.getBatches();
    assert(&mutableRef == &inventory.batches);
    mutableRef.push_back(makeBatch(3));
    assert(inventory.batches.size() == 3);

    // const: read-only view of the same vector
    const Inventory& constInventory = inventory;
    const vector<Batch>& constRef = constInventory.getBatches();
    assert(&constRef == &inventory.batches);
    assert(constRef.size() == 3);
    assert(constRef[2].getId() == 3);
}

void UnitInventoryTests::unit_Inventory_getBatchCount() {
    const vector<Batch> none;
    Inventory inventory(none);
    assert(inventory.getBatchCount() == 0);

    inventory.addBatch(makeBatch(1));
    inventory.addBatch(makeBatch(2));
    assert(inventory.getBatchCount() == 2);

    inventory.removeBatch(0);
    assert(inventory.getBatchCount() == 1);

    // failed removal does not change the count
    inventory.removeBatch(5);
    assert(inventory.getBatchCount() == 1);

    inventory.clear();
    assert(inventory.getBatchCount() == 0);
}

void UnitInventoryTests::unit_Inventory_isEmpty() {
    const vector<Batch> none;
    Inventory inventory(none);
    assert(inventory.isEmpty());

    inventory.addBatch(makeBatch(1));
    assert(!inventory.isEmpty());

    inventory.removeBatch(0);
    assert(inventory.isEmpty());

    const vector<Batch> one(1, makeBatch(1));
    const Inventory filled(one);
    assert(!filled.isEmpty());
}

void UnitInventoryTests::unit_Inventory_clear() {
    vector<Batch> initial;
    initial.push_back(makeBatch(1));
    initial.push_back(makeBatch(2));
    Inventory inventory(initial);

    inventory.clear();
    assert(inventory.batches.empty());

    // clearing an empty inventory is harmless
    inventory.clear();
    assert(inventory.batches.empty());

    // still usable after clear()
    inventory.addBatch(makeBatch(5));
    assert(inventory.batches.size() == 1);
}

void run_unit_test_Inventory() {
    UnitInventoryTests::unit_Inventory_constructor();
    UnitInventoryTests::unit_Inventory_copyConstructor();
    UnitInventoryTests::unit_Inventory_operatorAssignment();
    UnitInventoryTests::unit_Inventory_destructor();
    UnitInventoryTests::unit_Inventory_addBatch();
    UnitInventoryTests::unit_Inventory_removeBatch();
    UnitInventoryTests::unit_Inventory_getBatches();
    UnitInventoryTests::unit_Inventory_getBatchCount();
    UnitInventoryTests::unit_Inventory_isEmpty();
    UnitInventoryTests::unit_Inventory_clear();
}
