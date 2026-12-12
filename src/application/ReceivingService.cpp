#include "ReceivingService.h"

#include "IReceivingRepository.h"
#include "BatchOpeningPolicy.h"

#include <map>
#include <stdexcept>

ReceivingService::ReceivingService(IReceivingRepository& repository)
    : repository_(repository) {}

void ReceivingService::requireActiveSupplier(int supplierId) const {
    const auto supplier = repository_.findSupplier(supplierId);
    if (!supplier) throw std::runtime_error("Supplier not found.");
    if (!supplier->canReceiveShipments()) throw std::runtime_error("Supplier is inactive.");
}

int ReceivingService::createShipment(const ShipmentDraft& draft) {
    if (draft.resources.empty()) throw std::runtime_error("Invalid shipment items.");

    requireActiveSupplier(draft.supplierId);
    const auto& receipt = draft.receiptDate;
    const Shipment shipment = Shipment::create(draft.supplierId, Date(receipt.day, receipt.month, receipt.year),
                                               draft.resources, draft.unitPurchasePrices);
    for (const auto& item : shipment.getResources()) {
        if (!repository_.findResource(item.first)) throw std::runtime_error("Resource not found.");
    }
    return repository_.insertShipment(shipment);
}

bool ReceivingService::acceptShipment(const ShipmentInspection& inspection) {
    const auto shipment = repository_.findShipment(inspection.shipmentId);
    return shipment && shipment->accept(inspection.measurements) &&
           repository_.saveShipmentAcceptance(*shipment);
}

OpenBatchesResult ReceivingService::openBatches(int shipmentId) {
    const auto shipment = repository_.findShipment(shipmentId);
    if (!shipment) return {OpenBatchesStatus::ShipmentNotFound, {}};
    const auto blocker = BatchOpeningPolicy::blocker(
        *shipment, repository_.hasBatchesForShipment(shipmentId));
    if (blocker) return {*blocker, {}};

    std::map<int, int> shelfLives;
    for (const auto& item : shipment->getResources()) {
        const int resourceId = item.first;
        const auto shelfLife = repository_.findShelfLife(resourceId);
        if (!shelfLife || *shelfLife <= 0) return {OpenBatchesStatus::MissingShelfLife, {}};
        shelfLives.emplace(resourceId, *shelfLife);
    }
    return repository_.insertBatchesForShipment(shipmentId, shipment->draftBatches(shelfLives));
}
