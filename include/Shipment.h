/**
 * @file Shipment.h
 * @brief Declares the shipment record received from a supplier.
 */

#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <map>
#include <vector>
#include "Date.h"
#include "IShipment.h"

/**
 * @class Shipment
 * @brief Represents a delivery with received quantities mapped by resource id.
 */
class Shipment : public IShipment {
    friend class UnitShipmentTests; ///< Lets the unit tests inspect private state.
    friend class BurgerFactory;
private:
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;

    Shipment(const Shipment& other);
    Shipment(int id, int supplierId, const Date& receiptDate);

public:
    /**
     * @brief Assigns another shipment to this one.
     * @param other Shipment to copy.
     * @return Reference to this shipment.
     */
    Shipment& operator=(const Shipment& other);

    /**
     * @brief Destroys the shipment object.
     */
    ~Shipment() override = default;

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

    /** Sets the price per declared unit for a resource already in the shipment. */
    void setUnitPurchasePrice(int resourceId, double price);

    /** Returns the recorded unit price, or zero for an item without a recorded price. */
    double getUnitPurchasePrice(int resourceId) const;

    const std::map<int, double>& getUnitPurchasePrices() const;

    /**
     * @brief Checks whether the shipment is awaiting inspection and contains resources.
     * @return true if the shipment can be inspected, false otherwise.
     */
    bool canBeAccepted() const override;

    /**
     * @brief Compares measured quantities with the declared shipment quantities.
     * @param quantities Measured quantities in ascending resource identifier order.
     * @return true if every quantity matches within the accepted tolerance, false otherwise.
     */
    bool matchesMeasuredQuantities(const std::vector<double>& quantities) const override;

    /** @brief Marks this shipment as accepted after inspection. */
    void accept() override;
};

#endif
