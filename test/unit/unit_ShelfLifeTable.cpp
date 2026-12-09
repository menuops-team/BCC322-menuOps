/**
 * @file unit_ShelfLifeTable.cpp
 * @brief Implements the unit tests for ShelfLifeTable.
 */

#include "unit_ShelfLifeTable.h"

#include <cassert>

#include "ShelfLifeTable.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/CopyOnWrite.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"
#include "bodies/ResourceBatchServiceBody.h"


void UnitShelfLifeTableTests::unit_ShelfLifeTable_constructor() {
    const ShelfLifeTable table;
    assert(table.pImpl_->shelfLifeDays.empty());
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_copyConstructor() {
    ShelfLifeTable original;
    makeUnique(original.pImpl_);
    original.pImpl_->shelfLifeDays[1] = 30;
    makeUnique(original.pImpl_);
    original.pImpl_->shelfLifeDays[2] = 7;

    ShelfLifeTable copied(original);
    assert(copied.pImpl_->shelfLifeDays.size() == 2);
    assert(copied.pImpl_->shelfLifeDays.at(1) == 30);
    assert(copied.pImpl_->shelfLifeDays.at(2) == 7);

    makeUnique(copied.pImpl_);
    copied.pImpl_->shelfLifeDays[1] = 45;
    assert(original.pImpl_->shelfLifeDays.at(1) == 30);
    assert(copied.pImpl_->shelfLifeDays.at(1) == 45);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_operatorAssignment() {
    ShelfLifeTable source;
    makeUnique(source.pImpl_);
    source.pImpl_->shelfLifeDays[3] = 14;
    makeUnique(source.pImpl_);
    source.pImpl_->shelfLifeDays[4] = 60;

    ShelfLifeTable assigned;
    makeUnique(assigned.pImpl_);
    assigned.pImpl_->shelfLifeDays[99] = 1;
    ShelfLifeTable& result = (assigned = source);

    assert(&result == &assigned);
    assert(assigned.pImpl_->shelfLifeDays.size() == 2);
    assert(assigned.pImpl_->shelfLifeDays.at(3) == 14);
    assert(assigned.pImpl_->shelfLifeDays.at(4) == 60);

    ShelfLifeTable& self = assigned;
    assigned = self;
    assert(assigned.pImpl_->shelfLifeDays.size() == 2);
    assert(assigned.pImpl_->shelfLifeDays.at(3) == 14);

    makeUnique(assigned.pImpl_);
    assigned.pImpl_->shelfLifeDays[3] = 21;
    assert(source.pImpl_->shelfLifeDays.at(3) == 14);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_destructor() {
    {
        const ShelfLifeTable table;
        (void)table;
    }

    ShelfLifeTable* dynamic = new ShelfLifeTable();
    delete dynamic;
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_setShelfLife() {
    ShelfLifeTable table;

    table.setShelfLife(10, 30);
    assert(table.pImpl_->shelfLifeDays.size() == 1);
    assert(table.pImpl_->shelfLifeDays.at(10) == 30);

    // Setting an existing resource replaces its shelf-life value.
    table.setShelfLife(10, 45);
    assert(table.pImpl_->shelfLifeDays.size() == 1);
    assert(table.pImpl_->shelfLifeDays.at(10) == 45);

    table.setShelfLife(20, 0);
    assert(table.pImpl_->shelfLifeDays.at(20) == 0);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_getShelfLife() {
    ShelfLifeTable table;
    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[10] = 30;

    assert(table.getShelfLife(10) == 30);
    assert(table.getShelfLife(999) == -1);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_containsResource() {
    ShelfLifeTable table;
    assert(!table.containsResource(10));

    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[10] = 30;
    assert(table.containsResource(10));
    assert(!table.containsResource(11));
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_removeResource() {
    ShelfLifeTable table;
    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[10] = 30;
    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[20] = 7;

    assert(table.removeResource(10));
    assert(table.pImpl_->shelfLifeDays.count(10) == 0);
    assert(table.pImpl_->shelfLifeDays.count(20) == 1);
    assert(table.pImpl_->shelfLifeDays.size() == 1);

    // Missing resources and repeated removal report false.
    assert(!table.removeResource(10));
    assert(!table.removeResource(999));
    assert(table.pImpl_->shelfLifeDays.size() == 1);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_clear() {
    ShelfLifeTable table;
    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[10] = 30;
    makeUnique(table.pImpl_);
    table.pImpl_->shelfLifeDays[20] = 7;

    table.clear();
    assert(table.pImpl_->shelfLifeDays.empty());

    // Clearing an empty table is harmless.
    table.clear();
    assert(table.pImpl_->shelfLifeDays.empty());
}

void run_unit_test_ShelfLifeTable() {
    UnitShelfLifeTableTests::unit_ShelfLifeTable_constructor();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_copyConstructor();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_operatorAssignment();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_destructor();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_setShelfLife();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_getShelfLife();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_containsResource();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_removeResource();
    UnitShelfLifeTableTests::unit_ShelfLifeTable_clear();
}
