#ifndef RESOURCE_BATCH_QUERY_SERVICE_H
#define RESOURCE_BATCH_QUERY_SERVICE_H

#include "IResourceBatchQueries.h"
#include "BatchOrderingPolicy.h"

class IInventoryReadModel;

/** Implements read queries over the configured application data sources. */
class ResourceBatchQueryService final : public IResourceBatchQueries {
public:
    /** The read model must outlive the service. */
    explicit ResourceBatchQueryService(const IInventoryReadModel& readModel);
    /** The read model and injected ordering policy must outlive the service. */
    ResourceBatchQueryService(const IInventoryReadModel& readModel,
                              const IBatchOrderingPolicy& orderingPolicy);

    /** @copydoc IResourceBatchQueries::getResources */
    std::vector<ResourceView> getResources() const override;
    /** @copydoc IResourceBatchQueries::getSuppliers */
    std::vector<SupplierView> getSuppliers() const override;
    /** @copydoc IResourceBatchQueries::getShipments */
    std::vector<ShipmentView> getShipments() const override;
    /** @copydoc IResourceBatchQueries::getBatches */
    std::vector<BatchView> getBatches() const override;
    /** @copydoc IResourceBatchQueries::getPriorityBatches */
    std::vector<BatchView> getPriorityBatches() const override;
    /** @copydoc IResourceBatchQueries::getSupplierPerformanceReport */
    std::vector<SupplierPerformanceView> getSupplierPerformanceReport() const override;
    /** @copydoc IResourceBatchQueries::rankSuppliersByPurchasedValue */
    std::vector<SupplierRankingView> rankSuppliersByPurchasedValue() const override;
    /** @copydoc IResourceBatchQueries::compareResourcePricesBySupplier */
    std::vector<SupplierResourcePriceView> compareResourcePricesBySupplier(int resourceId) const override;
    /** @copydoc IResourceBatchQueries::findCheapestSupplierForResource */
    std::optional<SupplierResourcePriceView> findCheapestSupplierForResource(int resourceId) const override;
    /** @copydoc IResourceBatchQueries::getShipmentAcceptanceRates */
    std::vector<SupplierAcceptanceRateView> getShipmentAcceptanceRates() const override;

    /** @brief Copying query services is disabled because they retain a read-model reference. */
    ResourceBatchQueryService(const ResourceBatchQueryService&) = delete;
    /** @brief Copy assignment is disabled because the service retains a read-model reference. */
    ResourceBatchQueryService& operator=(const ResourceBatchQueryService&) = delete;

private:
    const IInventoryReadModel& readModel_;
    FefoBatchOrderingPolicy defaultOrderingPolicy_;
    const IBatchOrderingPolicy* orderingPolicy_;
};

#endif
