/**
 * @file Batch.cpp
 * @brief Implements the batch lifecycle and validation logic.
 */

#include "Batch.h"
#include "BatchPriority.h"

#include <cmath>
#include <stdexcept>
#include "bodies/BatchBody.h"
#include "bodies/CopyOnWrite.h"

using namespace std;

/**
 * @brief Constructs Batch and initializes the object.
 */
Batch::Batch(int id, int resourceId, int shipmentId, double quantity, double purchasePrice, 
    const Date& expirationDate, BatchStatus status) {
    setId(id);
    setResourceId(resourceId);
    setShipmentId(shipmentId);
    setQuantity(quantity);
    setPurchasePrice(purchasePrice);
    setExpirationDate(expirationDate);
    setStatus(status);
}

/**
 * @brief Constructs Batch and copies the existing state into the new object.
 */
Batch::Batch(const Batch& other) : Handle<BatchBody>(other) {}

/**
 * @copydoc Batch::operator=
 */
Batch& Batch::operator=(const Batch& other) {
    Handle<BatchBody>::operator=(other);
    return *this;
}

/**
 * @copydoc Batch::~Batch
 */
Batch::~Batch() = default;

/**
 * @copydoc Batch::getId
 */
int Batch::getId() const {
    return pImpl_->id;
}

/**
 * @copydoc Batch::getResourceId
 */
int Batch::getResourceId() const {
    return pImpl_->resourceId;
}

/**
 * @copydoc Batch::getShipmentId
 */
int Batch::getShipmentId() const {
    return pImpl_->shipmentId;
}

/**
 * @copydoc Batch::getQuantity
 */
double Batch::getQuantity() const {
    return pImpl_->quantity;
}

/**
 * @copydoc Batch::getPurchasePrice
 */
double Batch::getPurchasePrice() const {
    return pImpl_->purchasePrice;
}

/**
 * @copydoc Batch::getExpirationDate
 */
const Date& Batch::getExpirationDate() const {
    return pImpl_->expirationDate;
}

/**
 * @copydoc Batch::getStatus
 */
BatchStatus Batch::getStatus() const {
    return pImpl_->status;
}

/**
 * @copydoc Batch::isUsable
 */
bool Batch::isUsable() const {
    return BatchPriority::isUsable(getQuantity(), getStatus());
}

BatchStatus Batch::statusAt(const Date& today) const {
    constexpr int nearExpirationDays = 3;
    if (getQuantity() <= 0.0) return BatchStatus::DEPLETED;

    const auto daysLeft = today.daysBetween(getExpirationDate());
    if (daysLeft < 0) return BatchStatus::EXPIRED;
    if (daysLeft <= nearExpirationDays) return BatchStatus::NEAR_EXPIRATION;
    return BatchStatus::AVAILABLE;
}

/**
 * @copydoc Batch::setId
 */
void Batch::setId(int id) {
    makeUnique(pImpl_);
    if (id <= 0) {
        throw invalid_argument("Batch ID must be positive");
    }
    pImpl_->id = id;
}

/**
 * @copydoc Batch::setResourceId
 */
void Batch::setResourceId(int resourceId) {
    makeUnique(pImpl_);
    if (resourceId <= 0) {
        throw invalid_argument("Resource ID must be positive");
    }
    pImpl_->resourceId = resourceId;
}

/**
 * @copydoc Batch::setShipmentId
 */
void Batch::setShipmentId(int shipmentId) {
    makeUnique(pImpl_);
    if (shipmentId <= 0) {
        throw invalid_argument("Shipment ID must be positive");
    }
    pImpl_->shipmentId = shipmentId;
}

/**
 * @copydoc Batch::setQuantity
 */
void Batch::setQuantity(double quantity) {
    makeUnique(pImpl_);
    if (!isfinite(quantity) || quantity <= 0.0) {
        throw invalid_argument("Batch quantity must be positive and finite");
    }
    pImpl_->quantity = quantity;
}

/**
 * @copydoc Batch::setPurchasePrice
 */
void Batch::setPurchasePrice(double price) {
    makeUnique(pImpl_);
    if (!isfinite(price) || price < 0.0) {
        throw invalid_argument("Batch purchase price must be non-negative and finite");
    }
    pImpl_->purchasePrice = price;
}

/**
 * @copydoc Batch::setExpirationDate
 */
void Batch::setExpirationDate(const Date& date) {
    makeUnique(pImpl_);
    if (!date.isValid()) {
        throw invalid_argument("Batch expiration date must be valid");
    }
    pImpl_->expirationDate = date;
}

/**
 * @copydoc Batch::setStatus
 */
void Batch::setStatus(BatchStatus status) {
    makeUnique(pImpl_);
    switch (status) {
        case BatchStatus::AVAILABLE:
        case BatchStatus::NEAR_EXPIRATION:
        case BatchStatus::EXPIRED:
        case BatchStatus::DEPLETED:
            break;
        default:
            throw invalid_argument("Invalid batch status");
    }
    pImpl_->status = status;
}
