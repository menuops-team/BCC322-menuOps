#ifndef RESOURCE_BATCH_QUERY_SERVICE_H
#define RESOURCE_BATCH_QUERY_SERVICE_H

#include "IResourceBatchQueries.h"

class BurgerStore;
class IInventoryRepository;

/** Implements read queries over the configured application data sources. */
#include "HandleBody.h"
struct ResourceBatchQueryServiceBody;

class ResourceBatchQueryService final : public IResourceBatchQueries {
public:
    explicit ResourceBatchQueryService(const BurgerStore& store);
    ResourceBatchQueryService(const BurgerStore& store, const IInventoryRepository& repository);

    std::vector<ResourceView> getResources() const override;
    std::vector<SupplierView> getSuppliers() const override;
    std::vector<ShipmentView> getShipments() const override;
    std::vector<BatchView> getBatches() const override;
    std::vector<BatchView> getPriorityBatches() const override;

    ResourceBatchQueryService(const ResourceBatchQueryService&) = delete;
    ResourceBatchQueryService& operator=(const ResourceBatchQueryService&) = delete;
    ~ResourceBatchQueryService() override;

private:
    Handle<ResourceBatchQueryServiceBody> pImpl_;
};

#endif
