#ifndef SQLITE_INVENTORY_REPOSITORY_H
#define SQLITE_INVENTORY_REPOSITORY_H

/**
 * @file SqliteInventoryRepository.h
 * @brief Declares the SQLite-backed inventory repository.
 */

#include <memory>
#include <string>

#include "IInventoryRepository.h"
#include "IInventoryReadModel.h"

#include "HandleBody.h"
struct SqliteInventoryRepositoryBody;

class SqliteInventoryRepository final : public IInventoryRepository, public IInventoryReadModel, public Handle<SqliteInventoryRepositoryBody> {
public:
    /** @brief Opens or creates the SQLite database at @p databasePath.
     * @param databasePath Filesystem path to the database file.
     */
    explicit SqliteInventoryRepository(const std::string& databasePath);
    /** @brief Copying a repository would duplicate connection ownership and is disabled. */
    SqliteInventoryRepository(const SqliteInventoryRepository&) = delete;
    /** @brief Copy assignment is disabled for repository connection ownership. */
    SqliteInventoryRepository& operator=(const SqliteInventoryRepository&) = delete;
    /** @brief Closes the database connection. */
    ~SqliteInventoryRepository() override;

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

};

#endif
