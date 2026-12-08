#ifndef RESOURCEBATCHSERVICEBODY_H
#define RESOURCEBATCHSERVICEBODY_H

#include "HandleBody.h"
#include "BurgerStore.h"
#include "IInventoryRepository.h"

struct ResourceBatchServiceBody : public Body {
    explicit ResourceBatchServiceBody(BurgerStore& store) : burgerStore(store) {}
    BurgerStore& burgerStore;
    int nextBatchId;
    IInventoryRepository* inventoryRepository = nullptr;
};

#endif
