#ifndef RESOURCEBATCHSERVICEBODY_H
#define RESOURCEBATCHSERVICEBODY_H

#include "HandleBody.h"
#include "BurgerStore.h"
#include "IInventoryRepository.h"

struct ResourceBatchServiceBody : public Body {
    BurgerStore* burgerStore = nullptr;
    int nextBatchId;
    IInventoryRepository* inventoryRepository = nullptr;
};

#endif
