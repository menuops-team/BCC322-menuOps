#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

/**
 * @file IInventoryRepository.h
 * @brief Declares persistence operations for resources, suppliers, shipments, and batches.
 */

#include <memory>
#include <optional>
#include <vector>

#include "Batch.h"
#include "BatchDraft.h"
#include "OpenBatchesResult.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

/** Persistence required to execute inventory commands. */
class IInventoryRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~IInventoryRepository() = default;

    /** @brief Inserts a resource and returns its assigned identifier. */
    virtual int insertResource(const Resource& resource) = 0;
    /** @brief Returns an owned resource copy, or null when the identifier is unknown. */
    virtual std::unique_ptr<Resource> findResource(int resourceId) const = 0;
    /** @brief Sets a resource’s shelf life in days and returns false when the resource is unknown. */
    virtual bool setShelfLife(int resourceId, int days) = 0;
    /** @brief Returns the shelf life in days, or an empty optional if none is configured. */
    virtual std::optional<int> findShelfLife(int resourceId) const = 0;

    /** @brief Inserts a supplier and returns its assigned identifier. */
    virtual int insertSupplier(const Supplier& supplier) = 0;
    /** @brief Returns an owned supplier copy, or null when the identifier is unknown. */
    virtual std::unique_ptr<Supplier> findSupplier(int supplierId) const = 0;

    /** @brief Persists a shipment and returns its assigned identifier. */
    virtual int insertShipment(const Shipment& shipment) = 0;
    /** @brief Returns an owned shipment copy, or null when the identifier is unknown. */
    virtual std::unique_ptr<Shipment> findShipment(int shipmentId) const = 0;
    /** Saves the accepted snapshot only if the stored shipment is still pending and matches. */
    virtual bool saveShipmentAcceptance(const Shipment& shipment) = 0;

    /** @brief Checks whether any inventory batches have already been created for a shipment. */
    virtual bool hasBatchesForShipment(int shipmentId) const = 0;
    /** Checks the current shipment and persists the complete set atomically. */
    virtual OpenBatchesResult insertBatchesForShipment(
        int shipmentId, const std::vector<BatchDraft>& drafts) = 0;
    /** @brief Loads inventory batches for status updates. */
    virtual std::vector<Batch> getBatchEntities() const = 0;
    /** @brief Persists the statuses carried by the supplied batches. */
    virtual void saveBatchStatuses(const std::vector<Batch>& batches) = 0;
};

#endif
