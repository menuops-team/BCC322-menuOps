#ifndef RESOURCE_BATCH_VIEWS_H
#define RESOURCE_BATCH_VIEWS_H

#include <cstddef>
#include <string>
#include <map>
#include "BatchStatus.h"
#include "Date.h"

/** Read-only application projections consumed by presentation adapters. */
struct ResourceView {
    int id;
    std::string name;
};

struct SupplierView {
    int id;
    std::string name;
    std::string cnpj;
    std::string contact;
    std::string deliveryTerms;
    bool active;
};

struct ShipmentView {
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;
};

struct BatchView {
    int id;
    int resourceId;
    int shipmentId;
    double quantity;
    double purchasePrice;
    Date expirationDate;
    BatchStatus status;
};

/**
 * Consolidated performance of one supplier (Sprint backlog: relatorio de desempenho).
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

/** Supplier position in the ranking by purchased value. */
struct SupplierRankingView {
    int position;               ///< 1-based position (ties receive consecutive positions).
    int supplierId;
    std::string supplierName;
    double purchasedValue;      ///< Total value of accepted shipments.
    double share;               ///< purchasedValue / total purchased value of all suppliers (0.0..1.0).
};

/** Weighted average price paid to one supplier for one resource. */
struct SupplierResourcePriceView {
    int supplierId;
    std::string supplierName;
    int resourceId;
    double totalQuantity;       ///< Quantity bought from the supplier (accepted shipments, priced items).
    double weightedAveragePrice;///< sum(quantity * unit price) / sum(quantity).
};

/** Shipment acceptance index of one supplier. */
struct SupplierAcceptanceRateView {
    int supplierId;
    std::string supplierName;
    int registeredShipments;
    int acceptedShipments;
    double acceptanceRate;      ///< acceptedShipments / registeredShipments (0.0 when none registered).
};

#endif
