/**
 * @file unit_ResourceBatchQueryService.h
 * @brief Declares the unit tests of the supplier analysis queries.
 */

#ifndef UNIT_RESOURCEBATCHQUERYSERVICE
#define UNIT_RESOURCEBATCHQUERYSERVICE

/**
 * @class UnitResourceBatchQueryServiceTests
 * @brief Groups the unit tests of the supplier analysis queries of ResourceBatchQueryService.
 */
class UnitResourceBatchQueryServiceTests {
public:
    /** @brief Tests the supplier performance report. */
    static void unit_ResourceBatchQueryService_getSupplierPerformanceReport();
    /** @brief Tests the ranking of suppliers by purchased value. */
    static void unit_ResourceBatchQueryService_rankSuppliersByPurchasedValue();
    /** @brief Tests the weighted average price comparison per resource. */
    static void unit_ResourceBatchQueryService_compareResourcePricesBySupplier();
    /** @brief Tests the search for the supplier with the lowest average price. */
    static void unit_ResourceBatchQueryService_findCheapestSupplierForResource();
    /** @brief Tests the shipment acceptance rate per supplier. */
    static void unit_ResourceBatchQueryService_getShipmentAcceptanceRates();
};

/** @brief Runs every unit test of the supplier analysis queries. */
void run_unit_test_ResourceBatchQueryService();

#endif
