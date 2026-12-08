/**
 * @file Batch.cpp
 * @brief Implements the batch lifecycle and validation logic.
 */

#include "Batch.h"

#include <cmath>
#include <stdexcept>
#include "bodies/BatchBody.h"
#include "bodies/CopyOnWrite.h"

using namespace std;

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

Batch::Batch(const Batch& other) : Handle<BatchBody>(other) {}

Batch& Batch::operator=(const Batch& other) {
    Handle<BatchBody>::operator=(other);
    return *this;
}

Batch::~Batch() = default;

int Batch::getId() const {
    return pImpl_->id;
}

int Batch::getResourceId() const {
    return pImpl_->resourceId;
}

int Batch::getShipmentId() const {
    return pImpl_->shipmentId;
}

double Batch::getQuantity() const {
    return pImpl_->quantity;
}

double Batch::getPurchasePrice() const {
    return pImpl_->purchasePrice;
}

const Date& Batch::getExpirationDate() const {
    return pImpl_->expirationDate;
}

BatchStatus Batch::getStatus() const {
    return pImpl_->status;
}

bool Batch::isUsable() const {
    return (pImpl_->status == BatchStatus::AVAILABLE || pImpl_->status == BatchStatus::NEAR_EXPIRATION)
        && pImpl_->quantity > 0.0;
}


void Batch::setId(int id) {
    makeUnique(pImpl_);
    if (id <= 0) {
        throw invalid_argument("Batch ID must be positive");
    }
    pImpl_->id = id;
}

void Batch::setResourceId(int resourceId) {
    makeUnique(pImpl_);
    if (resourceId <= 0) {
        throw invalid_argument("Resource ID must be positive");
    }
    pImpl_->resourceId = resourceId;
}

void Batch::setShipmentId(int shipmentId) {
    makeUnique(pImpl_);
    if (shipmentId <= 0) {
        throw invalid_argument("Shipment ID must be positive");
    }
    pImpl_->shipmentId = shipmentId;
}

void Batch::setQuantity(double quantity) {
    makeUnique(pImpl_);
    if (!isfinite(quantity) || quantity <= 0.0) {
        throw invalid_argument("Batch quantity must be positive and finite");
    }
    pImpl_->quantity = quantity;
}

void Batch::setPurchasePrice(double price) {
    makeUnique(pImpl_);
    if (!isfinite(price) || price < 0.0) {
        throw invalid_argument("Batch purchase price must be non-negative and finite");
    }
    pImpl_->purchasePrice = price;
}

void Batch::setExpirationDate(const Date& date) {
    makeUnique(pImpl_);
    if (!date.isValid()) {
        throw invalid_argument("Batch expiration date must be valid");
    }
    pImpl_->expirationDate = date;
}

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
