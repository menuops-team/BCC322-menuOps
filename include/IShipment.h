#ifndef ISHIPMENT_H
#define ISHIPMENT_H

#include <vector>
#include "ShipmentInspection.h"

/**
 * @file IShipment.h
 * @brief Defines the behavioral contract for shipment inspection.
 */

/**
 * @class IShipment
 * @brief Describes shipment validation and acceptance operations.
 */
class IShipment {
public:
    /** @brief Destroys the shipment through its interface. */
    virtual ~IShipment() = default;

    /**
     * @brief Checks whether the shipment is awaiting inspection and has contents.
     * @return true if inspection can proceed; otherwise false.
     */
    virtual bool canBeAccepted() const = 0;

    /**
     * @brief Compares measured quantities with the shipment declaration.
     * @param quantities Measurements identified by resource, in any order.
     * @return true if the measurements match; otherwise false.
     */
    virtual bool matchesMeasuredQuantities(const std::vector<ShipmentMeasurement>& quantities) const = 0;

    /** @brief Marks the shipment as accepted after a successful inspection. */
    virtual void accept() = 0;
};

#endif
