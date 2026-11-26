#ifndef ISHIPMENT_REPOSITORY_H
#define ISHIPMENT_REPOSITORY_H

#include <vector>

class Shipment;

/** Interface for storing and querying shipments. */
class IShipmentRepository {
public:
    virtual ~IShipmentRepository() = default;
    virtual void addShipment(Shipment* shipment) = 0;
    virtual Shipment* searchShipment(int id) const = 0;
    virtual const std::vector<Shipment*>& getShipments() const = 0;
};

#endif
