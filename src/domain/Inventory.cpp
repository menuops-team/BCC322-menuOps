/**
 * @file Inventory.cpp
 * @brief Implements the inventory operations used to manage batches.
 */

#include "Inventory.h"
#include "bodies/InventoryBody.h"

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

// Copia profunda: getBatches() entrega referencia mutavel, que nao pode ser compartilhada.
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
vector<Batch>& Inventory::getBatches() {
    return pImpl_->batches;
}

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
