#include "ResourceBatchQueryService.h"

#include "BurgerStore.h"
#include "IInventoryRepository.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
#include <algorithm>
#include "bodies/ResourceBatchQueryServiceBody.h"

ResourceBatchQueryService::ResourceBatchQueryService(const BurgerStore& store)
    : pImpl_(new ResourceBatchQueryServiceBody(store)) {}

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
    for (const Resource* resource : pImpl_->store_.getResources()) {
        result.push_back({resource->getId(), resource->getName()});
    }
    return result;
}

std::vector<SupplierView> ResourceBatchQueryService::getSuppliers() const {
    if (pImpl_->inventoryRepository_) {
        return pImpl_->inventoryRepository_->getSuppliers();
    }

    std::vector<SupplierView> result;
    for (const Supplier* supplier : pImpl_->store_.getSuppliers()) {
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
    for (const Shipment* shipment : pImpl_->store_.getShipments()) {
        result.push_back({shipment->getId(), shipment->getSupplierId(),
                          shipment->getReceiptDate(), shipment->isAccepted(),
                          shipment->getResources(), shipment->getUnitPurchasePrices()});
    }
    return result;
}

std::vector<BatchView> ResourceBatchQueryService::getBatches() const {
    std::vector<BatchView> result;
    const auto saved = pImpl_->inventoryRepository_ ? pImpl_->inventoryRepository_->getBatches() : std::vector<Batch>{};
    const auto& batches = pImpl_->inventoryRepository_ ? saved : pImpl_->store_.getInventory().getBatches();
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
    const auto& allBatches = pImpl_->inventoryRepository_ ? saved : pImpl_->store_.getInventory().getBatches();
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
