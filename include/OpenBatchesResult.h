#ifndef OPEN_BATCHES_RESULT_H
#define OPEN_BATCHES_RESULT_H

/**
 * @file OpenBatchesResult.h
 * @brief Declares the result returned by a shipment batch-opening operation.
 */

#include <vector>
#include "OpenBatchesStatus.h"

/** @brief Combines the opening outcome with identifiers of created batches. */
struct OpenBatchesResult {
    OpenBatchesStatus status; ///< Outcome of the opening attempt.
    std::vector<int> batchIds; ///< Identifiers of batches created on success.
};

#endif
