
/**
 * @file BurgerStore.h
 * @brief Declares the main domain root that aggregates resources, suppliers, and shipments.
 */

#ifndef BURGERSTORE_H
#define BURGERSTORE_H

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "ShelfLifeTable.h"
#include "Inventory.h"

class Resource;
class Supplier;
class Shipment;

#include "HandleBody.h"
struct BurgerStoreBody;

/**
 * @class BurgerStore
 * @brief Domain root that owns the collections and inventory state of the application.
 */

class BurgerStore : public Handle<BurgerStoreBody> {

    friend class UnitBurgerStoreTests;
    


public:
    /**
     * @brief Constructs an empty burger domain.
     */
    BurgerStore();

    /**
     * @brief Destroys the domain and releases owned objects.
     */
    ~BurgerStore();

    /**
     * @brief Copy constructor.
     * @param other Domain to copy from.
     */
    BurgerStore(const BurgerStore& other);

    /**
     * @brief Copies another domain.
     * @param other Domain to copy.
     * @return Reference to this domain.
     */
    BurgerStore& operator=(const BurgerStore& other);

    /**
     * @brief Move constructor.
     * @param other Domain to move from.
     */
    BurgerStore(BurgerStore&& other);

    /**
     * @brief Moves another domain into this one.
     * @param other Domain to move.
     * @return Reference to this domain.
     */
    BurgerStore& operator=(BurgerStore&& other);

    /**
     * @brief Adds a resource to the domain.
     * @param resource Resource pointer to store.
     */
    void addResource(Resource* resource);

    /**
     * @brief Adds a supplier to the domain.
     * @param supplier Supplier pointer to store.
     */
    void addSupplier(Supplier* supplier);

    /**
     * @brief Adds a shipment to the domain.
     * @param shipment Shipment pointer to store.
     */
    void addShipment(Shipment* shipment);

    /** Adds a resource and consumes ownership even if insertion throws. */
    void addResource(std::unique_ptr<Resource> resource);
    /** Adds a supplier and consumes ownership even if insertion throws. */
    void addSupplier(std::unique_ptr<Supplier> supplier);
    /** Adds a shipment and consumes ownership even if insertion throws. */
    void addShipment(std::unique_ptr<Shipment> shipment);

    /** Checks whether a resource already has the supplied name. */
    bool hasResourceNamed(const std::string& name) const;
    /** Checks whether the supplier registration number is already in use. */
    bool hasSupplierCnpj(const std::string& cnpj) const;
    /** Returns the next resource identifier, or throws when identifiers are exhausted. */
    int nextResourceId() const;
    /** Returns the next supplier identifier, or throws when identifiers are exhausted. */
    int nextSupplierId() const;
    /** Returns the next shipment identifier, or throws when identifiers are exhausted. */
    int nextShipmentId() const;

    /** Visits borrowed resources in insertion order. The callback must leave the collection intact. */
    void forEachResource(const std::function<void(const Resource&)>& visit) const;
    /** Visits borrowed suppliers in insertion order. The callback must leave the collection intact. */
    void forEachSupplier(const std::function<void(const Supplier&)>& visit) const;
    /** Visits borrowed shipments in insertion order. The callback must leave the collection intact. */
    void forEachShipment(const std::function<void(const Shipment&)>& visit) const;

    /**
     * @brief Searches for a resource by identifier.
     * @param id Identifier to search for.
     * @return Resource pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Resource* searchResource(int id) const;

    /**
     * @brief Searches for a supplier by identifier.
     * @param id Identifier to search for.
     * @return Supplier pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Supplier* searchSupplier(int id) const;

    /**
     * @brief Searches for a shipment by identifier.
     * @param id Identifier to search for.
     * @return Shipment pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Shipment* searchShipment(int id) const;

    /**
     * @brief Returns the read-only resource collection.
     * @return Constant reference to the resource list.
     */
    const std::vector<Resource*>& getResources() const;

    /**
     * @brief Returns the read-only supplier collection.
     * @return Constant reference to the supplier list.
     */
    const std::vector<Supplier*>& getSuppliers() const;

    /**
     * @brief Returns the read-only shipment collection.
     * @return Constant reference to the shipment list.
     */
    const std::vector<Shipment*>& getShipments() const;

    /**
     * @brief Returns the inventory managed by the domain.
     * @return Mutable reference to the inventory.
     */
    Inventory& getInventory();

    /**
     * @brief Returns the inventory managed by the domain.
     * @return Read-only reference to the inventory.
     */
    const Inventory& getInventory() const;

    /**
     * @brief Returns the shelf-life table managed by the domain.
     * @return Mutable reference to the shelf-life table.
     */
    ShelfLifeTable& getShelfLifeTable();

    /**
     * @brief Returns the shelf-life table managed by the domain.
     * @return Read-only reference to the shelf-life table.
     */
    const ShelfLifeTable& getShelfLifeTable() const;

};

#endif
