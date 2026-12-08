#ifndef IINVENTORY_REPOSITORY_H
#define IINVENTORY_REPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ResourceBatchViews.h"

class Shipment;

/** Persistence operations for catalogs and incoming shipments. */
class IInventoryRepository {
public:
    virtual ~IInventoryRepository() = default;

    virtual int insertResource(const std::string& name) = 0;
    virtual std::optional<ResourceView> findResource(int resourceId) const = 0;
    virtual std::vector<ResourceView> getResources() const = 0;
    virtual bool setShelfLife(int resourceId, int days) = 0;
    virtual std::optional<int> findShelfLife(int resourceId) const = 0;

    virtual int insertSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) = 0;
    virtual std::optional<SupplierView> findSupplier(int supplierId) const = 0;
    virtual std::vector<SupplierView> getSuppliers() const = 0;

    virtual int insertShipment(const Shipment& shipment) = 0;
    virtual std::unique_ptr<Shipment> findShipment(int shipmentId) const = 0;
    virtual std::vector<ShipmentView> getShipments() const = 0;
    virtual bool saveShipmentAcceptance(int shipmentId) = 0;
};

#endif
