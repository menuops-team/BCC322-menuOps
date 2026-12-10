#ifndef RESOURCE_BATCH_QUERY_SERVICE_H
#define RESOURCE_BATCH_QUERY_SERVICE_H

#include "IResourceBatchQueries.h"

class BurgerStore;
class IInventoryRepository;

/** Implements read queries over the configured application data sources. */
#include "HandleBody.h"
struct ResourceBatchQueryServiceBody;

class ResourceBatchQueryService final : public IResourceBatchQueries, public Handle<ResourceBatchQueryServiceBody> {
public:
    explicit ResourceBatchQueryService(const BurgerStore& store);
    ResourceBatchQueryService(const BurgerStore& store, const IInventoryRepository& repository);

    std::vector<ResourceView> getResources() const override;
    std::vector<SupplierView> getSuppliers() const override;
    std::vector<ShipmentView> getShipments() const override;
    std::vector<BatchView> getBatches() const override;
    std::vector<BatchView> getPriorityBatches() const override;
    std::vector<SupplierPerformanceView> getSupplierPerformanceReport() const override;
    std::vector<SupplierRankingView> rankSuppliersByPurchasedValue() const override;
    std::vector<SupplierResourcePriceView> compareResourcePricesBySupplier(int resourceId) const override;
    std::optional<SupplierResourcePriceView> findCheapestSupplierForResource(int resourceId) const override;
    std::vector<SupplierAcceptanceRateView> getShipmentAcceptanceRates() const override;

    ResourceBatchQueryService(const ResourceBatchQueryService&) = delete;
    ResourceBatchQueryService& operator=(const ResourceBatchQueryService&) = delete;
    ~ResourceBatchQueryService() override;

};

#endif
