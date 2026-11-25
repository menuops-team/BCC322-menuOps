#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

#include "Inventory.h"
#include "ShelfLifeTable.h"

/** Interface for accessing inventory and shelf-life data. */
class IInventoryRepository {
public:
    virtual ~IInventoryRepository() = default;
    virtual Inventory& getInventory() = 0;
    virtual const Inventory& getInventory() const = 0;
    virtual ShelfLifeTable& getShelfLifeTable() = 0;
    virtual const ShelfLifeTable& getShelfLifeTable() const = 0;
};

#endif
