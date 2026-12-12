#ifndef SHIPMENT_DRAFT_H
#define SHIPMENT_DRAFT_H

/**
 * @file ShipmentDraft.h
 * @brief Declares the input data used to create a shipment.
 */

#include <map>
#include "DateInput.h"

/**
 * @struct ShipmentDraft
 * @brief Input data for registering a shipment; it is not a domain entity.
 */
struct ShipmentDraft {
    int supplierId; ///< Identifier of the supplier for this shipment.
    DateInput receiptDate; ///< Date when the shipment was received.
    std::map<int, double> resources; ///< Quantities keyed by resource identifier.
    std::map<int, double> unitPurchasePrices; ///< Price per declared unit, keyed by resource identifier.

    /**
     * @brief Creates a shipment draft with its supplier and receipt date.
     * @param supplierId Identifier of the supplier.
     * @param receiptDate Date the shipment was received.
     */
    ShipmentDraft(int supplierId, const DateInput& receiptDate) : supplierId(supplierId), receiptDate(receiptDate) {}
};

#endif
