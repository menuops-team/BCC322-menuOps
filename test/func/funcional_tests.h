/**
 * @file funcional_tests.h
 * @brief Declares the functional tests for the inventory and logistics domain.
 */

#ifndef FUNCIONAL_TESTS_H
#define FUNCIONAL_TESTS_H

/**
 * @brief Validates the registration of a resource and its shelf life configuration.
 */
void testP1_registerResource();

/**
 * @brief Validates supplier registration in the system.
 */
void testP2_registerSupplier();

/**
 * @brief Validates the creation of a shipment associated with a supplier.
 */
void testP3_registerShipmentEntry();

/**
 * @brief Validates opening inventory batches from an accepted shipment.
 */
void testP4_openBatches();

/**
 * @brief Validates the reevaluation of batch statuses (NEAR_EXPIRATION, EXPIRED) on a given date.
 */
void testP5_reevaluateBatchStatus();

/**
 * @brief Validates the priority order of batches for consumption.
 */
void testP6_priorityBatches();

/**
 * @brief Ensures duplicate resource registration is rejected.
 */
void testA1_duplicateResource();

/**
 * @brief Ensures a supplier with invalid CNPJ data is rejected.
 */
void testA2_supplierInvalidCnpj();

/**
 * @brief Ensures shipment acceptance fails when measured quantities differ.
 */
void testA3_shipmentWeightMismatch();

/**
 * @brief Ensures batches cannot be opened for non-accepted shipments.
 */
void testA4_openBatchesOfUnacceptedShipment();


/**
 * @brief Ensures expired batches do not appear in the priority list.
 */
void testA8_expiredBatchNotListed();

void testP7_supplierPerformanceReport();
void testA12_supplierWithoutShipmentsInPerformanceReport();
void testP8_rankSuppliersByPurchasedValue();
void testA13_supplierRankingTieBreaksById();
void testP9_compareResourcePricesBySupplier();
void testA14_compareResourcePricesIgnoresZeroPrice();
void testP10_findCheapestSupplierForResource();
void testA15_findCheapestSupplierWithoutValidPrice();
void testP11_shipmentAcceptanceRates();
void testA16_supplierWithoutShipmentsHasZeroAcceptanceRate();
#endif