#include "ResourceBatchQueryService.h"

#include "IInventoryRepository.h"
#include <algorithm>
#include <map>
#include "bodies/ResourceBatchQueryServiceBody.h"

namespace {

/** Totals accumulated per supplier from its registered shipments. */
struct SupplierTotals {
    int shipments = 0;
    int accepted = 0;
    double receivedQuantity = 0.0;
    double purchasedValue = 0.0;
};

/** Accumulates every shipment into the totals of its supplier (shipments of unknown suppliers are ignored). */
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

ResourceBatchQueryService::ResourceBatchQueryService(const IInventoryRepository& repository) {
    pImpl_->inventoryRepository_ = &repository;
}

ResourceBatchQueryService::~ResourceBatchQueryService() = default;

std::vector<ResourceView> ResourceBatchQueryService::getResources() const {
    return pImpl_->inventoryRepository_->getResources();
}

std::vector<SupplierView> ResourceBatchQueryService::getSuppliers() const {
    return pImpl_->inventoryRepository_->getSuppliers();
}

std::vector<ShipmentView> ResourceBatchQueryService::getShipments() const {
    return pImpl_->inventoryRepository_->getShipments();
}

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

std::optional<SupplierResourcePriceView> ResourceBatchQueryService::findCheapestSupplierForResource(int resourceId) const {
    const std::vector<SupplierResourcePriceView> prices = compareResourcePricesBySupplier(resourceId);
    if (prices.empty()) return std::nullopt;
    return prices.front();
}

std::vector<SupplierAcceptanceRateView> ResourceBatchQueryService::getShipmentAcceptanceRates() const {
    std::vector<SupplierAcceptanceRateView> result;
    for (const SupplierPerformanceView& entry : getSupplierPerformanceReport()) {
        result.push_back({entry.supplierId, entry.supplierName, entry.shipmentCount,
                          entry.acceptedShipmentCount, entry.acceptanceRate});
    }
    return result;
}
