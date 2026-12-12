/**
 * @file InMemoryInventoryRepository.cpp
 * @brief Implements the InMemoryInventoryRepository persistence adapter.
 */

#include "InMemoryInventoryRepository.h"

#include "BatchOpeningPolicy.h"
#include "BurgerFactory.h"
#include "BurgerStore.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {

/** @brief Builds the read projection for a resource entity. */
ResourceView viewOf(const Resource& resource) {
    return {resource.getId(), resource.getName()};
}

/** @brief Builds the read projection for a supplier entity. */
SupplierView viewOf(const Supplier& supplier) {
    return {supplier.getId(), supplier.getName(), supplier.getCnpj(), supplier.getContact(),
            supplier.getDeliveryTerms(), supplier.isActive()};
}

/** @brief Builds the read projection for a shipment, including declared prices. */
ShipmentView viewOf(const Shipment& shipment) {
    return {shipment.getId(), shipment.getSupplierId(), shipment.getReceiptDate(),
            shipment.isAccepted(), shipment.getResources(), shipment.getUnitPurchasePrices()};
}

} // namespace

InMemoryInventoryRepository::InMemoryInventoryRepository(BurgerStore& store) : store_(store) {}

int InMemoryInventoryRepository::insertResource(const Resource& resource) {
    const auto name = resource.getName();
    if (store_.hasResourceNamed(name)) throw std::runtime_error("Resource already exists.");
    const int id = store_.nextResourceId();
    auto saved = Resource::restore(id, name);
    store_.addResource(std::move(saved));
    return id;
}

std::unique_ptr<Resource> InMemoryInventoryRepository::findResource(int resourceId) const {
    const Resource* resource = store_.searchResource(resourceId);
    return resource ? BurgerFactory::copyResourceOwned(*resource) : nullptr;
}

std::vector<ResourceView> InMemoryInventoryRepository::getResources() const {
    std::vector<ResourceView> result;
    store_.forEachResource([&result](const Resource& resource) { result.push_back(viewOf(resource)); });
    return result;
}

bool InMemoryInventoryRepository::setShelfLife(int resourceId, int days) {
    if (store_.searchResource(resourceId) == nullptr) return false;
    store_.getShelfLifeTable().setShelfLife(resourceId, days);
    return true;
}

std::optional<int> InMemoryInventoryRepository::findShelfLife(int resourceId) const {
    const ShelfLifeTable& table = store_.getShelfLifeTable();
    if (store_.searchResource(resourceId) == nullptr || !table.containsResource(resourceId)) {
        return std::nullopt;
    }
    return table.getShelfLife(resourceId);
}

int InMemoryInventoryRepository::insertSupplier(const Supplier& supplier) {
    const auto cnpj = supplier.getCnpj();
    if (store_.hasSupplierCnpj(cnpj)) throw std::runtime_error("Supplier already exists.");
    const int id = store_.nextSupplierId();
    auto saved = Supplier::restore(id, supplier.getName(), cnpj, supplier.getContact(),
                                   supplier.getDeliveryTerms(), supplier.isActive());
    store_.addSupplier(std::move(saved));
    return id;
}

std::unique_ptr<Supplier> InMemoryInventoryRepository::findSupplier(int supplierId) const {
    const Supplier* supplier = store_.searchSupplier(supplierId);
    return supplier ? BurgerFactory::copySupplierOwned(*supplier) : nullptr;
}

std::vector<SupplierView> InMemoryInventoryRepository::getSuppliers() const {
    std::vector<SupplierView> result;
    store_.forEachSupplier([&result](const Supplier& supplier) { result.push_back(viewOf(supplier)); });
    return result;
}

int InMemoryInventoryRepository::insertShipment(const Shipment& shipment) {
    if (store_.searchSupplier(shipment.getSupplierId()) == nullptr) {
        throw std::runtime_error("Supplier not found.");
    }
    for (const auto& [resourceId, quantity] : shipment.getResources()) {
        if (store_.searchResource(resourceId) == nullptr) throw std::runtime_error("Resource not found.");
        if (!std::isfinite(quantity) || quantity <= 0.0) throw std::runtime_error("Invalid shipment items.");
    }
    const int id = store_.nextShipmentId();
    store_.addShipment(BurgerFactory::copyShipmentOwned(id, shipment));
    return id;
}

std::unique_ptr<Shipment> InMemoryInventoryRepository::findShipment(int shipmentId) const {
    const Shipment* shipment = store_.searchShipment(shipmentId);
    return shipment ? BurgerFactory::copyShipmentOwned(*shipment) : nullptr;
}

std::vector<ShipmentView> InMemoryInventoryRepository::getShipments() const {
    std::vector<ShipmentView> result;
    store_.forEachShipment([&result](const Shipment& shipment) { result.push_back(viewOf(shipment)); });
    return result;
}

bool InMemoryInventoryRepository::saveShipmentAcceptance(const Shipment& shipment) {
    Shipment* current = store_.searchShipment(shipment.getId());
    if (!current || !shipment.isAccepted() || current->isAccepted() ||
        current->getResources().empty() || current->getResources() != shipment.getResources()) {
        return false;
    }
    *current = *Shipment::restore(current->getId(), current->getSupplierId(), current->getReceiptDate(),
                                  true, current->getResources(), current->getUnitPurchasePrices());
    return true;
}

bool InMemoryInventoryRepository::hasBatchesForShipment(int shipmentId) const {
    const auto& batches = store_.getInventory().getBatches();
    return std::any_of(batches.begin(), batches.end(), [shipmentId](const Batch& batch) {
        return batch.getShipmentId() == shipmentId;
    });
}

OpenBatchesResult InMemoryInventoryRepository::insertBatchesForShipment(
    int shipmentId, const std::vector<BatchDraft>& drafts) {
    const Shipment* shipment = store_.searchShipment(shipmentId);
    if (!shipment) return {OpenBatchesStatus::ShipmentNotFound, {}};
    const auto blocker = BatchOpeningPolicy::blocker(*shipment, hasBatchesForShipment(shipmentId));
    if (blocker) return {*blocker, {}};
    shipment->validateDrafts(drafts);
    for (const BatchDraft& draft : drafts) {
        const auto shelfLife = findShelfLife(draft.resourceId);
        if (!BatchOpeningPolicy::shelfLifeUnchanged(draft, shelfLife)) {
            return {OpenBatchesStatus::ShelfLifeChanged, {}};
        }
    }

    const auto& saved = store_.getInventory().getBatches();
    std::vector<Batch> additions;
    additions.reserve(drafts.size());
    int largest = 0;
    for (const Batch& batch : saved) largest = std::max(largest, batch.getId());
    if (drafts.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - largest)) {
        throw std::runtime_error("No identifiers available.");
    }
    OpenBatchesResult result{OpenBatchesStatus::Opened, {}};
    result.batchIds.reserve(drafts.size());
    for (const BatchDraft& draft : drafts) {
        additions.emplace_back(++largest, draft.resourceId, draft.shipmentId, draft.quantity,
                           draft.purchasePrice, draft.expirationDate, draft.status);
        result.batchIds.push_back(largest);
    }
    store_.getInventory().addBatches(additions);
    return result;
}

std::vector<BatchView> InMemoryInventoryRepository::getBatches() const {
    const BurgerStore& store = store_;
    const auto& batches = store.getInventory().getBatches();
    std::vector<BatchView> result;
    result.reserve(batches.size());
    for (const Batch& batch : batches) {
        result.push_back({batch.getId(), batch.getResourceId(), batch.getShipmentId(),
                          batch.getQuantity(), batch.getPurchasePrice(),
                          batch.getExpirationDate(), batch.getStatus()});
    }
    return result;
}

std::vector<Batch> InMemoryInventoryRepository::getBatchEntities() const {
    const BurgerStore& store = store_;
    return store.getInventory().getBatches();
}

/**
 * @details Applies updates to a copied batch collection and replaces the stored
 * collection only after every requested batch identifier is found.
 */
void InMemoryInventoryRepository::saveBatchStatuses(const std::vector<Batch>& batches) {
    if (batches.empty()) return;
    store_.getInventory().updateBatchStatuses(batches);
}
