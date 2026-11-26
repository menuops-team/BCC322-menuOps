/**
 * @file unit_ShelfLifeTable.h
 * @brief Declares the unit tests of the ShelfLifeTable class.
 */

#ifndef UNIT_SHELFLIFETABLE_H
#define UNIT_SHELFLIFETABLE_H

/** @class UnitShelfLifeTableTests Groups the ShelfLifeTable unit tests. */
class UnitShelfLifeTableTests {
public:
    static void unit_ShelfLifeTable_constructor();
    static void unit_ShelfLifeTable_copyConstructor();
    static void unit_ShelfLifeTable_operatorAssignment();
    static void unit_ShelfLifeTable_destructor();
    static void unit_ShelfLifeTable_setShelfLife();
    static void unit_ShelfLifeTable_getShelfLife();
    static void unit_ShelfLifeTable_containsResource();
    static void unit_ShelfLifeTable_removeResource();
    static void unit_ShelfLifeTable_clear();
};

/** @brief Runs every unit test of ShelfLifeTable. */
void run_unit_test_ShelfLifeTable();

#endif
