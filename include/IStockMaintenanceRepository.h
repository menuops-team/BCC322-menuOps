#ifndef ISTOCK_MAINTENANCE_REPOSITORY_H
#define ISTOCK_MAINTENANCE_REPOSITORY_H

#include <vector>
#include "Batch.h"

/** Persistence needed to configure shelf life and update stock status. */
class IStockMaintenanceRepository {
public:
    virtual ~IStockMaintenanceRepository() = default;
    /** Returns false when the resource is not present. */
    virtual bool setShelfLife(int resourceId, int days) = 0;
    /** Returns batch values for status evaluation. */
    virtual std::vector<Batch> getBatchEntities() const = 0;
    /** Applies the requested status updates without persisting a partial set. */
    virtual void saveBatchStatuses(const std::vector<Batch>& batches) = 0;
};

#endif
