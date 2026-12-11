#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

/**
 * @file IInventoryRepository.h
 * @brief Declares persistence operations for resources, suppliers, shipments, and batches.
 */

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "Batch.h"
#include "ResourceBatchViews.h"

class Shipment;

/** @brief Persistence operations for catalogs, incoming shipments, and inventory.
 * Implementations may use durable storage or adapt an in-memory domain store.
 */
class IInventoryRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~IInventoryRepository() = default;

    /** @brief Inserts a resource and returns its assigned identifier. */
    virtual int insertResource(const std::string& name) = 0;
    /** @brief Finds a resource by identifier, or returns an empty optional if absent. */
    virtual std::optional<ResourceView> findResource(int resourceId) const = 0;
    /** @brief Returns all registered resources. */
    virtual std::vector<ResourceView> getResources() const = 0;
    /** @brief Sets a resource's shelf life in days; returns false if the resource is absent. */
    virtual bool setShelfLife(int resourceId, int days) = 0;
    /** @brief Returns the shelf life in days, or an empty optional if none is configured. */
    virtual std::optional<int> findShelfLife(int resourceId) const = 0;

    /** @brief Inserts a supplier and returns its assigned identifier. */
    virtual int insertSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) = 0;
    /** @brief Finds a supplier by identifier, or returns an empty optional if absent. */
    virtual std::optional<SupplierView> findSupplier(int supplierId) const = 0;
    /** @brief Returns all registered suppliers. */
    virtual std::vector<SupplierView> getSuppliers() const = 0;

    /** @brief Persists a shipment and returns its assigned identifier. */
    virtual int insertShipment(const Shipment& shipment) = 0;
    /** @brief Returns an owned shipment copy, or null when the identifier is unknown. */
    virtual std::unique_ptr<Shipment> findShipment(int shipmentId) const = 0;
    /** @brief Returns shipment summaries for all registered shipments. */
    virtual std::vector<ShipmentView> getShipments() const = 0;
    /** @brief Persists the accepted state; returns false if the shipment is absent. */
    virtual bool saveShipmentAcceptance(int shipmentId) = 0;

    /** @brief Checks whether any inventory batches have already been created for a shipment. */
    virtual bool hasBatchesForShipment(int shipmentId) const = 0;
    /** @brief Persists batches for a shipment and returns their assigned identifiers. */
    virtual std::vector<int> insertBatchesForShipment(int shipmentId, const std::vector<Batch>& batches) = 0;
    /** @brief Returns all inventory batches. */
    virtual std::vector<Batch> getBatches() const = 0;
    /** @brief Persists the statuses carried by the supplied batches. */
    virtual void saveBatchStatuses(const std::vector<Batch>& batches) = 0;
};

#endif
