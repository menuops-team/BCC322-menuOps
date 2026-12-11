#ifndef IRESOURCE_BATCH_SERVICE_H
#define IRESOURCE_BATCH_SERVICE_H

#include "IReceiving.h"
#include "IResourceCatalog.h"
#include "IStockMaintenance.h"
#include "ISupplierRegistry.h"

/** Combined command port for clients that need every inventory use case. */
class IResourceBatchService : public IResourceCatalog, public ISupplierRegistry,
                              public IReceiving, public IStockMaintenance {
public:
    using IReceiving::createShipment;
    virtual int createShipment(int supplierId, const DateInput& receiptDate) = 0;
};

#endif
