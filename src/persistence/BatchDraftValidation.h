#ifndef BATCH_DRAFT_VALIDATION_H
#define BATCH_DRAFT_VALIDATION_H

#include "BatchDraft.h"
#include "Shipment.h"

#include <set>
#include <stdexcept>

inline void validateBatchDrafts(const Shipment& shipment, const std::vector<BatchDraft>& drafts) {
    const auto& items = shipment.getResources();
    if (items.size() != drafts.size()) {
        throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
    }

    const Date receiptDate = shipment.getReceiptDate();
    std::set<int> seen;
    for (const BatchDraft& draft : drafts) {
        if (draft.shipmentId != shipment.getId()) {
            throw std::invalid_argument("Batch shipment does not match.");
        }
        const auto item = items.find(draft.resourceId);
        if (item == items.end() || !seen.insert(draft.resourceId).second) {
            throw std::invalid_argument("Expected one batch per item in an accepted shipment.");
        }
        if (draft.quantity != item->second ||
            draft.purchasePrice != shipment.getUnitPurchasePrice(draft.resourceId)) {
            throw std::invalid_argument("Batch does not match the declared shipment item.");
        }
        if (receiptDate.daysBetween(draft.expirationDate) != draft.shelfLifeDays) {
            throw std::invalid_argument("Batch expiration does not match the shipment receipt date and shelf life.");
        }
    }
}

#endif
