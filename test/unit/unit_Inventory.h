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
    /**
     * @brief Tests construction and validation of Inventory.
     */
    static void unit_Inventory_constructor();
    /**
     * @brief Tests copy construction of Inventory.
     */
    static void unit_Inventory_copyConstructor();
    /**
     * @brief Tests copy assignment for Inventory.
     */
    static void unit_Inventory_operatorAssignment();
    /**
     * @brief Tests destruction of Inventory.
     */
    static void unit_Inventory_destructor();
    /**
     * @brief Tests adding Batch to Inventory.
     */
    static void unit_Inventory_addBatch();
    /**
     * @brief Tests removing Batch from Inventory.
     */
    static void unit_Inventory_removeBatch();
    /**
     * @brief Tests retrieval of Batches from Inventory.
     */
    static void unit_Inventory_getBatches();
    /** @brief Tests atomic bulk insertion and status updates. */
    static void unit_Inventory_bulkUpdatesAreAtomic();
    /**
     * @brief Tests retrieval of BatchCount from Inventory.
     */
    static void unit_Inventory_getBatchCount();
    /**
     * @brief Tests the empty-state check for Inventory.
     */
    static void unit_Inventory_isEmpty();
    /**
     * @brief Tests clearing all entries from Inventory.
     */
    static void unit_Inventory_clear();
};

/** @brief Runs every unit test of the Inventory class. */
void run_unit_test_Inventory();

#endif
