#ifndef BURGERSTOREBODY_H
#define BURGERSTOREBODY_H

#include "HandleBody.h"
#include <vector>
#include "Inventory.h"
#include "ShelfLifeTable.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"

struct BurgerStoreBody : public Body {
    BurgerStoreBody() = default;
    BurgerStoreBody(const BurgerStoreBody&) = delete;
    ~BurgerStoreBody() override {
        for (Resource* r : resourceList) delete r;
        for (Supplier* s : supplierList) delete s;
        for (Shipment* s : shipmentList) delete s;
    }
    std::vector<Resource*> resourceList;
    std::vector<Supplier*> supplierList;
    std::vector<Shipment*> shipmentList;
    Inventory generalInventory;
    ShelfLifeTable shelfLifeTable;
};

#endif
