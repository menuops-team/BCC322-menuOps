#ifndef IINVENTORY_READ_MODEL_H
#define IINVENTORY_READ_MODEL_H

#include <vector>

#include "ResourceBatchViews.h"

/** Persistent projections used by the query service. */
class IInventoryReadModel {
public:
    virtual ~IInventoryReadModel() = default;
    /** @brief Returns snapshots of all registered resources. */
    virtual std::vector<ResourceView> getResources() const = 0;
    /** @brief Returns snapshots of all registered suppliers. */
    virtual std::vector<SupplierView> getSuppliers() const = 0;
    /** @brief Returns snapshots of all registered shipments. */
    virtual std::vector<ShipmentView> getShipments() const = 0;
    /** @brief Returns snapshots of all inventory batches. */
    virtual std::vector<BatchView> getBatches() const = 0;
};

#endif
