/**
 * @file IResourceBatchService.h
 * @brief Declares the resource, shipment, and batch service interface.
 */

#ifndef IRESOURCE_BATCH_SERVICE_H
#define IRESOURCE_BATCH_SERVICE_H

#include <string>
#include <vector>
#include "Batch.h"
#include "Date.h"
#include "ShipmentDraft.h"
#include "ShipmentInspection.h"

class Shipment;

/**
 * @class IResourceBatchService
 * @brief Defines the use cases offered by the resource and inventory framework.
 */
class IResourceBatchService {
public:
    /** @brief Destroys the service through its interface. */
    virtual ~IResourceBatchService() = default;

    /**
     * @brief Registers a resource.
     * @param name Resource name.
     * @return Identifier assigned to the resource.
     */
    virtual int createResource(const std::string& name) = 0;

    /**
     * @brief Registers a supplier.
     * @param name Supplier name.
     * @param cnpj Supplier registration number.
     * @param contact Supplier contact information.
     * @param deliveryTerms Supplier delivery conditions.
     * @return Identifier assigned to the supplier.
     */
    virtual int createSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) = 0;

    /**
     * @brief Creates a shipment for a supplier and receipt date.
     * @param supplierId Identifier of the supplier.
     * @param receiptDate Shipment receipt date.
     * @return Identifier assigned to the shipment.
     */
    virtual int createShipment(int supplierId, const Date& receiptDate) = 0;
    /** Registers a shipment draft with its declared quantities and unit prices.
     * @param draft Supplier, receipt date, resource quantities, and optional unit prices.
     * @return Identifier assigned to the shipment.
     */
    virtual int createShipment(const ShipmentDraft& draft) = 0;

    /**
     * @brief Registers a shipment whose resource quantities were provided by the caller.
     * @param shipment Shipment data to register.
     * @return Identifier assigned to the registered shipment.
     */
    virtual int createShipment(const Shipment& shipment) = 0;

    /**
     * @brief Opens inventory batches for an accepted shipment.
     * @param shipmentId Identifier of the shipment.
     * @return Identifiers of the created batches; empty if no batches are created.
     */
    virtual std::vector<int> openBatches(int shipmentId) = 0;

    /**
     * @brief Returns usable batches in consumption priority order.
     * @return Batches ordered by expiration date, with identifier as a tie-breaker.
     */
    virtual std::vector<Batch> getPriorityBatches() const = 0;

    /**
     * @brief Recalculates the status of inventory batches for a reference date.
     * @param today Date used to evaluate expiration and remaining quantity.
     */
    virtual void reevaluateBatchStatus(const Date& today) = 0;
    /** Configures how many days after receipt a resource's batch expires.
     * @param resourceId Identifier of a registered resource.
     * @param days Shelf life in days.
     */
    virtual void setShelfLife(int resourceId, int days) = 0;

    /**
     * @brief Accepts a shipment when measured quantities match its declaration.
     * @param inspection Shipment identifier and measurements keyed by resource identifier.
     * @return true if the shipment is accepted; false if it is missing, already accepted,
     *         empty, or the measured quantities do not match.
     */
    virtual bool acceptShipment(const ShipmentInspection& inspection) = 0;
};

#endif
