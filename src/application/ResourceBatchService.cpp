/**
 * @file ResourceBatchService.cpp
 * @brief Implements the core business logic for resource, shipment, and batch operations.
 */

#include "ResourceBatchService.h"
#include "BurgerFactory.h"
#include "IInventoryRepository.h"
#include "Shipment.h"
#include "ShipmentDraft.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <iterator>
#include <map>
#include "bodies/ResourceBatchServiceBody.h"

namespace {

/**
 * @brief Converts a Gregorian calendar date to a day count from the Unix epoch.
 * @param y Calendar year.
 * @param m Month number in the range 1 through 12.
 * @param d Day number in the month.
 * @return Number of days from 1970-01-01 to the given date.
 */
long daysFromCivil(int y, int m, int d) {
    y -= m <= 2;
    const long era = (y >= 0 ? y : y - 399) / 400;
    const long yoe = y - era * 400;
    const long doy = (153L * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

/**
 * @brief Converts a day count from the Unix epoch to a Gregorian date.
 * @param z Number of days from 1970-01-01.
 * @return Date represented by the day count.
 */
Date civilFromDays(long z) {
    z += 719468;
    const long era = (z >= 0 ? z : z - 146096) / 146097;
    const long doe = z - era * 146097;
    const long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long y = yoe + era * 400;
    const long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const long mp = (5 * doy + 2) / 153;
    const int d = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    const int m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    y += (m <= 2);
    return Date(d, m, static_cast<int>(y));
}

/**
 * @brief Returns a date shifted by a number of calendar days.
 * @param date Starting date.
 * @param days Number of days to add; negative values subtract days.
 * @return Shifted date.
 */
Date addDays(const Date& date, int days) {
    return civilFromDays(daysFromCivil(date.getYear(), date.getMonth(), date.getDay()) + days);
}

/** @brief Number of days within which a usable batch is considered near expiration. */
const int NEAR_EXPIRATION_DAYS = 3;

/**
 * @brief Calculates the signed number of days between two dates.
 * @param from Start date.
 * @param to End date.
 * @return Positive if @p to is later, negative if it is earlier, or zero if equal.
 */
long daysBetween(const Date& from, const Date& to) {
    return daysFromCivil(to.getYear(), to.getMonth(), to.getDay()) -
           daysFromCivil(from.getYear(), from.getMonth(), from.getDay());
}

/**
 * @brief Determines the inventory status of a batch on a reference date.
 * @details Empty batches are depleted; expired batches are expired; batches
 * expiring within the configured three-day window are near expiration.
 */
BatchStatus statusForDate(const Batch& batch, const Date& today) {
    if (batch.getQuantity() <= 0.0) return BatchStatus::DEPLETED;

    const long daysLeft = daysBetween(today, batch.getExpirationDate());
    if (daysLeft < 0) return BatchStatus::EXPIRED;
    if (daysLeft <= NEAR_EXPIRATION_DAYS) return BatchStatus::NEAR_EXPIRATION;
    return BatchStatus::AVAILABLE;
}

/**
 * @brief Checks whether a batch is eligible for consumption.
 * @param b Batch to inspect.
 * @return true if the batch is usable; otherwise false.
 */
bool isUsable(const Batch& b) {
    return b.isUsable();
}

/**
 * @brief Orders batches by first-expiring-first-out priority.
 * @param a First batch to compare.
 * @param b Second batch to compare.
 * @return true if @p a should precede @p b, using the identifier to break date ties.
 */
bool consumeBefore(const Batch& a, const Batch& b) {
    if (a.getExpirationDate() < b.getExpirationDate()) return true;
    if (b.getExpirationDate() < a.getExpirationDate()) return false;
    return a.getId() < b.getId();
}

} 

/**
 * @brief Destroys ResourceBatchService and releases its owned resources.
 */
ResourceBatchService::~ResourceBatchService() {}

/** @copydoc ResourceBatchService::ResourceBatchService */
ResourceBatchService::ResourceBatchService(IInventoryRepository& repository) {
    pImpl_->inventoryRepository = &repository;
}

/**
 * @copydoc ResourceBatchService::createResource
 * @details Rejects blank or duplicate names before adding a resource to the repository.
 */
int ResourceBatchService::createResource(const std::string& name) {
    if (name.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::runtime_error("Invalid resource data.");
    }

    return pImpl_->inventoryRepository->insertResource(name);
}

/**
 * @copydoc ResourceBatchService::createSupplier
 * @details Rejects missing required data and duplicate CNPJs before storing the supplier.
 */
int ResourceBatchService::createSupplier(const std::string& name, const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    if (name.empty() || cnpj.empty()) {
        throw std::runtime_error("Invalid supplier data.");
    }

    return pImpl_->inventoryRepository->insertSupplier(name, cnpj, contact, deliveryTerms);
}

/**
 * @brief Implements requireActiveSupplier for ResourceBatchService.
 */
void ResourceBatchService::requireActiveSupplier(int supplierId) const {
    const auto supplier = pImpl_->inventoryRepository->findSupplier(supplierId);
    if (!supplier) {
        throw std::runtime_error("Supplier not found.");
    }
    if (!supplier->active) {
        throw std::runtime_error("Supplier is inactive.");
    }
}

/**
 * @brief Creates a shipment record for the specified supplier and receipt date.
 * @details The supplier must exist and be active, and the receipt date must be valid.
 */
int ResourceBatchService::createShipment(int supplierId, const Date& receiptDate) {
    return createShipment(BurgerFactory::createShipmentDraft(0, supplierId, receiptDate));
}

/**
 * @brief Registers a shipment draft with its declared quantities and prices.
 * @details Validates the supplier, date, resource identifiers and quantities before storage.
 * The service stores a copy and assigns it a new identifier; failures store nothing.
 */
int ResourceBatchService::createShipment(const ShipmentDraft& draft) {
    if (draft.resources.empty()) {
        throw std::runtime_error("Invalid shipment items.");
    }

    Shipment shipment = BurgerFactory::createShipmentDraft(
        0, draft.supplierId, draft.receiptDate);
    for (const auto& item : draft.resources) {
        shipment.addResource(item.first, item.second);
    }
    for (const auto& [resourceId, price] : draft.unitPurchasePrices) {
        shipment.setUnitPurchasePrice(resourceId, price);
    }
    return createShipment(shipment);
}
/**
 * @brief Validates and stores an existing shipment record.
 * @details Revalidates the supplier, receipt date, declared resource identifiers, and quantities.
 */
int ResourceBatchService::createShipment(const Shipment& shipment) {
    requireActiveSupplier(shipment.getSupplierId());
    if (!shipment.getReceiptDate().isValid()) 
        throw std::runtime_error("Invalid receipt date.");

    const std::map<int, double>& items = shipment.getResources();
    std::map<int, double>::const_iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if (!pImpl_->inventoryRepository->findResource(it->first)) {
            throw std::runtime_error("Resource not found.");
        }
        if (!std::isfinite(it->second) || it->second <= 0.0) {
            throw std::runtime_error("Invalid shipment items.");
        }
    }

    return pImpl_->inventoryRepository->insertShipment(shipment);
}

/**
 * @copydoc ResourceBatchService::acceptShipment
 * @details Acceptance occurs only when the shipment is pending and every measured quantity matches.
 */
bool ResourceBatchService::acceptShipment(const ShipmentInspection& inspection) {
    const int shipmentId = inspection.shipmentId;
    const auto shipment = pImpl_->inventoryRepository->findShipment(shipmentId);
    if (shipment == nullptr || !shipment->canBeAccepted()) return false;
    if (!shipment->matchesMeasuredQuantities(inspection.measurements)) return false;
    return pImpl_->inventoryRepository->saveShipmentAcceptance(shipmentId);
}

/**
 * @copydoc ResourceBatchService::openBatches
 * @details Derives each expiration date from receipt date and shelf life.
 * Validates every item before storing any batch, so the shipment is all-or-nothing.
 */
std::vector<int> ResourceBatchService::openBatches(int shipmentId) {
    const auto shipment = pImpl_->inventoryRepository->findShipment(shipmentId);
    if (shipment == nullptr) return {};
    if (!shipment->isAccepted()) {
        throw std::runtime_error("Shipment has not been accepted.");
    }

    if (pImpl_->inventoryRepository->hasBatchesForShipment(shipmentId)) return {};

    const std::map<int, double>& items = shipment->getResources();
    if (items.empty()) return {};

    const Date receipt = shipment->getReceiptDate();
    std::vector<int> shelfLives;
    shelfLives.reserve(items.size());
    for (const auto& [resourceId, quantity] : items) {
        const auto shelfLife = pImpl_->inventoryRepository->findShelfLife(resourceId);
        if (quantity <= 0.0 || !shelfLife || *shelfLife <= 0) return {};
        shelfLives.push_back(*shelfLife);
    }

    // Stage valid batches with provisional IDs; the repository assigns the stored IDs.
    std::vector<Batch> created;
    created.reserve(items.size());
    int batchId = 1;
    auto shelfLife = shelfLives.cbegin();
    for (const auto& [resourceId, quantity] : items) {
        created.emplace_back(batchId++, resourceId, shipmentId, quantity,
                             shipment->getUnitPurchasePrice(resourceId), addDays(receipt, *shelfLife),
                             BatchStatus::AVAILABLE);
        ++shelfLife;
    }

    return pImpl_->inventoryRepository->insertBatchesForShipment(shipmentId, created);
}

/**
 * @copydoc ResourceBatchService::setShelfLife
 * @details Rejects unknown resources and non-positive shelf-life periods.
 */
void ResourceBatchService::setShelfLife(int resourceId, int days) {
    if (days <= 0) {
        throw std::runtime_error("Shelf life must be positive.");
    }
    if (!pImpl_->inventoryRepository->setShelfLife(resourceId, days)) {
        throw std::runtime_error("Resource not found.");
    }
}
/**
 * @copydoc ResourceBatchService::reevaluateBatchStatus
 * @details Recalculates depleted, expired, near-expiration and available batch states.
 */
void ResourceBatchService::reevaluateBatchStatus(const Date& today) {
    if (!today.isValid()) return;

    auto batches = pImpl_->inventoryRepository->getBatches();
    for (Batch& batch : batches) {
        batch.setStatus(statusForDate(batch, today));
    }
    pImpl_->inventoryRepository->saveBatchStatuses(batches);
}

/**
 * @copydoc ResourceBatchService::getPriorityBatches
 * @details Sorts usable batches by expiration date, then by identifier to break ties.
 */
std::vector<Batch> ResourceBatchService::getPriorityBatches() const {
    const auto all = pImpl_->inventoryRepository->getBatches();

    std::vector<Batch> result;
    std::back_insert_iterator<std::vector<Batch> > out(result);
    std::vector<Batch>::const_iterator it;
    for (it = all.begin(); it != all.end(); ++it) {
        if (isUsable(*it)) {
            *out++ = *it;
        }
    }

    std::sort(result.begin(), result.end(), consumeBefore);
    return result;
}
