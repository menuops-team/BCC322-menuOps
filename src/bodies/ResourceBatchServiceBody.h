#ifndef RESOURCEBATCHSERVICEBODY_H
#define RESOURCEBATCHSERVICEBODY_H

#include "HandleBody.h"
#include "IInventoryRepository.h"

struct ResourceBatchServiceBody : public Body {
    IInventoryRepository* inventoryRepository = nullptr;
};

#endif
