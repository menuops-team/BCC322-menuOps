#ifndef STOCK_MAINTENANCE_SERVICE_H
#define STOCK_MAINTENANCE_SERVICE_H

#include "IStockMaintenance.h"

class IStockMaintenanceRepository;

/** Configures shelf life and updates stock status. */
class StockMaintenanceService final : public IStockMaintenance {
public:
    /** The repository is borrowed and must outlive this service. */
    explicit StockMaintenanceService(IStockMaintenanceRepository& repository);
    void setShelfLife(int resourceId, int days) override;
    void reevaluateBatchStatus(const DateInput& today) override;

private:
    IStockMaintenanceRepository& repository_;
};

#endif
