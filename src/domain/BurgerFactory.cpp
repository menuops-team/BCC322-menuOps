/**
 * @file BurgerFactory.cpp
 * @brief Implements centralized construction of domain entities.
 */

#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"

Resource* BurgerFactory::createResource(int id, const std::string& name) {
    return Resource::restore(id, name).release();
}

Resource BurgerFactory::createResourceValue(int id, const std::string& name) {
    return Resource(id, name);
}

Resource* BurgerFactory::copyResource(const Resource& resource) {
    return copyResourceOwned(resource).release();
}

Resource BurgerFactory::copyResourceValue(const Resource& resource) {
    return Resource(resource);
}

Supplier* BurgerFactory::createSupplier(int id, const std::string& name,
                                         const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    return Supplier::restore(id, name, cnpj, contact, deliveryTerms, true).release();
}

Supplier* BurgerFactory::copySupplier(const Supplier& supplier) {
    return copySupplierOwned(supplier).release();
}

Supplier BurgerFactory::createSupplierValue(int id, const std::string& name,
                                              const std::string& cnpj,
                                              const std::string& contact,
                                              const std::string& deliveryTerms) {
    Supplier supplier(id, name, cnpj, contact, deliveryTerms);
    supplier.setActive(true);
    return supplier;
}

Supplier BurgerFactory::copySupplierValue(const Supplier& supplier) {
    return Supplier(supplier);
}

Shipment* BurgerFactory::createShipment(int id, int supplierId,
                                         const Date& receiptDate) {
    return new Shipment(id, supplierId, receiptDate);
}

Shipment BurgerFactory::createShipmentDraft(int id, int supplierId,
                                               const Date& receiptDate) {
    return Shipment(id, supplierId, receiptDate);
}

/**
 * @brief Implements copyShipment for BurgerFactory.
 */
Shipment* BurgerFactory::copyShipment(int id, const Shipment& shipment) {
    return copyShipmentOwned(id, shipment).release();
}

/**
 * @brief Implements copyShipment for BurgerFactory.
 */
Shipment* BurgerFactory::copyShipment(const Shipment& shipment) {
    return copyShipmentOwned(shipment).release();
}

Shipment BurgerFactory::copyShipmentValue(const Shipment& shipment) {
    return Shipment(shipment);
}

std::unique_ptr<Resource> BurgerFactory::copyResourceOwned(const Resource& resource) {
    return std::unique_ptr<Resource>(new Resource(resource));
}

std::unique_ptr<Supplier> BurgerFactory::copySupplierOwned(const Supplier& supplier) {
    return std::unique_ptr<Supplier>(new Supplier(supplier));
}

std::unique_ptr<Shipment> BurgerFactory::copyShipmentOwned(const Shipment& shipment) {
    return std::unique_ptr<Shipment>(new Shipment(shipment));
}

std::unique_ptr<Shipment> BurgerFactory::copyShipmentOwned(int id, const Shipment& shipment) {
    auto copy = copyShipmentOwned(shipment);
    copy->setId(id);
    return copy;
}
