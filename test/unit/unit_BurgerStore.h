/**
 * @file unit_BurgerStore.h
 * @brief Declares the unit tests of the BurgerStore class.
 */

#ifndef UNIT_BURGERSTORE_H
#define UNIT_BURGERSTORE_H

class BurgerStore;

/** @brief Groups the BurgerStore unit tests and inspects its private state. */
class UnitBurgerStoreTests {
private:
    /**
     * @brief Fills a store with sample resources, suppliers and shipments.
     * @param burger Store whose collections will be populated.
     */
    static void populateCollections(BurgerStore& burger);

public:
    /**
     * @brief Tests construction and validation of BurgerStore.
     */
    static void unit_BurgerStore_constructor();
    /**
     * @brief Tests destruction of BurgerStore.
     */
    static void unit_BurgerStore_destructor();
    /**
     * @brief Tests copy construction of BurgerStore.
     */
    static void unit_BurgerStore_copyConstructor();
    /**
     * @brief Tests copy assignment for BurgerStore.
     */
    static void unit_BurgerStore_copyAssignment();
    /**
     * @brief Tests move construction of BurgerStore.
     */
    static void unit_BurgerStore_moveConstructor();
    /**
     * @brief Tests move assignment for BurgerStore.
     */
    static void unit_BurgerStore_moveAssignment();
    /**
     * @brief Tests adding Resource to BurgerStore.
     */
    static void unit_BurgerStore_addResource();
    /**
     * @brief Tests adding Supplier to BurgerStore.
     */
    static void unit_BurgerStore_addSupplier();
    /**
     * @brief Tests adding Shipment to BurgerStore.
     */
    static void unit_BurgerStore_addShipment();
    /**
     * @brief Tests searching for Resource in BurgerStore.
     */
    static void unit_BurgerStore_searchResource();
    /**
     * @brief Tests searching for Supplier in BurgerStore.
     */
    static void unit_BurgerStore_searchSupplier();
    /**
     * @brief Tests searching for Shipment in BurgerStore.
     */
    static void unit_BurgerStore_searchShipment();
    /**
     * @brief Tests retrieval of Resources from BurgerStore.
     */
    static void unit_BurgerStore_getResources();
    /**
     * @brief Tests retrieval of Suppliers from BurgerStore.
     */
    static void unit_BurgerStore_getSuppliers();
    /**
     * @brief Tests retrieval of Shipments from BurgerStore.
     */
    static void unit_BurgerStore_getShipments();
    /**
     * @brief Tests retrieval of Inventory from BurgerStore.
     */
    static void unit_BurgerStore_getInventory();
    /**
     * @brief Tests retrieval of InventoryConst from BurgerStore.
     */
    static void unit_BurgerStore_getInventoryConst();
    /**
     * @brief Tests retrieval of ShelfLifeTable from BurgerStore.
     */
    static void unit_BurgerStore_getShelfLifeTable();
    /**
     * @brief Tests retrieval of ShelfLifeTableConst from BurgerStore.
     */
    static void unit_BurgerStore_getShelfLifeTableConst();
};

/** @brief Runs every unit test of the BurgerStore class. */
void run_unit_test_BurgerStore();

#endif
