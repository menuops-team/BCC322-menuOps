/**
 * @file ResourceBatchService.cpp
 * @brief Provides a single entry point for all inventory commands.
 */

#include "ResourceBatchService.h"

#include "IInventoryRepository.h"

ResourceBatchService::ResourceBatchService(IInventoryRepository& repository)
    : catalog_(repository), suppliers_(repository), receiving_(repository), stock_(repository) {}

int ResourceBatchService::createResource(const std::string& name) {
    return catalog_.createResource(name);
}

int ResourceBatchService::createSupplier(const std::string& name, const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    return suppliers_.createSupplier(name, cnpj, contact, deliveryTerms);
}

int ResourceBatchService::createShipment(const ShipmentDraft& draft) {
    return receiving_.createShipment(draft);
}

bool ResourceBatchService::acceptShipment(const ShipmentInspection& inspection) {
    return receiving_.acceptShipment(inspection);
}

OpenBatchesResult ResourceBatchService::openBatches(int shipmentId) {
    return receiving_.openBatches(shipmentId);
}

void ResourceBatchService::setShelfLife(int resourceId, int days) {
    stock_.setShelfLife(resourceId, days);
}

void ResourceBatchService::reevaluateBatchStatus(const DateInput& today) {
    stock_.reevaluateBatchStatus(today);
}
