#ifndef BATCH_PRIORITY_H
#define BATCH_PRIORITY_H

#include "BatchStatus.h"
#include "Date.h"

/** Eligibility and first-expiring-first-out order for inventory consumption. */
namespace BatchPriority {

inline bool isUsable(double quantity, BatchStatus status) {
    return quantity > 0.0 &&
           (status == BatchStatus::AVAILABLE || status == BatchStatus::NEAR_EXPIRATION);
}

inline bool precedes(int leftId, const Date& leftExpiration,
                     int rightId, const Date& rightExpiration) {
    if (leftExpiration == rightExpiration) return leftId < rightId;
    return leftExpiration < rightExpiration;
}

} // namespace BatchPriority

#endif
