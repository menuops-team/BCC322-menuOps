#ifndef RESOURCE_BATCH_SERVICE_H
#define RESOURCE_BATCH_SERVICE_H

#include "IResourceBatchService.h"
#include "ResourceCatalogService.h"
#include "SupplierRegistryService.h"
#include "ReceivingService.h"
#include "StockMaintenanceService.h"

class IInventoryRepository;

/** Coordinates resource, supplier, shipment and batch commands. */
class ResourceBatchService final : public IResourceBatchService {
public:
    /** The repository must outlive the service. */
    explicit ResourceBatchService(IInventoryRepository& repository);

    /** @brief Copying is disabled because the service retains a repository reference. */
    ResourceBatchService(const ResourceBatchService&) = delete;
    /** @brief Copy assignment is disabled because the service retains a repository reference. */
    ResourceBatchService& operator=(const ResourceBatchService&) = delete;

    int createResource(const std::string& name) override;
    int createSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) override;
    int createShipment(const ShipmentDraft& draft) override;
    bool acceptShipment(const ShipmentInspection& inspection) override;
    OpenBatchesResult openBatches(int shipmentId) override;
    void setShelfLife(int resourceId, int days) override;
    void reevaluateBatchStatus(const DateInput& today) override;

private:
    ResourceCatalogService catalog_;
    SupplierRegistryService suppliers_;
    ReceivingService receiving_;
    StockMaintenanceService stock_;
};

#endif
