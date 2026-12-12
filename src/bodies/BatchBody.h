/**
 * @file BatchBody.h
 * @brief Declares the private state for Batch.
 */

#ifndef BATCHBODY_H
#define BATCHBODY_H

#include "HandleBody.h"
#include "BatchStatus.h"
#include "Date.h"

/** @brief Private state shared by handles to one inventory batch. */
struct BatchBody : public Body {
    int id; ///< Batch identifier.
    int resourceId; ///< Identifier of the resource in this batch.
    int shipmentId; ///< Identifier of the shipment that created the batch.
    double quantity; ///< Remaining resource quantity.
    double purchasePrice; ///< Purchase price per unit.
    Date expirationDate{1, 1, 2000}; ///< Expiration date; replaced during valid construction.
    BatchStatus status; ///< Current inventory status.

    /** @brief Copies every batch field from another body. */
    void copyFrom(const BatchBody& other) {
        id = other.id;
        resourceId = other.resourceId;
        shipmentId = other.shipmentId;
        quantity = other.quantity;
        purchasePrice = other.purchasePrice;
        expirationDate = other.expirationDate;
        status = other.status;
    }
};

#endif
