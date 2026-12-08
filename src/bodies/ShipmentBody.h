#ifndef SHIPMENTBODY_H
#define SHIPMENTBODY_H

#include "HandleBody.h"
#include <map>
#include "Date.h"

struct ShipmentBody : public Body {
    int id;
    int supplierId;
    Date receiptDate{1, 1, 2000};
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;

    void copyFrom(const ShipmentBody& other) {
        id = other.id;
        supplierId = other.supplierId;
        receiptDate = other.receiptDate;
        accepted = other.accepted;
        resources = other.resources;
        unitPurchasePrices = other.unitPurchasePrices;
    }
};

#endif
