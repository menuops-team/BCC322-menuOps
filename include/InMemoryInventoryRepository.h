#ifndef IN_MEMORY_INVENTORY_REPOSITORY_H
#define IN_MEMORY_INVENTORY_REPOSITORY_H

/**
 * @file InMemoryInventoryRepository.h
 * @brief Declares the repository adapter backed by a BurgerStore instance.
 */

#include "IInventoryRepository.h"

class BurgerStore;

/** @brief Adapts a BurgerStore to the inventory repository contract.
 * The referenced store must outlive this adapter; operations update that store directly.
 */
class InMemoryInventoryRepository final : public IInventoryRepository {
public:
    /** @brief Creates an adapter over p store without taking ownership of it.
     * @param store Domain store that backs repository operations.
     */
    explicit InMemoryInventoryRepository(BurgerStore& store);

    /** @copydoc IInventoryRepository::insertResource */
    int insertResource(const std::string& name) override;
    /** @copydoc IInventoryRepository::findResource */
    std::optional<ResourceView> findResource(int resourceId) const override;
    /** @copydoc IInventoryRepository::getResources */
    std::vector<ResourceView> getResources() const override;
    /** @copydoc IInventoryRepository::setShelfLife */
    bool setShelfLife(int resourceId, int days) override;
    /** @copydoc IInventoryRepository::findShelfLife */
    std::optional<int> findShelfLife(int resourceId) const override;

    /** @copydoc IInventoryRepository::insertSupplier */
    int insertSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) override;
    /** @copydoc IInventoryRepository::findSupplier */
    std::optional<SupplierView> findSupplier(int supplierId) const override;
    /** @copydoc IInventoryRepository::getSuppliers */
    std::vector<SupplierView> getSuppliers() const override;

    /** @copydoc IInventoryRepository::insertShipment */
    int insertShipment(const Shipment& shipment) override;
    /** @copydoc IInventoryRepository::findShipment */
    std::unique_ptr<Shipment> findShipment(int shipmentId) const override;
    /** @copydoc IInventoryRepository::getShipments */
    std::vector<ShipmentView> getShipments() const override;
    /** @copydoc IInventoryRepository::saveShipmentAcceptance */
    bool saveShipmentAcceptance(int shipmentId) override;

    /** @copydoc IInventoryRepository::hasBatchesForShipment */
    bool hasBatchesForShipment(int shipmentId) const override;
    /** @copydoc IInventoryRepository::insertBatchesForShipment */
    std::vector<int> insertBatchesForShipment(int shipmentId, const std::vector<Batch>& batches) override;
    /** @copydoc IInventoryRepository::getBatches */
    std::vector<Batch> getBatches() const override;
    /** @copydoc IInventoryRepository::saveBatchStatuses */
    void saveBatchStatuses(const std::vector<Batch>& batches) override;

private:
    BurgerStore& store_;
};

#endif
