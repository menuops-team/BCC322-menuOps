/**
 * @file unit_Batch.cpp
 * @brief Implements the unit tests for Batch.
 */

#include "unit_Batch.h"

#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "Batch.h"

namespace {
/** @brief Creates a batch with valid sample data for the unit tests. */
Batch makeBatch() {
    return Batch(1, 2, 3, 4.5, 6.75, Date(15, 6, 2030), BatchStatus::AVAILABLE);
}

/**
 * @brief Asserts that an operation throws std::invalid_argument.
 * @tparam Function Type of the callable operation.
 * @param operation Operation expected to throw.
 */
template <typename Function>
void assertInvalidArgument(Function operation) {
    bool thrown = false;
    try {
        operation();
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
}
}

void UnitBatchTests::unit_Batch_constructor() {
    const Batch batch = makeBatch();
    assert(batch.id == 1);
    assert(batch.resourceId == 2);
    assert(batch.shipmentId == 3);
    assert(batch.quantity == 4.5);
    assert(batch.purchasePrice == 6.75);
    assert(batch.expirationDate == Date(15, 6, 2030));
    assert(batch.status == BatchStatus::AVAILABLE);

    assertInvalidArgument([] { Batch(0, 2, 3, 4.5, 6.75, Date(15, 6, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 0, 3, 4.5, 6.75, Date(15, 6, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 2, -1, 4.5, 6.75, Date(15, 6, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 2, 3, 0.0, 6.75, Date(15, 6, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 2, 3, 4.5, -1.0, Date(15, 6, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 2, 3, 4.5, 6.75, Date(31, 2, 2030), BatchStatus::AVAILABLE); });
    assertInvalidArgument([] { Batch(1, 2, 3, 4.5, 6.75, Date(15, 6, 2030), static_cast<BatchStatus>(99)); });
}

void UnitBatchTests::unit_Batch_copyConstructor() {
    const Batch original = makeBatch();
    Batch copied(original);

    assert(copied.id == original.id);
    assert(copied.resourceId == original.resourceId);
    assert(copied.shipmentId == original.shipmentId);
    assert(copied.quantity == original.quantity);
    assert(copied.purchasePrice == original.purchasePrice);
    assert(copied.expirationDate == original.expirationDate);
    assert(copied.status == original.status);

    copied.quantity = 9.0;
    copied.status = BatchStatus::NEAR_EXPIRATION;
    assert(original.quantity == 4.5);
    assert(original.status == BatchStatus::AVAILABLE);
}

void UnitBatchTests::unit_Batch_operatorAssignment() {
    Batch assigned = makeBatch();
    const Batch source(8, 9, 10, 12.0, 3.25, Date(20, 7, 2031), BatchStatus::EXPIRED);

    Batch& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.id == 8);
    assert(assigned.resourceId == 9);
    assert(assigned.shipmentId == 10);
    assert(assigned.quantity == 12.0);
    assert(assigned.purchasePrice == 3.25);
    assert(assigned.expirationDate == Date(20, 7, 2031));
    assert(assigned.status == BatchStatus::EXPIRED);

    Batch& self = assigned;
    assigned = self;
    assert(assigned.id == 8);
    assert(assigned.quantity == 12.0);
    assert(assigned.status == BatchStatus::EXPIRED);
}

void UnitBatchTests::unit_Batch_destructor() {
    {
        const Batch batch = makeBatch();
        (void)batch;
    }

    Batch* dynamic = new Batch(makeBatch());
    delete dynamic;
}

void UnitBatchTests::unit_Batch_getters() {
    Batch batch = makeBatch();

    // the attributes are set directly, so only the getters are exercised
    batch.id = 11;
    batch.resourceId = 12;
    batch.shipmentId = 13;
    batch.quantity = 14.5;
    batch.purchasePrice = 15.25;
    batch.expirationDate = Date(1, 2, 2032);
    batch.status = BatchStatus::EXPIRED;

    assert(batch.getId() == 11);
    assert(batch.getResourceId() == 12);
    assert(batch.getShipmentId() == 13);
    assert(batch.getQuantity() == 14.5);
    assert(batch.getPurchasePrice() == 15.25);
    assert(batch.getExpirationDate() == Date(1, 2, 2032));
    assert(batch.getStatus() == BatchStatus::EXPIRED);
}

void UnitBatchTests::unit_Batch_setId() {
    Batch batch = makeBatch();
    batch.setId(25);
    assert(batch.id == 25);

    assertInvalidArgument([&] { batch.setId(0); });
    assertInvalidArgument([&] { batch.setId(-1); });
    assert(batch.id == 25);
}

void UnitBatchTests::unit_Batch_setResourceId() {
    Batch batch = makeBatch();
    batch.setResourceId(25);
    assert(batch.resourceId == 25);

    assertInvalidArgument([&] { batch.setResourceId(0); });
    assertInvalidArgument([&] { batch.setResourceId(-1); });
    assert(batch.resourceId == 25);
}

void UnitBatchTests::unit_Batch_setShipmentId() {
    Batch batch = makeBatch();
    batch.setShipmentId(25);
    assert(batch.shipmentId == 25);

    assertInvalidArgument([&] { batch.setShipmentId(0); });
    assertInvalidArgument([&] { batch.setShipmentId(-1); });
    assert(batch.shipmentId == 25);
}

void UnitBatchTests::unit_Batch_setQuantity() {
    Batch batch = makeBatch();
    batch.setQuantity(12.5);
    assert(batch.quantity == 12.5);

    assertInvalidArgument([&] { batch.setQuantity(0.0); });
    assertInvalidArgument([&] { batch.setQuantity(-1.0); });
    assertInvalidArgument([&] { batch.setQuantity(std::numeric_limits<double>::quiet_NaN()); });
    assertInvalidArgument([&] { batch.setQuantity(std::numeric_limits<double>::infinity()); });
    assert(batch.quantity == 12.5);
}

void UnitBatchTests::unit_Batch_setPurchasePrice() {
    Batch batch = makeBatch();
    batch.setPurchasePrice(0.0);
    assert(batch.purchasePrice == 0.0);
    batch.setPurchasePrice(12.5);
    assert(batch.purchasePrice == 12.5);

    assertInvalidArgument([&] { batch.setPurchasePrice(-1.0); });
    assertInvalidArgument([&] { batch.setPurchasePrice(std::numeric_limits<double>::quiet_NaN()); });
    assertInvalidArgument([&] { batch.setPurchasePrice(std::numeric_limits<double>::infinity()); });
    assert(batch.purchasePrice == 12.5);
}

void UnitBatchTests::unit_Batch_setExpirationDate() {
    Batch batch = makeBatch();
    batch.setExpirationDate(Date(1, 1, 2031));
    assert(batch.expirationDate == Date(1, 1, 2031));

    assertInvalidArgument([&] { batch.setExpirationDate(Date(31, 2, 2031)); });
    assert(batch.expirationDate == Date(1, 1, 2031));
}

void UnitBatchTests::unit_Batch_setStatus() {
    Batch batch = makeBatch();
    batch.setStatus(BatchStatus::NEAR_EXPIRATION);
    assert(batch.status == BatchStatus::NEAR_EXPIRATION);
    batch.setStatus(BatchStatus::EXPIRED);
    assert(batch.status == BatchStatus::EXPIRED);
    batch.setStatus(BatchStatus::DEPLETED);
    assert(batch.status == BatchStatus::DEPLETED);
    batch.setStatus(BatchStatus::AVAILABLE);
    assert(batch.status == BatchStatus::AVAILABLE);

    assertInvalidArgument([&] { batch.setStatus(static_cast<BatchStatus>(99)); });
    assert(batch.status == BatchStatus::AVAILABLE);
}

void run_unit_test_Batch() {
    UnitBatchTests::unit_Batch_constructor();
    UnitBatchTests::unit_Batch_copyConstructor();
    UnitBatchTests::unit_Batch_operatorAssignment();
    UnitBatchTests::unit_Batch_destructor();
    UnitBatchTests::unit_Batch_getters();
    UnitBatchTests::unit_Batch_setId();
    UnitBatchTests::unit_Batch_setResourceId();
    UnitBatchTests::unit_Batch_setShipmentId();
    UnitBatchTests::unit_Batch_setQuantity();
    UnitBatchTests::unit_Batch_setPurchasePrice();
    UnitBatchTests::unit_Batch_setExpirationDate();
    UnitBatchTests::unit_Batch_setStatus();
}
