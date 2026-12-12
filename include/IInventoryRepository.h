#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

#include "IResourceCatalogRepository.h"
#include "ISupplierRegistryRepository.h"
#include "IReceivingRepository.h"
#include "IStockMaintenanceRepository.h"

/** Combined persistence contract for adapters supporting all inventory commands. */
class IInventoryRepository : public IResourceCatalogRepository, public ISupplierRegistryRepository,
                             public IReceivingRepository, public IStockMaintenanceRepository {
public:
    ~IInventoryRepository() override = default;
};

#endif
