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
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/CopyOnWrite.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"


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
    assert(batch.pImpl_->id == 1);
    assert(batch.pImpl_->resourceId == 2);
    assert(batch.pImpl_->shipmentId == 3);
    assert(batch.pImpl_->quantity == 4.5);
    assert(batch.pImpl_->purchasePrice == 6.75);
    assert(batch.pImpl_->expirationDate == Date(15, 6, 2030));
    assert(batch.pImpl_->status == BatchStatus::AVAILABLE);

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

    assert(copied.pImpl_->id == original.pImpl_->id);
    assert(copied.pImpl_->resourceId == original.pImpl_->resourceId);
    assert(copied.pImpl_->shipmentId == original.pImpl_->shipmentId);
    assert(copied.pImpl_->quantity == original.pImpl_->quantity);
    assert(copied.pImpl_->purchasePrice == original.pImpl_->purchasePrice);
    assert(copied.pImpl_->expirationDate == original.pImpl_->expirationDate);
    assert(copied.pImpl_->status == original.pImpl_->status);

    makeUnique(copied.pImpl_);
    copied.pImpl_->quantity = 9.0;
    makeUnique(copied.pImpl_);
    copied.pImpl_->status = BatchStatus::NEAR_EXPIRATION;
    assert(original.pImpl_->quantity == 4.5);
    assert(original.pImpl_->status == BatchStatus::AVAILABLE);
}

void UnitBatchTests::unit_Batch_operatorAssignment() {
    Batch assigned = makeBatch();
    const Batch source(8, 9, 10, 12.0, 3.25, Date(20, 7, 2031), BatchStatus::EXPIRED);

    Batch& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->id == 8);
    assert(assigned.pImpl_->resourceId == 9);
    assert(assigned.pImpl_->shipmentId == 10);
    assert(assigned.pImpl_->quantity == 12.0);
    assert(assigned.pImpl_->purchasePrice == 3.25);
    assert(assigned.pImpl_->expirationDate == Date(20, 7, 2031));
    assert(assigned.pImpl_->status == BatchStatus::EXPIRED);

    Batch& self = assigned;
    assigned = self;
    assert(assigned.pImpl_->id == 8);
    assert(assigned.pImpl_->quantity == 12.0);
    assert(assigned.pImpl_->status == BatchStatus::EXPIRED);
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
    makeUnique(batch.pImpl_);
    batch.pImpl_->id = 11;
    makeUnique(batch.pImpl_);
    batch.pImpl_->resourceId = 12;
    makeUnique(batch.pImpl_);
    batch.pImpl_->shipmentId = 13;
    makeUnique(batch.pImpl_);
    batch.pImpl_->quantity = 14.5;
    makeUnique(batch.pImpl_);
    batch.pImpl_->purchasePrice = 15.25;
    makeUnique(batch.pImpl_);
    batch.pImpl_->expirationDate = Date(1, 2, 2032);
    makeUnique(batch.pImpl_);
    batch.pImpl_->status = BatchStatus::EXPIRED;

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
    assert(batch.pImpl_->id == 25);

    assertInvalidArgument([&] { batch.setId(0); });
    assertInvalidArgument([&] { batch.setId(-1); });
    assert(batch.pImpl_->id == 25);
}

void UnitBatchTests::unit_Batch_setResourceId() {
    Batch batch = makeBatch();
    batch.setResourceId(25);
    assert(batch.pImpl_->resourceId == 25);

    assertInvalidArgument([&] { batch.setResourceId(0); });
    assertInvalidArgument([&] { batch.setResourceId(-1); });
    assert(batch.pImpl_->resourceId == 25);
}

void UnitBatchTests::unit_Batch_setShipmentId() {
    Batch batch = makeBatch();
    batch.setShipmentId(25);
    assert(batch.pImpl_->shipmentId == 25);

    assertInvalidArgument([&] { batch.setShipmentId(0); });
    assertInvalidArgument([&] { batch.setShipmentId(-1); });
    assert(batch.pImpl_->shipmentId == 25);
}

void UnitBatchTests::unit_Batch_setQuantity() {
    Batch batch = makeBatch();
    batch.setQuantity(12.5);
    assert(batch.pImpl_->quantity == 12.5);

    assertInvalidArgument([&] { batch.setQuantity(0.0); });
    assertInvalidArgument([&] { batch.setQuantity(-1.0); });
    assertInvalidArgument([&] { batch.setQuantity(std::numeric_limits<double>::quiet_NaN()); });
    assertInvalidArgument([&] { batch.setQuantity(std::numeric_limits<double>::infinity()); });
    assert(batch.pImpl_->quantity == 12.5);
}

void UnitBatchTests::unit_Batch_setPurchasePrice() {
    Batch batch = makeBatch();
    batch.setPurchasePrice(0.0);
    assert(batch.pImpl_->purchasePrice == 0.0);
    batch.setPurchasePrice(12.5);
    assert(batch.pImpl_->purchasePrice == 12.5);

    assertInvalidArgument([&] { batch.setPurchasePrice(-1.0); });
    assertInvalidArgument([&] { batch.setPurchasePrice(std::numeric_limits<double>::quiet_NaN()); });
    assertInvalidArgument([&] { batch.setPurchasePrice(std::numeric_limits<double>::infinity()); });
    assert(batch.pImpl_->purchasePrice == 12.5);
}

void UnitBatchTests::unit_Batch_setExpirationDate() {
    Batch batch = makeBatch();
    batch.setExpirationDate(Date(1, 1, 2031));
    assert(batch.pImpl_->expirationDate == Date(1, 1, 2031));

    assertInvalidArgument([&] { batch.setExpirationDate(Date(31, 2, 2031)); });
    assert(batch.pImpl_->expirationDate == Date(1, 1, 2031));
}

void UnitBatchTests::unit_Batch_setStatus() {
    Batch batch = makeBatch();
    batch.setStatus(BatchStatus::NEAR_EXPIRATION);
    assert(batch.pImpl_->status == BatchStatus::NEAR_EXPIRATION);
    batch.setStatus(BatchStatus::EXPIRED);
    assert(batch.pImpl_->status == BatchStatus::EXPIRED);
    batch.setStatus(BatchStatus::DEPLETED);
    assert(batch.pImpl_->status == BatchStatus::DEPLETED);
    batch.setStatus(BatchStatus::AVAILABLE);
    assert(batch.pImpl_->status == BatchStatus::AVAILABLE);

    assertInvalidArgument([&] { batch.setStatus(static_cast<BatchStatus>(99)); });
    assert(batch.pImpl_->status == BatchStatus::AVAILABLE);
}

void UnitBatchTests::unit_Batch_statusAtAndUsability() {
    Batch batch = makeBatch();
    assert(batch.isUsable());
    assert(batch.statusAt(Date(11, 6, 2030)) == BatchStatus::AVAILABLE);
    assert(batch.statusAt(Date(12, 6, 2030)) == BatchStatus::NEAR_EXPIRATION);
    assert(batch.statusAt(Date(15, 6, 2030)) == BatchStatus::NEAR_EXPIRATION);
    assert(batch.statusAt(Date(16, 6, 2030)) == BatchStatus::EXPIRED);
    assert(batch.getStatus() == BatchStatus::AVAILABLE); // a projection does not mutate the batch

    batch.setStatus(BatchStatus::NEAR_EXPIRATION);
    assert(batch.isUsable());
    batch.setStatus(BatchStatus::EXPIRED);
    assert(!batch.isUsable());
    batch.setStatus(BatchStatus::DEPLETED);
    assert(!batch.isUsable());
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
    UnitBatchTests::unit_Batch_statusAtAndUsability();
}
