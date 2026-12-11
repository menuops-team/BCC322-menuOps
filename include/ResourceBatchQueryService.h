#ifndef RESOURCE_BATCH_QUERY_SERVICE_H
#define RESOURCE_BATCH_QUERY_SERVICE_H

#include "IResourceBatchQueries.h"

class IInventoryRepository;

/** @brief Implements read queries over the configured application data sources. */
#include "HandleBody.h"
struct ResourceBatchQueryServiceBody;

class ResourceBatchQueryService final : public IResourceBatchQueries, public Handle<ResourceBatchQueryServiceBody> {
public:
    /** @brief Creates query operations over a repository.
     * @param repository Data source, which must outlive this service.
     */
    explicit ResourceBatchQueryService(const IInventoryRepository& repository);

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

    /** @brief Copying query services is disabled because they retain a repository reference. */
    ResourceBatchQueryService(const ResourceBatchQueryService&) = delete;
    /** @brief Copy assignment is disabled because the service retains a repository reference. */
    ResourceBatchQueryService& operator=(const ResourceBatchQueryService&) = delete;
    /** @brief Destroys the query service. */
    ~ResourceBatchQueryService() override;

};

#endif
