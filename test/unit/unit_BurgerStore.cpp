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

void UnitBurgerStoreTests::populateCollections(BurgerStore& burger) {
    burger.resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    burger.resourceList.push_back(BurgerFactory::createResource(2, "Lettuce"));
    burger.supplierList.push_back(BurgerFactory::createSupplier(1, "Supplier A", "111", "Contact A", "Terms A"));
    burger.supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier B", "222", "Contact B", "Terms B"));
    burger.shipmentList.push_back(BurgerFactory::createShipment(1, 1, Date(1, 1, 2030)));
    burger.shipmentList.push_back(BurgerFactory::createShipment(2, 2, Date(2, 1, 2030)));
}

void UnitBurgerStoreTests::unit_BurgerStore_constructor() {
    const BurgerStore burger;
    assert(burger.resourceList.empty());
    assert(burger.supplierList.empty());
    assert(burger.shipmentList.empty());
    assert(burger.generalInventory.isEmpty());
}

void UnitBurgerStoreTests::unit_BurgerStore_destructor() {
    BurgerStore* burger = new BurgerStore;
    burger->resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    burger->supplierList.push_back(BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms"));
    burger->shipmentList.push_back(BurgerFactory::createShipment(1, 1, Date(1, 1, 2030)));
    delete burger;
}

void UnitBurgerStoreTests::unit_BurgerStore_copyConstructor() {
    BurgerStore original;
    original.resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    original.supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms"));
    original.shipmentList.push_back(BurgerFactory::createShipment(3, 2, Date(1, 1, 2030)));

    const BurgerStore copied(original);
    assert(copied.resourceList.size() == 1);
    assert(copied.supplierList.size() == 1);
    assert(copied.shipmentList.size() == 1);
    assert(copied.resourceList[0] != original.resourceList[0]);
    assert(copied.supplierList[0] != original.supplierList[0]);
    assert(copied.shipmentList[0] != original.shipmentList[0]);
}

void UnitBurgerStoreTests::unit_BurgerStore_copyAssignment() {
    BurgerStore source;
    source.resourceList.push_back(BurgerFactory::createResource(1, "Tomato"));
    source.supplierList.push_back(BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms"));
    source.shipmentList.push_back(BurgerFactory::createShipment(3, 2, Date(1, 1, 2030)));
    BurgerStore assigned;

    BurgerStore& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.resourceList.size() == 1);
    assert(assigned.supplierList.size() == 1);
    assert(assigned.shipmentList.size() == 1);
    assert(assigned.resourceList[0] != source.resourceList[0]);
    assert(assigned.supplierList[0] != source.supplierList[0]);
    assert(assigned.shipmentList[0] != source.shipmentList[0]);
}

void UnitBurgerStoreTests::unit_BurgerStore_moveConstructor() {
    BurgerStore source;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    Supplier* supplier = BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = BurgerFactory::createShipment(3, 2, Date(1, 1, 2030));
    source.resourceList.push_back(resource);
    source.supplierList.push_back(supplier);
    source.shipmentList.push_back(shipment);

    BurgerStore moved(std::move(source));
    assert(moved.resourceList.size() == 1);
    assert(moved.supplierList.size() == 1);
    assert(moved.shipmentList.size() == 1);
    assert(moved.resourceList[0] == resource);
    assert(moved.supplierList[0] == supplier);
    assert(moved.shipmentList[0] == shipment);
    assert(source.resourceList.empty());
    assert(source.supplierList.empty());
    assert(source.shipmentList.empty());
}

void UnitBurgerStoreTests::unit_BurgerStore_moveAssignment() {
    BurgerStore source;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    Supplier* supplier = BurgerFactory::createSupplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = BurgerFactory::createShipment(3, 2, Date(1, 1, 2030));
    source.resourceList.push_back(resource);
    source.supplierList.push_back(supplier);
    source.shipmentList.push_back(shipment);
    BurgerStore assigned;

    BurgerStore& result = (assigned = std::move(source));
    assert(&result == &assigned);
    assert(assigned.resourceList.size() == 1);
    assert(assigned.supplierList.size() == 1);
    assert(assigned.shipmentList.size() == 1);
    assert(assigned.resourceList[0] == resource);
    assert(assigned.supplierList[0] == supplier);
    assert(assigned.shipmentList[0] == shipment);
    assert(source.resourceList.empty());
    assert(source.supplierList.empty());
    assert(source.shipmentList.empty());
}

void UnitBurgerStoreTests::unit_BurgerStore_addResource() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    burger.addResource(resource);
    assert(burger.resourceList.size() == 1);
    assert(burger.resourceList[0] == resource);
    burger.addResource(nullptr);
    assert(burger.resourceList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_addSupplier() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms");
    burger.addSupplier(supplier);
    assert(burger.supplierList.size() == 1);
    assert(burger.supplierList[0] == supplier);
    burger.addSupplier(nullptr);
    assert(burger.supplierList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_addShipment() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(1, 1, Date(1, 1, 2030));
    burger.addShipment(shipment);
    assert(burger.shipmentList.size() == 1);
    assert(burger.shipmentList[0] == shipment);
    burger.addShipment(nullptr);
    assert(burger.shipmentList.size() == 1);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchResource() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(7, "Tomato");
    burger.resourceList.push_back(resource);
    assert(burger.searchResource(7) == resource);
    assert(burger.searchResource(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchSupplier() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(7, "Supplier", "123", "Contact", "Terms");
    burger.supplierList.push_back(supplier);
    assert(burger.searchSupplier(7) == supplier);
    assert(burger.searchSupplier(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_searchShipment() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(7, 1, Date(1, 1, 2030));
    burger.shipmentList.push_back(shipment);
    assert(burger.searchShipment(7) == shipment);
    assert(burger.searchShipment(8) == nullptr);
}

void UnitBurgerStoreTests::unit_BurgerStore_getResources() {
    BurgerStore burger;
    Resource* resource = BurgerFactory::createResource(1, "Tomato");
    burger.resourceList.push_back(resource);
    const std::vector<Resource*>& resources = burger.getResources();
    assert(&resources == &burger.resourceList);
    assert(resources.size() == 1);
    assert(resources[0] == resource);
}

void UnitBurgerStoreTests::unit_BurgerStore_getSuppliers() {
    BurgerStore burger;
    Supplier* supplier = BurgerFactory::createSupplier(1, "Supplier", "123", "Contact", "Terms");
    burger.supplierList.push_back(supplier);
    const std::vector<Supplier*>& suppliers = burger.getSuppliers();
    assert(&suppliers == &burger.supplierList);
    assert(suppliers.size() == 1);
    assert(suppliers[0] == supplier);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShipments() {
    BurgerStore burger;
    Shipment* shipment = BurgerFactory::createShipment(1, 1, Date(1, 1, 2030));
    burger.shipmentList.push_back(shipment);
    const std::vector<Shipment*>& shipments = burger.getShipments();
    assert(&shipments == &burger.shipmentList);
    assert(shipments.size() == 1);
    assert(shipments[0] == shipment);
}

void UnitBurgerStoreTests::unit_BurgerStore_getInventory() {
    BurgerStore burger;
    populateCollections(burger);
    Inventory& inventory = burger.getInventory();
    assert(&inventory == &burger.generalInventory);
}

void UnitBurgerStoreTests::unit_BurgerStore_getInventoryConst() {
    BurgerStore setup;
    populateCollections(setup);
    const BurgerStore& burger = setup;
    const Inventory& inventory = burger.getInventory();
    assert(&inventory == &setup.generalInventory);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTable() {
    BurgerStore burger;
    populateCollections(burger);
    ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &burger.shelfLifeTable);
}

void UnitBurgerStoreTests::unit_BurgerStore_getShelfLifeTableConst() {
    BurgerStore setup;
    populateCollections(setup);
    const BurgerStore& burger = setup;
    const ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &setup.shelfLifeTable);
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
