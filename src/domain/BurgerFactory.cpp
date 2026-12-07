/**
 * @file BurgerFactory.cpp
 * @brief Implements centralized construction of domain entities.
 */

#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"

Resource* BurgerFactory::createResource(int id, const std::string& name) {
    return new Resource(id, name);
}

Resource BurgerFactory::createResourceValue(int id, const std::string& name) {
    return Resource(id, name);
}

Resource* BurgerFactory::copyResource(const Resource& resource) {
    return new Resource(resource);
}

Resource BurgerFactory::copyResourceValue(const Resource& resource) {
    return Resource(resource);
}

Supplier* BurgerFactory::createSupplier(int id, const std::string& name,
                                         const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    Supplier* supplier = new Supplier(id, name, cnpj, contact, deliveryTerms);
    supplier->setActive(true);
    return supplier;
}

Supplier* BurgerFactory::copySupplier(const Supplier& supplier) {
    return new Supplier(supplier);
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

Shipment* BurgerFactory::copyShipment(int id, const Shipment& shipment) {
    Shipment* copy = new Shipment(shipment);
    copy->setId(id);
    return copy;
}

Shipment* BurgerFactory::copyShipment(const Shipment& shipment) {
    return new Shipment(shipment);
}

Shipment BurgerFactory::copyShipmentValue(const Shipment& shipment) {
    return Shipment(shipment);
}
