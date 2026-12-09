#ifndef BATCHBODY_H
#define BATCHBODY_H

#include "HandleBody.h"
#include "BatchStatus.h"
#include "Date.h"

struct BatchBody : public Body {
    int id;
    int resourceId;
    int shipmentId;
    double quantity;
    double purchasePrice;
    Date expirationDate{1, 1, 2000};
    BatchStatus status;

    void copyFrom(const BatchBody& other) {
        id = other.id;
        resourceId = other.resourceId;
        shipmentId = other.shipmentId;
        quantity = other.quantity;
        purchasePrice = other.purchasePrice;
        expirationDate = other.expirationDate;
        status = other.status;
    }
};

#endif
