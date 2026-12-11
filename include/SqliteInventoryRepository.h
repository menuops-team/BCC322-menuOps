#ifndef SQLITE_INVENTORY_REPOSITORY_H
#define SQLITE_INVENTORY_REPOSITORY_H

/**
 * @file SqliteInventoryRepository.h
 * @brief Declares the SQLite-backed inventory repository.
 */

#include <memory>
#include <string>

#include "IInventoryRepository.h"

#include "HandleBody.h"
struct SqliteInventoryRepositoryBody;

/** @brief SQLite-backed implementation of the inventory persistence port.
 * The database connection is opened for the supplied path and managed by this object.
 */
class SqliteInventoryRepository final : public IInventoryRepository, public Handle<SqliteInventoryRepositoryBody> {
public:
    /** @brief Opens or creates the SQLite database at p databasePath.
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

};

#endif
