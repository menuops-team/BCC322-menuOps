#ifndef ISTOCK_MAINTENANCE_H
#define ISTOCK_MAINTENANCE_H

#include "DateInput.h"

class IStockMaintenance {
public:
    virtual ~IStockMaintenance() = default;
    /** @brief Sets how many days after receipt a resource’s batch expires. */
    virtual void setShelfLife(int resourceId, int days) = 0;
    /** @brief Recalculates inventory status for the supplied reference date. */
    virtual void reevaluateBatchStatus(const DateInput& today) = 0;
};

#endif
