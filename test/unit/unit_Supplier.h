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
    /**
     * @brief Tests construction and validation of Supplier.
     */
    static void unit_Supplier_constructor();
    /**
     * @brief Tests copy construction of Supplier.
     */
    static void unit_Supplier_copyConstructor();
    /**
     * @brief Tests copy assignment for Supplier.
     */
    static void unit_Supplier_operatorAssignment();
    /**
     * @brief Tests destruction of Supplier.
     */
    static void unit_Supplier_destructor();
    /**
     * @brief Tests the is active behavior of Supplier.
     */
    static void unit_Supplier_isActive();
    /**
     * @brief Tests updating and validating Active on Supplier.
     */
    static void unit_Supplier_setActive();
    /**
     * @brief Tests retrieval of Id from Supplier.
     */
    static void unit_Supplier_getId();
    /**
     * @brief Tests updating and validating Id on Supplier.
     */
    static void unit_Supplier_setId();
    /**
     * @brief Tests retrieval of Name from Supplier.
     */
    static void unit_Supplier_getName();
    /**
     * @brief Tests updating and validating Name on Supplier.
     */
    static void unit_Supplier_setName();
    /**
     * @brief Tests retrieval of Cnpj from Supplier.
     */
    static void unit_Supplier_getCnpj();
    /**
     * @brief Tests updating and validating Cnpj on Supplier.
     */
    static void unit_Supplier_setCnpj();
    /**
     * @brief Tests retrieval of Contact from Supplier.
     */
    static void unit_Supplier_getContact();
    /**
     * @brief Tests updating and validating Contact on Supplier.
     */
    static void unit_Supplier_setContact();
    /**
     * @brief Tests retrieval of DeliveryTerms from Supplier.
     */
    static void unit_Supplier_getDeliveryTerms();
    /**
     * @brief Tests updating and validating DeliveryTerms on Supplier.
     */
    static void unit_Supplier_setDeliveryTerms();

};

/** @brief Runs every unit test of the Supplier class. */
void run_unit_test_Supplier();

#endif
