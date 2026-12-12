#ifndef BATCH_ORDERING_POLICY_H
#define BATCH_ORDERING_POLICY_H

#include "ResourceBatchViews.h"

/**
 * @brief Extension point for ordering usable batches in the priority query.
 *
 * Applications can implement this interface with any ordering criterion and
 * inject it into ResourceBatchQueryService. The comparator must provide a
 * strict weak ordering, as required by std::sort.
 */
class IBatchOrderingPolicy {
public:
    virtual ~IBatchOrderingPolicy() = default;

    /** Returns whether left should be shown before right. */
    virtual bool precedes(const BatchView& left, const BatchView& right) const = 0;
};

/** Default policy: first-expiring-first-out, with batch ID as tie-breaker. */
class FefoBatchOrderingPolicy final : public IBatchOrderingPolicy {
public:
    bool precedes(const BatchView& left, const BatchView& right) const override {
        if (!(left.expirationDate == right.expirationDate))
            return left.expirationDate < right.expirationDate;
        return left.id < right.id;
    }
};

#endif
