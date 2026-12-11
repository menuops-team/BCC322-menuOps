#ifndef ISHIPMENT_H
#define ISHIPMENT_H

#include <map>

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

    /** Accepts a pending shipment when every measured quantity matches its declaration. */
    virtual bool accept(const std::map<int, double>& measured) = 0;
};

#endif
