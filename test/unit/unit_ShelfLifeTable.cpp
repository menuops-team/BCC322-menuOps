#include "unit_ShelfLifeTable.h"

#include <cassert>

#include "ShelfLifeTable.h"

void UnitShelfLifeTableTests::unit_ShelfLifeTable_constructor() {
    const ShelfLifeTable table;
    assert(table.shelfLifeDays.empty());
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_copyConstructor() {
    ShelfLifeTable original;
    original.setShelfLife(1, 30);
    original.setShelfLife(2, 7);

    ShelfLifeTable copied(original);
    assert(copied.shelfLifeDays.size() == 2);
    assert(copied.shelfLifeDays.at(1) == 30);
    assert(copied.shelfLifeDays.at(2) == 7);

    copied.setShelfLife(1, 45);
    assert(original.shelfLifeDays.at(1) == 30);
    assert(copied.shelfLifeDays.at(1) == 45);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_operatorAssignment() {
    ShelfLifeTable source;
    source.setShelfLife(3, 14);
    source.setShelfLife(4, 60);

    ShelfLifeTable assigned;
    assigned.setShelfLife(99, 1);
    ShelfLifeTable& result = (assigned = source);

    assert(&result == &assigned);
    assert(assigned.shelfLifeDays.size() == 2);
    assert(assigned.shelfLifeDays.at(3) == 14);
    assert(assigned.shelfLifeDays.at(4) == 60);

    ShelfLifeTable& self = assigned;
    assigned = self;
    assert(assigned.shelfLifeDays.size() == 2);
    assert(assigned.shelfLifeDays.at(3) == 14);

    assigned.setShelfLife(3, 21);
    assert(source.shelfLifeDays.at(3) == 14);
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
    assert(table.shelfLifeDays.size() == 1);
    assert(table.shelfLifeDays.at(10) == 30);

    // Setting an existing resource replaces its shelf-life value.
    table.setShelfLife(10, 45);
    assert(table.shelfLifeDays.size() == 1);
    assert(table.shelfLifeDays.at(10) == 45);

    table.setShelfLife(20, 0);
    assert(table.shelfLifeDays.at(20) == 0);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_getShelfLife() {
    ShelfLifeTable table;
    table.setShelfLife(10, 30);

    assert(table.getShelfLife(10) == 30);
    assert(table.getShelfLife(999) == -1);
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_containsResource() {
    ShelfLifeTable table;
    assert(!table.containsResource(10));

    table.setShelfLife(10, 30);
    assert(table.containsResource(10));
    assert(!table.containsResource(11));
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_removeResource() {
    ShelfLifeTable table;
    table.setShelfLife(10, 30);
    table.setShelfLife(20, 7);

    assert(table.removeResource(10));
    assert(!table.containsResource(10));
    assert(table.getShelfLife(10) == -1);
    assert(table.containsResource(20));

    // Missing resources and repeated removal report false.
    assert(!table.removeResource(10));
    assert(!table.removeResource(999));
}

void UnitShelfLifeTableTests::unit_ShelfLifeTable_clear() {
    ShelfLifeTable table;
    table.setShelfLife(10, 30);
    table.setShelfLife(20, 7);

    table.clear();
    assert(table.shelfLifeDays.empty());
    assert(table.getShelfLife(10) == -1);

    // Clearing an empty table is harmless; it remains usable afterward.
    table.clear();
    table.setShelfLife(30, 90);
    assert(table.containsResource(30));
    assert(table.getShelfLife(30) == 90);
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
