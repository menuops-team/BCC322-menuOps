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

/** @brief Validates the supplier performance report. */
void testP7_supplierPerformanceReport();
/** @brief Ensures suppliers without shipments appear correctly in the performance report. */
void testA12_supplierWithoutShipmentsInPerformanceReport();
/** @brief Validates supplier ranking by total purchased value. */
void testP8_rankSuppliersByPurchasedValue();
/** @brief Ensures equal supplier totals are ranked by supplier identifier. */
void testA13_supplierRankingTieBreaksById();
/** @brief Validates resource price comparison across suppliers. */
void testP9_compareResourcePricesBySupplier();
/** @brief Ensures zero-price entries are ignored in resource price comparisons. */
void testA14_compareResourcePricesIgnoresZeroPrice();
/** @brief Validates selection of the cheapest supplier for a resource. */
void testP10_findCheapestSupplierForResource();
/** @brief Ensures no cheapest supplier is returned without a valid price. */
void testA15_findCheapestSupplierWithoutValidPrice();
/** @brief Validates shipment acceptance rate calculations. */
void testP11_shipmentAcceptanceRates();
/** @brief Ensures suppliers without shipments have a zero acceptance rate. */
void testA16_supplierWithoutShipmentsHasZeroAcceptanceRate();
#endif
