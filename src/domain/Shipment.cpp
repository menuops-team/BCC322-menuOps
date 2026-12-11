/**
 * @file Shipment.cpp
 * @brief Implements shipment creation, storage, and quantity tracking.
 */

#include "../include/Shipment.h"
#include <cmath>
#include <set>
#include <stdexcept>
#include "bodies/ShipmentBody.h"
#include "bodies/CopyOnWrite.h"
using namespace std;

/**
 * @brief Constructs Shipment and copies the existing state into the new object.
 */
Shipment::Shipment(const Shipment& other) : Handle<ShipmentBody>(other) {}

/**
 * @brief Constructs Shipment and initializes the object.
 */
Shipment::Shipment(int id, int supplierId, const Date& receiptDate) {
    pImpl_->receiptDate = receiptDate;
    pImpl_->id = id;
    pImpl_->supplierId = supplierId;
    pImpl_->accepted = false;
}

/**
 * @brief Assigns another Shipment state to this object.
 */
Shipment& Shipment::operator=(const Shipment& other) {
    Handle<ShipmentBody>::operator=(other);
    return *this;
}

/**
 * @copydoc Shipment::~Shipment
 */
Shipment::~Shipment() = default;

/**
 * @copydoc Shipment::getId
 */
int Shipment::getId() const {
    return pImpl_->id;
}

/**
 * @copydoc Shipment::getSupplierId
 */
int Shipment::getSupplierId() const {
    return pImpl_->supplierId;
}

/**
 * @copydoc Shipment::getReceiptDate
 */
Date Shipment::getReceiptDate() const {
    return pImpl_->receiptDate;
}

/**
 * @copydoc Shipment::isAccepted
 */
bool Shipment::isAccepted() const {
    return pImpl_->accepted;
}

/**
 * @copydoc Shipment::setId
 */
void Shipment::setId(int id) {
    makeUnique(pImpl_);
    pImpl_->id = id;
}

/**
 * @copydoc Shipment::setSupplierId
 */
void Shipment::setSupplierId(int supplierId) {
    makeUnique(pImpl_);
    pImpl_->supplierId = supplierId;
}

/**
 * @copydoc Shipment::setReceiptDate
 */
void Shipment::setReceiptDate(const Date& receiptDate) {
    makeUnique(pImpl_);
    pImpl_->receiptDate = receiptDate;
}

/**
 * @copydoc Shipment::setAccepted
 */
void Shipment::setAccepted(bool accepted) {
    makeUnique(pImpl_);
    pImpl_->accepted = accepted;
}

/**
 * @brief Implements addResource for Shipment.
 */
void Shipment::addResource(int resourceId, double quantity) {
    makeUnique(pImpl_);
    pImpl_->resources[resourceId] += quantity;
}

/**
 * @copydoc Shipment::removeResource
 */
bool Shipment::removeResource(int resourceId) {
    makeUnique(pImpl_);
    pImpl_->unitPurchasePrices.erase(resourceId);
    return pImpl_->resources.erase(resourceId) > 0;
}

/**
 * @brief Implements getResources for Shipment.
 */
const std::map<int, double>& Shipment::getResources() const {
    return pImpl_->resources;
}

/**
 * @copydoc Shipment::setUnitPurchasePrice
 */
void Shipment::setUnitPurchasePrice(int resourceId, double price) {
    makeUnique(pImpl_);
    if (pImpl_->resources.find(resourceId) == pImpl_->resources.end()) {
        throw std::invalid_argument("Resource is not in the shipment.");
    }
    if (!std::isfinite(price) || price < 0.0) {
        throw std::invalid_argument("Unit purchase price must be non-negative and finite.");
    }
    pImpl_->unitPurchasePrices[resourceId] = price;
}

/**
 * @copydoc Shipment::getUnitPurchasePrice
 */
double Shipment::getUnitPurchasePrice(int resourceId) const {
    const auto price = pImpl_->unitPurchasePrices.find(resourceId);
    return price != pImpl_->unitPurchasePrices.end() ? price->second : 0.0;
}

/**
 * @brief Implements getUnitPurchasePrices for Shipment.
 */
const std::map<int, double>& Shipment::getUnitPurchasePrices() const {
    return pImpl_->unitPurchasePrices;
}

/**
 * @copydoc Shipment::canBeAccepted
 */
bool Shipment::canBeAccepted() const {
    return !pImpl_->accepted && !pImpl_->resources.empty();
}

/**
 * @copydoc Shipment::matchesMeasuredQuantities
 */
bool Shipment::matchesMeasuredQuantities(const vector<ShipmentMeasurement>& quantities) const {
    if (pImpl_->resources.empty() || pImpl_->resources.size() != quantities.size()) return false;
    std::set<int> seen;
    for (const auto& measured : quantities) {
        const auto item = pImpl_->resources.find(measured.resourceId);
        if (item == pImpl_->resources.end() || !seen.insert(measured.resourceId).second ||
            !std::isfinite(item->second) || !std::isfinite(measured.quantity) ||
            std::fabs(item->second - measured.quantity) > 1e-6) return false;
    }
    return true;
}

/**
 * @copydoc Shipment::accept
 */
void Shipment::accept() {
    makeUnique(pImpl_);
    pImpl_->accepted = true;
}
