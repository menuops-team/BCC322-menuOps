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

BurgerStore::BurgerStore() = default;

BurgerStore::~BurgerStore() {
    vector<Resource*>::iterator resourceIt;
    for (resourceIt = resourceList.begin(); resourceIt != resourceList.end(); ++resourceIt) {
        delete *resourceIt;
    }

    vector<Supplier*>::iterator supplierIt;
    for (supplierIt = supplierList.begin(); supplierIt != supplierList.end(); ++supplierIt) {
        delete *supplierIt;
    }

    vector<Shipment*>::iterator shipmentIt;
    for (shipmentIt = shipmentList.begin(); shipmentIt != shipmentList.end(); ++shipmentIt) {
        delete *shipmentIt;
    }
}

BurgerStore::BurgerStore(const BurgerStore& other) : generalInventory(other.generalInventory), shelfLifeTable(other.shelfLifeTable) {

    try {
        vector<Resource*>::const_iterator resourceIt;
        for (resourceIt = other.resourceList.begin();
             resourceIt != other.resourceList.end(); ++resourceIt) {
            resourceList.push_back(BurgerFactory::copyResource(**resourceIt));
        }

        vector<Supplier*>::const_iterator supplierIt;
        for (supplierIt = other.supplierList.begin();
             supplierIt != other.supplierList.end(); ++supplierIt) {
            supplierList.push_back(BurgerFactory::copySupplier(**supplierIt));
        }

        vector<Shipment*>::const_iterator shipmentIt;
        for (shipmentIt = other.shipmentList.begin();
             shipmentIt != other.shipmentList.end(); ++shipmentIt) {
            shipmentList.push_back(BurgerFactory::copyShipment(**shipmentIt));
        }
    }
    catch (...) {
        vector<Resource*>::iterator resourceIt;
        for (resourceIt = resourceList.begin(); resourceIt != resourceList.end(); ++resourceIt) {
            delete *resourceIt;
        }

        vector<Supplier*>::iterator supplierIt;
        for (supplierIt = supplierList.begin(); supplierIt != supplierList.end(); ++supplierIt) {
            delete *supplierIt;
        }

        vector<Shipment*>::iterator shipmentIt;
        for (shipmentIt = shipmentList.begin(); shipmentIt != shipmentList.end(); ++shipmentIt) {
            delete *shipmentIt;
        }

        throw;
    }
}

BurgerStore& BurgerStore::operator=(const BurgerStore& other) {
    if (this != &other) {
        BurgerStore temp(other);
        *this = move(temp);
    }

    return *this;
}

BurgerStore::BurgerStore(BurgerStore&& other)
    : resourceList(move(other.resourceList)),
      supplierList(move(other.supplierList)),
      shipmentList(move(other.shipmentList)),
      generalInventory(move(other.generalInventory)),
      shelfLifeTable(move(other.shelfLifeTable)) {

    other.resourceList.clear();
    other.supplierList.clear();
    other.shipmentList.clear();
}

BurgerStore& BurgerStore::operator=(BurgerStore&& other) {
    if (this != &other) {
        vector<Resource*>::iterator resourceIt;
        for (resourceIt = resourceList.begin(); resourceIt != resourceList.end(); ++resourceIt) {
            delete *resourceIt;
        }

        vector<Supplier*>::iterator supplierIt;
        for (supplierIt = supplierList.begin(); supplierIt != supplierList.end(); ++supplierIt) {
            delete *supplierIt;
        }

        vector<Shipment*>::iterator shipmentIt;
        for (shipmentIt = shipmentList.begin(); shipmentIt != shipmentList.end(); ++shipmentIt) {
            delete *shipmentIt;
        }

        resourceList = move(other.resourceList);
        supplierList = move(other.supplierList);
        shipmentList = move(other.shipmentList);

        generalInventory = move(other.generalInventory);
        shelfLifeTable = move(other.shelfLifeTable);

        other.resourceList.clear();
        other.supplierList.clear();
        other.shipmentList.clear();
    }

    return *this;
}

//add 

void BurgerStore::addResource(Resource* resource) {
    addObject(resourceList, resource);
}

void BurgerStore::addSupplier(Supplier* supplier) {
    addObject(supplierList, supplier);
}

void BurgerStore::addShipment(Shipment* shipment) {
    addObject(shipmentList, shipment);
}


//Search id
Resource* BurgerStore::searchResource(int id) const {
    return searchObject(resourceList, id);
}

Supplier* BurgerStore::searchSupplier(int id) const {
    return searchObject(supplierList, id);
}

Shipment* BurgerStore::searchShipment(int id) const {
    return searchObject(shipmentList, id);
}


//Getters
const vector<Resource*>& BurgerStore::getResources() const {
    return resourceList;
}

const vector<Supplier*>& BurgerStore::getSuppliers() const {
    return supplierList;
}

const vector<Shipment*>& BurgerStore::getShipments() const {
    return shipmentList;
}

Inventory& BurgerStore::getInventory() {
    return generalInventory;
}

const Inventory& BurgerStore::getInventory() const {
    return generalInventory;
}

ShelfLifeTable& BurgerStore::getShelfLifeTable() {
    return shelfLifeTable;
}

const ShelfLifeTable& BurgerStore::getShelfLifeTable() const {
    return shelfLifeTable;
}
