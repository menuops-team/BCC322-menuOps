/**
 * @file BurgerStore.cpp
 * @brief Implements the aggregate domain model for resources, suppliers, and shipments.
 */

#include "BurgerStore.h"
#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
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

template <typename T>
void addOwned(vector<T*>& container, std::unique_ptr<T> object) {
    if (object) {
        container.push_back(object.get());
        object.release();
    }
}

template <typename T>
int nextId(const vector<T*>& objects) {
    int largest = 0;
    for (const T* object : objects) {
        if (object) largest = std::max(largest, object->getId());
    }
    if (largest == std::numeric_limits<int>::max()) {
        throw std::runtime_error("No identifiers available.");
    }
    return largest + 1;
}

}

/**
 * @brief Constructs BurgerStore and initializes the object.
 */
BurgerStore::BurgerStore() {}

BurgerStore::~BurgerStore() = default;

/**
 * @brief Constructs BurgerStore and copies the existing state into the new object.
 */
BurgerStore::BurgerStore(const BurgerStore& other) : BurgerStore() {
    pImpl_->generalInventory = other.pImpl_->generalInventory;
    pImpl_->shelfLifeTable = other.pImpl_->shelfLifeTable;
    for (const Resource* r : other.pImpl_->resourceList)
        addResource(BurgerFactory::copyResourceOwned(*r));
    for (const Supplier* s : other.pImpl_->supplierList)
        addSupplier(BurgerFactory::copySupplierOwned(*s));
    for (const Shipment* s : other.pImpl_->shipmentList)
        addShipment(BurgerFactory::copyShipmentOwned(*s));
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

void BurgerStore::addResource(Resource* resource) {
    addObject(pImpl_->resourceList, resource);
}

void BurgerStore::addSupplier(Supplier* supplier) {
    addObject(pImpl_->supplierList, supplier);
}

void BurgerStore::addShipment(Shipment* shipment) {
    addObject(pImpl_->shipmentList, shipment);
}


void BurgerStore::addResource(std::unique_ptr<Resource> resource) {
    addOwned(pImpl_->resourceList, std::move(resource));
}

void BurgerStore::addSupplier(std::unique_ptr<Supplier> supplier) {
    addOwned(pImpl_->supplierList, std::move(supplier));
}

void BurgerStore::addShipment(std::unique_ptr<Shipment> shipment) {
    addOwned(pImpl_->shipmentList, std::move(shipment));
}

bool BurgerStore::hasResourceNamed(const std::string& name) const {
    return std::any_of(pImpl_->resourceList.begin(), pImpl_->resourceList.end(),
                       [&name](const Resource* resource) { return resource->hasName(name); });
}

bool BurgerStore::hasSupplierCnpj(const std::string& cnpj) const {
    return std::any_of(pImpl_->supplierList.begin(), pImpl_->supplierList.end(),
                       [&cnpj](const Supplier* supplier) { return supplier->getCnpj() == cnpj; });
}

int BurgerStore::nextResourceId() const { return nextId(pImpl_->resourceList); }
int BurgerStore::nextSupplierId() const { return nextId(pImpl_->supplierList); }
int BurgerStore::nextShipmentId() const { return nextId(pImpl_->shipmentList); }

void BurgerStore::forEachResource(const std::function<void(const Resource&)>& visit) const {
    for (const Resource* resource : pImpl_->resourceList) visit(*resource);
}

void BurgerStore::forEachSupplier(const std::function<void(const Supplier&)>& visit) const {
    for (const Supplier* supplier : pImpl_->supplierList) visit(*supplier);
}

void BurgerStore::forEachShipment(const std::function<void(const Shipment&)>& visit) const {
    for (const Shipment* shipment : pImpl_->shipmentList) visit(*shipment);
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
