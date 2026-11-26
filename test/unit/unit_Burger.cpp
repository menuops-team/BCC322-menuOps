#include "unit_Burger.h"

#include <cassert>
#include <utility>

#include "Burger.h"
#include "Date.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

void UnitBurgerTests::populateCollections(Burger& burger) {
    burger.resourceList.push_back(new Resource(1, "Tomato"));
    burger.resourceList.push_back(new Resource(2, "Lettuce"));
    burger.supplierList.push_back(new Supplier(1, "Supplier A", "111", "Contact A", "Terms A"));
    burger.supplierList.push_back(new Supplier(2, "Supplier B", "222", "Contact B", "Terms B"));
    burger.shipmentList.push_back(new Shipment(1, 1, Date(1, 1, 2030)));
    burger.shipmentList.push_back(new Shipment(2, 2, Date(2, 1, 2030)));
}

void UnitBurgerTests::unit_Burger_constructor() {
    const Burger burger;
    assert(burger.resourceList.empty());
    assert(burger.supplierList.empty());
    assert(burger.shipmentList.empty());
    assert(burger.generalInventory.isEmpty());
}

void UnitBurgerTests::unit_Burger_destructor() {
    Burger* burger = new Burger;
    burger->resourceList.push_back(new Resource(1, "Tomato"));
    burger->supplierList.push_back(new Supplier(1, "Supplier", "123", "Contact", "Terms"));
    burger->shipmentList.push_back(new Shipment(1, 1, Date(1, 1, 2030)));
    delete burger;
}

void UnitBurgerTests::unit_Burger_copyConstructor() {
    Burger original;
    original.resourceList.push_back(new Resource(1, "Tomato"));
    original.supplierList.push_back(new Supplier(2, "Supplier", "123", "Contact", "Terms"));
    original.shipmentList.push_back(new Shipment(3, 2, Date(1, 1, 2030)));

    const Burger copied(original);
    assert(copied.resourceList.size() == 1);
    assert(copied.supplierList.size() == 1);
    assert(copied.shipmentList.size() == 1);
    assert(copied.resourceList[0] != original.resourceList[0]);
    assert(copied.supplierList[0] != original.supplierList[0]);
    assert(copied.shipmentList[0] != original.shipmentList[0]);
}

void UnitBurgerTests::unit_Burger_copyAssignment() {
    Burger source;
    source.resourceList.push_back(new Resource(1, "Tomato"));
    source.supplierList.push_back(new Supplier(2, "Supplier", "123", "Contact", "Terms"));
    source.shipmentList.push_back(new Shipment(3, 2, Date(1, 1, 2030)));
    Burger assigned;

    Burger& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.resourceList.size() == 1);
    assert(assigned.supplierList.size() == 1);
    assert(assigned.shipmentList.size() == 1);
    assert(assigned.resourceList[0] != source.resourceList[0]);
    assert(assigned.supplierList[0] != source.supplierList[0]);
    assert(assigned.shipmentList[0] != source.shipmentList[0]);
}

void UnitBurgerTests::unit_Burger_moveConstructor() {
    Burger source;
    Resource* resource = new Resource(1, "Tomato");
    Supplier* supplier = new Supplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = new Shipment(3, 2, Date(1, 1, 2030));
    source.resourceList.push_back(resource);
    source.supplierList.push_back(supplier);
    source.shipmentList.push_back(shipment);

    Burger moved(std::move(source));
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

void UnitBurgerTests::unit_Burger_moveAssignment() {
    Burger source;
    Resource* resource = new Resource(1, "Tomato");
    Supplier* supplier = new Supplier(2, "Supplier", "123", "Contact", "Terms");
    Shipment* shipment = new Shipment(3, 2, Date(1, 1, 2030));
    source.resourceList.push_back(resource);
    source.supplierList.push_back(supplier);
    source.shipmentList.push_back(shipment);
    Burger assigned;

    Burger& result = (assigned = std::move(source));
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

void UnitBurgerTests::unit_Burger_addResource() {
    Burger burger;
    Resource* resource = new Resource(1, "Tomato");
    burger.addResource(resource);
    assert(burger.resourceList.size() == 1);
    assert(burger.resourceList[0] == resource);
    burger.addResource(nullptr);
    assert(burger.resourceList.size() == 1);
}

void UnitBurgerTests::unit_Burger_addSupplier() {
    Burger burger;
    Supplier* supplier = new Supplier(1, "Supplier", "123", "Contact", "Terms");
    burger.addSupplier(supplier);
    assert(burger.supplierList.size() == 1);
    assert(burger.supplierList[0] == supplier);
    burger.addSupplier(nullptr);
    assert(burger.supplierList.size() == 1);
}

void UnitBurgerTests::unit_Burger_addShipment() {
    Burger burger;
    Shipment* shipment = new Shipment(1, 1, Date(1, 1, 2030));
    burger.addShipment(shipment);
    assert(burger.shipmentList.size() == 1);
    assert(burger.shipmentList[0] == shipment);
    burger.addShipment(nullptr);
    assert(burger.shipmentList.size() == 1);
}

void UnitBurgerTests::unit_Burger_searchResource() {
    Burger burger;
    Resource* resource = new Resource(7, "Tomato");
    burger.resourceList.push_back(resource);
    assert(burger.searchResource(7) == resource);
    assert(burger.searchResource(8) == nullptr);
}

void UnitBurgerTests::unit_Burger_searchSupplier() {
    Burger burger;
    Supplier* supplier = new Supplier(7, "Supplier", "123", "Contact", "Terms");
    burger.supplierList.push_back(supplier);
    assert(burger.searchSupplier(7) == supplier);
    assert(burger.searchSupplier(8) == nullptr);
}

void UnitBurgerTests::unit_Burger_searchShipment() {
    Burger burger;
    Shipment* shipment = new Shipment(7, 1, Date(1, 1, 2030));
    burger.shipmentList.push_back(shipment);
    assert(burger.searchShipment(7) == shipment);
    assert(burger.searchShipment(8) == nullptr);
}

void UnitBurgerTests::unit_Burger_getResources() {
    Burger burger;
    Resource* resource = new Resource(1, "Tomato");
    burger.resourceList.push_back(resource);
    const std::vector<Resource*>& resources = burger.getResources();
    assert(&resources == &burger.resourceList);
    assert(resources.size() == 1);
    assert(resources[0] == resource);
}

void UnitBurgerTests::unit_Burger_getSuppliers() {
    Burger burger;
    Supplier* supplier = new Supplier(1, "Supplier", "123", "Contact", "Terms");
    burger.supplierList.push_back(supplier);
    const std::vector<Supplier*>& suppliers = burger.getSuppliers();
    assert(&suppliers == &burger.supplierList);
    assert(suppliers.size() == 1);
    assert(suppliers[0] == supplier);
}

void UnitBurgerTests::unit_Burger_getShipments() {
    Burger burger;
    Shipment* shipment = new Shipment(1, 1, Date(1, 1, 2030));
    burger.shipmentList.push_back(shipment);
    const std::vector<Shipment*>& shipments = burger.getShipments();
    assert(&shipments == &burger.shipmentList);
    assert(shipments.size() == 1);
    assert(shipments[0] == shipment);
}

void UnitBurgerTests::unit_Burger_getInventory() {
    Burger burger;
    populateCollections(burger);
    Inventory& inventory = burger.getInventory();
    assert(&inventory == &burger.generalInventory);
}

void UnitBurgerTests::unit_Burger_getInventoryConst() {
    Burger setup;
    populateCollections(setup);
    const Burger& burger = setup;
    const Inventory& inventory = burger.getInventory();
    assert(&inventory == &setup.generalInventory);
}

void UnitBurgerTests::unit_Burger_getShelfLifeTable() {
    Burger burger;
    populateCollections(burger);
    ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &burger.shelfLifeTable);
}

void UnitBurgerTests::unit_Burger_getShelfLifeTableConst() {
    Burger setup;
    populateCollections(setup);
    const Burger& burger = setup;
    const ShelfLifeTable& table = burger.getShelfLifeTable();
    assert(&table == &setup.shelfLifeTable);
}

void run_unit_test_Burger() {
    UnitBurgerTests::unit_Burger_constructor();
    UnitBurgerTests::unit_Burger_destructor();
    UnitBurgerTests::unit_Burger_copyConstructor();
    UnitBurgerTests::unit_Burger_copyAssignment();
    UnitBurgerTests::unit_Burger_moveConstructor();
    UnitBurgerTests::unit_Burger_moveAssignment();
    UnitBurgerTests::unit_Burger_addResource();
    UnitBurgerTests::unit_Burger_addSupplier();
    UnitBurgerTests::unit_Burger_addShipment();
    UnitBurgerTests::unit_Burger_searchResource();
    UnitBurgerTests::unit_Burger_searchSupplier();
    UnitBurgerTests::unit_Burger_searchShipment();
    UnitBurgerTests::unit_Burger_getResources();
    UnitBurgerTests::unit_Burger_getSuppliers();
    UnitBurgerTests::unit_Burger_getShipments();
    UnitBurgerTests::unit_Burger_getInventory();
    UnitBurgerTests::unit_Burger_getInventoryConst();
    UnitBurgerTests::unit_Burger_getShelfLifeTable();
    UnitBurgerTests::unit_Burger_getShelfLifeTableConst();
}
