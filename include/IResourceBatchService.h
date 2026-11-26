

#ifndef IRESOURCE_BATCH_SERVICE_H
#define IRESOURCE_BATCH_SERVICE_H

#include <string>
#include <vector>
#include "Date.h"
#include "Batch.h"
#include "ShipmentDraft.h"

/** Public application operations for resources, shipments, and batches. */
class IResourceBatchService {
public:
    virtual ~IResourceBatchService() = default;

    virtual int createResource(const std::string& name) = 0;
    virtual int createSupplier(const std::string& name, const std::string& cnpj, const std::string& contact, const std::string& deliveryTerms) = 0;
    virtual int createShipment(int supplierId, const Date& receiptDate) = 0;
    virtual int createShipment(const ShipmentDraft& shipment) = 0;
    virtual std::vector<int> openBatches(int shipmentId) = 0;
    virtual std::vector<Batch> getPriorityBatches() const = 0;
    virtual void reevaluateBatchStatus(const Date& today) = 0;
    virtual bool acceptShipment(int shipmentId, const std::vector<double>& measuredQuantities) = 0;
};

#endif
