/**
 * @file unit_ResourceBatchService.cpp
 * @brief Implements the unit tests for ResourceBatchService.
 */

#include "unit_ResourceBatchService.h"

#include <cassert>
#include <stdexcept>
#include <string>
#include <vector>

#include "Batch.h"
#include "BatchStatus.h"
#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"
#include "BurgerFactory.h"
#include "Date.h"
#include "Resource.h"
#include "ResourceBatchService.h"
#include "ResourceBatchQueryService.h"
#include "ShelfLifeTable.h"
#include "Shipment.h"
#include "Supplier.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"
#include "bodies/ResourceBatchServiceBody.h"


using namespace std;

namespace {

/**
 * @brief Bundles the store and service used by a service unit test.
 * @details The fixture is not copied because the service retains a reference to its store.
 */
struct Fixture {
    BurgerStore burger;
    InMemoryInventoryRepository repository;
    ResourceBatchService service;
    Fixture() : burger(), repository(burger), service(repository) {}
};

/** @brief Shelf life in days used by the resource test helpers. */
const int SHELF_LIFE_DAYS = 10;

/**
 * @brief Creates a calendar date for the test cases.
 * @param day Day of month.
 * @param month Month of year.
 * @param year Calendar year.
 * @return The requested date value.
 */
Date makeDate(int day, int month, int year) {
    return Date(day, month, year);
}

/**
 * @brief Checks whether an operation throws std::runtime_error.
 * @tparam F Type of the callable operation.
 * @param f Operation expected to throw.
 * @return true if the expected exception was thrown, false otherwise.
 */
template <typename F>
bool throwsRuntimeError(F&& f) {
    try {
        f();
    } catch (const runtime_error&) {
        return true;
    }
    return false;
}

/**
 * @brief Configures the test shelf life for a resource.
 * @param fx Test fixture containing the store and service.
 * @param resourceId Identifier of the resource to configure.
 */
void prepareShelfLife(Fixture& fx, int resourceId) {
    fx.burger.getShelfLifeTable().setShelfLife(resourceId, SHELF_LIFE_DAYS);
}

/**
 * @brief Registers a supplier through the test service.
 * @param fx Test fixture containing the service.
 * @param cnpj Supplier registration number.
 * @return Identifier assigned to the supplier.
 */
int addSupplier(Fixture& fx, const string& cnpj = "12.345.678/0001-90") {
    return fx.service.createSupplier("Frigorifico Alfa", cnpj,
                                     "alfa@mail.com", "Entrega em 48h");
}

/**
 * @brief Creates a resource and configures its shelf life.
 * @param fx Test fixture containing the store and service.
 * @param name Resource name.
 * @return Identifier assigned to the resource.
 */
int addResource(Fixture& fx, const string& name) {
    int id = fx.service.createResource(name);
    prepareShelfLife(fx, id);
    return id;
}

/**
 * @brief Builds measured quantities matching a shipment declaration.
 * @param shipment Shipment whose declared quantities are copied.
 * @return Measurements paired with their resource identifiers.
 */
vector<ShipmentMeasurement> exactMeasures(const Shipment* shipment) {
    vector<ShipmentMeasurement> measured;
    for (const auto& entry : shipment->getResources())
        measured.push_back({entry.first, entry.second});
    return measured;
}

/**
 * @brief Creates and accepts a shipment containing one resource.
 * @param fx Test fixture containing the service.
 * @param supplierId Supplier responsible for the shipment.
 * @param resourceId Resource included in the shipment.
 * @param receipt Shipment receipt date.
 * @param quantity Declared quantity of the resource.
 * @return Identifier assigned to the shipment.
 */
int addAcceptedShipment(Fixture& fx, int supplierId, int resourceId,
                        const Date& receipt, double quantity) {
    Shipment draft = BurgerFactory::createShipmentDraft(1, supplierId, receipt);
    draft.addResource(resourceId, quantity);
    int shipmentId = fx.service.createShipment(draft);

    Shipment* stored = fx.burger.searchShipment(shipmentId);
    assert(stored != nullptr);
    bool accepted = fx.service.acceptShipment({shipmentId, exactMeasures(stored)});
    assert(accepted);
    return shipmentId;
}

/**
 * @brief Returns the number of batches currently stored in the fixture.
 * @param fx Test fixture containing the store.
 * @return Number of inventory batches.
 */
size_t inventorySize(Fixture& fx) {
    return fx.burger.getInventory().getBatches().size();
}

/**
 * @brief Returns the status of a batch at a given inventory position.
 * @param fx Test fixture containing the store.
 * @param index Zero-based batch position.
 * @return Status of the selected batch.
 */
BatchStatus statusOf(Fixture& fx, size_t index) {
    return fx.burger.getInventory().getBatches().at(index).getStatus();
}

} // namespace

void UnitResourceBatchServiceTests::unit_ResourceBatchService_constructor() {
    BurgerStore burger;
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);

    assert(service.pImpl_->inventoryRepository == &repository);

    // O construtor nao cria nenhuma entidade
    assert(burger.getResources().empty());
    assert(burger.getSuppliers().empty());
    assert(burger.getShipments().empty());
    assert(service.getPriorityBatches().empty());
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_destructor() {
    BurgerStore burger;
    InMemoryInventoryRepository repository(burger);
    int resourceId;

    {
        ResourceBatchService service(repository);
        resourceId = service.createResource("Carne");
    }

    // O servico nao e dono dos repositorios: os dados continuam no BurgerStore
    assert(burger.searchResource(resourceId) != nullptr);
    assert(burger.getResources().size() == 1);

    // Destruicao via ponteiro da interface (destrutor virtual)
    IResourceBatchService* viaInterface = new ResourceBatchService(repository);
    delete viaInterface;
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createResource() {
    Fixture fx;

    int a = fx.service.createResource("Carne");
    int b = fx.service.createResource("Queijo");
    assert(a == 1);
    assert(b == a + 1);
    assert(fx.burger.getResources().size() == 2);

    // Dados gravados no recurso
    Resource* r = fx.burger.searchResource(a);
    assert(r != nullptr);
    assert(r->getId() == a);
    assert(r->getName() == "Carne");

    // Nome duplicado
    assert(throwsRuntimeError([&] { fx.service.createResource("Carne"); }));
    assert(fx.burger.getResources().size() == 2);

    // Nome vazio ou so com espacos
    assert(throwsRuntimeError([&] { fx.service.createResource(""); }));
    assert(throwsRuntimeError([&] { fx.service.createResource("   "); }));
    assert(fx.burger.getResources().size() == 2);

    // Falhas nao impedem novas criacoes validas
    int c = fx.service.createResource("Pao");
    assert(c == b + 1);
    assert(fx.burger.getResources().size() == 3);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createSupplier() {
    Fixture fx;

    int a = fx.service.createSupplier("Frigorifico Alfa", "12.345.678/0001-90",
                                      "alfa@mail.com", "Entrega em 48h");
    int b = fx.service.createSupplier("Hortifruti Beta", "98.765.432/0001-10",
                                      "beta@mail.com", "Entrega semanal");
    assert(a == 1);
    assert(b == a + 1);
    assert(fx.burger.getSuppliers().size() == 2);

    // Dados gravados no fornecedor (nasce ativo)
    Supplier* s = fx.burger.searchSupplier(a);
    assert(s != nullptr);
    assert(s->getId() == a);
    assert(s->getName() == "Frigorifico Alfa");
    assert(s->getCnpj() == "12.345.678/0001-90");
    assert(s->getContact() == "alfa@mail.com");
    assert(s->getDeliveryTerms() == "Entrega em 48h");
    assert(s->isActive() == true);

    // CNPJ duplicado
    assert(throwsRuntimeError([&] {
        fx.service.createSupplier("Outro Nome", "12.345.678/0001-90",
                                  "x@mail.com", "Entrega diaria");
    }));

    // Nome vazio
    assert(throwsRuntimeError([&] {
        fx.service.createSupplier("", "11.111.111/0001-11",
                                  "x@mail.com", "Entrega diaria");
    }));

    // CNPJ vazio
    assert(throwsRuntimeError([&] {
        fx.service.createSupplier("Sem CNPJ", "",
                                  "x@mail.com", "Entrega diaria");
    }));

    assert(fx.burger.getSuppliers().size() == 2);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentByDate() {
    Fixture fx;
    int supplierId = addSupplier(fx);
    Date receipt = makeDate(26, 11, 2026);

    int s1 = fx.service.createShipment(supplierId, receipt);
    int s2 = fx.service.createShipment(supplierId, makeDate(27, 11, 2026));
    assert(s1 == 1);
    assert(s2 == s1 + 1);
    assert(fx.burger.getShipments().size() == 2);

    // Dados gravados no shipment
    Shipment* stored = fx.burger.searchShipment(s1);
    assert(stored != nullptr);
    assert(stored->getId() == s1);
    assert(stored->getSupplierId() == supplierId);
    assert(stored->getReceiptDate() == receipt);
    assert(stored->isAccepted() == false);
    assert(stored->getResources().empty());

    // Fornecedor inexistente
    assert(throwsRuntimeError([&] {
        fx.service.createShipment(supplierId + 1000, receipt);
    }));

    // Fornecedor inativo
    int inactiveId = addSupplier(fx, "98.765.432/0001-10");
    fx.burger.searchSupplier(inactiveId)->setActive(false);
    assert(throwsRuntimeError([&] {
        fx.service.createShipment(inactiveId, receipt);
    }));

    // Data invalida
    Date invalid = makeDate(31, 2, 2026);
    assert(!invalid.isValid());
    assert(throwsRuntimeError([&] {
        fx.service.createShipment(supplierId, invalid);
    }));

    // Falhas nao registram shipments
    assert(fx.burger.getShipments().size() == 2);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentByObject() {
    Fixture fx;
    int supplierId = addSupplier(fx);
    int resourceId = addResource(fx, "Carne");
    Date receipt = makeDate(26, 11, 2026);

    // Shipment valido: o servico guarda uma copia e define o id
    Shipment draft = BurgerFactory::createShipmentDraft(99, supplierId, receipt);
    draft.addResource(resourceId, 5.0);
    int id = fx.service.createShipment(draft);

    assert(id == 1); // o id 99 do rascunho e ignorado
    assert(fx.burger.getShipments().size() == 1);
    Shipment* stored = fx.burger.searchShipment(id);
    assert(stored != nullptr);
    assert(stored != &draft);
    assert(stored->getId() == id);
    assert(stored->getSupplierId() == supplierId);
    assert(stored->getReceiptDate() == receipt);
    assert(stored->getResources().size() == 1);
    assert(stored->getResources().at(resourceId) == 5.0);

    // O mesmo rascunho pode ser registrado de novo (nova copia, novo id)
    int id2 = fx.service.createShipment(draft);
    assert(id2 == id + 1);
    assert(fx.burger.getShipments().size() == 2);

    // Recurso inexistente
    Shipment badResource = BurgerFactory::createShipmentDraft(1, supplierId, receipt);
    badResource.addResource(resourceId + 1000, 1.0);
    assert(throwsRuntimeError([&] { fx.service.createShipment(badResource); }));

    // Fornecedor inexistente
    Shipment badSupplier = BurgerFactory::createShipmentDraft(1, supplierId + 1000, receipt);
    badSupplier.addResource(resourceId, 1.0);
    assert(throwsRuntimeError([&] { fx.service.createShipment(badSupplier); }));

    // Fornecedor inativo
    int inactiveId = addSupplier(fx, "98.765.432/0001-10");
    fx.burger.searchSupplier(inactiveId)->setActive(false);
    Shipment fromInactive = BurgerFactory::createShipmentDraft(1, inactiveId, receipt);
    fromInactive.addResource(resourceId, 1.0);
    assert(throwsRuntimeError([&] { fx.service.createShipment(fromInactive); }));

    // Falhas nao registram shipments
    assert(fx.burger.getShipments().size() == 2);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_acceptShipment() {
    Fixture fx;
    int supplierId = addSupplier(fx);
    int resourceId = addResource(fx, "Carne");
    Date receipt = makeDate(26, 11, 2026);

    Shipment draft = BurgerFactory::createShipmentDraft(1, supplierId, receipt);
    draft.addResource(resourceId, 5.0);

    // Quantidades conferem: aceita
    int okId = fx.service.createShipment(draft);
    Shipment* ok = fx.burger.searchShipment(okId);
    assert(ok->isAccepted() == false);
    assert(fx.service.acceptShipment({okId, exactMeasures(ok)}) == true);
    assert(ok->isAccepted() == true);

    // Shipment ja aceito nao e aceito de novo
    assert(fx.service.acceptShipment({okId, exactMeasures(ok)}) == false);

    // Quantidade divergente: rejeita
    int badId = fx.service.createShipment(draft);
    Shipment* bad = fx.burger.searchShipment(badId);
    assert(fx.service.acceptShipment({badId, {{resourceId, 4.0}}}) == false);
    assert(bad->isAccepted() == false);

    // Diferenca dentro da tolerancia: aceita
    int tolId = fx.service.createShipment(draft);
    Shipment* tol = fx.burger.searchShipment(tolId);
    assert(fx.service.acceptShipment({tolId, {{resourceId, 5.0 + 1e-9}}}) == true);
    assert(tol->isAccepted() == true);

    // Numero de medidas diferente do declarado: rejeita
    int sizeId = fx.service.createShipment(draft);
    Shipment* sized = fx.burger.searchShipment(sizeId);
    assert(fx.service.acceptShipment({sizeId, {}}) == false);
    assert(fx.service.acceptShipment({sizeId, {{resourceId, 5.0}, {resourceId, 1.0}}}) == false);
    assert(sized->isAccepted() == false);

    // Identificadores devem corresponder exatamente, independentemente da ordem.
    int cheeseId = addResource(fx, "Queijo");
    Shipment twoItems = BurgerFactory::createShipmentDraft(1, supplierId, receipt);
    twoItems.addResource(resourceId, 5.0);
    twoItems.addResource(cheeseId, 3.0);
    int mappedId = fx.service.createShipment(twoItems);
    Shipment* mapped = fx.burger.searchShipment(mappedId);
    assert(!fx.service.acceptShipment({mappedId, {{resourceId, 5.0}, {resourceId, 5.0}}}));
    assert(!fx.service.acceptShipment({mappedId, {{resourceId, 5.0}, {cheeseId + 1000, 3.0}}}));
    assert(!fx.service.acceptShipment({mappedId, {{resourceId, 5.0}}}));
    assert(!fx.service.acceptShipment({mappedId, {{resourceId, 3.0}, {cheeseId, 5.0}}}));
    assert(!mapped->isAccepted());
    assert(fx.service.acceptShipment({mappedId, {{cheeseId, 3.0}, {resourceId, 5.0}}}));
    assert(mapped->isAccepted());

    // Shipment sem itens: rejeita
    int emptyId = fx.service.createShipment(supplierId, receipt);
    assert(fx.service.acceptShipment({emptyId, {}}) == false);
    assert(fx.burger.searchShipment(emptyId)->isAccepted() == false);

    // Shipment inexistente: rejeita
    assert(fx.service.acceptShipment({okId + 1000, {{resourceId, 5.0}}}) == false);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_openBatches() {
    Fixture fx;
    int supplierId = addSupplier(fx);
    int resourceId = addResource(fx, "Carne");
    Date receipt = makeDate(10, 11, 2026);

    // Shipment aceito: abre um lote por recurso
    int shipmentId = addAcceptedShipment(fx, supplierId, resourceId, receipt, 5.0);
    vector<int> ids = fx.service.openBatches(shipmentId);

    assert(ids.size() == 1);
    assert(ids[0] == 1);
    assert(inventorySize(fx) == 1);

    vector<Batch> batches = fx.service.getPriorityBatches();
    assert(batches.size() == 1);
    assert(batches[0].getId() == ids[0]);
    assert(batches[0].getResourceId() == resourceId);
    assert(batches[0].getShipmentId() == shipmentId);
    assert(batches[0].getQuantity() == 5.0);
    assert(batches[0].getStatus() == BatchStatus::AVAILABLE);
    // validade = recebimento (10/11/2026) + 10 dias
    assert(batches[0].getExpirationDate() == makeDate(20, 11, 2026));

    // Um shipment so pode ser aberto uma vez
    assert(fx.service.openBatches(shipmentId).empty());
    assert(inventorySize(fx) == 1);

    // Shipment com dois recursos: dois lotes com ids unicos
    int cheeseId = addResource(fx, "Queijo");
    Shipment draft = BurgerFactory::createShipmentDraft(2, supplierId, receipt);
    draft.addResource(resourceId, 2.0);
    draft.addResource(cheeseId, 3.0);
    int twoId = fx.service.createShipment(draft);
    assert(fx.service.acceptShipment({twoId,
        exactMeasures(fx.burger.searchShipment(twoId))}));

    vector<int> twoIds = fx.service.openBatches(twoId);
    assert(twoIds.size() == 2);
    assert(twoIds[0] == ids[0] + 1);
    assert(twoIds[1] == ids[0] + 2);
    assert(inventorySize(fx) == 3);
    assert(fx.service.getPriorityBatches().size() == 3);

    // Shipment inexistente: nada e aberto
    assert(fx.service.openBatches(shipmentId + 1000).empty());
    assert(inventorySize(fx) == 3);

    // Shipment nao aceito: lanca e nao altera o estado
    int pendingId = fx.service.createShipment(supplierId, receipt);
    assert(throwsRuntimeError([&] { fx.service.openBatches(pendingId); }));
    assert(inventorySize(fx) == 3);

    // Tudo ou nada: um item sem vida util impede a abertura de todos
    int lettuceId = fx.service.createResource("Alface"); // sem shelf life
    Shipment mixed = BurgerFactory::createShipmentDraft(3, supplierId, receipt);
    mixed.addResource(resourceId, 1.0);
    mixed.addResource(lettuceId, 1.0);
    int mixedId = fx.service.createShipment(mixed);
    assert(fx.service.acceptShipment({mixedId,
        exactMeasures(fx.burger.searchShipment(mixedId))}));

    assert(fx.service.openBatches(mixedId).empty());
    assert(inventorySize(fx) == 3);
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_getPriorityBatches() {
    Fixture fx;

    // Sem lotes
    assert(fx.service.getPriorityBatches().empty());

    int supplierId = addSupplier(fx);
    int resourceId = addResource(fx, "Carne");

    // A: vence 20/11; B: recebido antes, vence 15/11; C: igual a A (empate)
    int shipA = addAcceptedShipment(fx, supplierId, resourceId, makeDate(10, 11, 2026), 1.0);
    int idA = fx.service.openBatches(shipA).at(0);
    int shipB = addAcceptedShipment(fx, supplierId, resourceId, makeDate(5, 11, 2026), 1.0);
    int idB = fx.service.openBatches(shipB).at(0);
    int shipC = addAcceptedShipment(fx, supplierId, resourceId, makeDate(10, 11, 2026), 1.0);
    int idC = fx.service.openBatches(shipC).at(0);

    // FEFO: menor validade primeiro; empate: menor id
    vector<Batch> priority = fx.service.getPriorityBatches();
    assert(priority.size() == 3);
    assert(priority[0].getId() == idB);
    assert(priority[1].getId() == idA);
    assert(priority[2].getId() == idC);

    // Lote proximo do vencimento continua na lista; vencido sai.
    // Em 17/11: B (15/11) vencido; A e C (20/11) faltam 3 dias.
    fx.service.reevaluateBatchStatus(makeDate(17, 11, 2026));
    priority = fx.service.getPriorityBatches();
    assert(priority.size() == 2);
    assert(priority[0].getId() == idA);
    assert(priority[1].getId() == idC);
    assert(priority[0].getStatus() == BatchStatus::NEAR_EXPIRATION);

    // Em data muito futura, todos vencem e nenhum e prioritario
    fx.service.reevaluateBatchStatus(makeDate(1, 1, 2200));
    assert(fx.service.getPriorityBatches().empty());
}

void UnitResourceBatchServiceTests::unit_ResourceBatchService_reevaluateBatchStatus() {
    Fixture fx;

    // Sem lotes: nao lanca e nao altera o estado
    fx.service.reevaluateBatchStatus(makeDate(26, 11, 2026));
    assert(inventorySize(fx) == 0);

    int supplierId = addSupplier(fx);
    int resourceId = addResource(fx, "Carne");
    int shipmentId = addAcceptedShipment(fx, supplierId, resourceId,
                                         makeDate(10, 11, 2026), 5.0);
    const int batchId = fx.service.openBatches(shipmentId).at(0);
    assert(inventorySize(fx) == 1);
    // validade do lote: 20/11/2026
    assert(statusOf(fx, 0) == BatchStatus::AVAILABLE);

    // Longe do vencimento: disponivel
    fx.service.reevaluateBatchStatus(makeDate(1, 1, 2000));
    assert(statusOf(fx, 0) == BatchStatus::AVAILABLE);

    // Faltam 4 dias: ainda disponivel
    fx.service.reevaluateBatchStatus(makeDate(16, 11, 2026));
    assert(statusOf(fx, 0) == BatchStatus::AVAILABLE);

    // Faltam 3 dias: proximo do vencimento
    fx.service.reevaluateBatchStatus(makeDate(17, 11, 2026));
    assert(statusOf(fx, 0) == BatchStatus::NEAR_EXPIRATION);

    // No proprio dia da validade ainda e valido
    fx.service.reevaluateBatchStatus(makeDate(20, 11, 2026));
    assert(statusOf(fx, 0) == BatchStatus::NEAR_EXPIRATION);

    // Um dia depois: vencido
    fx.service.reevaluateBatchStatus(makeDate(21, 11, 2026));
    assert(statusOf(fx, 0) == BatchStatus::EXPIRED);

    // Reavaliar com a mesma data e idempotente
    fx.service.reevaluateBatchStatus(makeDate(21, 11, 2026));
    assert(statusOf(fx, 0) == BatchStatus::EXPIRED);

    // Data invalida e ignorada
    fx.service.reevaluateBatchStatus(makeDate(31, 2, 2026));
    assert(statusOf(fx, 0) == BatchStatus::EXPIRED);

    // Voltar a uma data anterior recalcula o status
    fx.service.reevaluateBatchStatus(makeDate(1, 1, 2000));
    assert(statusOf(fx, 0) == BatchStatus::AVAILABLE);

    // Reavaliar nao altera quantidade nem ids
    assert(fx.burger.getInventory().getBatches().at(0).getQuantity() == 5.0);
    assert(fx.burger.getInventory().getBatches().at(0).getId() == batchId);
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
    assert(queries.getResources().size() == 2);
    assert(!first.setShelfLife(999, 5) && !first.findShelfLife(999));
    commands.setShelfLife(meat, 10);
    otherCommands.setShelfLife(bread, 3);

    Shipment missingSupplier = BurgerFactory::createShipmentDraft(0, 999, Date(1, 6, 2026));
    missingSupplier.addResource(meat, 1.0);
    assert(throwsRuntimeError([&] { first.insertShipment(missingSupplier); }));
    Shipment missingResource = BurgerFactory::createShipmentDraft(0, supplier, Date(1, 6, 2026));
    missingResource.addResource(999, 1.0);
    assert(throwsRuntimeError([&] { first.insertShipment(missingResource); }));
    assert(queries.getShipments().empty());

    ShipmentDraft draft(supplier, Date(1, 6, 2026));
    draft.resources = {{meat, 2.0}, {bread, 3.0}};
    draft.unitPurchasePrices = {{meat, 8.0}, {bread, 1.5}};
    const int shipmentId = commands.createShipment(draft);
    assert(shipmentId == 1);
    assert(!commands.acceptShipment({shipmentId, {{meat, 2.0}, {bread, 4.0}}}));
    auto snapshot = first.findShipment(shipmentId);
    assert(snapshot && !snapshot->isAccepted());
    assert(snapshot->getUnitPurchasePrice(meat) == 8.0);
    snapshot->accept();
    snapshot->addResource(meat, 10.0);
    assert(!second.findShipment(shipmentId)->isAccepted());
    assert(second.findShipment(shipmentId)->getResources().at(meat) == 2.0);
    assert(second.saveShipmentAcceptance(shipmentId));
    assert(!first.saveShipmentAcceptance(shipmentId));
    assert(queries.getShipments().front().accepted);

    ShipmentDraft next(supplier, Date(2, 6, 2026));
    next.resources = {{meat, 1.0}};
    const int nextShipment = otherCommands.createShipment(next);
    assert(nextShipment == shipmentId + 1);
    assert(otherCommands.acceptShipment({nextShipment, {{meat, 1.0}}}));
    const auto firstIds = commands.openBatches(shipmentId);
    const auto nextIds = otherCommands.openBatches(nextShipment);
    assert(firstIds.size() == 2 && firstIds[0] == 1 && firstIds[1] == 2);
    assert(nextIds.size() == 1 && nextIds[0] == 3);
    assert(otherCommands.openBatches(shipmentId).empty());

    const int emptyShipment = commands.createShipment(supplier, Date(3, 6, 2026));
    assert(!first.saveShipmentAcceptance(emptyShipment));
    const int thirdShipment = commands.createShipment(draft);
    assert(commands.acceptShipment({thirdShipment, {{meat, 2.0}, {bread, 3.0}}}));
    const Date expiry(11, 6, 2026);
    const std::vector<Batch> duplicateItems = {
        Batch(10, meat, thirdShipment, 2.0, 8.0, expiry, BatchStatus::AVAILABLE),
        Batch(11, meat, thirdShipment, 2.0, 8.0, expiry, BatchStatus::AVAILABLE)};
    bool rejected = false;
    try {
        first.insertBatchesForShipment(thirdShipment, duplicateItems);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected && !second.hasBatchesForShipment(thirdShipment));
    const auto thirdIds = otherCommands.openBatches(thirdShipment);
    assert(thirdIds.size() == 2 && thirdIds[0] == 4 && thirdIds[1] == 5);

    auto updates = first.getBatches();
    updates[0].setStatus(BatchStatus::EXPIRED);
    updates[0].setQuantity(100.0);
    updates.emplace_back(999, meat, shipmentId, 1.0, 0.0, expiry, BatchStatus::EXPIRED);
    assert(throwsRuntimeError([&] { second.saveBatchStatuses(updates); }));
    assert(first.getBatches()[0].getStatus() == BatchStatus::AVAILABLE);
    updates.pop_back();
    second.saveBatchStatuses(updates);
    const auto saved = first.getBatches();
    assert(saved[0].getStatus() == BatchStatus::EXPIRED);
    assert(saved[0].getQuantity() == 2.0);
    assert(queries.getBatches()[0].status == BatchStatus::EXPIRED);
}

void run_unit_test_ResourceBatchService() {
    UnitResourceBatchServiceTests::unit_ResourceBatchService_constructor();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_destructor();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createResource();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createSupplier();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentByDate();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_createShipmentByObject();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_acceptShipment();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_openBatches();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_getPriorityBatches();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_reevaluateBatchStatus();
    UnitResourceBatchServiceTests::unit_ResourceBatchService_inMemoryRepository();
}
