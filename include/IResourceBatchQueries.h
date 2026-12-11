#ifndef IRESOURCE_BATCH_QUERIES_H
#define IRESOURCE_BATCH_QUERIES_H

/**
 * @file IResourceBatchQueries.h
 * @brief Declares read operations for inventory data and supplier reports.
 */

#include <optional>
#include <vector>
#include "ResourceBatchViews.h"

/** @brief Read port exposing presentation-friendly snapshots of current application state. */
class IResourceBatchQueries {
public:
    /** @brief Destroys the query port through its interface. */
    virtual ~IResourceBatchQueries() = default;

    /** @brief Returns snapshots of all registered resources. */
    virtual std::vector<ResourceView> getResources() const = 0;
    /** @brief Returns snapshots of all registered suppliers. */
    virtual std::vector<SupplierView> getSuppliers() const = 0;
    /** @brief Returns snapshots of all registered shipments. */
    virtual std::vector<ShipmentView> getShipments() const = 0;
    /** @brief Returns snapshots of all inventory batches. */
    virtual std::vector<BatchView> getBatches() const = 0;
    /** @brief Returns usable batches ordered for consumption, earliest expiration first. */
    virtual std::vector<BatchView> getPriorityBatches() const = 0;

    /** @brief Per-supplier report: shipments, accepted shipments, received quantity, purchased value and acceptance rate. */
    virtual std::vector<SupplierPerformanceView> getSupplierPerformanceReport() const = 0;

    /** @brief Suppliers ordered by the total value of accepted shipments (highest first). */
    virtual std::vector<SupplierRankingView> rankSuppliersByPurchasedValue() const = 0;

    /** @brief Weighted average price paid to each supplier for a resource, cheapest first. */
    virtual std::vector<SupplierResourcePriceView> compareResourcePricesBySupplier(int resourceId) const = 0;

    /** @brief Supplier with the lowest weighted average price for a resource; empty when there is no priced purchase. */
    virtual std::optional<SupplierResourcePriceView> findCheapestSupplierForResource(int resourceId) const = 0;

    /** @brief Proportion of accepted shipments over registered shipments, for every supplier. */
    virtual std::vector<SupplierAcceptanceRateView> getShipmentAcceptanceRates() const = 0;
};

#endif
