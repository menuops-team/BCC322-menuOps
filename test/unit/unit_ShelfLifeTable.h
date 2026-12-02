/**
 * @file unit_ShelfLifeTable.h
 * @brief Declares the unit tests of the ShelfLifeTable class.
 */

#ifndef UNIT_SHELFLIFETABLE_H
#define UNIT_SHELFLIFETABLE_H

/**
 * @class UnitShelfLifeTableTests
 * @brief Groups the unit tests of ShelfLifeTable.
 */
class UnitShelfLifeTableTests {
public:
    /**
     * @brief Tests construction and validation of ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_constructor();
    /**
     * @brief Tests copy construction of ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_copyConstructor();
    /**
     * @brief Tests copy assignment for ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_operatorAssignment();
    /**
     * @brief Tests destruction of ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_destructor();
    /**
     * @brief Tests updating and validating ShelfLife on ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_setShelfLife();
    /**
     * @brief Tests retrieval of ShelfLife from ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_getShelfLife();
    /**
     * @brief Tests the contains resource behavior of ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_containsResource();
    /**
     * @brief Tests removing Resource from ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_removeResource();
    /**
     * @brief Tests clearing all entries from ShelfLifeTable.
     */
    static void unit_ShelfLifeTable_clear();
};

/** @brief Runs every unit test of ShelfLifeTable. */
void run_unit_test_ShelfLifeTable();

#endif
