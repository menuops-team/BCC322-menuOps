#ifndef IRECEIVING_H
#define IRECEIVING_H

#include "OpenBatchesResult.h"
#include "ShipmentDraft.h"
#include "ShipmentInspection.h"

class IReceiving {
public:
    virtual ~IReceiving() = default;
    /** @brief Registers declared quantities and optional unit prices from the supplier’s shipment. */
    virtual int createShipment(const ShipmentDraft& draft) = 0;
    /** @brief Accepts a pending shipment when every measurement matches the declaration. */
    virtual bool acceptShipment(const ShipmentInspection& inspection) = 0;
    /** @brief Opens all batches for an accepted shipment and returns the outcome. */
    virtual OpenBatchesResult openBatches(int shipmentId) = 0;
};

#endif
