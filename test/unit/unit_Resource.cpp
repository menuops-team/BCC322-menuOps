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

using namespace std;

void UnitResourceTests::unit_Resource_constructor() {
    const Resource resource = BurgerFactory::createResourceValue(1, "Blend");
    assert(resource.id == 1);
    assert(resource.name == "Blend");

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
    assert(copied.id == 2);
    assert(copied.name == "Pao");

    // the copy is independent from the original
    Resource modified = BurgerFactory::copyResourceValue(original);
    modified.id = 3;
    modified.name = "Tomate";
    assert(original.id == 2);
    assert(original.name == "Pao");
}

void UnitResourceTests::unit_Resource_operatorAssignment() {
    Resource assigned = BurgerFactory::createResourceValue(1, "Blend");
    const Resource source = BurgerFactory::createResourceValue(2, "Pao");

    Resource& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.id == 2);
    assert(assigned.name == "Pao");

    // self-assignment keeps the content
    Resource& self = assigned;
    assigned = self;
    assert(assigned.id == 2);
    assert(assigned.name == "Pao");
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
    resource.id = 7;
    assert(resource.getId() == 7);
}

void UnitResourceTests::unit_Resource_getName() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");
    resource.name = "Queijo";
    assert(resource.getName() == "Queijo");
}

void UnitResourceTests::unit_Resource_setId() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");

    resource.setId(25);
    assert(resource.id == 25);

    // invalid ids throw and keep the previous value
    bool thrown = false;
    try {
        resource.setId(0);
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.id == 25);

    thrown = false;
    try {
        resource.setId(-1);
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.id == 25);
}

void UnitResourceTests::unit_Resource_setName() {
    Resource resource = BurgerFactory::createResourceValue(1, "Blend");

    resource.setName("Tomate");
    assert(resource.name == "Tomate");

    // names with inner spaces are accepted
    resource.setName("Queijo Prato");
    assert(resource.name == "Queijo Prato");

    // empty or whitespace-only names throw and keep the previous value
    bool thrown = false;
    try {
        resource.setName("");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.name == "Queijo Prato");

    thrown = false;
    try {
        resource.setName(" \t\n\r\f\v");
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
    assert(resource.name == "Queijo Prato");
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
