#ifndef RESOURCE_BATCH_VIEWS_H
#define RESOURCE_BATCH_VIEWS_H

/**
 * @file ResourceBatchViews.h
 * @brief Declares read-only projections used by application queries and presentation.
 */

#include <cstddef>
#include <string>
#include <map>
#include "BatchStatus.h"
#include "Date.h"

/**
 * @brief Read-only application projections consumed by presentation adapters.
 * Identifiers in maps refer to resource identifiers unless stated otherwise.

 */
struct ResourceView {
    int id; ///< Resource identifier.
    std::string name; ///< Display name.
};

struct SupplierView {
    int id; ///< Supplier identifier.
    std::string name; ///< Supplier name.
    std::string cnpj; ///< Brazilian corporate taxpayer identifier.
    std::string contact; ///< Contact details.
    std::string deliveryTerms; ///< Agreed delivery conditions.
    bool active; ///< Whether the supplier may receive shipment requests.
};

struct ShipmentView {
    int id; ///< Shipment identifier.
    int supplierId; ///< Identifier of the supplying vendor.
    Date receiptDate; ///< Date the shipment was received.
    bool accepted; ///< Whether inspection accepted the shipment.
    std::map<int, double> resources; ///< Declared quantities keyed by resource identifier.
    std::map<int, double> unitPurchasePrices; ///< Unit prices keyed by resource identifier.
};

struct BatchView {
    int id; ///< Batch identifier.
    int resourceId; ///< Identifier of the resource in the batch.
    int shipmentId; ///< Identifier of the shipment that created the batch.
    double quantity; ///< Remaining quantity.
    double purchasePrice; ///< Purchase price per unit.
    Date expirationDate; ///< Date after which the batch is expired.
    BatchStatus status; ///< Current inventory status.
};

/**

 * @brief Consolidated performance of one supplier (Sprint backlog: relatorio de desempenho).
 * Purchased value and received quantity only consider ACCEPTED shipments.

 */
struct SupplierPerformanceView {
    int supplierId;
    std::string supplierName;
    int shipmentCount;          ///< All shipments registered for the supplier.
    int acceptedShipmentCount;  ///< Shipments accepted after inspection.
    double receivedQuantity;    ///< Sum of declared quantities of accepted shipments.
    double purchasedValue;      ///< Sum of quantity * unit price of accepted shipments.
    double acceptanceRate;      ///< acceptedShipmentCount / shipmentCount (0.0 when no shipments).
};

/** @brief Supplier position in the ranking by purchased value. */
struct SupplierRankingView {
    int position;               ///< 1-based position (ties receive consecutive positions).
    int supplierId;
    std::string supplierName;
    double purchasedValue;      ///< Total value of accepted shipments.
    double share;               ///< purchasedValue / total purchased value of all suppliers (0.0..1.0).
};

/** @brief Weighted average price paid to one supplier for one resource. */
struct SupplierResourcePriceView {
    int supplierId;
    std::string supplierName;
    int resourceId;
    double totalQuantity;       ///< Quantity bought from the supplier (accepted shipments, priced items).
    double weightedAveragePrice;///< sum(quantity * unit price) / sum(quantity).
};

/** @brief Shipment acceptance index of one supplier. */
struct SupplierAcceptanceRateView {
    int supplierId;
    std::string supplierName;
    int registeredShipments;
    int acceptedShipments;
    double acceptanceRate;      ///< acceptedShipments / registeredShipments (0.0 when none registered).
};

#endif
