#ifndef SHIPMENT_INSPECTION_H
#define SHIPMENT_INSPECTION_H

/**
 * @file ShipmentInspection.h
 * @brief Declares the measured quantities supplied when inspecting a shipment.
 */

#include <map>

/** @brief Input used to validate and accept a shipment after inspection. */
struct ShipmentInspection {
    int shipmentId; ///< Identifier of the shipment being inspected.
    std::map<int, double> measurements; ///< Measured quantities keyed by resource identifier.
};

#endif
