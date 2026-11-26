/**
 * @file ResourceBatchService.h
 * @brief Declares the business service that manages resources, batches, and shipments.
 */

#ifndef RESOURCEBATCHSERVICE_H
#define RESOURCEBATCHSERVICE_H

#include <string>
#include <vector>
#include "Date.h"
#include "Batch.h"
#include "IResourceBatchService.h"
#include "IResourceRepository.h"
#include "ISupplierRepository.h"
#include "IShipmentRepository.h"
#include "IInventoryRepository.h"

class Burger;
class Shipment;

/**
 * @class ResourceBatchService
 * @brief Coordinates the domain operations that create and validate resources, suppliers, shipments, and batches.
 */
class ResourceBatchService : public IResourceBatchService {
    friend class UnitResourceBatchServiceTests;
private:
    IResourceRepository& resourceRepository;
    ISupplierRepository& supplierRepository;
    IShipmentRepository& shipmentRepository;
    IInventoryRepository& inventoryRepository;
    int nextBatchId;

public:
    /**
     * @brief Creates the service bound to a burger domain.
     * @param burger Domain instance to operate on.
     */
    explicit ResourceBatchService(Burger& burger);
    ResourceBatchService(IResourceRepository& resources,
                         ISupplierRepository& suppliers,
                         IShipmentRepository& shipments,
                         IInventoryRepository& inventory);

    ResourceBatchService(const ResourceBatchService&) = delete;
    ResourceBatchService& operator=(const ResourceBatchService&) = delete;

    /**
     * @brief Destroys the service.
     */
    ~ResourceBatchService() override;

    /**
     * @brief Creates a new resource in the domain.
     * @param name Name of the resource.
     * @return Newly assigned resource identifier.
     * @throws std::runtime_error If the name is invalid or already exists.
     */
    int createResource(const std::string& name) override;

    /**
     * @brief Creates a supplier in the domain.
     * @param name Supplier name.
     * @param cnpj Supplier registration number.
     * @param contact Contact details.
     * @param deliveryTerms Delivery conditions.
     * @return Newly assigned supplier identifier.
     * @throws std::runtime_error If data is invalid or the CNPJ is duplicated.
     */
    int createSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) override;

    /**
     * @brief Creates a shipment from a supplier and receipt date.
     * @param supplierId Identifier of the supplier.
     * @param receiptDate Date the shipment was received.
     * @return Newly assigned shipment identifier.
     * @throws std::runtime_error If the supplier is invalid or the date is invalid.
     */
    int createShipment(int supplierId, const Date& receiptDate) override;

    /**
     * @brief Creates a shipment using an existing shipment object.
     * @param shipment Shipment instance to register.
     * @return Newly assigned shipment identifier.
     * @throws std::runtime_error If any item is invalid or the supplier is not acceptable.
     */
    int createShipment(const Shipment& shipment) override;

    /**
     * @brief Opens inventory batches for a previously accepted shipment.
     * @param shipmentId Identifier of the shipment.
     * @return List of created batch identifiers.
     */
    std::vector<int> openBatches(int shipmentId) override;

    /**
     * @brief Returns pending batches ordered by expiration priority.
     * @return Batches sorted by earliest expiration and lowest identifier.
     */
    std::vector<Batch> getPriorityBatches() const override;

    /**
     * @brief Re-evaluates the status of all batches for a given reference date.
     * @param today Reference date used for stock status assessment.
     */
    void reevaluateBatchStatus(const Date& today) override;

    /**
     * @brief Validates measured quantities against a shipment declaration.
     * @param shipmentId Identifier of the shipment.
     * @param measuredQuantities Quantities observed during receiving inspection.
     * @return true if all quantities match the declaration, false otherwise.
     */
    bool acceptShipment(int shipmentId, const std::vector<double>& measuredQuantities) override;
};

#endif
