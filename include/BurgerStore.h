
/**
 * @file BurgerStore.h
 * @brief Declares the main domain root that aggregates resources, suppliers, and shipments.
 */

#ifndef BURGERSTORE_H
#define BURGERSTORE_H

#include <vector>
#include "ShelfLifeTable.h"
#include "Inventory.h"

class Resource;
class Supplier;
class Shipment;

/**
 * @class BurgerStore
 * @brief Domain root that owns the collections and inventory state of the application.
 */

class BurgerStore {

    friend class UnitBurgerStoreTests;
    
    std::vector<Resource*> resourceList;
    std::vector<Supplier*> supplierList;
    std::vector<Shipment*> shipmentList;

    Inventory generalInventory;
    ShelfLifeTable shelfLifeTable;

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
