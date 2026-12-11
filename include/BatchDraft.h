#ifndef BATCH_DRAFT_H
#define BATCH_DRAFT_H

#include "BatchStatus.h"
#include "Date.h"

/** Domain data for one batch awaiting a persistent identifier. */
struct BatchDraft {
    int shipmentId;
    int resourceId;
    double quantity;
    double purchasePrice;
    Date expirationDate;
    BatchStatus status;
    int shelfLifeDays;
};

#endif
