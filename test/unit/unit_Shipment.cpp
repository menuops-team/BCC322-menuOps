/**
 * @file unit_Shipment.cpp
 * @brief Implements the unit tests for Shipment.
 */

#include "unit_Shipment.h"

#include <cassert>
#include <map>

#include "Date.h"
#include "Shipment.h"
#include "BurgerFactory.h"

using namespace std;

void UnitShipmentTests::unit_Shipment_constructor() {
    const Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    assert(shipment.id == 1);
    assert(shipment.supplierId == 2);
    assert(shipment.receiptDate == Date(25, 11, 2026));
    assert(!shipment.accepted);
    assert(shipment.resources.empty());
}

void UnitShipmentTests::unit_Shipment_copyConstructor() {
    Shipment original = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    original.accepted = true;
    original.resources[10] = 5.5;

    Shipment copied = BurgerFactory::copyShipmentValue(original);
    assert(copied.id == 1);
    assert(copied.supplierId == 2);
    assert(copied.receiptDate == Date(25, 11, 2026));
    assert(copied.accepted);
    assert(copied.resources.size() == 1);
    assert(copied.resources.at(10) == 5.5);

    // the copy is independent from the original
    copied.resources[20] = 1.0;
    copied.id = 9;
    assert(original.resources.size() == 1);
    assert(original.id == 1);
}

void UnitShipmentTests::unit_Shipment_operatorAssignment() {
    Shipment assigned = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    assigned.resources[99] = 1.0;

    Shipment source = BurgerFactory::createShipmentDraft(5, 6, Date(25, 11, 2026));
    source.accepted = true;
    source.resources[10] = 5.5;

    Shipment& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.id == 5);
    assert(assigned.supplierId == 6);
    assert(assigned.receiptDate == Date(25, 11, 2026));
    assert(assigned.accepted);
    assert(assigned.resources.size() == 1);
    assert(assigned.resources.at(10) == 5.5);

    // self-assignment keeps the content
    Shipment& self = assigned;
    assigned = self;
    assert(assigned.id == 5);
    assert(assigned.resources.size() == 1);
}

void UnitShipmentTests::unit_Shipment_destructor() {
    {
        const Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
        (void)shipment;
    }

    Shipment* dynamic = BurgerFactory::createShipment(1, 2, Date(25, 11, 2026));
    delete dynamic;
}

void UnitShipmentTests::unit_Shipment_getId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.id = 7;
    assert(shipment.getId() == 7);
}

void UnitShipmentTests::unit_Shipment_getSupplierId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.supplierId = 8;
    assert(shipment.getSupplierId() == 8);
}

void UnitShipmentTests::unit_Shipment_getReceiptDate() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    shipment.receiptDate = Date(25, 11, 2026);
    assert(shipment.getReceiptDate() == Date(25, 11, 2026));
}

void UnitShipmentTests::unit_Shipment_isAccepted() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.accepted = false;
    assert(!shipment.isAccepted());

    shipment.accepted = true;
    assert(shipment.isAccepted());
}

void UnitShipmentTests::unit_Shipment_setId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.setId(30);
    assert(shipment.id == 30);
}

void UnitShipmentTests::unit_Shipment_setSupplierId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.setSupplierId(40);
    assert(shipment.supplierId == 40);
}

void UnitShipmentTests::unit_Shipment_setReceiptDate() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    shipment.setReceiptDate(Date(25, 11, 2026));
    assert(shipment.receiptDate == Date(25, 11, 2026));
}

void UnitShipmentTests::unit_Shipment_setAccepted() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));

    shipment.setAccepted(true);
    assert(shipment.accepted);

    shipment.setAccepted(false);
    assert(!shipment.accepted);
}

void UnitShipmentTests::unit_Shipment_addResource() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));

    shipment.addResource(10, 5.5);
    assert(shipment.resources.size() == 1);
    assert(shipment.resources.at(10) == 5.5);

    // different resource creates another entry
    shipment.addResource(20, 3.0);
    assert(shipment.resources.size() == 2);
    assert(shipment.resources.at(20) == 3.0);

    // same resource accumulates the quantity
    shipment.addResource(10, 4.5);
    assert(shipment.resources.size() == 2);
    assert(shipment.resources.at(10) == 10.0);
}

void UnitShipmentTests::unit_Shipment_removeResource() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.resources[10] = 5.5;
    shipment.resources[20] = 3.0;

    assert(shipment.removeResource(10));
    assert(shipment.resources.size() == 1);
    assert(shipment.resources.count(10) == 0);
    assert(shipment.resources.count(20) == 1);

    // unknown resource or already removed
    assert(!shipment.removeResource(10));
    assert(!shipment.removeResource(99));
    assert(shipment.resources.size() == 1);

    assert(shipment.removeResource(20));
    assert(shipment.resources.empty());
}

void UnitShipmentTests::unit_Shipment_getResources() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    assert(shipment.getResources().empty());

    shipment.resources[10] = 5.5;
    shipment.resources[20] = 3.0;

    const map<int, double>& resources = shipment.getResources();
    assert(&resources == &shipment.resources);
    assert(resources.size() == 2);
    assert(resources.at(10) == 5.5);
    assert(resources.at(20) == 3.0);
}

void run_unit_test_Shipment() {
    UnitShipmentTests::unit_Shipment_constructor();
    UnitShipmentTests::unit_Shipment_copyConstructor();
    UnitShipmentTests::unit_Shipment_operatorAssignment();
    UnitShipmentTests::unit_Shipment_destructor();
    UnitShipmentTests::unit_Shipment_getId();
    UnitShipmentTests::unit_Shipment_getSupplierId();
    UnitShipmentTests::unit_Shipment_getReceiptDate();
    UnitShipmentTests::unit_Shipment_isAccepted();
    UnitShipmentTests::unit_Shipment_setId();
    UnitShipmentTests::unit_Shipment_setSupplierId();
    UnitShipmentTests::unit_Shipment_setReceiptDate();
    UnitShipmentTests::unit_Shipment_setAccepted();
    UnitShipmentTests::unit_Shipment_addResource();
    UnitShipmentTests::unit_Shipment_removeResource();
    UnitShipmentTests::unit_Shipment_getResources();
}
