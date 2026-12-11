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
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/CopyOnWrite.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"


using namespace std;

void UnitShipmentTests::unit_Shipment_constructor() {
    const Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    assert(shipment.pImpl_->id == 1);
    assert(shipment.pImpl_->supplierId == 2);
    assert(shipment.pImpl_->receiptDate == Date(25, 11, 2026));
    assert(!shipment.pImpl_->accepted);
    assert(shipment.pImpl_->resources.empty());
}

void UnitShipmentTests::unit_Shipment_copyConstructor() {
    auto restored = Shipment::restore(1, 2, Date(25, 11, 2026), true,
                                      {{10, 5.5}}, {});
    Shipment original = BurgerFactory::copyShipmentValue(*restored);

    Shipment copied = BurgerFactory::copyShipmentValue(original);
    assert(copied.pImpl_->id == 1);
    assert(copied.pImpl_->supplierId == 2);
    assert(copied.pImpl_->receiptDate == Date(25, 11, 2026));
    assert(copied.pImpl_->accepted);
    assert(copied.pImpl_->resources.size() == 1);
    assert(copied.pImpl_->resources.at(10) == 5.5);

    // the copy is independent from the original
    makeUnique(copied.pImpl_);
    copied.pImpl_->resources[20] = 1.0;
    makeUnique(copied.pImpl_);
    copied.pImpl_->id = 9;
    assert(original.pImpl_->resources.size() == 1);
    assert(original.pImpl_->id == 1);
}

void UnitShipmentTests::unit_Shipment_operatorAssignment() {
    Shipment assigned = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    makeUnique(assigned.pImpl_);
    assigned.pImpl_->resources[99] = 1.0;

    auto restored = Shipment::restore(5, 6, Date(25, 11, 2026), true,
                                     {{10, 5.5}}, {});
    Shipment source = BurgerFactory::copyShipmentValue(*restored);

    Shipment& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->id == 5);
    assert(assigned.pImpl_->supplierId == 6);
    assert(assigned.pImpl_->receiptDate == Date(25, 11, 2026));
    assert(assigned.pImpl_->accepted);
    assert(assigned.pImpl_->resources.size() == 1);
    assert(assigned.pImpl_->resources.at(10) == 5.5);

    // self-assignment keeps the content
    Shipment& self = assigned;
    assigned = self;
    assert(assigned.pImpl_->id == 5);
    assert(assigned.pImpl_->resources.size() == 1);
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
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->id = 7;
    assert(shipment.getId() == 7);
}

void UnitShipmentTests::unit_Shipment_getSupplierId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->supplierId = 8;
    assert(shipment.getSupplierId() == 8);
}

void UnitShipmentTests::unit_Shipment_getReceiptDate() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->receiptDate = Date(25, 11, 2026);
    assert(shipment.getReceiptDate() == Date(25, 11, 2026));
}

void UnitShipmentTests::unit_Shipment_isAccepted() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    assert(!shipment.isAccepted());
    shipment.addResource(10, 5.5);
    assert(shipment.accept({{10, 5.5}}));
    assert(shipment.isAccepted());
}

void UnitShipmentTests::unit_Shipment_setId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.setId(30);
    assert(shipment.pImpl_->id == 30);
}

void UnitShipmentTests::unit_Shipment_setSupplierId() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    shipment.setSupplierId(40);
    assert(shipment.pImpl_->supplierId == 40);
}

void UnitShipmentTests::unit_Shipment_setReceiptDate() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(1, 1, 2000));
    shipment.setReceiptDate(Date(25, 11, 2026));
    assert(shipment.pImpl_->receiptDate == Date(25, 11, 2026));
}

void UnitShipmentTests::unit_Shipment_accept() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));

    assert(!shipment.canBeAccepted());
    assert(!shipment.accept({}));
    shipment.addResource(10, 5.5);
    assert(shipment.canBeAccepted());
    assert(!shipment.accept({{10, 4.5}}));
    assert(!shipment.isAccepted());
    assert(shipment.accept({{10, 5.5}}));
    assert(shipment.isAccepted());
    assert(!shipment.canBeAccepted());
    assert(!shipment.accept({{10, 5.5}}));
}

void UnitShipmentTests::unit_Shipment_addResource() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));

    shipment.addResource(10, 5.5);
    assert(shipment.pImpl_->resources.size() == 1);
    assert(shipment.pImpl_->resources.at(10) == 5.5);

    // different resource creates another entry
    shipment.addResource(20, 3.0);
    assert(shipment.pImpl_->resources.size() == 2);
    assert(shipment.pImpl_->resources.at(20) == 3.0);

    // same resource accumulates the quantity
    shipment.addResource(10, 4.5);
    assert(shipment.pImpl_->resources.size() == 2);
    assert(shipment.pImpl_->resources.at(10) == 10.0);
}

void UnitShipmentTests::unit_Shipment_removeResource() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->resources[10] = 5.5;
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->resources[20] = 3.0;

    assert(shipment.removeResource(10));
    assert(shipment.pImpl_->resources.size() == 1);
    assert(shipment.pImpl_->resources.count(10) == 0);
    assert(shipment.pImpl_->resources.count(20) == 1);

    // unknown resource or already removed
    assert(!shipment.removeResource(10));
    assert(!shipment.removeResource(99));
    assert(shipment.pImpl_->resources.size() == 1);

    assert(shipment.removeResource(20));
    assert(shipment.pImpl_->resources.empty());
}

void UnitShipmentTests::unit_Shipment_getResources() {
    Shipment shipment = BurgerFactory::createShipmentDraft(1, 2, Date(25, 11, 2026));
    assert(shipment.getResources().empty());

    makeUnique(shipment.pImpl_);
    shipment.pImpl_->resources[10] = 5.5;
    makeUnique(shipment.pImpl_);
    shipment.pImpl_->resources[20] = 3.0;

    const map<int, double>& resources = shipment.getResources();
    assert(&resources == &shipment.pImpl_->resources);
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
    UnitShipmentTests::unit_Shipment_accept();
    UnitShipmentTests::unit_Shipment_addResource();
    UnitShipmentTests::unit_Shipment_removeResource();
    UnitShipmentTests::unit_Shipment_getResources();
}
