/**
 * @file ShelfLifeTable.cpp
 * @brief Implements the shelf-life registry behavior.
 */

#include "../include/ShelfLifeTable.h"
#include "bodies/ShelfLifeTableBody.h"
using namespace std;

ShelfLifeTable::ShelfLifeTable() : pImpl_(new ShelfLifeTableBody) {}

ShelfLifeTable::ShelfLifeTable(const ShelfLifeTable& other) : pImpl_(other.pImpl_) {}

ShelfLifeTable& ShelfLifeTable::operator=(const ShelfLifeTable& other) {
    pImpl_ = other.pImpl_;
    return *this;
}

ShelfLifeTable::~ShelfLifeTable() = default;

void ShelfLifeTable::setShelfLife(int resourceId, int days) {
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
    return pImpl_->shelfLifeDays.erase(resourceId) > 0;
}

void ShelfLifeTable::clear() {
    pImpl_->shelfLifeDays.clear();
}