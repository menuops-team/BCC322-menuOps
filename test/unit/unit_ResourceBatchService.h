/**
 * @file unit_ResourceBatchService.h
 * @brief Declares the unit tests of the ResourceBatchService class.
 */

#ifndef UNIT_RESOURCEBATCHSERVICE
#define UNIT_RESOURCEBATCHSERVICE

/**
 * @class UnitResourceBatchServiceTests
 * @brief Groups the unit tests of ResourceBatchService (friend of ResourceBatchService).
 */
class UnitResourceBatchServiceTests {
public:
    static void unit_ResourceBatchService_constructor();
    static void unit_ResourceBatchService_constructorRepositories();
    static void unit_ResourceBatchService_destructor();
    static void unit_ResourceBatchService_createResource();
    static void unit_ResourceBatchService_createSupplier();
    static void unit_ResourceBatchService_createShipmentByDate();
    static void unit_ResourceBatchService_createShipmentByObject();
    static void unit_ResourceBatchService_acceptShipment();
    static void unit_ResourceBatchService_openBatches();
    static void unit_ResourceBatchService_getPriorityBatches();
    static void unit_ResourceBatchService_reevaluateBatchStatus();
};

/** @brief Runs every unit test of the ResourceBatchService class. */
void run_unit_test_ResourceBatchService();

#endif