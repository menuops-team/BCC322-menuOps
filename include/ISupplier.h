#ifndef ISUPPLIER_H
#define ISUPPLIER_H

/**
 * @file ISupplier.h
 * @brief Defines the behavioral contract for a supplier.
 */

/**
 * @class ISupplier
 * @brief Describes a supplier's eligibility to receive shipment requests.
 */
class ISupplier {
public:
    /** @brief Destroys the supplier through its interface. */
    virtual ~ISupplier() = default;

    /**
     * @brief Checks whether shipments can be received from this supplier.
     * @return true if the supplier is eligible; otherwise false.
     */
    virtual bool canReceiveShipments() const = 0;
};

#endif
