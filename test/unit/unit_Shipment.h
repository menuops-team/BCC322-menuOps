/**
 * @file unit_Shipment.h
 * @brief Declares the unit tests of the Shipment class.
 */

#ifndef UNIT_SHIPMENT
#define UNIT_SHIPMENT

/**
 * @class UnitShipmentTests
 * @brief Groups the unit tests of Shipment (friend of Shipment).
 */
class UnitShipmentTests {
public:
    /**
     * @brief Tests construction and validation of Shipment.
     */
    static void unit_Shipment_constructor();
    /**
     * @brief Tests copy construction of Shipment.
     */
    static void unit_Shipment_copyConstructor();
    /**
     * @brief Tests copy assignment for Shipment.
     */
    static void unit_Shipment_operatorAssignment();
    /**
     * @brief Tests destruction of Shipment.
     */
    static void unit_Shipment_destructor();
    /**
     * @brief Tests retrieval of Id from Shipment.
     */
    static void unit_Shipment_getId();
    /**
     * @brief Tests retrieval of SupplierId from Shipment.
     */
    static void unit_Shipment_getSupplierId();
    /**
     * @brief Tests retrieval of ReceiptDate from Shipment.
     */
    static void unit_Shipment_getReceiptDate();
    /**
     * @brief Tests the is accepted behavior of Shipment.
     */
    static void unit_Shipment_isAccepted();
    /**
     * @brief Tests updating and validating Id on Shipment.
     */
    static void unit_Shipment_setId();
    /**
     * @brief Tests updating and validating SupplierId on Shipment.
     */
    static void unit_Shipment_setSupplierId();
    /**
     * @brief Tests updating and validating ReceiptDate on Shipment.
     */
    static void unit_Shipment_setReceiptDate();
    /**
     * @brief Tests updating and validating Accepted on Shipment.
     */
    static void unit_Shipment_setAccepted();
    /**
     * @brief Tests adding Resource to Shipment.
     */
    static void unit_Shipment_addResource();
    /**
     * @brief Tests removing Resource from Shipment.
     */
    static void unit_Shipment_removeResource();
    /**
     * @brief Tests retrieval of Resources from Shipment.
     */
    static void unit_Shipment_getResources();
};

/** @brief Runs every unit test of the Shipment class. */
void run_unit_test_Shipment();

#endif
