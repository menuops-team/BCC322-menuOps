#ifndef BATCH_OPENING_POLICY_H
#define BATCH_OPENING_POLICY_H

#include <optional>

#include "BatchDraft.h"
#include "OpenBatchesStatus.h"

class Shipment;

/** Shared domain rules for deciding whether a shipment can open inventory batches. */
class BatchOpeningPolicy {
public:
    /** Returns the first opening blocker, if any. */
    static std::optional<OpenBatchesStatus> blocker(const Shipment& shipment,
                                                    bool alreadyOpened);

    /** Checks that a draft still uses the current positive shelf life. */
    static bool shelfLifeUnchanged(const BatchDraft& draft,
                                   std::optional<int> currentShelfLife);
};

#endif
