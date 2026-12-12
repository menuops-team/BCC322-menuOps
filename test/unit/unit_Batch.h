/**
 * @file unit_Batch.h
 * @brief Declares the unit tests of the Batch class.
 */

#ifndef UNIT_BATCH_H
#define UNIT_BATCH_H

/**
 * @class UnitBatchTests
 * @brief Groups the unit tests of Batch.
 */
class UnitBatchTests {
public:
    /**
     * @brief Tests construction and validation of Batch.
     */
    static void unit_Batch_constructor();
    /**
     * @brief Tests copy construction of Batch.
     */
    static void unit_Batch_copyConstructor();
    /**
     * @brief Tests copy assignment for Batch.
     */
    static void unit_Batch_operatorAssignment();
    /**
     * @brief Tests destruction of Batch.
     */
    static void unit_Batch_destructor();
    /**
     * @brief Tests the getter methods of Batch.
     */
    static void unit_Batch_getters();
    /**
     * @brief Tests updating and validating Id on Batch.
     */
    static void unit_Batch_setId();
    /**
     * @brief Tests updating and validating ResourceId on Batch.
     */
    static void unit_Batch_setResourceId();
    /**
     * @brief Tests updating and validating ShipmentId on Batch.
     */
    static void unit_Batch_setShipmentId();
    /**
     * @brief Tests updating and validating Quantity on Batch.
     */
    static void unit_Batch_setQuantity();
    /**
     * @brief Tests updating and validating PurchasePrice on Batch.
     */
    static void unit_Batch_setPurchasePrice();
    /**
     * @brief Tests updating and validating ExpirationDate on Batch.
     */
    static void unit_Batch_setExpirationDate();
    /**
     * @brief Tests updating and validating Status on Batch.
     */
    static void unit_Batch_setStatus();
    /**
     * @brief Tests reference-date status and consumption eligibility.
     */
    static void unit_Batch_statusAtAndUsability();
};

/** @brief Runs every unit test of Batch. */
void run_unit_test_Batch();

#endif
