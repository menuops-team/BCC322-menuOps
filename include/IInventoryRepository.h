/**
 * @file IInventoryRepository.h
 * @brief Declares the inventory repository interface.
 */

#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

#include "Inventory.h"
#include "ShelfLifeTable.h"

/**
 * @class IInventoryRepository
 * @brief Defines access to inventory batches and resource shelf-life data.
 */
class IInventoryRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~IInventoryRepository() = default;

    /**
     * @brief Returns the mutable inventory.
     * @return Reference to the inventory managed by the repository.
     */
    virtual Inventory& getInventory() = 0;

    /**
     * @brief Returns the read-only inventory.
     * @return Constant reference to the inventory managed by the repository.
     */
    virtual const Inventory& getInventory() const = 0;

    /**
     * @brief Returns the mutable shelf-life table.
     * @return Reference to the shelf-life table managed by the repository.
     */
    virtual ShelfLifeTable& getShelfLifeTable() = 0;

    /**
     * @brief Returns the read-only shelf-life table.
     * @return Constant reference to the shelf-life table managed by the repository.
     */
    virtual const ShelfLifeTable& getShelfLifeTable() const = 0;
};

#endif