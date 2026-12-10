#ifndef IRESOURCE_BATCH_QUERIES_H
#define IRESOURCE_BATCH_QUERIES_H

#include <optional>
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

    /** Per-supplier report: shipments, accepted shipments, received quantity, purchased value and acceptance rate. */
    virtual std::vector<SupplierPerformanceView> getSupplierPerformanceReport() const = 0;

    /** Suppliers ordered by the total value of accepted shipments (highest first). */
    virtual std::vector<SupplierRankingView> rankSuppliersByPurchasedValue() const = 0;

    /** Weighted average price paid to each supplier for a resource, cheapest first. */
    virtual std::vector<SupplierResourcePriceView> compareResourcePricesBySupplier(int resourceId) const = 0;

    /** Supplier with the lowest weighted average price for a resource; empty when there is no priced purchase. */
    virtual std::optional<SupplierResourcePriceView> findCheapestSupplierForResource(int resourceId) const = 0;

    /** Proportion of accepted shipments over registered shipments, for every supplier. */
    virtual std::vector<SupplierAcceptanceRateView> getShipmentAcceptanceRates() const = 0;
};

#endif
