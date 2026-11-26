#ifndef SHIPMENT_DRAFT_H
#define SHIPMENT_DRAFT_H

#include <map>
#include "Date.h"

/** Input data for registering a shipment. This is not a domain entity. */
struct ShipmentDraft {
    int supplierId;
    Date receiptDate;
    std::map<int, double> resources;

    ShipmentDraft(int supplierId, const Date& receiptDate) : supplierId(supplierId), receiptDate(receiptDate) {}
};

#endif
