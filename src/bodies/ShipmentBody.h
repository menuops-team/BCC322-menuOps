#ifndef SHIPMENTBODY_H
#define SHIPMENTBODY_H

#include "HandleBody.h"
#include <map>
#include "Date.h"

struct ShipmentBody : public Body {
    explicit ShipmentBody(const Date& date) : receiptDate(date) {}
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;
};

#endif
