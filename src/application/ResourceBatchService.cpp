/**
 * @file ResourceBatchService.cpp
 * @brief Implements the core business logic for resource, shipment, and batch operations.
 */

#include "ResourceBatchService.h"
#include "BurgerFactory.h"
#include "BurgerStore.h"
#include "IInventoryRepository.h"
#include "Resource.h"
#include "Supplier.h"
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

BatchStatus statusForDate(const Batch& batch, const Date& today) {
    if (batch.getQuantity() <= 0.0) return BatchStatus::DEPLETED;

    const long daysLeft = daysBetween(today, batch.getExpirationDate());
    if (daysLeft < 0) return BatchStatus::EXPIRED;
    if (daysLeft <= NEAR_EXPIRATION_DAYS) return BatchStatus::NEAR_EXPIRATION;
    return BatchStatus::AVAILABLE;
}

/**
 * @brief Calculates the next identifier after the largest identifier in a collection.
 * @tparam T Type of the pointed-to entities.
 * @param list Collection of entity pointers.
 * @return One greater than the maximum existing identifier, or 1 for an empty list.
 */
template <typename T>
int nextId(const std::vector<T*>& list) {
    int maxId = 0;
    typename std::vector<T*>::const_iterator it;
    for (it = list.begin(); it != list.end(); ++it) {
        if (*it != nullptr && (*it)->getId() > maxId) {
            maxId = (*it)->getId();
        }
    }
    return maxId + 1;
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

ResourceBatchService::~ResourceBatchService() {}

ResourceBatchService::ResourceBatchService(BurgerStore& burger) {
    pImpl_->burgerStore = &burger;
    pImpl_->nextBatchId = 1;
}

ResourceBatchService::ResourceBatchService(BurgerStore& burger, IInventoryRepository& repository)
    : ResourceBatchService(burger) {
    pImpl_->inventoryRepository = &repository;
}

/** @details Rejects blank or duplicate names before adding a resource to the store. */
int ResourceBatchService::createResource(const std::string& name) {
    if (name.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::runtime_error("Invalid resource data.");
    }

    if (pImpl_->inventoryRepository) {
        return pImpl_->inventoryRepository->insertResource(name);
    }

    // Rejects a duplicated name.
    const std::vector<Resource*>& resources = pImpl_->burgerStore->getResources();
    std::vector<Resource*>::const_iterator it;
    for (it = resources.begin(); it != resources.end(); ++it) {
        if ((*it)->getName() == name) {
            throw std::runtime_error("Resource already exists.");
        }
    }

    const int id = nextId(resources);
    pImpl_->burgerStore->addResource(BurgerFactory::createResource(id, name));
    return id;
}

/** @details Rejects missing required data and duplicate CNPJs before storing the supplier. */
int ResourceBatchService::createSupplier(const std::string& name, const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    if (name.empty() || cnpj.empty()) {
        throw std::runtime_error("Invalid supplier data.");
    }

    if (pImpl_->inventoryRepository) {
        return pImpl_->inventoryRepository->insertSupplier(name, cnpj, contact, deliveryTerms);
    }

    const std::vector<Supplier*>& suppliers = pImpl_->burgerStore->getSuppliers();
    std::vector<Supplier*>::const_iterator it;
    for (it = suppliers.begin(); it != suppliers.end(); ++it) {
        if ((*it)->getCnpj() == cnpj) {
            throw std::runtime_error("Supplier already exists.");
        }
    }

    const int id = nextId(suppliers);
    pImpl_->burgerStore->addSupplier(BurgerFactory::createSupplier(
        id, name, cnpj, contact, deliveryTerms));
    return id;
}

void ResourceBatchService::requireActiveSupplier(int supplierId) const {
    std::optional<bool> active;
    if (pImpl_->inventoryRepository) {
        const auto supplier = pImpl_->inventoryRepository->findSupplier(supplierId);
        if (supplier) {
            active = supplier->active;
        }
    } else if (const Supplier* supplier = pImpl_->burgerStore->searchSupplier(supplierId)) {
        active = supplier->canReceiveShipments();
    }

    if (!active.has_value()) {
        throw std::runtime_error("Supplier not found.");
    }
    if (!*active) {
        throw std::runtime_error("Supplier is inactive.");
    }
}

/** @details The supplier must exist and be active, and the receipt date must be valid. */
int ResourceBatchService::createShipment(int supplierId, const Date& receiptDate) {
    return createShipment(BurgerFactory::createShipmentDraft(0, supplierId, receiptDate));
}

/**
 * @details Validates the supplier, date, resource identifiers and quantities before storage.
 *          The service stores a copy and assigns it a new identifier; failures store nothing.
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
int ResourceBatchService::createShipment(const Shipment& shipment) {
    requireActiveSupplier(shipment.getSupplierId());
    if (!shipment.getReceiptDate().isValid()) 
        throw std::runtime_error("Invalid receipt date.");

    const std::map<int, double>& items = shipment.getResources();
    std::map<int, double>::const_iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        const bool resourceExists = pImpl_->inventoryRepository
            ? pImpl_->inventoryRepository->findResource(it->first).has_value()
            : pImpl_->burgerStore->searchResource(it->first) != nullptr;
        if (!resourceExists) {
            throw std::runtime_error("Resource not found.");
        }
        if (!std::isfinite(it->second) || it->second <= 0.0) {
            throw std::runtime_error("Invalid shipment items.");
        }
    }

    if (pImpl_->inventoryRepository) {
        return pImpl_->inventoryRepository->insertShipment(shipment);
    }

    const int id = nextId(pImpl_->burgerStore->getShipments());
    pImpl_->burgerStore->addShipment(BurgerFactory::copyShipment(id, shipment));
    return id;
}

/** @details Acceptance occurs only when the shipment is pending and every measured quantity matches. */
bool ResourceBatchService::acceptShipment(int shipmentId,
                                          const std::vector<double>& measuredQuantities) {
    const auto saved = pImpl_->inventoryRepository ? pImpl_->inventoryRepository->findShipment(shipmentId) : nullptr;
    Shipment* shipment = pImpl_->inventoryRepository ? saved.get() : pImpl_->burgerStore->searchShipment(shipmentId);
    if (shipment == nullptr || !shipment->canBeAccepted()) return false;
    if (!shipment->matchesMeasuredQuantities(measuredQuantities)) return false;
    shipment->accept();
    return !pImpl_->inventoryRepository || pImpl_->inventoryRepository->saveShipmentAcceptance(shipmentId);
}

std::optional<int> ResourceBatchService::findResourceShelfLife(int resourceId) const {
    if (pImpl_->inventoryRepository) {
        return pImpl_->inventoryRepository->findShelfLife(resourceId);
    }
    const ShelfLifeTable& table = pImpl_->burgerStore->getShelfLifeTable();
    if (!pImpl_->burgerStore->searchResource(resourceId) || !table.containsResource(resourceId)) {
        return std::nullopt;
    }
    return table.getShelfLife(resourceId);
}

/**
 * @details Expiration is calculated from the receipt date and each resource's shelf life.
 *          All items are validated before any batch is stored, so creation is all-or-nothing.
 */
std::vector<int> ResourceBatchService::openBatches(int shipmentId) {
    std::vector<int> ids;

    const auto saved = pImpl_->inventoryRepository ? pImpl_->inventoryRepository->findShipment(shipmentId) : nullptr;
    const Shipment* shipment = pImpl_->inventoryRepository ? saved.get() : pImpl_->burgerStore->searchShipment(shipmentId);
    if (shipment == nullptr) return ids;
    if (!shipment->isAccepted()) {
        throw std::runtime_error("Shipment has not been accepted.");
    }

    if (pImpl_->inventoryRepository) {
        if (pImpl_->inventoryRepository->hasBatchesForShipment(shipmentId)) return ids;
    } else {
        const auto& existing = pImpl_->burgerStore->getInventory().getBatches();
        if (std::any_of(existing.begin(), existing.end(), [shipmentId](const Batch& batch) {
                return batch.getShipmentId() == shipmentId;
            })) return ids;
    }

    const std::map<int, double>& items = shipment->getResources();
    if (items.empty()) return ids;

    const Date receipt = shipment->getReceiptDate();
    std::vector<int> shelfLives;
    shelfLives.reserve(items.size());
    for (const auto& [resourceId, quantity] : items) {
        const auto shelfLife = findResourceShelfLife(resourceId);
        if (quantity <= 0.0 || !shelfLife || *shelfLife <= 0) return ids;
        shelfLives.push_back(*shelfLife);
    }

    // Stage the batches until every item has been validated.
    std::vector<Batch> created;
    created.reserve(items.size());
    int batchId = pImpl_->nextBatchId;
    auto shelfLife = shelfLives.cbegin();
    for (const auto& [resourceId, quantity] : items) {
        created.emplace_back(batchId++, resourceId, shipmentId, quantity,
                             shipment->getUnitPurchasePrice(resourceId), addDays(receipt, *shelfLife),
                             BatchStatus::AVAILABLE);
        ++shelfLife;
    }

    if (pImpl_->inventoryRepository) {
        return pImpl_->inventoryRepository->insertBatchesForShipment(shipmentId, created);
    }

    Inventory& inventory = pImpl_->burgerStore->getInventory();
    std::vector<Batch>::const_iterator cit;
    for (cit = created.begin(); cit != created.end(); ++cit) {
        inventory.addBatch(*cit);
        ids.push_back(cit->getId());
    }
    pImpl_->nextBatchId = batchId;

    return ids;
}

/** @details Rejects unknown resources and non-positive shelf-life periods. */
void ResourceBatchService::setShelfLife(int resourceId, int days) {
    if (pImpl_->inventoryRepository) {
        if (days <= 0) {
            throw std::runtime_error("Shelf life must be positive.");
        }
        if (!pImpl_->inventoryRepository->setShelfLife(resourceId, days)) {
            throw std::runtime_error("Resource not found.");
        }
        return;
    }
    if (pImpl_->burgerStore->searchResource(resourceId) == nullptr) {
        throw std::runtime_error("Resource not found.");
    }
    if (days <= 0) {
        throw std::runtime_error("Shelf life must be positive.");
    }
    pImpl_->burgerStore->getShelfLifeTable().setShelfLife(resourceId, days);
}
/** @details Recalculates depleted, expired, near-expiration and available batch states. */
void ResourceBatchService::reevaluateBatchStatus(const Date& today) {
    if (!today.isValid()) return;

    auto saved = pImpl_->inventoryRepository ? pImpl_->inventoryRepository->getBatches() : std::vector<Batch>{};
    auto& batches = pImpl_->inventoryRepository ? saved : pImpl_->burgerStore->getInventory().getBatches();
    for (Batch& batch : batches) {
        batch.setStatus(statusForDate(batch, today));
    }
    if (pImpl_->inventoryRepository) {
        pImpl_->inventoryRepository->saveBatchStatuses(batches);
    }
}

/** @details Sorts usable batches by expiration date, then by identifier to break ties. */
std::vector<Batch> ResourceBatchService::getPriorityBatches() const {
    const auto saved = pImpl_->inventoryRepository ? pImpl_->inventoryRepository->getBatches() : std::vector<Batch>{};
    const auto& all = pImpl_->inventoryRepository ? saved : pImpl_->burgerStore->getInventory().getBatches();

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
