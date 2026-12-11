/**
 * @file InMemoryInventoryRepository.cpp
 * @brief Implements the InMemoryInventoryRepository persistence adapter.
 */

#include "InMemoryInventoryRepository.h"

#include "BatchDraftValidation.h"
#include "BurgerFactory.h"
#include "BurgerStore.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace {

/** @brief Allocates the next positive identifier after all objects currently stored. */
template <typename T>
int nextId(const std::vector<T*>& objects) {
    int largest = 0;
    for (const T* object : objects) {
        if (object != nullptr) largest = std::max(largest, object->getId());
    }
    if (largest == std::numeric_limits<int>::max()) {
        throw std::runtime_error("No identifiers available.");
    }
    return largest + 1;
}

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

/**
 * @copydoc InMemoryInventoryRepository::InMemoryInventoryRepository
 */
InMemoryInventoryRepository::InMemoryInventoryRepository(BurgerStore& store) : store_(store) {}

int InMemoryInventoryRepository::insertResource(const Resource& resource) {
    const auto name = resource.getName();
    const auto& resources = store_.getResources();
    for (const Resource* existing : resources) {
        if (existing->hasName(name)) throw std::runtime_error("Resource already exists.");
    }
    const int id = nextId(resources);
    auto saved = Resource::restore(id, name);
    store_.addResource(saved.get());
    saved.release();
    return id;
}

std::unique_ptr<Resource> InMemoryInventoryRepository::findResource(int resourceId) const {
    const Resource* resource = store_.searchResource(resourceId);
    return resource ? std::unique_ptr<Resource>(BurgerFactory::copyResource(*resource)) : nullptr;
}

/**
 * @copydoc InMemoryInventoryRepository::getResources
 */
std::vector<ResourceView> InMemoryInventoryRepository::getResources() const {
    std::vector<ResourceView> result;
    for (const Resource* resource : store_.getResources()) result.push_back(viewOf(*resource));
    return result;
}

/**
 * @copydoc InMemoryInventoryRepository::setShelfLife
 */
bool InMemoryInventoryRepository::setShelfLife(int resourceId, int days) {
    if (store_.searchResource(resourceId) == nullptr) return false;
    store_.getShelfLifeTable().setShelfLife(resourceId, days);
    return true;
}

/**
 * @copydoc InMemoryInventoryRepository::findShelfLife
 */
std::optional<int> InMemoryInventoryRepository::findShelfLife(int resourceId) const {
    const ShelfLifeTable& table = store_.getShelfLifeTable();
    if (store_.searchResource(resourceId) == nullptr || !table.containsResource(resourceId)) {
        return std::nullopt;
    }
    return table.getShelfLife(resourceId);
}

int InMemoryInventoryRepository::insertSupplier(const Supplier& supplier) {
    const auto cnpj = supplier.getCnpj();
    const auto& suppliers = store_.getSuppliers();
    for (const Supplier* existing : suppliers) {
        if (existing->getCnpj() == cnpj) throw std::runtime_error("Supplier already exists.");
    }
    const int id = nextId(suppliers);
    auto saved = Supplier::restore(id, supplier.getName(), cnpj, supplier.getContact(),
                                   supplier.getDeliveryTerms(), supplier.isActive());
    store_.addSupplier(saved.get());
    saved.release();
    return id;
}

std::unique_ptr<Supplier> InMemoryInventoryRepository::findSupplier(int supplierId) const {
    const Supplier* supplier = store_.searchSupplier(supplierId);
    return supplier ? std::unique_ptr<Supplier>(BurgerFactory::copySupplier(*supplier)) : nullptr;
}

/**
 * @copydoc InMemoryInventoryRepository::getSuppliers
 */
std::vector<SupplierView> InMemoryInventoryRepository::getSuppliers() const {
    std::vector<SupplierView> result;
    for (const Supplier* supplier : store_.getSuppliers()) result.push_back(viewOf(*supplier));
    return result;
}

/**
 * @copydoc InMemoryInventoryRepository::insertShipment
 */
int InMemoryInventoryRepository::insertShipment(const Shipment& shipment) {
    if (store_.searchSupplier(shipment.getSupplierId()) == nullptr) {
        throw std::runtime_error("Supplier not found.");
    }
    for (const auto& [resourceId, quantity] : shipment.getResources()) {
        if (store_.searchResource(resourceId) == nullptr) throw std::runtime_error("Resource not found.");
        if (!std::isfinite(quantity) || quantity <= 0.0) throw std::runtime_error("Invalid shipment items.");
    }
    const int id = nextId(store_.getShipments());
    std::unique_ptr<Shipment> saved(BurgerFactory::copyShipment(id, shipment));
    store_.addShipment(saved.get());
    saved.release();
    return id;
}

/**
 * @copydoc InMemoryInventoryRepository::findShipment
 */
std::unique_ptr<Shipment> InMemoryInventoryRepository::findShipment(int shipmentId) const {
    const Shipment* shipment = store_.searchShipment(shipmentId);
    return shipment ? std::unique_ptr<Shipment>(BurgerFactory::copyShipment(*shipment)) : nullptr;
}

/**
 * @copydoc InMemoryInventoryRepository::getShipments
 */
std::vector<ShipmentView> InMemoryInventoryRepository::getShipments() const {
    std::vector<ShipmentView> result;
    for (const Shipment* shipment : store_.getShipments()) result.push_back(viewOf(*shipment));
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

/**
 * @copydoc InMemoryInventoryRepository::hasBatchesForShipment
 */
bool InMemoryInventoryRepository::hasBatchesForShipment(int shipmentId) const {
    const auto& batches = store_.getInventory().getBatches();
    return std::any_of(batches.begin(), batches.end(), [shipmentId](const Batch& batch) {
        return batch.getShipmentId() == shipmentId;
    });
}

OpenBatchesResult InMemoryInventoryRepository::insertBatchesForShipment(
    int shipmentId, const std::vector<BatchDraft>& drafts) {
    if (hasBatchesForShipment(shipmentId)) return {OpenBatchesStatus::AlreadyOpened, {}};

    const Shipment* shipment = store_.searchShipment(shipmentId);
    if (!shipment) return {OpenBatchesStatus::ShipmentNotFound, {}};
    if (!shipment->isAccepted()) return {OpenBatchesStatus::ShipmentNotAccepted, {}};
    if (shipment->getResources().empty()) return {OpenBatchesStatus::EmptyShipment, {}};
    validateBatchDrafts(*shipment, drafts);
    for (const BatchDraft& draft : drafts) {
        const auto shelfLife = findShelfLife(draft.resourceId);
        if (!shelfLife || *shelfLife != draft.shelfLifeDays || *shelfLife <= 0) {
            return {OpenBatchesStatus::ShelfLifeChanged, {}};
        }
    }

    auto saved = store_.getInventory().getBatches();
    int largest = 0;
    for (const Batch& batch : saved) largest = std::max(largest, batch.getId());
    if (drafts.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - largest)) {
        throw std::runtime_error("No identifiers available.");
    }
    OpenBatchesResult result{OpenBatchesStatus::Opened, {}};
    result.batchIds.reserve(drafts.size());
    for (const BatchDraft& draft : drafts) {
        saved.emplace_back(++largest, draft.resourceId, draft.shipmentId, draft.quantity,
                           draft.purchasePrice, draft.expirationDate, draft.status);
        result.batchIds.push_back(largest);
    }
    store_.getInventory().getBatches().swap(saved);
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
 * @copydoc InMemoryInventoryRepository::saveBatchStatuses
 * @details Applies updates to a copied batch collection and replaces the stored
 * collection only after every requested batch identifier is found.
 */
void InMemoryInventoryRepository::saveBatchStatuses(const std::vector<Batch>& batches) {
    if (batches.empty()) return;
    auto saved = store_.getInventory().getBatches();
    std::unordered_map<int, Batch*> byId;
    byId.reserve(saved.size());
    for (Batch& batch : saved) byId.emplace(batch.getId(), &batch);
    for (const Batch& batch : batches) {
        const auto found = byId.find(batch.getId());
        if (found == byId.end()) throw std::runtime_error("Batch not found.");
        found->second->setStatus(batch.getStatus());
    }
    store_.getInventory().getBatches().swap(saved);
}
