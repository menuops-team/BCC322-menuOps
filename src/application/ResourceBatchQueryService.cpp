#include "ResourceBatchQueryService.h"

#include "BurgerStore.h"
#include "IInventoryRepository.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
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

ResourceBatchQueryService::ResourceBatchQueryService(const BurgerStore& store) {
    pImpl_->store_ = &store;
}

ResourceBatchQueryService::~ResourceBatchQueryService() = default;

ResourceBatchQueryService::ResourceBatchQueryService(const BurgerStore& store,
                                                     const IInventoryRepository& repository)
    : ResourceBatchQueryService(store) {
    pImpl_->inventoryRepository_ = &repository;
}

std::vector<ResourceView> ResourceBatchQueryService::getResources() const {
    if (pImpl_->inventoryRepository_) {
        return pImpl_->inventoryRepository_->getResources();
    }

    std::vector<ResourceView> result;
    for (const Resource* resource : pImpl_->store_->getResources()) {
        result.push_back({resource->getId(), resource->getName()});
    }
    return result;
}

std::vector<SupplierView> ResourceBatchQueryService::getSuppliers() const {
    if (pImpl_->inventoryRepository_) {
        return pImpl_->inventoryRepository_->getSuppliers();
    }

    std::vector<SupplierView> result;
    for (const Supplier* supplier : pImpl_->store_->getSuppliers()) {
        result.push_back({supplier->getId(), supplier->getName(), supplier->getCnpj(),
                          supplier->getContact(), supplier->getDeliveryTerms(),
                          supplier->isActive()});
    }
    return result;
}

std::vector<ShipmentView> ResourceBatchQueryService::getShipments() const {
    if (pImpl_->inventoryRepository_) {
        return pImpl_->inventoryRepository_->getShipments();
    }

    std::vector<ShipmentView> result;
    for (const Shipment* shipment : pImpl_->store_->getShipments()) {
        result.push_back({shipment->getId(), shipment->getSupplierId(),
                          shipment->getReceiptDate(), shipment->isAccepted(),
                          shipment->getResources(), shipment->getUnitPurchasePrices()});
    }
    return result;
}

std::vector<BatchView> ResourceBatchQueryService::getBatches() const {
    std::vector<BatchView> result;
    const auto saved = pImpl_->inventoryRepository_ ? pImpl_->inventoryRepository_->getBatches() : std::vector<Batch>{};
    const auto& batches = pImpl_->inventoryRepository_ ? saved : pImpl_->store_->getInventory().getBatches();
    for (const Batch& batch : batches) {
        result.push_back({batch.getId(), batch.getResourceId(), batch.getShipmentId(),
                          batch.getQuantity(), batch.getPurchasePrice(),
                          batch.getExpirationDate(), batch.getStatus()});
    }
    return result;
}

std::vector<BatchView> ResourceBatchQueryService::getPriorityBatches() const {
    std::vector<Batch> batches;
    const auto saved = pImpl_->inventoryRepository_ ? pImpl_->inventoryRepository_->getBatches() : std::vector<Batch>{};
    const auto& allBatches = pImpl_->inventoryRepository_ ? saved : pImpl_->store_->getInventory().getBatches();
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
