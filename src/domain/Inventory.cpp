/**
 * @file Inventory.cpp
 * @brief Implements the inventory operations used to manage batches.
 */

#include "Inventory.h"
#include "bodies/InventoryBody.h"

using namespace std;

Inventory::Inventory() : pImpl_(new InventoryBody) {}

Inventory::Inventory(const std::vector<Batch>& batches) : Inventory() {
    pImpl_->batches = batches;
}

// Copia profunda: getBatches() entrega referencia mutavel, que nao pode ser compartilhada.
Inventory::Inventory(const Inventory& other) : pImpl_(new InventoryBody(*other.pImpl_)) {}

Inventory& Inventory::operator=(const Inventory& other) {
    Inventory copy(other);
    pImpl_.swap(copy.pImpl_);
    return *this;
}

Inventory::~Inventory() = default;

void Inventory::addBatch(const Batch& batch) {
    pImpl_->batches.push_back(batch);
}

bool Inventory::removeBatch(int index) {
    if (index < 0 || index >= (int) pImpl_->batches.size()) {
        return false;
    }
    pImpl_->batches.erase(pImpl_->batches.begin() + index);
    return true;
}

vector<Batch>& Inventory::getBatches() {
    return pImpl_->batches;
}

const vector<Batch>& Inventory::getBatches() const {
    return pImpl_->batches;
}

int Inventory::getBatchCount() const {
    return pImpl_->batches.size();
}

bool Inventory::isEmpty() const {
    return pImpl_->batches.empty();
}

void Inventory::clear() {
    pImpl_->batches.clear();
}
