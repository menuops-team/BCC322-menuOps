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
    testP7_supplierPerformanceReport();
    testA12_supplierWithoutShipmentsInPerformanceReport();
    testP8_rankSuppliersByPurchasedValue();
    testA13_supplierRankingTieBreaksById();
    testP9_compareResourcePricesBySupplier();
    testA14_compareResourcePricesIgnoresZeroPrice();
    testP10_findCheapestSupplierForResource();
    testA15_findCheapestSupplierWithoutValidPrice();
    testP11_shipmentAcceptanceRates();
    testA16_supplierWithoutShipmentsHasZeroAcceptanceRate();
    return 0;
}