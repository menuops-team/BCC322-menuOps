#ifndef INVENTORYBODY_H
#define INVENTORYBODY_H

#include "HandleBody.h"
#include <vector>
#include "Batch.h"

struct InventoryBody : public Body {
    std::vector<Batch> batches;
};

#endif
