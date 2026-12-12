/**
 * @file BurgerFactory.h
 * @brief Declares the factory responsible for constructing domain entities.
 */

#ifndef BURGERFACTORY_H
#define BURGERFACTORY_H

#include <memory>
#include <string>

class Resource;
class Supplier;
class Shipment;
class Date;

/**
 * @class BurgerFactory
 * @brief Centralizes construction of resources, suppliers, and shipments.
 *
 * Value-returning methods return independent values. Raw-pointer methods
 * transfer ownership to the caller; owned-copy methods return unique pointers.
 */
class BurgerFactory {
public:
    /** Returns an owned copy; the caller controls its lifetime. */
    static std::unique_ptr<Resource> copyResourceOwned(const Resource& resource);
    static std::unique_ptr<Supplier> copySupplierOwned(const Supplier& supplier);
    static std::unique_ptr<Shipment> copyShipmentOwned(const Shipment& shipment);
    static std::unique_ptr<Shipment> copyShipmentOwned(int id, const Shipment& shipment);
    /** Creates a heap-allocated resource for storage by the domain store.
     * @param id Identifier assigned by the application service.
     * @param name Resource name.
     * @return Pointer to the created resource; ownership passes to the caller.
     */
    static Resource* createResource(int id, const std::string& name);
    /** @brief Creates a resource value with the supplied identity and name. */
    static Resource createResourceValue(int id, const std::string& name);
    /** @brief Copies a resource into a heap-allocated object; ownership passes to the caller. */
    static Resource* copyResource(const Resource& resource);
    /** @brief Returns an independent value copy of a resource. */
    static Resource copyResourceValue(const Resource& resource);
    /** Creates a heap-allocated supplier; ownership passes to the caller.
     * @param id Identifier assigned by the application service.
     * @param name Supplier name.
     * @param cnpj Supplier registration number.
     * @param contact Contact details.
     * @param deliveryTerms Delivery conditions.
     */
    static Supplier* createSupplier(int id, const std::string& name,
                                    const std::string& cnpj,
                                    const std::string& contact,
                                    const std::string& deliveryTerms);
    /** @brief Creates a supplier value with the supplied data. */
    static Supplier createSupplierValue(int id, const std::string& name,
                                        const std::string& cnpj,
                                        const std::string& contact,
                                        const std::string& deliveryTerms);
    /** @brief Copies a supplier into a heap-allocated object; ownership passes to the caller. */
    static Supplier* copySupplier(const Supplier& supplier);
    /** @brief Returns an independent value copy of a supplier. */
    static Supplier copySupplierValue(const Supplier& supplier);
    /** @brief Creates a heap-allocated shipment; ownership passes to the caller. */
    static Shipment* createShipment(int id, int supplierId, const Date& receiptDate);
    /** @brief Creates a shipment value for use as a draft before registration. */
    static Shipment createShipmentDraft(int id, int supplierId, const Date& receiptDate);
    /** @brief Copies a shipment and assigns the supplied identifier; ownership passes to the caller. */
    static Shipment* copyShipment(int id, const Shipment& shipment);
    /** @brief Copies a shipment into a heap-allocated object; ownership passes to the caller. */
    static Shipment* copyShipment(const Shipment& shipment);
    /** @brief Returns an independent value copy of a shipment. */
    static Shipment copyShipmentValue(const Shipment& shipment);
};

#endif
