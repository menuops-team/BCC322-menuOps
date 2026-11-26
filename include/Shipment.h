/**
 * @file Shipment.h
 * @brief Declares the shipment record received from a supplier.
 */

#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <map>
#include "Date.h"

/**
 * @class Shipment
 * @brief Represents a delivery with received quantities mapped by resource id.
 */
class Shipment {
    friend class UnitShipmentTests; ///< Lets the unit tests inspect private state.
private:
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;

public:
    Shipment() = delete;

    /**
     * @brief Copy constructor.
     * @param other Shipment to copy from.
     */
    Shipment(const Shipment& other);

    /**
     * @brief Constructs a shipment with its basic metadata.
     * @param id Unique shipment identifier.
     * @param supplierId Identifier of the supplier responsible for the shipment.
     * @param receiptDate Date of receipt.
     */
    Shipment(int id, int supplierId, const Date& receiptDate);

    /**
     * @brief Assigns another shipment to this one.
     * @param other Shipment to copy.
     * @return Reference to this shipment.
     */
    Shipment& operator=(const Shipment& other);

    /**
     * @brief Destroys the shipment object.
     */
    virtual ~Shipment() = default;

    /**
     * @brief Returns the shipment identifier.
     * @return Shipment identifier.
     */
    int getId() const;

    /**
     * @brief Returns the supplier identifier.
     * @return Supplier identifier.
     */
    int getSupplierId() const;

    /**
     * @brief Returns the receipt date.
     * @return Date the shipment was received.
     */
    Date getReceiptDate() const;

    /**
     * @brief Verifies whether the shipment was accepted after inspection.
     * @return true if the shipment was accepted, false otherwise.
     */
    bool isAccepted() const;

    /**
     * @brief Sets the shipment identifier.
     * @param id New shipment identifier.
     */
    void setId(int id);

    /**
     * @brief Sets the supplier identifier.
     * @param supplierId New supplier identifier.
     */
    void setSupplierId(int supplierId);

    /**
     * @brief Sets the receipt date.
     * @param receiptDate New receipt date.
     */
    void setReceiptDate(const Date& receiptDate);

    /**
     * @brief Sets the acceptance flag.
     * @param accepted true if the shipment was accepted.
     */
    void setAccepted(bool accepted);

    /**
     * @brief Adds or accumulates a resource quantity in the shipment.
     * @param resourceId Identifier of the resource.
     * @param quantity Quantity received for that resource.
     */
    void addResource(int resourceId, double quantity);

    /**
     * @brief Removes a resource entry from the shipment.
     * @param resourceId Identifier of the resource to remove.
     * @return true if the resource was removed, false otherwise.
     */
    bool removeResource(int resourceId);

    /**
     * @brief Returns the resource map for this shipment.
     * @return Read-only map of resource identifiers to quantities.
     */
    const std::map<int, double>& getResources() const;
};

#endif
