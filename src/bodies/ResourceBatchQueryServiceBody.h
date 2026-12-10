#ifndef RESOURCEBATCHQUERYSERVICEBODY_H
#define RESOURCEBATCHQUERYSERVICEBODY_H

#include "HandleBody.h"
#include "IInventoryRepository.h"

struct ResourceBatchQueryServiceBody : public Body {
    const IInventoryRepository* inventoryRepository_ = nullptr;
};

#endif
