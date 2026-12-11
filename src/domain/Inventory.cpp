/**
 * @file Inventory.cpp
 * @brief Implements the inventory operations used to manage batches.
 */

#include "Inventory.h"
#include "bodies/InventoryBody.h"

#include <stdexcept>
#include <unordered_map>

using namespace std;

/**
 * @brief Constructs Inventory and initializes the object.
 */
Inventory::Inventory() {}

/**
 * @brief Constructs Inventory and initializes the object.
 */
Inventory::Inventory(const std::vector<Batch>& batches) : Inventory() {
    pImpl_->batches = batches;
}

/**
 * @brief Constructs Inventory and copies the existing state into the new object.
 */
Inventory::Inventory(const Inventory& other) : Inventory() {
    pImpl_->batches = other.pImpl_->batches;
}

/**
 * @copydoc Inventory::operator=
 */
Inventory& Inventory::operator=(const Inventory& other) {
    Inventory copy(other);
    std::swap(pImpl_, copy.pImpl_);
    return *this;
}

/**
 * @copydoc Inventory::~Inventory
 */
Inventory::~Inventory() = default;

/**
 * @copydoc Inventory::addBatch
 */
void Inventory::addBatch(const Batch& batch) {
    pImpl_->batches.push_back(batch);
}

/** @copydoc Inventory::addBatches */
void Inventory::addBatches(const std::vector<Batch>& batches) {
    auto replacement = pImpl_->batches;
    replacement.insert(replacement.end(), batches.begin(), batches.end());
    pImpl_->batches.swap(replacement);
}

/** @copydoc Inventory::updateBatchStatuses */
void Inventory::updateBatchStatuses(const std::vector<Batch>& batches) {
    auto replacement = pImpl_->batches;
    std::unordered_map<int, Batch*> byId;
    byId.reserve(replacement.size());
    for (Batch& batch : replacement) byId.emplace(batch.getId(), &batch);

    for (const Batch& batch : batches) {
        const auto found = byId.find(batch.getId());
        if (found == byId.end()) throw std::runtime_error("Batch not found.");
        found->second->setStatus(batch.getStatus());
    }

    pImpl_->batches.swap(replacement);
}

/**
 * @copydoc Inventory::removeBatch
 */
bool Inventory::removeBatch(int index) {
    if (index < 0 || index >= (int) pImpl_->batches.size()) {
        return false;
    }
    pImpl_->batches.erase(pImpl_->batches.begin() + index);
    return true;
}

/**
 * @brief Returns the Batches collection or domain component.
 */
/**
 * @brief Returns the Batches collection or domain component.
 */
const vector<Batch>& Inventory::getBatches() const {
    return pImpl_->batches;
}

/**
 * @copydoc Inventory::getBatchCount
 */
int Inventory::getBatchCount() const {
    return pImpl_->batches.size();
}

/**
 * @copydoc Inventory::isEmpty
 */
bool Inventory::isEmpty() const {
    return pImpl_->batches.empty();
}

/**
 * @copydoc Inventory::clear
 */
void Inventory::clear() {
    pImpl_->batches.clear();
}
