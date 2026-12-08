#ifndef RESOURCE_BATCH_QUERY_SERVICE_H
#define RESOURCE_BATCH_QUERY_SERVICE_H

#include "IResourceBatchQueries.h"

class BurgerStore;

/** Implements read queries over the domain aggregate for application adapters. */
class ResourceBatchQueryService final : public IResourceBatchQueries {
public:
    explicit ResourceBatchQueryService(const BurgerStore& store);

    std::vector<ResourceView> getResources() const override;
    std::vector<SupplierView> getSuppliers() const override;
    std::vector<ShipmentView> getShipments() const override;
    std::vector<BatchView> getBatches() const override;
    std::vector<BatchView> getPriorityBatches() const override;

private:
    const BurgerStore& store_;
};

#endif
