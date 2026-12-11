#ifndef IRESOURCE_BATCH_QUERIES_H
#define IRESOURCE_BATCH_QUERIES_H

/**
 * @file IResourceBatchQueries.h
 * @brief Declares read operations for inventory data and supplier reports.
 */

#include <optional>

#include "IBatchQueries.h"
#include "IResourceQueries.h"
#include "IShipmentQueries.h"
#include "ISupplierQueries.h"

class ISupplierReports {
public:
    virtual ~ISupplierReports() = default;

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

/** Combined query port for clients that need every inventory projection. */
class IResourceBatchQueries : public IResourceQueries, public ISupplierQueries,
                              public IShipmentQueries, public IBatchQueries,
                              public ISupplierReports {
};

#endif
