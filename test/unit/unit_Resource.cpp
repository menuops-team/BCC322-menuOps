/**
 * @file unit_Resource.cpp
 * @brief Implements the unit tests for Resource.
 */

#include "unit_Resource.h"

#include <cassert>
#include <stdexcept>
#include <string>

#include "Resource.h"
#include "BurgerFactory.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/CopyOnWrite.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"
#include "bodies/ResourceBatchServiceBody.h"


using namespace std;

void UnitResourceTests::unit_Resource_constructor() {
    const Resource resource = BurgerFactory::createResourceValue(1, "Blend");
    assert(resource.pImpl_->id == 1);
    assert(resource.pImpl_->name == "Blend");

    // invalid id
    bool thrown = false;
    try {
        Resource invalid = BurgerFactory::createResourceValue(0, "Blend");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);

    thrown = false;
    try {
        Resource invalid = BurgerFactory::createResourceValue(-5, "Blend");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);

    // invalid name
    thrown = false;
    try {
        Resource invalid = BurgerFactory::createResourceValue(1, "");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);

    thrown = false;
    try {
        Resource invalid = BurgerFactory::createResourceValue(1, "   ");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
}

void UnitResourceTests::unit_Resource_copyConstructor() {
    const Resource original = BurgerFactory::createResourceValue(2, "Pao");
    const Resource copied = BurgerFactory::copyResourceValue(original);
    assert(copied.pImpl_->id == 2);
    assert(copied.pImpl_->name == "Pao");

    // the copy is independent from the original
    Resource modified = BurgerFactory::copyResourceValue(original);
    makeUnique(modified.pImpl_);
    modified.pImpl_->id = 3;
    makeUnique(modified.pImpl_);
    modified.pImpl_->name = "Tomate";
    assert(original.pImpl_->id == 2);
    assert(original.pImpl_->name == "Pao");
}

void UnitResourceTests::unit_Resource_operatorAssignment() {
    Resource assigned = BurgerFactory::createResourceValue(1, "Blend");
    const Resource source = BurgerFactory::createResourceValue(2, "Pao");

    Resource& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->id == 2);
    assert(assigned.pImpl_->name == "Pao");

    // self-assignment keeps the content
    Resource& self = assigned;
    assigned = self;
    assert(assigned.pImpl_->id == 2);
    assert(assigned.pImpl_->name == "Pao");
}

void UnitResourceTests::unit_Resource_destructor() {
    {
        const Resource resource = BurgerFactory::createResourceValue(1, "Blend");
        (void)resource;
    }

    Resource* dynamic = BurgerFactory::createResource(1, "Blend");
    delete dynamic;
}

void UnitResourceTests::unit_Resource_getId() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");
    makeUnique(resource.pImpl_);
    resource.pImpl_->id = 7;
    assert(resource.getId() == 7);
}

void UnitResourceTests::unit_Resource_getName() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");
    makeUnique(resource.pImpl_);
    resource.pImpl_->name = "Queijo";
    assert(resource.getName() == "Queijo");
}

void UnitResourceTests::unit_Resource_setId() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");

    resource.setId(25);
    assert(resource.pImpl_->id == 25);

    // invalid ids throw and keep the previous value
    bool thrown = false;
    try {
        resource.setId(0);
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.pImpl_->id == 25);

    thrown = false;
    try {
        resource.setId(-1);
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.pImpl_->id == 25);
}

void UnitResourceTests::unit_Resource_setName() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");

    resource.setName("Tomate");
    assert(resource.pImpl_->name == "Tomate");

    // names with inner spaces are accepted
    resource.setName("Queijo Prato");
    assert(resource.pImpl_->name == "Queijo Prato");

    // empty or whitespace-only names throw and keep the previous value
    bool thrown = false;
    try {
        resource.setName("");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.pImpl_->name == "Queijo Prato");

    thrown = false;
    try {
        resource.setName(" \t\n\r\f\v");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.pImpl_->name == "Queijo Prato");
}

void run_unit_test_Resource() {
    UnitResourceTests::unit_Resource_constructor();
    UnitResourceTests::unit_Resource_copyConstructor();
    UnitResourceTests::unit_Resource_operatorAssignment();
    UnitResourceTests::unit_Resource_destructor();
    UnitResourceTests::unit_Resource_getId();
    UnitResourceTests::unit_Resource_getName();
    UnitResourceTests::unit_Resource_setId();
    UnitResourceTests::unit_Resource_setName();
}
