#include "BatchOpeningPolicy.h"

#include "Shipment.h"

std::optional<OpenBatchesStatus> BatchOpeningPolicy::blocker(const Shipment& shipment,
                                                              bool alreadyOpened) {
    if (!shipment.isAccepted()) return OpenBatchesStatus::ShipmentNotAccepted;
    if (alreadyOpened) return OpenBatchesStatus::AlreadyOpened;
    if (shipment.getResources().empty()) return OpenBatchesStatus::EmptyShipment;
    return std::nullopt;
}

bool BatchOpeningPolicy::shelfLifeUnchanged(const BatchDraft& draft,
                                            std::optional<int> currentShelfLife) {
    return currentShelfLife && *currentShelfLife > 0 &&
           *currentShelfLife == draft.shelfLifeDays;
}
