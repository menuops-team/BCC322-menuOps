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

Shipment::Shipment(const Shipment& other) : Handle<ShipmentBody>(other) {}

Shipment::Shipment(int id, int supplierId, const Date& receiptDate) {
    pImpl_->receiptDate = receiptDate;
    pImpl_->id = id;
    pImpl_->supplierId = supplierId;
    pImpl_->accepted = false;
}

Shipment& Shipment::operator=(const Shipment& other) {
    Handle<ShipmentBody>::operator=(other);
    return *this;
}

Shipment::~Shipment() = default;

int Shipment::getId() const {
    return pImpl_->id;
}

int Shipment::getSupplierId() const {
    return pImpl_->supplierId;
}

Date Shipment::getReceiptDate() const {
    return pImpl_->receiptDate;
}

bool Shipment::isAccepted() const {
    return pImpl_->accepted;
}

void Shipment::setId(int id) {
    makeUnique(pImpl_);
    pImpl_->id = id;
}

void Shipment::setSupplierId(int supplierId) {
    makeUnique(pImpl_);
    pImpl_->supplierId = supplierId;
}

void Shipment::setReceiptDate(const Date& receiptDate) {
    makeUnique(pImpl_);
    pImpl_->receiptDate = receiptDate;
}

void Shipment::setAccepted(bool accepted) {
    makeUnique(pImpl_);
    pImpl_->accepted = accepted;
}

void Shipment::addResource(int resourceId, double quantity) {
    makeUnique(pImpl_);
    pImpl_->resources[resourceId] += quantity;
}

bool Shipment::removeResource(int resourceId) {
    makeUnique(pImpl_);
    pImpl_->unitPurchasePrices.erase(resourceId);
    return pImpl_->resources.erase(resourceId) > 0;
}

const std::map<int, double>& Shipment::getResources() const {
    return pImpl_->resources;
}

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

double Shipment::getUnitPurchasePrice(int resourceId) const {
    const auto price = pImpl_->unitPurchasePrices.find(resourceId);
    return price != pImpl_->unitPurchasePrices.end() ? price->second : 0.0;
}

const std::map<int, double>& Shipment::getUnitPurchasePrices() const {
    return pImpl_->unitPurchasePrices;
}

bool Shipment::canBeAccepted() const {
    return !pImpl_->accepted && !pImpl_->resources.empty();
}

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

void Shipment::accept() {
    makeUnique(pImpl_);
    pImpl_->accepted = true;
}
