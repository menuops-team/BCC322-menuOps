#ifndef IN_MEMORY_INVENTORY_REPOSITORY_H
#define IN_MEMORY_INVENTORY_REPOSITORY_H

#include "IInventoryRepository.h"

class BurgerStore;

/** Adapts a BurgerStore to the inventory repository contract. The store must outlive this adapter. */
class InMemoryInventoryRepository final : public IInventoryRepository {
public:
    explicit InMemoryInventoryRepository(BurgerStore& store);

    int insertResource(const std::string& name) override;
    std::optional<ResourceView> findResource(int resourceId) const override;
    std::vector<ResourceView> getResources() const override;
    bool setShelfLife(int resourceId, int days) override;
    std::optional<int> findShelfLife(int resourceId) const override;

    int insertSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) override;
    std::optional<SupplierView> findSupplier(int supplierId) const override;
    std::vector<SupplierView> getSuppliers() const override;

    int insertShipment(const Shipment& shipment) override;
    std::unique_ptr<Shipment> findShipment(int shipmentId) const override;
    std::vector<ShipmentView> getShipments() const override;
    bool saveShipmentAcceptance(int shipmentId) override;

    bool hasBatchesForShipment(int shipmentId) const override;
    std::vector<int> insertBatchesForShipment(int shipmentId, const std::vector<Batch>& batches) override;
    std::vector<Batch> getBatches() const override;
    void saveBatchStatuses(const std::vector<Batch>& batches) override;

private:
    BurgerStore& store_;
};

#endif
