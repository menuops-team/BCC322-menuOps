/**
 * @file Shipment.cpp
 * @brief Implements shipment creation, storage, and quantity tracking.
 */

#include "Shipment.h"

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

/** @copydoc Shipment::addResource */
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

bool Shipment::accept(const std::map<int, double>& measured) {
    const auto& declared = getResources();
    if (!canBeAccepted() || declared.size() != measured.size()) return false;

    for (const auto& [resourceId, quantity] : measured) {
        const auto item = declared.find(resourceId);
        if (item == declared.end() || !std::isfinite(item->second) || !std::isfinite(quantity) ||
            std::fabs(item->second - quantity) > 1e-6) {
            return false;
        }
    }

    makeUnique(pImpl_);
    pImpl_->accepted = true;
    return true;
}

Shipment Shipment::create(int supplierId, const Date& receiptDate,
    const std::map<int, double>& resources, const std::map<int, double>& unitPurchasePrices) {
    if (!receiptDate.isValid()) throw std::runtime_error("Invalid receipt date.");

    Shipment shipment(0, supplierId, receiptDate);
    for (const auto& [resourceId, quantity] : resources) {
        if (!std::isfinite(quantity) || quantity <= 0.0) {
            throw std::runtime_error("Invalid shipment items.");
        }
        shipment.addResource(resourceId, quantity);
    }
    for (const auto& [resourceId, price] : unitPurchasePrices) {
        shipment.setUnitPurchasePrice(resourceId, price);
    }
    return shipment;
}

std::unique_ptr<Shipment> Shipment::restore(int id, int supplierId, const Date& receiptDate,
    bool accepted, const std::map<int, double>& resources,
    const std::map<int, double>& unitPurchasePrices) {
    auto shipment = std::unique_ptr<Shipment>(new Shipment(id, supplierId, receiptDate));
    shipment->pImpl_->resources = resources;
    for (const auto& [resourceId, price] : unitPurchasePrices) {
        shipment->setUnitPurchasePrice(resourceId, price);
    }
    shipment->pImpl_->accepted = accepted;
    return shipment;
}

std::vector<BatchDraft> Shipment::draftBatches(const std::map<int, int>& shelfLives) const {
    if (!isAccepted()) throw std::logic_error("Shipment has not been accepted.");

    std::vector<BatchDraft> drafts;
    drafts.reserve(getResources().size());
    const Date receiptDate = getReceiptDate();
    for (const auto& [resourceId, quantity] : getResources()) {
        const int days = shelfLives.at(resourceId);
        if (days <= 0) throw std::invalid_argument("Shelf life must be positive.");
        drafts.push_back({getId(), resourceId, quantity, getUnitPurchasePrice(resourceId),
                          receiptDate.addDays(days), BatchStatus::AVAILABLE, days});
    }
    return drafts;
}

void Shipment::validateDrafts(const std::vector<BatchDraft>& drafts) const {
    const auto& items = getResources();
    if (items.size() != drafts.size()) {
        throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
    }

    const Date receiptDate = getReceiptDate();
    std::set<int> seen;
    for (const BatchDraft& draft : drafts) {
        if (draft.shipmentId != getId()) {
            throw std::invalid_argument("Batch shipment does not match.");
        }
        const auto item = items.find(draft.resourceId);
        if (item == items.end() || !seen.insert(draft.resourceId).second) {
            throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
        }
        if (draft.quantity != item->second ||
            draft.purchasePrice != getUnitPurchasePrice(draft.resourceId)) {
            throw std::invalid_argument("Batch does not match the declared shipment item.");
        }
        if (receiptDate.daysBetween(draft.expirationDate) != draft.shelfLifeDays) {
            throw std::invalid_argument("Batch expiration does not match the shipment receipt date and shelf life.");
        }
    }
}
