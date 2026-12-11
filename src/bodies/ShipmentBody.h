/**
 * @file ShipmentBody.h
 * @brief Declares the private state for Shipment.
 */

#ifndef SHIPMENTBODY_H
#define SHIPMENTBODY_H

#include "HandleBody.h"
#include <map>
#include "Date.h"

/** @brief Private shipment state shared by Shipment handles. */
struct ShipmentBody : public Body {
    int id; ///< Shipment identifier.
    int supplierId; ///< Identifier of the supplier for this shipment.
    Date receiptDate{1, 1, 2000}; ///< Receipt date; replaced during valid construction.
    bool accepted; ///< Whether inspection accepted the shipment.
    std::map<int, double> resources; ///< Declared quantities keyed by resource identifier.
    std::map<int, double> unitPurchasePrices; ///< Unit prices keyed by resource identifier.

    /** @brief Copies every shipment field from another body. */
    void copyFrom(const ShipmentBody& other) {
        id = other.id;
        supplierId = other.supplierId;
        receiptDate = other.receiptDate;
        accepted = other.accepted;
        resources = other.resources;
        unitPurchasePrices = other.unitPurchasePrices;
    }
};

#endif
