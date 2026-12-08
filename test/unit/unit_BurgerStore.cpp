/**
 * @file unit_BurgerStore.cpp
 * @brief Implements the unit tests for BurgerStore.
 */

#include "unit_BurgerStore.h"

#include <cassert>
#include <utility>

#include "BurgerStore.h"
#include "BurgerFactory.h"
#include "Date.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"
#include "bodies/ResourceBatchServiceBody.h"


void UnitBurgerStoreTests::populateCollections(BurgerStore& burger) {
    burger.pImpl_->resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    burger.pImpl_->resourceList.push_back(BurgerFactory::createResource(2, "Lettuce"));
    burger.pImpl_->supplierList.push_back(BurgerFactory::createSupplier(1, "Supplier A", "111", "Contact A", "Terms A"));
    burger.pImpl_->supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier B", "222", "Contact B", "Terms B"));
    burger.pImpl_->shipmentList.push_back(BurgerFactory::createShipment(1, 1, Date(1, 1, 2030)));
    burger.pImpl_->shipmentList.push_back(BurgerFactory::createShipment(2, 2, Date(2, 1, 2030)));
}

void UnitBurgerStoreTests::unit_BurgerStore_constructor() {
    const BurgerStore burger;
    assert(burger.pImpl_->resourceList.empty());
    assert(burger.pImpl_->supplierList.empty());
    assert(burger.pImpl_->shipmentList.empty());
    assert(burger.pImpl_->generalInventory.isEmpty());
}

void UnitBurgerStoreTests::unit_BurgerStore_destructor() {
    BurgerStore* burger = new BurgerStore;
    burger->pImpl_->resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    burger->pImpl_->supplierList.push_back(BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms"));
    burger->pImpl_->shipmentList.push_back(BurgerFactory::createShipment(1, 1, Date(1, 1, 2030)));
    delete burger;
}

void UnitBurgerStoreTests::unit_BurgerStore_copyConstructor() {
    BurgerStore original;
    original.pImpl_->resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    original.pImpl_->supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms"));
    original.pImpl_->shipmentList.push_back(BurgerFactory::createShipment(3, 2, Date(1, 1, 2030)));

    const BurgerStore copied(original);
    assert(copied.pImpl_->resourceList.size() == 1);
    assert(copied.pImpl_->supplierList.size() == 1);
    assert(copied.pImpl_->shipmentList.size() == 1);
    assert(copied.pImpl_->resourceList[0] != original.pImpl_->resourceList[0]);
    assert(copied.pImpl_->supplierList[0] != original.pImpl_->supplierList[0]);
    assert(copied.pImpl_->shipmentList[0] != original.pImpl_->shipmentList[0]);
}

void UnitBurgerStoreTests::unit_BurgerStore_copyAssignment() {
    BurgerStore source;
    source.pImpl_->resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    source.pImpl_->supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms"));
    source.pImpl_->shipmentList.push_back(BurgerFactory::createShipment(3, 2, Date(1, 1, 2030)));
    BurgerStore assigned;

    BurgerStore& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->resourceList.size() == 1);
    assert(assigned.pImpl_->supplierList.size() == 1);
    assert(assigned.pImpl_->shipmentList.size() == 1);
    assert(assigned.pImpl_->resourceList[0] != source.pImpl_->resourceList[0]);
    assert(assigned.pImpl_->supplierList[0] != source.pImpl_->supplierList[0]);
    assert(assigned.pImpl_->shipmentList[0] != source.pImpl_->shipmentList[0]);
}

void UnitBurgerStoreTests::unit_BurgerStore_moveConstructor() {
    BurgerStore source;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    Supplier* supplier = BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = BurgerFactory::createShipment(3, 2, Date(1, 1, 2030));
    source.pImpl_->resourceList.push_back(resource);
    source.pImpl_->supplierList.push_back(supplier);
    source.pImpl_->shipmentList.push_back(shipment);

    BurgerStore moved(std::move(source));
    assert(moved.pImpl_->resourceList.size() == 1);
    assert(moved.pImpl_->supplierList.size() == 1);
    assert(moved.pImpl_->shipmentList.size() == 1);
    assert(moved.pImpl_->resourceList[0] == resource);
    assert(moved.pImpl_->supplierList[0] == supplier);
    assert(moved.pImpl_->shipmentList[0] == shipment);
    assert(source.pImpl_->resourceList.empty());
    assert(source.pImpl_->supplierList.empty());
    assert(source.pImpl_->shipmentList.empty());
}

void UnitBurgerStoreTests::unit_BurgerStore_moveAssignment() {
    BurgerStore source;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    Supplier* supplier = BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = BurgerFactory::createShipment(3, 2, Date(1, 1, 2030));
    source.pImpl_->resourceList.push_back(resource);
    source.pImpl_->supplierList.push_back(supplier);
    source.pImpl_->shipmentList.push_back(shipment);
    BurgerStore assigned;

    BurgerStore& result = (assigned = std::move(source));
    assert(&result == &assigned);
    assert(assigned.pImpl_->resourceList.size() == 1);
    assert(assigned.pImpl_->supplierList.size() == 1);
    assert(assigned.pImpl_->shipmentList.size() == 1);
    assert(assigned.pImpl_->resourceList[0] == resource);
    assert(assigned.pImpl_->supplierList[0] == supplier);
    assert(assigned.pImpl_->shipmentList[0] == shipment);
    assert(source.pImpl_->resourceList.empty());
    assert(source.pImpl_->supplierList.empty());
    assert(source.pImpl_->shipmentList.empty());
}

void UnitBurgerStoreTests::unit_BurgerStore_addResource() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    burger.addResource(resource);
    assert(burger.pImpl_->resourceList.size() == 1);
    assert(burger.pImpl_->resourceList[0] == resource);
    burger.addResource(nullptr);
    assert(burger.pImpl_->resourceList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_addSupplier() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms");
    burger.addSupplier(supplier);
    assert(burger.pImpl_->supplierList.size() == 1);
    assert(burger.pImpl_->supplierList[0] == supplier);
    burger.addSupplier(nullptr);
    assert(burger.pImpl_->supplierList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_addShipment() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(1, 1, Date(1, 1, 2030));
    burger.addShipment(shipment);
    assert(burger.pImpl_->shipmentList.size() == 1);
    assert(burger.pImpl_->shipmentList[0] == shipment);
    burger.addShipment(nullptr);
    assert(burger.pImpl_->shipmentList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchResource() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(7, "Tomato");
    burger.pImpl_->resourceList.push_back(resource);
    assert(burger.searchResource(7) == resource);
    assert(burger.searchResource(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchSupplier() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(7, "Supplier", "123", "Contact", "Terms");
    burger.pImpl_->supplierList.push_back(supplier);
    assert(burger.searchSupplier(7) == supplier);
    assert(burger.searchSupplier(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchShipment() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(7, 1, Date(1, 1, 2030));
    burger.pImpl_->shipmentList.push_back(shipment);
    assert(burger.searchShipment(7) == shipment);
    assert(burger.searchShipment(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_getResources() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    burger.pImpl_->resourceList.push_back(resource);
    const std::vector<Resource*>& resources = burger.getResources();
    assert(&resources == &burger.pImpl_->resourceList);
    assert(resources.size() == 1);
    assert(resources[0] == resource);
}

void UnitBurgerStoreTests::unit_BurgerStore_getSuppliers() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms");
    burger.pImpl_->supplierList.push_back(supplier);
    const std::vector<Supplier*>& suppliers = burger.getSuppliers();
    assert(&suppliers == &burger.pImpl_->supplierList);
    assert(suppliers.size() == 1);
    assert(suppliers[0] == supplier);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShipments() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(1, 1, Date(1, 1, 2030));
    burger.pImpl_->shipmentList.push_back(shipment);
    const std::vector<Shipment*>& shipments = burger.getShipments();
    assert(&shipments == &burger.pImpl_->shipmentList);
    assert(shipments.size() == 1);
    assert(shipments[0] == shipment);
}

void UnitBurgerStoreTests::unit_BurgerStore_getInventory() {
    BurgerStore burger;
    populateCollections(burger);
    Inventory& inventory = burger.getInventory();
    assert(&inventory == &burger.pImpl_->generalInventory);
}

void UnitBurgerStoreTests::unit_BurgerStore_getInventoryConst() {
    BurgerStore setup;
    populateCollections(setup);
    const BurgerStore& burger = setup;
    const Inventory& inventory = burger.getInventory();
    assert(&inventory == &setup.pImpl_->generalInventory);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTable() {
    BurgerStore burger;
    populateCollections(burger);
    ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &burger.pImpl_->shelfLifeTable);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTableConst() {
    BurgerStore setup;
    populateCollections(setup);
    const BurgerStore& burger = setup;
    const ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &setup.pImpl_->shelfLifeTable);
}

void run_unit_test_BurgerStore() {
    UnitBurgerStoreTests::unit_BurgerStore_constructor();
    UnitBurgerStoreTests::unit_BurgerStore_destructor();
    UnitBurgerStoreTests::unit_BurgerStore_copyConstructor();
    UnitBurgerStoreTests::unit_BurgerStore_copyAssignment();
    UnitBurgerStoreTests::unit_BurgerStore_moveConstructor();
    UnitBurgerStoreTests::unit_BurgerStore_moveAssignment();
    UnitBurgerStoreTests::unit_BurgerStore_addResource();
    UnitBurgerStoreTests::unit_BurgerStore_addSupplier();
    UnitBurgerStoreTests::unit_BurgerStore_addShipment();
    UnitBurgerStoreTests::unit_BurgerStore_searchResource();
    UnitBurgerStoreTests::unit_BurgerStore_searchSupplier();
    UnitBurgerStoreTests::unit_BurgerStore_searchShipment();
    UnitBurgerStoreTests::unit_BurgerStore_getResources();
    UnitBurgerStoreTests::unit_BurgerStore_getSuppliers();
    UnitBurgerStoreTests::unit_BurgerStore_getShipments();
    UnitBurgerStoreTests::unit_BurgerStore_getInventory();
    UnitBurgerStoreTests::unit_BurgerStore_getInventoryConst();
    UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTable();
    UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTableConst();
}
