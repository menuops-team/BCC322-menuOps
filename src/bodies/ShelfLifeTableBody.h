/**
 * @file ShelfLifeTableBody.h
 * @brief Declares the private state for ShelfLifeTable.
 */

#ifndef SHELFLIFETABLEBODY_H
#define SHELFLIFETABLEBODY_H

#include "HandleBody.h"
#include <map>

/** @brief Private shelf-life registry shared by ShelfLifeTable handles. */
struct ShelfLifeTableBody : public Body {
    std::map<int, int> shelfLifeDays; ///< Shelf-life days keyed by resource identifier.

    /** @brief Copies the full resource-to-shelf-life mapping. */
    void copyFrom(const ShelfLifeTableBody& other) {
        shelfLifeDays = other.shelfLifeDays;
    }
};

#endif
