
/**
 * @file Burger.h
 * @brief Declares the main domain root that aggregates resources, suppliers, and shipments.
 */

#ifndef BURGER_H
#define BURGER_H

#include <vector>
#include "ShelfLifeTable.h"
#include "Inventory.h"
#include "IResourceRepository.h"
#include "ISupplierRepository.h"
#include "IShipmentRepository.h"
#include "IInventoryRepository.h"

class Resource;
class Supplier;
class Shipment;

/**
 * @class Burger
 * @brief Domain root that owns the collections and inventory state of the application.
 */

class Burger : public IResourceRepository,
               public ISupplierRepository,
               public IShipmentRepository,
               public IInventoryRepository {

    friend class UnitBurgerTests;
    
    std::vector<Resource*> resourceList;
    std::vector<Supplier*> supplierList;
    std::vector<Shipment*> shipmentList;

    Inventory generalInventory;
    ShelfLifeTable shelfLifeTable;

public:
    /**
     * @brief Constructs an empty burger domain.
     */
    Burger();

    /**
     * @brief Destroys the domain and releases owned objects.
     */
    ~Burger();

    /**
     * @brief Copy constructor.
     * @param other Domain to copy from.
     */
    Burger(const Burger& other);

    /**
     * @brief Copies another domain.
     * @param other Domain to copy.
     * @return Reference to this domain.
     */
    Burger& operator=(const Burger& other);

    /**
     * @brief Move constructor.
     * @param other Domain to move from.
     */
    Burger(Burger&& other);

    /**
     * @brief Moves another domain into this one.
     * @param other Domain to move.
     * @return Reference to this domain.
     */
    Burger& operator=(Burger&& other);

    /**
     * @brief Adds a resource to the domain.
     * @param resource Resource pointer to store.
     */
    void addResource(Resource* resource) override;

    /**
     * @brief Adds a supplier to the domain.
     * @param supplier Supplier pointer to store.
     */
    void addSupplier(Supplier* supplier) override;

    /**
     * @brief Adds a shipment to the domain.
     * @param shipment Shipment pointer to store.
     */
    void addShipment(Shipment* shipment) override;

    /**
     * @brief Searches for a resource by identifier.
     * @param id Identifier to search for.
     * @return Resource pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Resource* searchResource(int id) const override;

    /**
     * @brief Searches for a supplier by identifier.
     * @param id Identifier to search for.
     * @return Supplier pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Supplier* searchSupplier(int id) const override;

    /**
     * @brief Searches for a shipment by identifier.
     * @param id Identifier to search for.
     * @return Shipment pointer if found or nullptr otherwise.
     * @note The caller must not delete the returned pointer.
     */
    Shipment* searchShipment(int id) const override;

    /**
     * @brief Returns the read-only resource collection.
     * @return Constant reference to the resource list.
     */
    const std::vector<Resource*>& getResources() const override;

    /**
     * @brief Returns the read-only supplier collection.
     * @return Constant reference to the supplier list.
     */
    const std::vector<Supplier*>& getSuppliers() const override;

    /**
     * @brief Returns the read-only shipment collection.
     * @return Constant reference to the shipment list.
     */
    const std::vector<Shipment*>& getShipments() const override;

    /**
     * @brief Returns the inventory managed by the domain.
     * @return Mutable reference to the inventory.
     */
    Inventory& getInventory() override;

    /**
     * @brief Returns the inventory managed by the domain.
     * @return Read-only reference to the inventory.
     */
    const Inventory& getInventory() const override;

    /**
     * @brief Returns the shelf-life table managed by the domain.
     * @return Mutable reference to the shelf-life table.
     */
    ShelfLifeTable& getShelfLifeTable() override;

    /**
     * @brief Returns the shelf-life table managed by the domain.
     * @return Read-only reference to the shelf-life table.
     */
    const ShelfLifeTable& getShelfLifeTable() const override;
};

#endif
