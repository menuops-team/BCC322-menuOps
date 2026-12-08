#ifndef RESOURCEBATCHQUERYSERVICEBODY_H
#define RESOURCEBATCHQUERYSERVICEBODY_H

#include "HandleBody.h"
#include "BurgerStore.h"
#include "IInventoryRepository.h"

struct ResourceBatchQueryServiceBody : public Body {
    explicit ResourceBatchQueryServiceBody(const BurgerStore& store) : store_(store) {}
    const BurgerStore& store_;
    const IInventoryRepository* inventoryRepository_ = nullptr;
};

#endif
