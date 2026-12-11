/**
 * @file BurgerStore.cpp
 * @brief Implements the aggregate domain model for resources, suppliers, and shipments.
 */

#include "BurgerStore.h"
#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
#include <utility>
#include "bodies/BurgerStoreBody.h"
using namespace std;

namespace{

/**
 * @brief Adds a non-null object to an owning pointer collection.
 * @tparam T Type of the stored object.
 * @param container Collection that receives the object.
 * @param object Object to append; null pointers are ignored.
 */
template <typename T>
void addObject(vector<T*>& container, T* object) {
    if (object != nullptr) {
        container.push_back(object);
    }
}

/**
 * @brief Finds an object in a pointer collection by its identifier.
 * @tparam T Type of the stored object.
 * @param container Collection to search.
 * @param id Identifier to find.
 * @return Matching object pointer, or nullptr if no object matches.
 */
template <typename T>
T* searchObject(const vector<T*>& container, int id) {
    typename vector<T*>::const_iterator it;

    for (it = container.begin(); it != container.end(); ++it) {
        if ((*it)->getId() == id) {
            return *it;
        }
    }

    return nullptr;
}

}

/**
 * @brief Constructs BurgerStore and initializes the object.
 */
BurgerStore::BurgerStore() {}

/**
 * @copydoc BurgerStore::~BurgerStore
 */
BurgerStore::~BurgerStore() = default;

/**
 * @brief Constructs BurgerStore and copies the existing state into the new object.
 */
BurgerStore::BurgerStore(const BurgerStore& other) : BurgerStore() {
    pImpl_->generalInventory = other.pImpl_->generalInventory;
    pImpl_->shelfLifeTable = other.pImpl_->shelfLifeTable;
    for (const Resource* r : other.pImpl_->resourceList)
        pImpl_->resourceList.push_back(BurgerFactory::copyResource(*r));
    for (const Supplier* s : other.pImpl_->supplierList)
        pImpl_->supplierList.push_back(BurgerFactory::copySupplier(*s));
    for (const Shipment* s : other.pImpl_->shipmentList)
        pImpl_->shipmentList.push_back(BurgerFactory::copyShipment(*s));
}

/**
 * @brief Assigns another BurgerStore state to this object.
 */
BurgerStore& BurgerStore::operator=(const BurgerStore& other) {
    if (this != &other) {
        BurgerStore copy(other);
        std::swap(pImpl_, copy.pImpl_);
    }
    return *this;
}

// Mover troca os corpos; a origem continua valida e vazia.
/**
 * @brief Constructs BurgerStore and moves the existing state into the new object.
 */
BurgerStore::BurgerStore(BurgerStore&& other) : BurgerStore() {
    std::swap(pImpl_, other.pImpl_);
}

/**
 * @brief Assigns another BurgerStore state to this object.
 */
BurgerStore& BurgerStore::operator=(BurgerStore&& other) {
    if (this != &other) {
        BurgerStore moved(static_cast<BurgerStore&&>(other));
        std::swap(pImpl_, moved.pImpl_);
    }
    return *this;
}

//add 

/**
 * @copydoc BurgerStore::addResource
 */
void BurgerStore::addResource(Resource* resource) {
    addObject(pImpl_->resourceList, resource);
}

/**
 * @copydoc BurgerStore::addSupplier
 */
void BurgerStore::addSupplier(Supplier* supplier) {
    addObject(pImpl_->supplierList, supplier);
}

/**
 * @copydoc BurgerStore::addShipment
 */
void BurgerStore::addShipment(Shipment* shipment) {
    addObject(pImpl_->shipmentList, shipment);
}


//Search id
/**
 * @copydoc BurgerStore::searchResource
 */
Resource* BurgerStore::searchResource(int id) const {
    return searchObject(pImpl_->resourceList, id);
}

/**
 * @copydoc BurgerStore::searchSupplier
 */
Supplier* BurgerStore::searchSupplier(int id) const {
    return searchObject(pImpl_->supplierList, id);
}

/**
 * @copydoc BurgerStore::searchShipment
 */
Shipment* BurgerStore::searchShipment(int id) const {
    return searchObject(pImpl_->shipmentList, id);
}


//Getters
/**
 * @brief Implements getResources for BurgerStore.
 */
const vector<Resource*>& BurgerStore::getResources() const {
    return pImpl_->resourceList;
}

/**
 * @brief Implements getSuppliers for BurgerStore.
 */
const vector<Supplier*>& BurgerStore::getSuppliers() const {
    return pImpl_->supplierList;
}

/**
 * @brief Implements getShipments for BurgerStore.
 */
const vector<Shipment*>& BurgerStore::getShipments() const {
    return pImpl_->shipmentList;
}

/**
 * @brief Returns the Inventory collection or domain component.
 */
Inventory& BurgerStore::getInventory() {
    return pImpl_->generalInventory;
}

/**
 * @brief Returns the Inventory collection or domain component.
 */
const Inventory& BurgerStore::getInventory() const {
    return pImpl_->generalInventory;
}

/**
 * @brief Returns the ShelfLifeTable collection or domain component.
 */
ShelfLifeTable& BurgerStore::getShelfLifeTable() {
    return pImpl_->shelfLifeTable;
}

/**
 * @brief Returns the ShelfLifeTable collection or domain component.
 */
const ShelfLifeTable& BurgerStore::getShelfLifeTable() const {
    return pImpl_->shelfLifeTable;
}
