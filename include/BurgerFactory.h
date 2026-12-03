/**
 * @file BurgerFactory.h
 * @brief Declares the factory responsible for constructing domain entities.
 */

#ifndef BURGERFACTORY_H
#define BURGERFACTORY_H

#include <string>

class Resource;
class Supplier;
class Shipment;
class Date;

/**
 * @class BurgerFactory
 * @brief Centralizes construction of resources, suppliers, and shipments.
 *
 * Validation and identifier assignment remain with ResourceBatchService;
 * ownership of created entities is transferred to BurgerStore.
 */
class BurgerFactory {
public:
    static Resource* createResource(int id, const std::string& name);
    static Resource createResourceValue(int id, const std::string& name);
    static Resource* copyResource(const Resource& resource);
    static Resource copyResourceValue(const Resource& resource);
    static Supplier* createSupplier(int id, const std::string& name,
                                    const std::string& cnpj,
                                    const std::string& contact,
                                    const std::string& deliveryTerms);
    static Supplier createSupplierValue(int id, const std::string& name,
                                        const std::string& cnpj,
                                        const std::string& contact,
                                        const std::string& deliveryTerms);
    static Supplier* copySupplier(const Supplier& supplier);
    static Supplier copySupplierValue(const Supplier& supplier);
    static Shipment* createShipment(int id, int supplierId, const Date& receiptDate);
    static Shipment createShipmentDraft(int id, int supplierId, const Date& receiptDate);
    static Shipment* copyShipment(int id, const Shipment& shipment);
    static Shipment* copyShipment(const Shipment& shipment);
    static Shipment copyShipmentValue(const Shipment& shipment);
};

#endif
