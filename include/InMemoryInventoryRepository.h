#ifndef IN_MEMORY_INVENTORY_REPOSITORY_H
#define IN_MEMORY_INVENTORY_REPOSITORY_H

/**
 * @file InMemoryInventoryRepository.h
 * @brief Declares the repository adapter backed by a BurgerStore instance.
 */

#include "IInventoryRepository.h"
#include "IInventoryReadModel.h"

class BurgerStore;

/** Adapts a BurgerStore to the inventory repository contract. The store must outlive this adapter. */
class InMemoryInventoryRepository final : public IInventoryRepository, public IInventoryReadModel {
public:
    /** @brief Creates an adapter that borrows the store.
     * @param store Domain store that backs repository operations.
     */
    explicit InMemoryInventoryRepository(BurgerStore& store);

    /** @copydoc IInventoryRepository::insertResource */
    int insertResource(const Resource& resource) override;
    /** @copydoc IInventoryRepository::findResource */
    std::unique_ptr<Resource> findResource(int resourceId) const override;
    /** @copydoc IInventoryReadModel::getResources */
    std::vector<ResourceView> getResources() const override;
    /** @copydoc IInventoryRepository::setShelfLife */
    bool setShelfLife(int resourceId, int days) override;
    /** @copydoc IInventoryRepository::findShelfLife */
    std::optional<int> findShelfLife(int resourceId) const override;

    /** @copydoc IInventoryRepository::insertSupplier */
    int insertSupplier(const Supplier& supplier) override;
    /** @copydoc IInventoryRepository::findSupplier */
    std::unique_ptr<Supplier> findSupplier(int supplierId) const override;
    /** @copydoc IInventoryReadModel::getSuppliers */
    std::vector<SupplierView> getSuppliers() const override;

    /** @copydoc IInventoryRepository::insertShipment */
    int insertShipment(const Shipment& shipment) override;
    /** @copydoc IInventoryRepository::findShipment */
    std::unique_ptr<Shipment> findShipment(int shipmentId) const override;
    /** @copydoc IInventoryReadModel::getShipments */
    std::vector<ShipmentView> getShipments() const override;
    /** @copydoc IInventoryRepository::saveShipmentAcceptance */
    bool saveShipmentAcceptance(const Shipment& shipment) override;

    /** @copydoc IInventoryRepository::hasBatchesForShipment */
    bool hasBatchesForShipment(int shipmentId) const override;
    /** @copydoc IInventoryRepository::insertBatchesForShipment */
    OpenBatchesResult insertBatchesForShipment(int shipmentId, const std::vector<BatchDraft>& drafts) override;
    /** @copydoc IInventoryReadModel::getBatches */
    std::vector<BatchView> getBatches() const override;
    /** @copydoc IInventoryRepository::getBatchEntities */
    std::vector<Batch> getBatchEntities() const override;
    /** @copydoc IInventoryRepository::saveBatchStatuses */
    void saveBatchStatuses(const std::vector<Batch>& batches) override;

private:
    BurgerStore& store_;
};

#endif
