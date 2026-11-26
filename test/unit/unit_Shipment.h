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
    static void unit_Shipment_constructor();
    static void unit_Shipment_copyConstructor();
    static void unit_Shipment_operatorAssignment();
    static void unit_Shipment_destructor();
    static void unit_Shipment_getId();
    static void unit_Shipment_getSupplierId();
    static void unit_Shipment_getReceiptDate();
    static void unit_Shipment_isAccepted();
    static void unit_Shipment_setId();
    static void unit_Shipment_setSupplierId();
    static void unit_Shipment_setReceiptDate();
    static void unit_Shipment_setAccepted();
    static void unit_Shipment_addResource();
    static void unit_Shipment_removeResource();
    static void unit_Shipment_getResources();
};

/** @brief Runs every unit test of the Shipment class. */
void run_unit_test_Shipment();

#endif
