/**
 * @file BurgerStoreBody.h
 * @brief Declares the private state for BurgerStore.
 */

#ifndef BURGERSTOREBODY_H
#define BURGERSTOREBODY_H

#include "HandleBody.h"
#include <vector>
#include "Inventory.h"
#include "ShelfLifeTable.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"

/** @brief Private aggregate state owned by BurgerStore handles. */
struct BurgerStoreBody : public Body {
    /** @brief Creates an empty aggregate body. */
    BurgerStoreBody() = default;
    /** @brief Disables direct copying of the aggregate implementation. */
    BurgerStoreBody(const BurgerStoreBody&) = delete;
    /** @brief Deletes the entity pointers owned by this aggregate. */
    ~BurgerStoreBody() override {
        for (Resource* r : resourceList) delete r;
        for (Supplier* s : supplierList) delete s;
        for (Shipment* s : shipmentList) delete s;
    }
    std::vector<Resource*> resourceList; ///< Owned resources registered in the domain.
    std::vector<Supplier*> supplierList; ///< Owned suppliers registered in the domain.
    std::vector<Shipment*> shipmentList; ///< Owned shipments registered in the domain.
    Inventory generalInventory; ///< Current stock batches.
    ShelfLifeTable shelfLifeTable; ///< Shelf-life duration by resource identifier.
};

#endif
