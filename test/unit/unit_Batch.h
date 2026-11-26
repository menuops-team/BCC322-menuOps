/**
 * @file unit_Batch.h
 * @brief Declares the unit tests of the Batch class.
 */

#ifndef UNIT_BATCH_H
#define UNIT_BATCH_H

/** @class UnitBatchTests Groups the unit tests of Batch. */
class UnitBatchTests {
public:
    static void unit_Batch_constructor();
    static void unit_Batch_copyConstructor();
    static void unit_Batch_operatorAssignment();
    static void unit_Batch_destructor();
    static void unit_Batch_getters();
    static void unit_Batch_setId();
    static void unit_Batch_setResourceId();
    static void unit_Batch_setShipmentId();
    static void unit_Batch_setQuantity();
    static void unit_Batch_setPurchasePrice();
    static void unit_Batch_setExpirationDate();
    static void unit_Batch_setStatus();
};

/** @brief Runs every unit test of Batch. */
void run_unit_test_Batch();

#endif
