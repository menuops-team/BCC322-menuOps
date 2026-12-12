#ifndef RECEIVING_SERVICE_H
#define RECEIVING_SERVICE_H

#include "IReceiving.h"

class IReceivingRepository;

/** Receives shipments and opens their batches. */
class ReceivingService final : public IReceiving {
public:
    /** The repository is borrowed and must outlive this service. */
    explicit ReceivingService(IReceivingRepository& repository);
    int createShipment(const ShipmentDraft& draft) override;
    bool acceptShipment(const ShipmentInspection& inspection) override;
    OpenBatchesResult openBatches(int shipmentId) override;

private:
    void requireActiveSupplier(int supplierId) const;
    IReceivingRepository& repository_;
};

#endif
