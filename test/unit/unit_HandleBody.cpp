/**
 * @file unit_HandleBody.cpp
 * @brief Implements tests for the Handle/Body ownership pattern.
 */
#include "unit_HandleBody.h"

#include <cassert>
#include <iostream>
#include <string>

#include "Batch.h"
#include "Date.h"
#include "Inventory.h"
#include "bodies/BatchBody.h"
#include "bodies/DateBody.h"
#include "bodies/InventoryBody.h"

namespace {

int numHandleCreated = 0, numHandleDeleted = 0, numBodyCreated = 0, numBodyDeleted = 0;

class System {                      // mesma interface de Sistema.h
public:
    virtual ~System() = default;
    virtual double getValue() = 0;
    virtual std::string getName() = 0;
};

class SystemBody : public Body {
public:
    SystemBody() { ++numBodyCreated; }
    ~SystemBody() override { ++numBodyDeleted; }
    std::string name;
    double value = 0.0;
};

class SystemHandle : public System, public Handle<SystemBody> {
public:
    SystemHandle(const std::string& name, double value) {
        pImpl_->name = name;
        pImpl_->value = value;
        ++numHandleCreated;
    }
    SystemHandle(const SystemHandle& other) : System(), Handle<SystemBody>(other) { ++numHandleCreated; }
    SystemHandle& operator=(const SystemHandle&) = default;   // usa o operator= do Handle
    ~SystemHandle() override { ++numHandleDeleted; }
    double getValue() override { return pImpl_->value; }
    std::string getName() override { return pImpl_->name; }
    int references() { return pImpl_->refCount(); }
};

}

void UnitHandleBodyTests::unit_Handle_systemMain() {
    SystemHandle s3("tiago", 7), s4("antonio", 8);
    assert(s3.getName() == "tiago" && s4.getName() == "antonio");

    s3 = s4;                                  // s3 passa a usar o corpo de s4
    assert(s3.getName() == "antonio" && s3.getValue() == 8);
    assert(s4.references() == 2 && numBodyDeleted == 1);

    SystemHandle& self = s3;
    s3 = self;                                // autoatribuicao
    assert(s3.references() == 2 && numBodyDeleted == 1);

    System& system = s3;                      // uso pela interface
    assert(system.getName() == "antonio");

    SystemHandle copy(s3);
    assert(copy.references() == 3 && numBodyCreated == 2);
}

void UnitHandleBodyTests::unit_Handle_lifeCycle() {
    // O escopo anterior terminou: tudo o que foi criado deve ter sido destruido.
    assert(numHandleCreated == 3 && numHandleDeleted == 3);
    assert(numBodyCreated == 2 && numBodyDeleted == 2);
}

void UnitHandleBodyTests::unit_Handle_domainClasses() {
    Date a(1, 2, 2026);
    Date b(a);
    assert(a.pImpl_ == b.pImpl_ && a.pImpl_->refCount() == 2);
    b.setDay(15);                             // escrita separa os corpos
    assert(a.pImpl_ != b.pImpl_);
    assert(a.getDay() == 1 && b.getDay() == 15);

    Batch first(1, 2, 3, 10.0, 5.0, a, BatchStatus::AVAILABLE);
    Batch second(first);
    assert(first.pImpl_ == second.pImpl_);
    second.setQuantity(4.0);
    assert(first.getQuantity() == 10.0 && second.getQuantity() == 4.0);
}

void UnitHandleBodyTests::unit_Handle_deepCopy() {
    Inventory a;
    a.addBatch(Batch(1, 2, 3, 10.0, 5.0, Date(1, 2, 2026), BatchStatus::AVAILABLE));
    std::vector<Batch>& escaped = a.getBatches();
    Inventory b(a);
    assert(a.pImpl_ != b.pImpl_);
    escaped.clear();
    assert(a.isEmpty() && b.getBatchCount() == 1);
}

void run_unit_test_HandleBody() {
    UnitHandleBodyTests::unit_Handle_systemMain();
    UnitHandleBodyTests::unit_Handle_lifeCycle();
    UnitHandleBodyTests::unit_Handle_domainClasses();
    UnitHandleBodyTests::unit_Handle_deepCopy();
}
