/**
 * @file InventoryBody.h
 * @brief Declares the private state for Inventory.
 */

#ifndef INVENTORYBODY_H
#define INVENTORYBODY_H

#include "HandleBody.h"
#include <vector>
#include "Batch.h"

/** @brief Private batch collection shared by Inventory handles. */
struct InventoryBody : public Body {
    std::vector<Batch> batches; ///< Batches currently held in inventory.
};

#endif
