/**
 * @file unit_Burger.h
 * @brief Declares the unit tests of the Burger class.
 */

#ifndef UNIT_BURGER_H
#define UNIT_BURGER_H

class Burger;

/** @brief Groups the Burger unit tests and inspects its private state. */
class UnitBurgerTests {
private:
    static void populateCollections(Burger& burger);

public:
    static void unit_Burger_constructor();
    static void unit_Burger_destructor();
    static void unit_Burger_copyConstructor();
    static void unit_Burger_copyAssignment();
    static void unit_Burger_moveConstructor();
    static void unit_Burger_moveAssignment();
    static void unit_Burger_addResource();
    static void unit_Burger_addSupplier();
    static void unit_Burger_addShipment();
    static void unit_Burger_searchResource();
    static void unit_Burger_searchSupplier();
    static void unit_Burger_searchShipment();
    static void unit_Burger_getResources();
    static void unit_Burger_getSuppliers();
    static void unit_Burger_getShipments();
    static void unit_Burger_getInventory();
    static void unit_Burger_getInventoryConst();
    static void unit_Burger_getShelfLifeTable();
    static void unit_Burger_getShelfLifeTableConst();
};

/** @brief Runs every unit test of the Burger class. */
void run_unit_test_Burger();

#endif
