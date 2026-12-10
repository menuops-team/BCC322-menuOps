#ifndef SHIPMENT_INSPECTION_H
#define SHIPMENT_INSPECTION_H

#include <vector>

/** A measured quantity associated with its resource. */
struct ShipmentMeasurement {
    int resourceId;
    double quantity;
};

/** Input for accepting a shipment after inspection. */
struct ShipmentInspection {
    int shipmentId;
    std::vector<ShipmentMeasurement> measurements;
};

#endif
