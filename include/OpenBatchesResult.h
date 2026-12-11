#ifndef OPEN_BATCHES_RESULT_H
#define OPEN_BATCHES_RESULT_H

#include <vector>

enum class OpenBatchesStatus {
    Opened,
    AlreadyOpened,
    ShipmentNotFound,
    ShipmentNotAccepted,
    EmptyShipment,
    MissingShelfLife,
    ShelfLifeChanged
};

struct OpenBatchesResult {
    OpenBatchesStatus status;
    std::vector<int> batchIds;
};

#endif
