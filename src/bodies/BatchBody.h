#ifndef BATCHBODY_H
#define BATCHBODY_H

#include "HandleBody.h"
#include "BatchStatus.h"
#include "Date.h"

struct BatchBody : public Body {
    explicit BatchBody(const Date& date) : expirationDate(date) {}
    int id;
    int resourceId;
    int shipmentId;
    double quantity;
    double purchasePrice;
    Date expirationDate;
    BatchStatus status;
};

#endif
