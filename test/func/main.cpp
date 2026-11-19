/**
 * @file main.cpp
 * @brief Runs the functional test suite for the inventory management workflow.
 */

#include "funcional_tests.h"

/**
 * @brief Executes all functional tests in sequence.
 * @return 0 when the suite completes successfully.
 */
int main() {
    testP1_registerResource();
    testP2_registerSupplier();
    testP3_registerShipmentEntry();
    testP4_openBatches();
    testP5_reevaluateBatchStatus();
    testP6_priorityBatches();
    testA1_duplicateResource();
    testA2_supplierInvalidCnpj();
    testA3_shipmentWeightMismatch();
    testA4_openBatchesOfUnacceptedShipment();
    testA8_expiredBatchNotListed();
    return 0;
}