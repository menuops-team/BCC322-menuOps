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
    /**
     * @brief Tests construction and validation of ResourceBatchService.
     */
    static void unit_ResourceBatchService_constructor();
    /**
     * @brief Tests destruction of ResourceBatchService.
     */
    static void unit_ResourceBatchService_destructor();
    /**
     * @brief Tests creating Resource through ResourceBatchService.
     */
    static void unit_ResourceBatchService_createResource();
    /**
     * @brief Tests creating Supplier through ResourceBatchService.
     */
    static void unit_ResourceBatchService_createSupplier();
    /**
     * @brief Tests creating ShipmentByDate through ResourceBatchService.
     */
    static void unit_ResourceBatchService_createShipmentByDate();
    /**
     * @brief Tests creating ShipmentByObject through ResourceBatchService.
     */
    static void unit_ResourceBatchService_createShipmentByObject();
    /**
     * @brief Tests shipment inspection and acceptance.
     */
    static void unit_ResourceBatchService_acceptShipment();
    /**
     * @brief Tests opening inventory batches from accepted shipments.
     */
    static void unit_ResourceBatchService_openBatches();
    /**
     * @brief Tests retrieval of PriorityBatches from ResourceBatchService.
     */
    static void unit_ResourceBatchService_getPriorityBatches();
    /**
     * @brief Tests recalculating batch statuses for a reference date.
     */
    static void unit_ResourceBatchService_reevaluateBatchStatus();

    /** @brief Tests the shared in-memory repository contract and its snapshot behavior. */
    static void unit_ResourceBatchService_inMemoryRepository();
};

/** @brief Runs every unit test of the ResourceBatchService class. */
void run_unit_test_ResourceBatchService();

#endif
