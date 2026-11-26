/**
 * @file IShipmentRepository.h
 * @brief Declares the shipment repository interface.
 */

#ifndef ISHIPMENT_REPOSITORY_H
#define ISHIPMENT_REPOSITORY_H

#include <vector>

class Shipment;

/**
 * @class IShipmentRepository
 * @brief Defines operations for storing and querying shipments.
 */
class IShipmentRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~IShipmentRepository() = default;

    /**
     * @brief Stores a shipment.
     * @param shipment Shipment to store. The repository assumes ownership.
     */
    virtual void addShipment(Shipment* shipment) = 0;

    /**
     * @brief Searches for a shipment by identifier.
     * @param id Identifier to search for.
     * @return Pointer to the shipment, or nullptr if it is not found.
     * @note The returned pointer is borrowed and must not be deleted by the caller.
     */
    virtual Shipment* searchShipment(int id) const = 0;

    /**
     * @brief Returns the stored shipments.
     * @return Read-only reference to the shipment collection.
     * @note The repository retains ownership of the pointed-to shipments.
     */
    virtual const std::vector<Shipment*>& getShipments() const = 0;
};

#endif