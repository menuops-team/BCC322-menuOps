/**
 * @file ShelfLifeTable.cpp
 * @brief Implements the shelf-life registry behavior.
 */

#include "../include/ShelfLifeTable.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/CopyOnWrite.h"
using namespace std;

/**
 * @brief Constructs ShelfLifeTable and initializes the object.
 */
ShelfLifeTable::ShelfLifeTable() {}

/**
 * @brief Constructs ShelfLifeTable and copies the existing state into the new object.
 */
ShelfLifeTable::ShelfLifeTable(const ShelfLifeTable& other) : Handle<ShelfLifeTableBody>(other) {}

ShelfLifeTable& ShelfLifeTable::operator=(const ShelfLifeTable& other) {
    Handle<ShelfLifeTableBody>::operator=(other);
    return *this;
}

ShelfLifeTable::~ShelfLifeTable() = default;

void ShelfLifeTable::setShelfLife(int resourceId, int days) {
    makeUnique(pImpl_);
    pImpl_->shelfLifeDays[resourceId] = days;
}

int ShelfLifeTable::getShelfLife(int resourceId) const {
    if (pImpl_->shelfLifeDays.find(resourceId) != pImpl_->shelfLifeDays.end()) {
        return pImpl_->shelfLifeDays.at(resourceId);
    }
    return -1;
}

bool ShelfLifeTable::containsResource(int resourceId) const {
    return pImpl_->shelfLifeDays.find(resourceId) != pImpl_->shelfLifeDays.end();
}

bool ShelfLifeTable::removeResource(int resourceId) {
    makeUnique(pImpl_);
    return pImpl_->shelfLifeDays.erase(resourceId) > 0;
}

void ShelfLifeTable::clear() {
    makeUnique(pImpl_);
    pImpl_->shelfLifeDays.clear();
}
