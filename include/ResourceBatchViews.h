#ifndef RESOURCE_BATCH_VIEWS_H
#define RESOURCE_BATCH_VIEWS_H

#include <cstddef>
#include <string>
#include <map>
#include "BatchStatus.h"
#include "Date.h"

/** Read-only application projections consumed by presentation adapters. */
struct ResourceView {
    int id;
    std::string name;
};

struct SupplierView {
    int id;
    std::string name;
    std::string cnpj;
    std::string contact;
    std::string deliveryTerms;
    bool active;
};

struct ShipmentView {
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;
};

struct BatchView {
    int id;
    int resourceId;
    int shipmentId;
    double quantity;
    double purchasePrice;
    Date expirationDate;
    BatchStatus status;
};

#endif
