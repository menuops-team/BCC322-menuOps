#ifndef SHIPMENT_INSPECTION_H
#define SHIPMENT_INSPECTION_H

/**
 * @file ShipmentInspection.h
 * @brief Declares the measured quantities supplied when inspecting a shipment.
 */

#include <vector>

/** @brief One measured quantity recorded during shipment inspection. */
struct ShipmentMeasurement {
    int resourceId; ///< Identifier of the measured resource.
    double quantity; ///< Measured quantity, in the resource's inventory unit.
};

/** @brief Input used to validate and accept a shipment after inspection. */
struct ShipmentInspection {
    int shipmentId; ///< Identifier of the shipment being inspected.
    std::vector<ShipmentMeasurement> measurements; ///< Measured quantities; order does not determine matching.
};

#endif
