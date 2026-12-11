/**
 * @file ResourceBatchService.cpp
 * @brief Coordinates inventory commands through domain entities and the repository.
 */

#include "ResourceBatchService.h"

#include "IInventoryRepository.h"

#include <map>
#include <stdexcept>

namespace {

Date toDate(const DateInput& input) {
    return Date(input.day, input.month, input.year);
}

} // namespace

ResourceBatchService::ResourceBatchService(IInventoryRepository& repository)
    : repository_(repository) {}

int ResourceBatchService::createResource(const std::string& name) {
    return repository_.insertResource(Resource::create(name));
}

int ResourceBatchService::createSupplier(const std::string& name, const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    return repository_.insertSupplier(Supplier::create(name, cnpj, contact, deliveryTerms));
}

/**
 * @brief Implements requireActiveSupplier for ResourceBatchService.
 */
void ResourceBatchService::requireActiveSupplier(int supplierId) const {
    const auto supplier = repository_.findSupplier(supplierId);
    if (!supplier) throw std::runtime_error("Supplier not found.");
    if (!supplier->canReceiveShipments()) throw std::runtime_error("Supplier is inactive.");
}

int ResourceBatchService::createShipment(int supplierId, const DateInput& receiptDate) {
    requireActiveSupplier(supplierId);
    return repository_.insertShipment(Shipment::create(supplierId, toDate(receiptDate)));
}

int ResourceBatchService::createShipment(const ShipmentDraft& draft) {
    if (draft.resources.empty()) throw std::runtime_error("Invalid shipment items.");

    requireActiveSupplier(draft.supplierId);
    const Shipment shipment = Shipment::create(draft.supplierId, toDate(draft.receiptDate),
                                               draft.resources, draft.unitPurchasePrices);
    for (const auto& item : shipment.getResources()) {
        if (!repository_.findResource(item.first)) throw std::runtime_error("Resource not found.");
    }
    return repository_.insertShipment(shipment);
}

bool ResourceBatchService::acceptShipment(const ShipmentInspection& inspection) {
    const auto shipment = repository_.findShipment(inspection.shipmentId);
    return shipment && shipment->accept(inspection.measurements) &&
           repository_.saveShipmentAcceptance(*shipment);
}

OpenBatchesResult ResourceBatchService::openBatches(int shipmentId) {
    const auto shipment = repository_.findShipment(shipmentId);
    if (!shipment) return {OpenBatchesStatus::ShipmentNotFound, {}};
    if (!shipment->isAccepted()) return {OpenBatchesStatus::ShipmentNotAccepted, {}};
    if (repository_.hasBatchesForShipment(shipmentId)) return {OpenBatchesStatus::AlreadyOpened, {}};
    if (shipment->getResources().empty()) return {OpenBatchesStatus::EmptyShipment, {}};

    std::map<int, int> shelfLives;
    for (const auto& item : shipment->getResources()) {
        const int resourceId = item.first;
        const auto shelfLife = repository_.findShelfLife(resourceId);
        if (!shelfLife || *shelfLife <= 0) return {OpenBatchesStatus::MissingShelfLife, {}};
        shelfLives.emplace(resourceId, *shelfLife);
    }
    return repository_.insertBatchesForShipment(shipmentId, shipment->draftBatches(shelfLives));
}

void ResourceBatchService::setShelfLife(int resourceId, int days) {
    if (days <= 0) throw std::runtime_error("Shelf life must be positive.");
    if (!repository_.setShelfLife(resourceId, days)) {
        throw std::runtime_error("Resource not found.");
    }
}

void ResourceBatchService::reevaluateBatchStatus(const DateInput& today) {
    const Date date = toDate(today);
    if (!date.isValid()) return;

    auto batches = repository_.getBatchEntities();
    for (Batch& batch : batches) {
        batch.setStatus(batch.statusAt(date));
    }
    repository_.saveBatchStatuses(batches);
}
