/**
 * @file unit_Inventory.h
 * @brief Declares the unit tests of the Inventory class.
 */

#ifndef UNIT_INVENTORY
#define UNIT_INVENTORY

/**
 * @class UnitInventoryTests
 * @brief Groups the unit tests of Inventory (friend of Inventory).
 */
class UnitInventoryTests {
public:
    static void unit_Inventory_constructor();
    static void unit_Inventory_copyConstructor();
    static void unit_Inventory_operatorAssignment();
    static void unit_Inventory_destructor();
    static void unit_Inventory_addBatch();
    static void unit_Inventory_removeBatch();
    static void unit_Inventory_getBatches();
    static void unit_Inventory_getBatchCount();
    static void unit_Inventory_isEmpty();
    static void unit_Inventory_clear();
};

/** @brief Runs every unit test of the Inventory class. */
void run_unit_test_Inventory();

#endif
