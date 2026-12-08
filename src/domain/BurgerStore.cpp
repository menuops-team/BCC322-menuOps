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

BurgerStore::BurgerStore() : pImpl_(new BurgerStoreBody) {}

BurgerStore::~BurgerStore() = default;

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

BurgerStore& BurgerStore::operator=(const BurgerStore& other) {
    if (this != &other) {
        BurgerStore copy(other);
        pImpl_.swap(copy.pImpl_);
    }
    return *this;
}

// Mover troca os corpos; a origem continua valida e vazia.
BurgerStore::BurgerStore(BurgerStore&& other) : BurgerStore() {
    pImpl_.swap(other.pImpl_);
}

BurgerStore& BurgerStore::operator=(BurgerStore&& other) {
    if (this != &other) {
        BurgerStore moved(static_cast<BurgerStore&&>(other));
        pImpl_.swap(moved.pImpl_);
    }
    return *this;
}

//add 

void BurgerStore::addResource(Resource* resource) {
    addObject(pImpl_->resourceList, resource);
}

void BurgerStore::addSupplier(Supplier* supplier) {
    addObject(pImpl_->supplierList, supplier);
}

void BurgerStore::addShipment(Shipment* shipment) {
    addObject(pImpl_->shipmentList, shipment);
}


//Search id
Resource* BurgerStore::searchResource(int id) const {
    return searchObject(pImpl_->resourceList, id);
}

Supplier* BurgerStore::searchSupplier(int id) const {
    return searchObject(pImpl_->supplierList, id);
}

Shipment* BurgerStore::searchShipment(int id) const {
    return searchObject(pImpl_->shipmentList, id);
}


//Getters
const vector<Resource*>& BurgerStore::getResources() const {
    return pImpl_->resourceList;
}

const vector<Supplier*>& BurgerStore::getSuppliers() const {
    return pImpl_->supplierList;
}

const vector<Shipment*>& BurgerStore::getShipments() const {
    return pImpl_->shipmentList;
}

Inventory& BurgerStore::getInventory() {
    return pImpl_->generalInventory;
}

const Inventory& BurgerStore::getInventory() const {
    return pImpl_->generalInventory;
}

ShelfLifeTable& BurgerStore::getShelfLifeTable() {
    return pImpl_->shelfLifeTable;
}

const ShelfLifeTable& BurgerStore::getShelfLifeTable() const {
    return pImpl_->shelfLifeTable;
}
