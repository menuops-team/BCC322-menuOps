/**
 * @file InMemoryInventoryRepository.cpp
 * @brief Implements the InMemoryInventoryRepository persistence adapter.
 */

#include "InMemoryInventoryRepository.h"

#include "BurgerFactory.h"
#include "BurgerStore.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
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

/**
 * @copydoc InMemoryInventoryRepository::insertResource
 */
int InMemoryInventoryRepository::insertResource(const std::string& name) {
    const auto& resources = store_.getResources();
    for (const Resource* resource : resources) {
        if (resource->getName() == name) throw std::runtime_error("Resource already exists.");
    }
    const int id = nextId(resources);
    std::unique_ptr<Resource> resource(BurgerFactory::createResource(id, name));
    store_.addResource(resource.get());
    resource.release();
    return id;
}

/**
 * @copydoc InMemoryInventoryRepository::findResource
 */
std::optional<ResourceView> InMemoryInventoryRepository::findResource(int resourceId) const {
    const Resource* resource = store_.searchResource(resourceId);
    return resource ? std::optional<ResourceView>(viewOf(*resource)) : std::nullopt;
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

/**
 * @copydoc InMemoryInventoryRepository::insertSupplier
 */
int InMemoryInventoryRepository::insertSupplier(const std::string& name, const std::string& cnpj,
                                                const std::string& contact,
                                                const std::string& deliveryTerms) {
    const auto& suppliers = store_.getSuppliers();
    for (const Supplier* supplier : suppliers) {
        if (supplier->getCnpj() == cnpj) throw std::runtime_error("Supplier already exists.");
    }
    const int id = nextId(suppliers);
    std::unique_ptr<Supplier> supplier(BurgerFactory::createSupplier(id, name, cnpj, contact, deliveryTerms));
    store_.addSupplier(supplier.get());
    supplier.release();
    return id;
}

/**
 * @copydoc InMemoryInventoryRepository::findSupplier
 */
std::optional<SupplierView> InMemoryInventoryRepository::findSupplier(int supplierId) const {
    const Supplier* supplier = store_.searchSupplier(supplierId);
    return supplier ? std::optional<SupplierView>(viewOf(*supplier)) : std::nullopt;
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

/**
 * @copydoc InMemoryInventoryRepository::saveShipmentAcceptance
 */
bool InMemoryInventoryRepository::saveShipmentAcceptance(int shipmentId) {
    Shipment* shipment = store_.searchShipment(shipmentId);
    if (shipment == nullptr || !shipment->canBeAccepted()) return false;
    shipment->accept();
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

/**
 * @copydoc InMemoryInventoryRepository::insertBatchesForShipment
 * @details Validates one batch per declared shipment item, stages the updated
 * collection, and swaps it into the store only after every batch is prepared.
 */
std::vector<int> InMemoryInventoryRepository::insertBatchesForShipment(
    int shipmentId, const std::vector<Batch>& batches) {
    if (batches.empty() || hasBatchesForShipment(shipmentId)) return {};

    const Shipment* shipment = store_.searchShipment(shipmentId);
    if (shipment == nullptr || !shipment->isAccepted() || shipment->getResources().size() != batches.size()) {
        throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
    }

    std::set<int> resources;
    for (const Batch& batch : batches) {
        if (batch.getShipmentId() != shipmentId) throw std::invalid_argument("Batch shipment does not match.");
        if (shipment->getResources().count(batch.getResourceId()) == 0 ||
            !resources.insert(batch.getResourceId()).second) {
            throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
        }
    }

    auto saved = store_.getInventory().getBatches();
    int largest = 0;
    for (const Batch& batch : saved) largest = std::max(largest, batch.getId());
    if (batches.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - largest)) {
        throw std::runtime_error("No identifiers available.");
    }
    std::vector<int> ids;
    ids.reserve(batches.size());
    for (const Batch& batch : batches) {
        Batch copy(batch);
        copy.setId(++largest);
        saved.push_back(copy);
        ids.push_back(largest);
    }
    store_.getInventory().getBatches().swap(saved);
    return ids;
}

/**
 * @copydoc InMemoryInventoryRepository::getBatches
 */
std::vector<Batch> InMemoryInventoryRepository::getBatches() const {
    return store_.getInventory().getBatches();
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
