/**
 * @file ResourceBatchQueryService.cpp
 * @brief Implements the ResourceBatchQueryService application use cases.
 */

#include "ResourceBatchQueryService.h"

#include "IInventoryRepository.h"
#include <algorithm>
#include <map>
#include "bodies/ResourceBatchQueryServiceBody.h"

namespace {

/** @brief Holds shipment counts, accepted quantities, and purchase value for one supplier. */
struct SupplierTotals {
    int shipments = 0;
    int accepted = 0;
    double receivedQuantity = 0.0;
    double purchasedValue = 0.0;
};

/**
 * @brief Accumulates shipment metrics by supplier.
 * @details Unknown suppliers are ignored. Quantity and value are accumulated
 * only from accepted shipments; shipments without a recorded price add no value.
 */
std::map<int, SupplierTotals> consolidateShipments(const std::vector<SupplierView>& suppliers,
                                                    const std::vector<ShipmentView>& shipments) {
    std::map<int, SupplierTotals> totals;
    for (const SupplierView& supplier : suppliers) totals[supplier.id];
    for (const ShipmentView& shipment : shipments) {
        auto found = totals.find(shipment.supplierId);
        if (found == totals.end()) continue;
        SupplierTotals& total = found->second;
        ++total.shipments;
        if (!shipment.accepted) continue;
        ++total.accepted;
        for (const auto& item : shipment.resources) {
            const auto price = shipment.unitPurchasePrices.find(item.first);
            const double unitPrice = price != shipment.unitPurchasePrices.end() ? price->second : 0.0;
            total.receivedQuantity += item.second;
            total.purchasedValue += item.second * unitPrice;
        }
    }
    return totals;
}

double rate(int part, int whole) {
    return whole > 0 ? static_cast<double>(part) / whole : 0.0;
}

} // namespace

/** @copydoc ResourceBatchQueryService::ResourceBatchQueryService */
ResourceBatchQueryService::ResourceBatchQueryService(const IInventoryRepository& repository) {
    pImpl_->inventoryRepository_ = &repository;
}

/**
 * @copydoc ResourceBatchQueryService::~ResourceBatchQueryService
 */
ResourceBatchQueryService::~ResourceBatchQueryService() = default;

/**
 * @copydoc ResourceBatchQueryService::getResources
 */
std::vector<ResourceView> ResourceBatchQueryService::getResources() const {
    return pImpl_->inventoryRepository_->getResources();
}

/**
 * @copydoc ResourceBatchQueryService::getSuppliers
 */
std::vector<SupplierView> ResourceBatchQueryService::getSuppliers() const {
    return pImpl_->inventoryRepository_->getSuppliers();
}

/**
 * @copydoc ResourceBatchQueryService::getShipments
 */
std::vector<ShipmentView> ResourceBatchQueryService::getShipments() const {
    return pImpl_->inventoryRepository_->getShipments();
}

/**
 * @copydoc ResourceBatchQueryService::getBatches
 */
std::vector<BatchView> ResourceBatchQueryService::getBatches() const {
    std::vector<BatchView> result;
    const auto batches = pImpl_->inventoryRepository_->getBatches();
    for (const Batch& batch : batches) {
        result.push_back({batch.getId(), batch.getResourceId(), batch.getShipmentId(),
                          batch.getQuantity(), batch.getPurchasePrice(),
                          batch.getExpirationDate(), batch.getStatus()});
    }
    return result;
}

/**
 * @copydoc ResourceBatchQueryService::getPriorityBatches
 * @details Excludes unusable batches and sorts the remainder by expiry date,
 * then by batch identifier.
 */
std::vector<BatchView> ResourceBatchQueryService::getPriorityBatches() const {
    std::vector<Batch> batches;
    const auto allBatches = pImpl_->inventoryRepository_->getBatches();
    for (const Batch& batch : allBatches) {
        if (batch.isUsable()) batches.push_back(batch);
    }
    std::sort(batches.begin(), batches.end(), [](const Batch& left, const Batch& right) {
        if (left.getExpirationDate() == right.getExpirationDate()) {
            return left.getId() < right.getId();
        }
        return left.getExpirationDate() < right.getExpirationDate();
    });

    std::vector<BatchView> result;
    for (const Batch& batch : batches) {
        result.push_back({batch.getId(), batch.getResourceId(), batch.getShipmentId(),
                          batch.getQuantity(), batch.getPurchasePrice(),
                          batch.getExpirationDate(), batch.getStatus()});
    }
    return result;
}

/**
 * @copydoc ResourceBatchQueryService::getSupplierPerformanceReport
 * @details Includes all suppliers, but counts received quantity and value only
 * from accepted shipments.
 */
std::vector<SupplierPerformanceView> ResourceBatchQueryService::getSupplierPerformanceReport() const {
    const std::vector<SupplierView> suppliers = getSuppliers();
    const std::map<int, SupplierTotals> totals = consolidateShipments(suppliers, getShipments());

    std::vector<SupplierPerformanceView> result;
    for (const SupplierView& supplier : suppliers) {
        const SupplierTotals& total = totals.at(supplier.id);
        result.push_back({supplier.id, supplier.name, total.shipments, total.accepted,
                          total.receivedQuantity, total.purchasedValue,
                          rate(total.accepted, total.shipments)});
    }
    return result;
}

/**
 * @copydoc ResourceBatchQueryService::rankSuppliersByPurchasedValue
 * @details Orders by purchased value descending and breaks ties by supplier
 * identifier; positions remain consecutive when values tie.
 */
std::vector<SupplierRankingView> ResourceBatchQueryService::rankSuppliersByPurchasedValue() const {
    std::vector<SupplierPerformanceView> report = getSupplierPerformanceReport();
    std::sort(report.begin(), report.end(),
              [](const SupplierPerformanceView& left, const SupplierPerformanceView& right) {
        if (left.purchasedValue == right.purchasedValue) return left.supplierId < right.supplierId;
        return left.purchasedValue > right.purchasedValue;
    });

    double grandTotal = 0.0;
    for (const SupplierPerformanceView& entry : report) grandTotal += entry.purchasedValue;

    std::vector<SupplierRankingView> result;
    int position = 1;
    for (const SupplierPerformanceView& entry : report) {
        result.push_back({position++, entry.supplierId, entry.supplierName, entry.purchasedValue,
                          grandTotal > 0.0 ? entry.purchasedValue / grandTotal : 0.0});
    }
    return result;
}

/**
 * @copydoc ResourceBatchQueryService::compareResourcePricesBySupplier
 * @details Uses accepted shipments with positive recorded quantities and prices,
 * computes a quantity-weighted average, and orders lowest price first.
 */
std::vector<SupplierResourcePriceView> ResourceBatchQueryService::compareResourcePricesBySupplier(int resourceId) const {
    const std::vector<SupplierView> suppliers = getSuppliers();
    struct Accumulator { double quantity = 0.0; double cost = 0.0; };
    std::map<int, Accumulator> bySupplier;

    for (const ShipmentView& shipment : getShipments()) {
        if (!shipment.accepted) continue;
        const auto item = shipment.resources.find(resourceId);
        const auto price = shipment.unitPurchasePrices.find(resourceId);
        if (item == shipment.resources.end() || price == shipment.unitPurchasePrices.end()) continue;
        // Items without a recorded price (zero) must not drag the average down.
        if (item->second <= 0.0 || price->second <= 0.0) continue;
        Accumulator& acc = bySupplier[shipment.supplierId];
        acc.quantity += item->second;
        acc.cost += item->second * price->second;
    }

    std::vector<SupplierResourcePriceView> result;
    for (const SupplierView& supplier : suppliers) {
        const auto found = bySupplier.find(supplier.id);
        if (found == bySupplier.end()) continue;
        result.push_back({supplier.id, supplier.name, resourceId, found->second.quantity,
                          found->second.cost / found->second.quantity});
    }
    std::sort(result.begin(), result.end(),
              [](const SupplierResourcePriceView& left, const SupplierResourcePriceView& right) {
        if (left.weightedAveragePrice == right.weightedAveragePrice) return left.supplierId < right.supplierId;
        return left.weightedAveragePrice < right.weightedAveragePrice;
    });
    return result;
}

/**
 * @copydoc ResourceBatchQueryService::findCheapestSupplierForResource
 * @details Returns the first result from the sorted comparison, or an empty
 * optional when no supplier has a priced purchase.
 */
std::optional<SupplierResourcePriceView> ResourceBatchQueryService::findCheapestSupplierForResource(int resourceId) const {
    const std::vector<SupplierResourcePriceView> prices = compareResourcePricesBySupplier(resourceId);
    if (prices.empty()) return std::nullopt;
    return prices.front();
}

/**
 * @copydoc ResourceBatchQueryService::getShipmentAcceptanceRates
 */
std::vector<SupplierAcceptanceRateView> ResourceBatchQueryService::getShipmentAcceptanceRates() const {
    std::vector<SupplierAcceptanceRateView> result;
    for (const SupplierPerformanceView& entry : getSupplierPerformanceReport()) {
        result.push_back({entry.supplierId, entry.supplierName, entry.shipmentCount,
                          entry.acceptedShipmentCount, entry.acceptanceRate});
    }
    return result;
}
