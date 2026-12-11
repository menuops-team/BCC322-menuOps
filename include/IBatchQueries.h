#ifndef IBATCH_QUERIES_H
#define IBATCH_QUERIES_H

#include <vector>

#include "ResourceBatchViews.h"

class IBatchQueries {
public:
    virtual ~IBatchQueries() = default;
    /** @brief Returns snapshots of all inventory batches. */
    virtual std::vector<BatchView> getBatches() const = 0;
    /** @brief Returns usable batches in expiration order, breaking ties by identifier. */
    virtual std::vector<BatchView> getPriorityBatches() const = 0;
};

#endif
