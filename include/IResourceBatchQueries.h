#ifndef IRESOURCE_BATCH_QUERIES_H
#define IRESOURCE_BATCH_QUERIES_H

#include <vector>
#include "ResourceBatchViews.h"

/** Read port exposing presentation-friendly snapshots of current application state. */
class IResourceBatchQueries {
public:
    virtual ~IResourceBatchQueries() = default;

    virtual std::vector<ResourceView> getResources() const = 0;
    virtual std::vector<SupplierView> getSuppliers() const = 0;
    virtual std::vector<ShipmentView> getShipments() const = 0;
    virtual std::vector<BatchView> getBatches() const = 0;
    virtual std::vector<BatchView> getPriorityBatches() const = 0;
};

#endif
