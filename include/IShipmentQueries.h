#ifndef ISHIPMENT_QUERIES_H
#define ISHIPMENT_QUERIES_H

#include <vector>

#include "ResourceBatchViews.h"

class IShipmentQueries {
public:
    virtual ~IShipmentQueries() = default;
    /** @brief Returns snapshots of all registered shipments. */
    virtual std::vector<ShipmentView> getShipments() const = 0;
};

#endif
