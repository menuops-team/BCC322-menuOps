/**
 * @file unit_ResourceBatchService.cpp
 * @brief Unit tests for inventory command and repository contracts.
 */

#include "unit_ResourceBatchService.h"

#include <cassert>
#include <stdexcept>
#include <string>
#include <vector>

#include "Batch.h"
#include "BatchDraft.h"
#include "BatchStatus.h"
#include "BurgerFactory.h"
#include "BurgerStore.h"
#include "Date.h"
#include "DateInput.h"
#include "InMemoryInventoryRepository.h"
#include "IResourceCatalogRepository.h"
#include "ResourceCatalogService.h"
#include "OpenBatchesResult.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "Shipment.h"
#include "ShipmentDraft.h"

using namespace std;

namespace {

struct CatalogOnlyRepository final : IResourceCatalogRepository {
    int calls = 0;
    string name;
    int insertResource(const Resource& resource) override {
        ++calls;
        name = resource.getName();
        return 42;
    }
};

struct Fixture {
    BurgerStore store;
    InMemoryInventoryRepository repository;
    ResourceBatchService commands;
    ResourceBatchQueryService queries;

    Fixture() : store(), repository(store), commands(repository), queries(repository) {}
};

DateInput inputDate(int day, int month, int year) {
    return {day, month, year};
}

Date date(int day, int month, int year) {
    return Date(day, month, year);
}

/** @brief Inserts an empty shipment directly for tests that seed repository state. */
int insertEmptyShipmentForTest(InMemoryInventoryRepository& repository, int supplierId,
                               const DateInput& receiptDate) {
    return repository.insertShipment(Shipment::create(
        supplierId, date(receiptDate.day, receiptDate.month, receiptDate.year)));
}

template <typename Action>
bool throwsRuntimeError(Action action) {
    try {
        action();
    } catch (const runtime_error&) {
        return true;
    }
    return false;
}

int addSupplier(Fixture& fixture, const string& cnpj = "12.345.678/0001-90") {
    return fixture.commands.createSupplier("Frigorifico Alfa", cnpj,
        "alfa@mail.com", "Entrega em 48h");
}

int addResource(Fixture& fixture, const string& name, int shelfLifeDays = 10) {
    const int id = fixture.commands.createResource(name);
    fixture.commands.setShelfLife(id, shelfLifeDays);
    return id;
}

int addAcceptedShipment(Fixture& fixture, int supplierId, int resourceId,
                        const Date& receipt, double quantity, double price = 0.0) {
    ShipmentDraft draft(supplierId,
        inputDate(receipt.getDay(), receipt.getMonth(), receipt.getYear()));
    draft.resources.emplace(resourceId, quantity);
    draft.unitPurchasePrices.emplace(resourceId, price);
    const int id = fixture.commands.createShipment(draft);
    assert(fixture.commands.acceptShipment({id, {{resourceId, quantity}}}));
    return id;
}

ShipmentView shipmentView(Fixture& fixture, int id) {
    const auto shipments = fixture.queries.getShipments();
    for (const ShipmentView& shipment : shipments) {
        if (shipment.id == id) return shipment;
    }
    throw runtime_error("Expected shipment view was missing.");
}

} // namespace

void UnitResourceBatchServiceTests::unit_ResourceBatchService_constructor() {
    Fixture fixture;
    assert(fixture.queries.getResources().empty());
    assert(fixture.queries.getSuppliers().empty());
    assert(fixture.queries.getShipments().empty());
    assert(fixture.queries.getBatches().empty());
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_destructor() {
    BurgerStore store;
    InMemoryInventoryRepository repository(store);
    ResourceBatchQueryService queries(repository);
    int resourceId;
    {
        ResourceBatchService commands(repository);
        resourceId = commands.createResource("Carne");
    }
    const auto resources = queries.getResources();
    assert(resources.size() == 1);
    assert(resources.front().id == resourceId && resources.front().name == "Carne");
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createResource() {
    Fixture fixture;
    const int meat = fixture.commands.createResource("Carne");
    const int cheese = fixture.commands.createResource("Queijo");
    assert(meat == 1 && cheese == meat + 1);

    auto resources = fixture.queries.getResources();
    assert(resources.size() == 2);
    assert(resources[0].id == meat && resources[0].name == "Carne");
    assert(resources[1].id == cheese && resources[1].name == "Queijo");

    assert(throwsRuntimeError([&] { fixture.commands.createResource("Carne"); }));
    assert(throwsRuntimeError([&] { fixture.commands.createResource(""); }));
    assert(throwsRuntimeError([&] { fixture.commands.createResource("   "); }));
    assert(fixture.queries.getResources().size() == 2);
    assert(fixture.commands.createResource("Pao") == cheese + 1);
    assert(fixture.queries.getResources().size() == 3);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createSupplier() {
    Fixture fixture;
    const int alfa = fixture.commands.createSupplier("Alfa", "12.345.678/0001-90",
        "alfa@mail.com", "Entrega em 48h");
    const int beta = fixture.commands.createSupplier("Beta", "98.765.432/0001-10",
        "beta@mail.com", "Entrega semanal");
    assert(alfa == 1 && beta == alfa + 1);

    const auto suppliers = fixture.queries.getSuppliers();
    assert(suppliers.size() == 2);
    assert(suppliers[0].id == alfa && suppliers[0].name == "Alfa");
    assert(suppliers[0].cnpj == "12.345.678/0001-90");
    assert(suppliers[0].contact == "alfa@mail.com");
    assert(suppliers[0].deliveryTerms == "Entrega em 48h");
    assert(suppliers[0].active);

    assert(throwsRuntimeError([&] {
        fixture.commands.createSupplier("Outro nome", "12.345.678/0001-90", "x", "diaria");
    }));
    assert(throwsRuntimeError([&] {
        fixture.commands.createSupplier("", "11.111.111/0001-11", "x", "diaria");
    }));
    assert(throwsRuntimeError([&] {
        fixture.commands.createSupplier("Sem CNPJ", "", "x", "diaria");
    }));
    assert(fixture.queries.getSuppliers().size() == 2);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentFromDraft() {
    Fixture fixture;
    const int supplierId = addSupplier(fixture);
    const int resourceId = addResource(fixture, "Carne");
    ShipmentDraft draft(supplierId, inputDate(26, 11, 2026));
    draft.resources.emplace(resourceId, 5.0);
    draft.unitPurchasePrices.emplace(resourceId, 6.75);

    const int id = fixture.commands.createShipment(draft);
    assert(id == 1);
    ShipmentView saved = shipmentView(fixture, id);
    assert(saved.id == id && saved.supplierId == supplierId);
    assert(saved.receiptDate == date(26, 11, 2026));
    assert(!saved.accepted);
    assert(saved.resources.size() == 1 && saved.resources.at(resourceId) == 5.0);
    assert(saved.unitPurchasePrices.at(resourceId) == 6.75);

    assert(fixture.commands.createShipment(draft) == id + 1);
    assert(fixture.queries.getShipments().size() == 2);

    ShipmentDraft missingResource(supplierId, inputDate(26, 11, 2026));
    missingResource.resources.emplace(resourceId + 1000, 1.0);
    assert(throwsRuntimeError([&] { fixture.commands.createShipment(missingResource); }));
    ShipmentDraft missingSupplier(supplierId + 1000, inputDate(26, 11, 2026));
    missingSupplier.resources.emplace(resourceId, 1.0);
    assert(throwsRuntimeError([&] { fixture.commands.createShipment(missingSupplier); }));
    ShipmentDraft invalidDate(supplierId, inputDate(31, 2, 2026));
    invalidDate.resources.emplace(resourceId, 1.0);
    assert(throwsRuntimeError([&] { fixture.commands.createShipment(invalidDate); }));
    ShipmentDraft emptyDraft(supplierId, inputDate(26, 11, 2026));
    assert(throwsRuntimeError([&] { fixture.commands.createShipment(emptyDraft); }));
    assert(fixture.queries.getShipments().size() == 2);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_acceptShipment() {
    Fixture fixture;
    const int supplierId = addSupplier(fixture);
    const int meat = addResource(fixture, "Carne");
    const DateInput receipt = inputDate(26, 11, 2026);
    ShipmentDraft draft(supplierId, receipt);
    draft.resources.emplace(meat, 5.0);

    const int acceptedId = fixture.commands.createShipment(draft);
    assert(!shipmentView(fixture, acceptedId).accepted);
    assert(fixture.commands.acceptShipment({acceptedId, {{meat, 5.0}}}));
    assert(shipmentView(fixture, acceptedId).accepted);
    assert(!fixture.commands.acceptShipment({acceptedId, {{meat, 5.0}}}));

    const int mismatchId = fixture.commands.createShipment(draft);
    assert(!fixture.commands.acceptShipment({mismatchId, {{meat, 4.0}}}));
    assert(!shipmentView(fixture, mismatchId).accepted);

    const int toleranceId = fixture.commands.createShipment(draft);
    assert(fixture.commands.acceptShipment({toleranceId, {{meat, 5.0 + 1e-9}}}));
    assert(shipmentView(fixture, toleranceId).accepted);

    const int incompleteId = fixture.commands.createShipment(draft);
    assert(!fixture.commands.acceptShipment({incompleteId, {}}));
    assert(!fixture.commands.acceptShipment({incompleteId, {{meat, 5.0}, {meat + 1, 1.0}}}));

    const int cheese = addResource(fixture, "Queijo");
    ShipmentDraft twoItems(supplierId, receipt);
    twoItems.resources.emplace(meat, 5.0);
    twoItems.resources.emplace(cheese, 3.0);
    const int mappedId = fixture.commands.createShipment(twoItems);
    assert(!fixture.commands.acceptShipment({mappedId, {{meat, 5.0}, {cheese + 1000, 3.0}}}));
    assert(!fixture.commands.acceptShipment({mappedId, {{meat, 5.0}}}));
    assert(!fixture.commands.acceptShipment({mappedId, {{meat, 3.0}, {cheese, 5.0}}}));
    assert(!shipmentView(fixture, mappedId).accepted);
    assert(fixture.commands.acceptShipment({mappedId, {{cheese, 3.0}, {meat, 5.0}}}));
    assert(shipmentView(fixture, mappedId).accepted);

    const int unknownId = acceptedId + 1000;
    assert(!fixture.commands.acceptShipment({unknownId, {{meat, 5.0}}}));
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_openBatches() {
    Fixture fixture;
    const int supplierId = addSupplier(fixture);
    const int meat = addResource(fixture, "Carne");
    const Date receipt = date(10, 11, 2026);

    const int shipmentId = addAcceptedShipment(fixture, supplierId, meat, receipt, 5.0, 6.75);
    const OpenBatchesResult opened = fixture.commands.openBatches(shipmentId);
    assert(opened.status == OpenBatchesStatus::Opened);
    assert(opened.batchIds.size() == 1 && opened.batchIds[0] == 1);

    const auto batches = fixture.queries.getBatches();
    assert(batches.size() == 1);
    assert(batches[0].id == opened.batchIds[0]);
    assert(batches[0].resourceId == meat && batches[0].shipmentId == shipmentId);
    assert(batches[0].quantity == 5.0 && batches[0].purchasePrice == 6.75);
    assert(batches[0].status == BatchStatus::AVAILABLE);
    assert(batches[0].expirationDate == date(20, 11, 2026));

    const OpenBatchesResult repeated = fixture.commands.openBatches(shipmentId);
    assert(repeated.status == OpenBatchesStatus::AlreadyOpened);
    assert(repeated.batchIds.empty());
    assert(fixture.queries.getBatches().size() == 1);

    const OpenBatchesResult missing = fixture.commands.openBatches(shipmentId + 1000);
    assert(missing.status == OpenBatchesStatus::ShipmentNotFound);
    const int pendingId = insertEmptyShipmentForTest(
        fixture.repository, supplierId, inputDate(10, 11, 2026));
    assert(fixture.commands.openBatches(pendingId).status == OpenBatchesStatus::ShipmentNotAccepted);

    const int noShelfLife = fixture.commands.createResource("Alface");
    ShipmentDraft mixed(supplierId, inputDate(10, 11, 2026));
    mixed.resources.emplace(meat, 1.0);
    mixed.resources.emplace(noShelfLife, 1.0);
    const int mixedId = fixture.commands.createShipment(mixed);
    assert(fixture.commands.acceptShipment({mixedId, {{meat, 1.0}, {noShelfLife, 1.0}}}));
    assert(fixture.commands.openBatches(mixedId).status == OpenBatchesStatus::MissingShelfLife);
    assert(fixture.queries.getBatches().size() == 1);

    auto acceptedEmpty = Shipment::restore(0, supplierId, receipt, true, {}, {});
    const int emptyId = fixture.repository.insertShipment(*acceptedEmpty);
    const OpenBatchesResult empty = fixture.commands.openBatches(emptyId);
    assert(empty.status == OpenBatchesStatus::EmptyShipment && empty.batchIds.empty());

    // A pending shipment with a legacy/previously persisted batch reports the
    // invalid shipment state before the duplicate-open state.
    Fixture conflicting;
    const int conflictSupplier = addSupplier(conflicting);
    const int conflictResource = addResource(conflicting, "Leite");
    ShipmentDraft pendingDraft(conflictSupplier, inputDate(10, 11, 2026));
    pendingDraft.resources.emplace(conflictResource, 1.0);
    const int conflictId = conflicting.commands.createShipment(pendingDraft);
    conflicting.store.getInventory().addBatch(Batch(99, conflictResource, conflictId,
        1.0, 0.0, date(20, 11, 2026), BatchStatus::AVAILABLE));
    assert(conflicting.commands.openBatches(conflictId).status ==
        OpenBatchesStatus::ShipmentNotAccepted);
    assert(conflicting.repository.insertBatchesForShipment(conflictId, {}).status ==
        OpenBatchesStatus::ShipmentNotAccepted);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_priorityAfterReevaluation() {
    Fixture fixture;
    assert(fixture.queries.getPriorityBatches().empty());

    const int supplier = addSupplier(fixture);
    const int meat = addResource(fixture, "Carne");
    const int firstShipment = addAcceptedShipment(fixture, supplier, meat, date(10, 11, 2026), 1.0);
    const int firstId = fixture.commands.openBatches(firstShipment).batchIds.at(0);
    const int earlierShipment = addAcceptedShipment(fixture, supplier, meat, date(5, 11, 2026), 1.0);
    const int earlierId = fixture.commands.openBatches(earlierShipment).batchIds.at(0);
    const int tiedShipment = addAcceptedShipment(fixture, supplier, meat, date(10, 11, 2026), 1.0);
    const int tiedId = fixture.commands.openBatches(tiedShipment).batchIds.at(0);

    auto priority = fixture.queries.getPriorityBatches();
    assert(priority.size() == 3);
    assert(priority[0].id == earlierId);
    assert(priority[1].id == firstId);
    assert(priority[2].id == tiedId);

    fixture.commands.reevaluateBatchStatus(inputDate(17, 11, 2026));
    priority = fixture.queries.getPriorityBatches();
    assert(priority.size() == 2);
    assert(priority[0].id == firstId && priority[1].id == tiedId);
    assert(priority[0].status == BatchStatus::NEAR_EXPIRATION);

    fixture.commands.reevaluateBatchStatus(inputDate(1, 1, 2200));
    assert(fixture.queries.getPriorityBatches().empty());
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_reevaluateBatchStatus() {
    Fixture fixture;
    fixture.commands.reevaluateBatchStatus(inputDate(26, 11, 2026));
    assert(fixture.queries.getBatches().empty());

    const int supplier = addSupplier(fixture);
    const int meat = addResource(fixture, "Carne");
    const int shipment = addAcceptedShipment(fixture, supplier, meat, date(10, 11, 2026), 5.0);
    const int batchId = fixture.commands.openBatches(shipment).batchIds.at(0);

    fixture.commands.reevaluateBatchStatus(inputDate(1, 1, 2000));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::AVAILABLE);
    fixture.commands.reevaluateBatchStatus(inputDate(16, 11, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::AVAILABLE);
    fixture.commands.reevaluateBatchStatus(inputDate(17, 11, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::NEAR_EXPIRATION);
    fixture.commands.reevaluateBatchStatus(inputDate(20, 11, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::NEAR_EXPIRATION);
    fixture.commands.reevaluateBatchStatus(inputDate(21, 11, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::EXPIRED);
    fixture.commands.reevaluateBatchStatus(inputDate(21, 11, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::EXPIRED);
    fixture.commands.reevaluateBatchStatus(inputDate(31, 2, 2026));
    assert(fixture.queries.getBatches().at(0).status == BatchStatus::EXPIRED);
    fixture.commands.reevaluateBatchStatus(inputDate(1, 1, 2000));

    const auto batches = fixture.queries.getBatches();
    assert(batches.size() == 1 && batches[0].id == batchId);
    assert(batches[0].quantity == 5.0);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_inMemoryRepository() {
    BurgerStore store;
    InMemoryInventoryRepository first(store);
    InMemoryInventoryRepository second(store);
    ResourceBatchService commands(first);
    ResourceBatchService otherCommands(second);
    ResourceBatchQueryService queries(second);

    const int meat = commands.createResource("Carne");
    const int bread = otherCommands.createResource("Pao");
    const int supplier = commands.createSupplier("Alfa", "123", "", "");
    assert(meat == 1 && bread == 2);
    commands.setShelfLife(meat, 10);
    otherCommands.setShelfLife(bread, 3);
    assert(queries.getResources().size() == 2);
    assert(!first.setShelfLife(999, 5) && !first.findShelfLife(999));

    ShipmentDraft draft(supplier, inputDate(1, 6, 2026));
    draft.resources = {{meat, 2.0}, {bread, 3.0}};
    draft.unitPurchasePrices = {{meat, 8.0}, {bread, 1.5}};
    const int shipmentId = commands.createShipment(draft);
    assert(!commands.acceptShipment({shipmentId, {{meat, 2.0}, {bread, 4.0}}}));

    auto alteredSnapshot = second.findShipment(shipmentId);
    assert(alteredSnapshot);
    alteredSnapshot->addResource(meat, 1.0);
    assert(alteredSnapshot->accept({{meat, 3.0}, {bread, 3.0}}));
    assert(!second.saveShipmentAcceptance(*alteredSnapshot));
    assert(!queries.getShipments().front().accepted);

    auto pending = first.findShipment(shipmentId);
    assert(pending && !pending->isAccepted());
    assert(pending->getUnitPurchasePrice(meat) == 8.0);
    auto competingSnapshot = second.findShipment(shipmentId);
    assert(pending->accept({{meat, 2.0}, {bread, 3.0}}));
    assert(first.saveShipmentAcceptance(*pending));
    assert(competingSnapshot->accept({{meat, 2.0}, {bread, 3.0}}));
    assert(!second.saveShipmentAcceptance(*competingSnapshot));
    assert(queries.getShipments().front().accepted);

    ShipmentDraft next(supplier, inputDate(2, 6, 2026));
    next.resources = {{meat, 1.0}};
    const int nextShipment = otherCommands.createShipment(next);
    assert(otherCommands.acceptShipment({nextShipment, {{meat, 1.0}}}));
    const auto firstResult = commands.openBatches(shipmentId);
    const auto nextResult = otherCommands.openBatches(nextShipment);
    assert(firstResult.status == OpenBatchesStatus::Opened && firstResult.batchIds.size() == 2);
    assert(nextResult.status == OpenBatchesStatus::Opened && nextResult.batchIds.size() == 1);

    const int thirdShipment = commands.createShipment(draft);
    assert(commands.acceptShipment({thirdShipment, {{meat, 2.0}, {bread, 3.0}}}));
    const auto accepted = first.findShipment(thirdShipment);
    const auto staleDrafts = accepted->draftBatches({{meat, 10}, {bread, 3}});
    otherCommands.setShelfLife(meat, 9);
    assert(first.insertBatchesForShipment(thirdShipment, staleDrafts).status ==
        OpenBatchesStatus::ShelfLifeChanged);
    assert(!second.hasBatchesForShipment(thirdShipment));

    const auto validItems = accepted->draftBatches({{meat, 9}, {bread, 3}});
    const vector<BatchDraft> duplicateItems = {validItems.front(), validItems.front()};
    bool rejected = false;
    try {
        first.insertBatchesForShipment(thirdShipment, duplicateItems);
    } catch (const invalid_argument&) {
        rejected = true;
    }
    assert(rejected && !second.hasBatchesForShipment(thirdShipment));

    const auto thirdResult = first.insertBatchesForShipment(thirdShipment, validItems);
    assert(thirdResult.status == OpenBatchesStatus::Opened && thirdResult.batchIds.size() == 2);
    assert(first.insertBatchesForShipment(thirdShipment, {}).status == OpenBatchesStatus::AlreadyOpened);

    auto updates = first.getBatchEntities();
    updates[0].setStatus(BatchStatus::EXPIRED);
    updates[0].setQuantity(100.0);
    updates.emplace_back(999, meat, shipmentId, 1.0, 0.0, validItems.front().expirationDate,
                         BatchStatus::EXPIRED);
    assert(throwsRuntimeError([&] { second.saveBatchStatuses(updates); }));
    assert(first.getBatchEntities()[0].getStatus() == BatchStatus::AVAILABLE);
    updates.pop_back();
    second.saveBatchStatuses(updates);
    const auto saved = queries.getBatches();
    assert(saved[0].status == BatchStatus::EXPIRED);
    assert(saved[0].quantity == 2.0);
}

void run_unit_test_ResourceBatchService() {
    CatalogOnlyRepository repository;
    ResourceCatalogService catalog(repository);
    assert(catalog.createResource("Carne") == 42);
    assert(repository.calls == 1 && repository.name == "Carne");
    assert(throwsRuntimeError([&] { catalog.createResource(""); }));
    assert(repository.calls == 1);

    UnitResourceBatchServiceTests::unit_ResourceBatchService_constructor();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_destructor();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createResource();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createSupplier();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentFromDraft();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_acceptShipment();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_openBatches();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_priorityAfterReevaluation();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_reevaluateBatchStatus();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_inMemoryRepository();
}
