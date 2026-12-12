#include "StockMaintenanceService.h"

#include "IStockMaintenanceRepository.h"

#include <stdexcept>

StockMaintenanceService::StockMaintenanceService(IStockMaintenanceRepository& repository)
    : repository_(repository) {}

void StockMaintenanceService::setShelfLife(int resourceId, int days) {
    if (days <= 0) throw std::runtime_error("Shelf life must be positive.");
    if (!repository_.setShelfLife(resourceId, days)) {
        throw std::runtime_error("Resource not found.");
    }
}

void StockMaintenanceService::reevaluateBatchStatus(const DateInput& today) {
    const Date date(today.day, today.month, today.year);
    if (!date.isValid()) return;

    auto batches = repository_.getBatchEntities();
    for (Batch& batch : batches) {
        batch.setStatus(batch.statusAt(date));
    }
    repository_.saveBatchStatuses(batches);
}
