/**
 * @file Batch.h
 * @brief Declares the batch entity used in stock and expiration control.
 */

#ifndef BATCH_H
#define BATCH_H

#include "Date.h"
#include "BatchStatus.h"
#include "IBatch.h"

#include "HandleBody.h"
struct BatchBody;

/**
 * @class Batch
 * @brief Represents a single inventory batch associated with a resource and shipment.
 */
class Batch : public IBatch, public Handle<BatchBody> {
    friend class UnitHandleBodyTests;
    friend class UnitBatchTests;
private:

public:
    Batch() = delete;

    /**
     * @brief Creates a batch and validates its fields.
     * @param id Unique identifier of the batch.
     * @param resourceId Identifier of the resource contained in the batch.
     * @param shipmentId Identifier of the shipment that originated the batch.
     * @param quantity Quantity of the resource in the batch.
     * @param purchasePrice Purchase price associated with the batch.
     * @param expirationDate Expiration date for the batch.
     * @param status Current batch status.
     * @throws std::invalid_argument If any validation rule fails.
     */
    Batch(int id, int resourceId, int shipmentId, double quantity,
          double purchasePrice, const Date& expirationDate, BatchStatus status);

    /**
     * @brief Copy constructor.
     * @param other Source batch to copy from.
     */
    Batch(const Batch& other);

    /**
     * @brief Assigns another batch to this one.
     * @param other Source batch to copy.
     * @return Reference to this batch.
     */
    Batch& operator=(const Batch& other);

    /**
     * @brief Destroys the batch.
     */
    ~Batch() override;

    /**
     * @brief Returns the batch identifier.
     * @return Batch identifier.
     */
    int getId() const;

    /**
     * @brief Returns the associated resource identifier.
     * @return Resource identifier.
     */
    int getResourceId() const;

    /**
     * @brief Returns the shipment identifier.
     * @return Shipment identifier.
     */
    int getShipmentId() const;

    /**
     * @brief Returns the quantity in the batch.
     * @return Quantity of resources currently in the batch.
     */
    double getQuantity() const;

    /**
     * @brief Returns the purchase price of the batch.
     * @return Purchase price.
     */
    double getPurchasePrice() const;

    /**
     * @brief Returns the expiration date.
     * @return Expiration date.
     */
    const Date& getExpirationDate() const;

    /**
     * @brief Returns the batch status.
     * @return Current status of the batch.
     */
    BatchStatus getStatus() const;

    /**
     * @brief Checks whether the batch is available for consumption.
     * @return true when the batch is available or near expiration and has quantity remaining.
     */
    bool isUsable() const override;

    /** Returns the stock status for a reference date. */
    BatchStatus statusAt(const Date& today) const;

    /**
     * @brief Sets the batch identifier.
     * @param id New batch identifier.
     * @throws std::invalid_argument If id is not positive.
     */
    void setId(int id);

    /**
     * @brief Sets the resource identifier.
     * @param resourceId New resource identifier.
     * @throws std::invalid_argument If resourceId is not positive.
     */
    void setResourceId(int resourceId);

    /**
     * @brief Sets the shipment identifier.
     * @param shipmentId New shipment identifier.
     * @throws std::invalid_argument If shipmentId is not positive.
     */
    void setShipmentId(int shipmentId);

    /**
     * @brief Sets the quantity of the batch.
     * @param quantity New quantity value.
     * @throws std::invalid_argument If quantity is not finite or is not positive.
     */
    void setQuantity(double quantity);

    /**
     * @brief Sets the purchase price of the batch.
     * @param price New purchase price.
     * @throws std::invalid_argument If price is negative or not finite.
     */
    void setPurchasePrice(double price);

    /**
     * @brief Sets the expiration date.
     * @param date New expiration date.
     * @throws std::invalid_argument If date is not valid.
     */
    void setExpirationDate(const Date& date);

    /**
     * @brief Sets the batch status.
     * @param status New status to assign.
     * @throws std::invalid_argument If status is invalid.
     */
    void setStatus(BatchStatus status);

};

#endif
