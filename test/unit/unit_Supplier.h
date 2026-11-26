/**
 * @file unit_Supplier.h
 * @brief Declares the unit tests of the Supplier class.
 */

#ifndef UNIT_SUPPLIER
#define UNIT_SUPPLIER

/**
 * @class UnitSupplierTests
 * @brief Groups the unit tests of Supplier (friend of Supplier).
 */

class UnitSupplierTests {
public:
    static void unit_Supplier_constructor();
    static void unit_Supplier_copyConstructor();
    static void unit_Supplier_operatorAssignment();
    static void unit_Supplier_destructor();
    static void unit_Supplier_isActive();
    static void unit_Supplier_setActive();
    static void unit_Supplier_getId();
    static void unit_Supplier_setId();
    static void unit_Supplier_getName();
    static void unit_Supplier_setName();
    static void unit_Supplier_getCnpj();
    static void unit_Supplier_setCnpj();
    static void unit_Supplier_getContact();
    static void unit_Supplier_setContact();
    static void unit_Supplier_getDeliveryTerms();
    static void unit_Supplier_setDeliveryTerms();

};

/** @brief Runs every unit test of the Supplier class. */
void run_unit_test_Supplier();

#endif