#ifndef RESOURCEBATCHQUERYSERVICEBODY_H
#define RESOURCEBATCHQUERYSERVICEBODY_H

#include "HandleBody.h"
#include "BurgerStore.h"
#include "IInventoryRepository.h"

struct ResourceBatchQueryServiceBody : public Body {
    const BurgerStore* store_ = nullptr;
    const IInventoryRepository* inventoryRepository_ = nullptr;
};

#endif
