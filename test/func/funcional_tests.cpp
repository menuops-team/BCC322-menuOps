/**
 * @file funcional_tests.cpp
 * @brief Implements the functional tests for the inventory and logistics domain.
 *
 * Each test follows a Given/When/Then scenario (DADO QUE / QUANDO / ENTAO) taken from the
 * requirements specification. Principal scenarios are named P<n> and alternative
 * scenarios are named A<n>, matching the identifiers used in the document.
 */

#include <cassert>
#include <algorithm>
#include <cmath>
#include <optional>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>
#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"
#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
#include "Batch.h"
#include "BatchStatus.h"
#include "Date.h"
#include "DateInput.h"
#include "ResourceBatchService.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchViews.h"
#include "ShipmentDraft.h"

using namespace std;

namespace {

SupplierView supplierView(ResourceBatchQueryService& queries, int id) {
    for (const SupplierView& supplier : queries.getSuppliers()) {
        if (supplier.id == id) return supplier;
    }
    throw runtime_error("Expected supplier view was missing.");
}

ShipmentView shipmentView(ResourceBatchQueryService& queries, int id) {
    for (const ShipmentView& shipment : queries.getShipments()) {
        if (shipment.id == id) return shipment;
    }
    throw runtime_error("Expected shipment view was missing.");
}

int createAcceptedShipment(ResourceBatchService& service, const ShipmentDraft& draft) {
    const int id = service.createShipment(draft);
    if (!service.acceptShipment({id, draft.resources})) {
        throw runtime_error("Expected the shipment inspection to match its declaration.");
    }
    return id;
}

}

// ---------------------------------------------------------------
// P1: Cadastrar insumo (UC1)
// ---------------------------------------------------------------
/**
 * @brief P1 (UC1) - Registers a new resource and configures its shelf life.
 *
 * @details Given that blend and bread are registered, when the stock clerk registers
 * tomato, then the registered resources are blend, bread and tomato, in this order.
 */
void testP1_registerResource() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE blend e pao ja estao cadastrados
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 365);

    int breadId = service.createResource("Pao");
    service.setShelfLife(breadId, 1);

    // QUANDO o estoquista cadastrar o tomate
    int tomatoId = service.createResource("Tomate");
    service.setShelfLife(tomatoId, 7);

    // ENTAO os insumos serao blend, pao e tomate
    const vector<ResourceView> resources = queries.getResources();
    assert(resources.size() == 3);
    assert(resources[0].name == "Blend");
    assert(resources[1].name == "Pao");
    assert(resources[2].name == "Tomate");
    assert(resources[2].id == tomatoId);
    assert(repository.findShelfLife(tomatoId) == 7);
}

// ---------------------------------------------------------------
// P2: Cadastrar fornecedor (UC2)
// ---------------------------------------------------------------
/**
 * @brief P2 (UC2) - Registers a new supplier.
 *
 * @details Given that Frigorifico X and Padaria Y are registered, when the manager
 * registers Hortifruti Z, then the suppliers are X, Y and Z, and Z is active.
 */
void testP2_registerSupplier() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE Frigorifico X e Padaria Y ja estao cadastrados
    service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    service.createSupplier("Padaria Y", "11.444.777/0001-61", "contato", "CIF");

    // QUANDO o gestor cadastrar Hortifruti Z
    int greengrocerId = service.createSupplier("Hortifruti Z", "12.345.678/0001-95", "(31) 3555-0100", "FOB");

    // ENTAO os fornecedores serao X, Y e Z, e Z ficara ativo
    const vector<SupplierView> suppliers = queries.getSuppliers();
    assert(suppliers.size() == 3);
    assert(suppliers[0].name == "Frigorifico X");
    assert(suppliers[1].name == "Padaria Y");
    assert(suppliers[2].name == "Hortifruti Z");

    const SupplierView greengrocer = supplierView(queries, greengrocerId);
    assert(greengrocer.active);
    assert(greengrocer.cnpj == "12.345.678/0001-95");
    assert(greengrocer.contact == "(31) 3555-0100");
    assert(greengrocer.deliveryTerms == "FOB");
}

// ---------------------------------------------------------------
// P3: Registrar entrada de carga (UC3)
// ---------------------------------------------------------------
/**
 * @brief P3 (UC3) - Registers the entry of an accepted shipment.
 *
 * @details Given that Frigorifico X is registered and 20 kg of blend are at the dock,
 * when the stock clerk registers the shipment checked against the invoice, then the
 * shipment is stored as accepted and linked to Frigorifico X.
 */
void testP3_registerShipmentEntry() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE o Frigorifico X esta cadastrado e ha 20 kg de blend na doca
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");

    // QUANDO o estoquista registrar a carga conferida com a NF
    ShipmentDraft shipment(supplierId, DateInput{28, 10, 2026});
    shipment.resources.emplace(blendId, 20.0);
    int shipmentId = createAcceptedShipment(service, shipment);

    // ENTAO a carga fica Aceita e vinculada ao Frigorifico X
    const ShipmentView registered = shipmentView(queries, shipmentId);
    assert(registered.accepted);
    assert(registered.supplierId == supplierId);
    assert(registered.receiptDate == Date(28, 10, 2026));

    const std::map<int, double>& shipmentResources = registered.resources;
    assert(shipmentResources.size() == 1);
    assert(shipmentResources.count(blendId) == 1);
    assert(shipmentResources.at(blendId) == 20.0);

    assert(queries.getShipments().size() == 1);
}

// ---------------------------------------------------------------
// P4: Abrir lotes (UC4)
// ---------------------------------------------------------------
/**
 * @brief P4 (UC4) - Opens inventory batches from an accepted shipment.
 *
 * @details Given an accepted shipment of 20 kg of blend (7 days shelf life) and no
 * batches, when the stock clerk opens the batches, then one AVAILABLE batch of 20 kg
 * is created, expiring on 04/11/2026.
 */
void testP4_openBatches() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE existe uma carga aceita de 20 kg de blend (validade 7 dias)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);

    ShipmentDraft shipment(supplierId, DateInput{28, 10, 2026});
    shipment.resources.emplace(blendId, 20.0);
    shipment.unitPurchasePrices.emplace(blendId, 22.75);
    int shipmentId = createAcceptedShipment(service, shipment);

    // ...e sem lotes registrados
    assert(queries.getBatches().empty());

    // QUANDO o estoquista abrir os lotes
    const OpenBatchesResult opened = service.openBatches(shipmentId);

    // ENTAO sera criado um lote de 20 kg, vencendo em 04/11/2026, AVAILABLE
    assert(opened.status == OpenBatchesStatus::Opened && opened.batchIds.size() == 1);
    assert(queries.getBatches().size() == 1);

    const BatchView batch = queries.getBatches()[0];
    assert(batch.id == opened.batchIds[0]);
    assert(batch.resourceId == blendId);
    assert(batch.shipmentId == shipmentId);
    assert(batch.quantity == 20.0);
    assert(batch.purchasePrice == 22.75);
    assert(batch.expirationDate == Date(4, 11, 2026));
    assert(batch.status == BatchStatus::AVAILABLE);
}

// ---------------------------------------------------------------
// P5: Reavaliar status dos lotes (UC5)
// ---------------------------------------------------------------
/**
 * @brief P5 (UC5) - Reevaluates the status of all batches on a given date.
 *
 * @details Given batch 1 (blend, expires 04/11), batch 2 (blend, expires 07/11) and
 * batch 3 (bread, expires 01/11), all AVAILABLE, when the stock clerk reevaluates the
 * statuses on 02/11/2026, then batch 1 becomes NEAR_EXPIRATION, batch 2 stays
 * AVAILABLE and batch 3 becomes EXPIRED. No batch is removed from the inventory.
 */
void testP5_reevaluateBatchStatus() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE existem lote 1 (blend, 20 kg, vence 04/11), lote 2 (blend, 10 kg, vence 07/11)
    // e lote 3 (pao, 10 un, vence 01/11), todos AVAILABLE
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    service.setShelfLife(breadId, 1);

    ShipmentDraft shipment1(supplierId, DateInput{28, 10, 2026});
    shipment1.resources.emplace(blendId, 20.0);
    int shipment1Id = createAcceptedShipment(service, shipment1);

    ShipmentDraft shipment2(supplierId, DateInput{31, 10, 2026});
    shipment2.resources.emplace(blendId, 10.0);
    int shipment2Id = createAcceptedShipment(service, shipment2);

    ShipmentDraft shipment3(supplierId, DateInput{31, 10, 2026});
    shipment3.resources.emplace(breadId, 10.0);
    int shipment3Id = createAcceptedShipment(service, shipment3);

    assert(service.openBatches(shipment1Id).status == OpenBatchesStatus::Opened);
    assert(service.openBatches(shipment2Id).status == OpenBatchesStatus::Opened);
    assert(service.openBatches(shipment3Id).status == OpenBatchesStatus::Opened);

    // QUANDO o estoquista reavaliar o status dos lotes em 02/11/2026
    service.reevaluateBatchStatus(DateInput{2, 11, 2026});

    // ENTAO lote 1 NEAR_EXPIRATION, lote 2 AVAILABLE, lote 3 EXPIRED, sem remover nenhum
    const vector<BatchView> batches = queries.getBatches();
    assert(batches.size() == 3);
    assert(batches[0].status == BatchStatus::NEAR_EXPIRATION);
    assert(batches[1].status == BatchStatus::AVAILABLE);
    assert(batches[2].status == BatchStatus::EXPIRED);
    assert(queries.getBatches().size() == 3);
}

// ---------------------------------------------------------------
// P6: Indicar lotes para consumo prioritario (UC6)
// ---------------------------------------------------------------
/**
 * @brief P6 (UC6) - Lists the batches for priority consumption (FEFO order).
 *
 * @details Given two blend batches (20 kg expiring 04/11 and 10 kg expiring 07/11),
 * when the chef queries the batches, then the list is [batch 1, batch 2], ordered by
 * expiration date. The batches are opened in reverse order so the test really
 * requires the sorting. The query does not change the domain.
 */
void testP6_priorityBatches() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE existem dois lotes de blend (20 kg vence 04/11, 10 kg vence 07/11)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);

    ShipmentDraft shipment1(supplierId, DateInput{28, 10, 2026});
    shipment1.resources.emplace(blendId, 20.0);
    int shipment1Id = createAcceptedShipment(service, shipment1);

    ShipmentDraft shipment2(supplierId, DateInput{31, 10, 2026});
    shipment2.resources.emplace(blendId, 10.0);
    int shipment2Id = createAcceptedShipment(service, shipment2);

    // Abertura na ordem inversa, para o teste realmente exigir a ordenacao
    const int batch2Id = service.openBatches(shipment2Id).batchIds.at(0);
    const int batch1Id = service.openBatches(shipment1Id).batchIds.at(0);

    // QUANDO o chef consultar os lotes em 02/11/2026
    const std::vector<BatchView> priorityBatches = queries.getPriorityBatches();

    // ENTAO [lote 1, lote 2], lote 1 NEAR_EXPIRATION e lote 2 AVAILABLE
    assert(priorityBatches.size() == 2);

    assert(priorityBatches[0].id == batch1Id);
    assert(priorityBatches[0].quantity == 20.0);
    assert(priorityBatches[0].expirationDate == Date(4, 11, 2026));
    assert(priorityBatches[0].status == BatchStatus::AVAILABLE);

    assert(priorityBatches[1].id == batch2Id);
    assert(priorityBatches[1].quantity == 10.0);
    assert(priorityBatches[1].expirationDate == Date(7, 11, 2026));
    assert(priorityBatches[1].status == BatchStatus::AVAILABLE);

    // a consulta nao altera o dominio
    assert(queries.getBatches().size() == 2);
}

// ---------------------------------------------------------------
// A1: Cadastrar insumo duplicado (UC1)
// ---------------------------------------------------------------
/**
 * @brief A1 (UC1) - Rejects the registration of a duplicated resource.
 *
 * @details Given that blend and bread are registered, when the stock clerk tries to
 * register another resource named blend, then the registration is refused with
 * "Resource already exists." and the resources remain blend and bread.
 */
void testA1_duplicateResource() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE blend e pao ja estao cadastrados
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    service.setShelfLife(breadId, 1);

    // QUANDO o estoquista tentar cadastrar outro insumo chamado blend
    bool threw = false;
    try {
        service.createResource("Blend");
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "Resource already exists.");
    }

    // ENTAO o cadastro e recusado e continuam blend e pao
    assert(threw);
    const vector<ResourceView> resources = queries.getResources();
    assert(resources.size() == 2);
    assert(resources[0].name == "Blend");
    assert(resources[1].name == "Pao");
}

// ---------------------------------------------------------------
// A2: Cadastrar fornecedor com CNPJ invalido (UC2)
// ---------------------------------------------------------------
/**
 * @brief A2 (UC2) - Rejects a supplier with invalid CNPJ data.
 *
 * @details Given that Frigorifico X and Padaria Y are registered, when the manager
 * tries to register Hortifruti Z with an invalid CNPJ, then the registration is
 * refused with "Invalid supplier data." and the suppliers remain X and Y.
 */
void testA2_supplierInvalidCnpj() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE Frigorifico X e Padaria Y ja estao cadastrados
    service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    service.createSupplier("Padaria Y", "11.444.777/0001-61", "contato", "CIF");

    // QUANDO o gestor tentar cadastrar Hortifruti Z com CNPJ invalido
    bool threw = false;
    try {
        service.createSupplier("Hortifruti Z", "", "(31) 3555-0100", "FOB");
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "Invalid supplier data.");
    }

    // ENTAO o cadastro e recusado e continuam X e Y
    assert(threw);
    const vector<SupplierView> suppliers = queries.getSuppliers();
    assert(suppliers.size() == 2);
    assert(suppliers[0].name == "Frigorifico X");
    assert(suppliers[1].name == "Padaria Y");
}

// ---------------------------------------------------------------
// A3: Carga com divergencia de peso nao e aceita (UC3)
// ---------------------------------------------------------------
/**
 * @brief A3 (UC3) - Does not accept a shipment whose measured weight differs.
 *
 * @details Given a shipment of 20 kg of blend at the dock, when the stock clerk checks
 * it and the weighing shows 18 kg, then the shipment is not accepted and its batches
 * cannot be opened ("Shipment has not been accepted.").
 */
void testA3_shipmentWeightMismatch() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE ha na doca uma carga de 20 kg de blend do Frigorifico X
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);

    ShipmentDraft shipment(supplierId, DateInput{28, 10, 2026});
    shipment.resources.emplace(blendId, 20.0);

    int shipmentId = service.createShipment(shipment);

    // QUANDO o estoquista conferir e a pesagem mostrar 18 kg
    bool accepted = service.acceptShipment({shipmentId, {{blendId, 18.0}}});

    // ENTAO a carga nao e aceita e nao e possivel abrir lotes dela
    assert(!accepted);
    assert(!shipmentView(queries, shipmentId).accepted);
    const OpenBatchesResult opened = service.openBatches(shipmentId);
    assert(opened.status == OpenBatchesStatus::ShipmentNotAccepted);
    assert(queries.getBatches().empty());
}

// ---------------------------------------------------------------
// A4: Abrir lotes de carga nao aceita (UC4)
// ---------------------------------------------------------------
/**
 * @brief A4 (UC4) - Refuses to open batches of a shipment that was not accepted.
 *
 * @details Given a 20 kg blend shipment that was not accepted, when the stock clerk
 * tries to open its batches, then the result reports ShipmentNotAccepted and no
 * batch is created.
 */
void testA4_openBatchesOfUnacceptedShipment() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE existe uma carga de 20 kg de blend que nao foi aceita
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);

    ShipmentDraft shipment(supplierId, DateInput{28, 10, 2026});
    shipment.resources.emplace(blendId, 20.0);

    int shipmentId = service.createShipment(shipment);   // sem acceptShipment

    // QUANDO o estoquista tentar abrir os lotes
    const OpenBatchesResult opened = service.openBatches(shipmentId);

    // ENTAO o resultado informa que a carga nao foi aceita e nenhum lote e criado
    assert(opened.status == OpenBatchesStatus::ShipmentNotAccepted);
    assert(queries.getBatches().empty());
}

// ---------------------------------------------------------------
// A8: Lote vencido nao aparece na lista prioritaria (UC6)
// ---------------------------------------------------------------
/**
 * @brief A8 (UC6) - Excludes expired batches from the priority list.
 *
 * @details Given an inventory with a blend batch (expires 04/11) and a bread batch
 * (expired 01/11), when the chef queries the batches on 02/11/2026, then the expired
 * batch does not appear and the list is [batch 1]. The expired batch remains in the
 * inventory, marked as EXPIRED.
 */
void testA8_expiredBatchNotListed() {
    BurgerStore burger = BurgerStore();
    InMemoryInventoryRepository repository(burger);
    ResourceBatchService service(repository);
    ResourceBatchQueryService queries(repository);

    // DADO QUE o inventario tem blend (vence 04/11) e pao (venceu 01/11)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    service.setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    service.setShelfLife(breadId, 1);

    ShipmentDraft blendShipment(supplierId, DateInput{28, 10, 2026});
    blendShipment.resources.emplace(blendId, 20.0);
    int blendShipmentId = createAcceptedShipment(service, blendShipment);

    ShipmentDraft breadShipment(supplierId, DateInput{31, 10, 2026});
    breadShipment.resources.emplace(breadId, 10.0);
    int breadShipmentId = createAcceptedShipment(service, breadShipment);

    int batch1Id = service.openBatches(blendShipmentId).batchIds.at(0);
    int batch3Id = service.openBatches(breadShipmentId).batchIds.at(0);

    // QUANDO o chef consultar os lotes em 02/11/2026
    service.reevaluateBatchStatus(DateInput{2, 11, 2026});
    vector<BatchView> priorityBatches = queries.getPriorityBatches();

    // ENTAO o lote vencido nao aparece e a lista e [lote 1]
    assert(priorityBatches.size() == 1);
    assert(priorityBatches[0].id == batch1Id);
    assert(priorityBatches[0].id != batch3Id);

    // o lote vencido continua no inventario, marcado como EXPIRED
    const auto batches = queries.getBatches();
    assert(batches.size() == 2);
    assert(batches[1].id == batch3Id && batches[1].status == BatchStatus::EXPIRED);
}

namespace {

bool qnear(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}

struct QFixture {
    BurgerStore burger;
    InMemoryInventoryRepository repository;
    ResourceBatchService service;
    ResourceBatchQueryService queries;
    int x, y, z, w, blend, bread;

    QFixture() : burger(), repository(burger), service(repository), queries(repository) {
        x = service.createSupplier(
            "Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
        y = service.createSupplier(
            "Padaria Y", "11.444.777/0001-61", "contato", "CIF");
        z = service.createSupplier(
            "Hortifruti Z", "12.345.678/0001-95", "contato", "FOB");
        w = service.createSupplier(
            "Frigorifico W", "13.456.789/0001-36", "contato", "FOB");

        blend = service.createResource("Blend");
        bread = service.createResource("Pao");
    }

    void ship(int supplierId, int resourceId, double quantity, double price, bool accepted) {
        ShipmentDraft draft(supplierId, DateInput{1, 6, 2026});
        draft.resources[resourceId] = quantity;
        draft.unitPurchasePrices[resourceId] = price;

        const int shipmentId = service.createShipment(draft);
        if (accepted) {
            assert(service.acceptShipment({shipmentId, {{resourceId, quantity}}}));
        }
    }
};

}
void testP7_supplierPerformanceReport() {
    QFixture f;
    f.ship(f.x, f.blend, 20, 32.5, true);
    f.ship(f.x, f.blend, 10, 33, true);
    f.ship(f.y, f.bread, 50, 1.5, true);
    auto r = f.queries.getSupplierPerformanceReport();
    assert(r.size() == 4);
    assert(r[0].supplierId == f.x
            && r[0].shipmentCount == 2
            && r[0].acceptedShipmentCount == 2
            && qnear(r[0].receivedQuantity, 30)
            && qnear(r[0].purchasedValue, 980)
            && qnear(r[0].acceptanceRate, 1));
    assert(r[1].supplierId == f.y
            && r[1].shipmentCount == 1
            && r[1].acceptedShipmentCount == 1
            && qnear(r[1].receivedQuantity, 50)
            && qnear(r[1].purchasedValue, 75));
}

void testA12_supplierWithoutShipmentsInPerformanceReport() {
    QFixture f;
    auto r = f.queries.getSupplierPerformanceReport();
    auto i = find_if(r.begin(), r.end(), [&](const SupplierPerformanceView& v) {
            return v.supplierId == f.z;
    });
    assert(i != r.end()
            && i->shipmentCount == 0
            && i->acceptedShipmentCount == 0
            && qnear(i->receivedQuantity, 0)
            && qnear(i->purchasedValue, 0)
            && qnear(i->acceptanceRate, 0));
}

void testP8_rankSuppliersByPurchasedValue() {
    QFixture f;
    f.ship(f.x, f.blend, 20, 32.5, true);
    f.ship(f.x, f.blend, 10, 33, true);
    f.ship(f.y, f.bread, 50, 1.5, true);
    auto r = f.queries.rankSuppliersByPurchasedValue();
    assert(r.size() == 4
            && r[0].position == 1
            && r[0].supplierId == f.x
            && qnear(r[0].purchasedValue, 980)
            && qnear(r[0].share, 980.0 / 1055)
            && r[1].position == 2
            && r[1].supplierId == f.y
            && qnear(r[1].purchasedValue, 75)
            && qnear(r[1].share, 75.0 / 1055));
}

void testA13_supplierRankingTieBreaksById() {
    QFixture f;
    f.ship(f.y, f.bread, 10, 4, true);
    f.ship(f.x, f.blend, 5, 8, true);
    auto r = f.queries.rankSuppliersByPurchasedValue();
    assert(r[0].position == 1
            && r[0].supplierId == f.x
            && r[1].position == 2
            && r[1].supplierId == f.y
            && qnear(r[0].purchasedValue, r[1].purchasedValue));
}

void testP9_compareResourcePricesBySupplier() {
    QFixture f;
    f.ship(f.x, f.blend, 20, 32.5, true);
    f.ship(f.x, f.blend, 10, 33, true);
    f.ship(f.w, f.blend, 15, 31, true);
    auto r = f.queries.compareResourcePricesBySupplier(f.blend);
    assert(r.size() == 2
            && r[0].supplierId == f.w
            && qnear(r[0].weightedAveragePrice, 31)
            && qnear(r[0].totalQuantity, 15)
            && r[1].supplierId == f.x
            && qnear(r[1].weightedAveragePrice, 32 + 2.0 / 3)
            && qnear(r[1].totalQuantity, 30));
}

void testA14_compareResourcePricesIgnoresZeroPrice() {
    QFixture f;
    f.ship(f.x, f.blend, 10, 32.5, true);
    f.ship(f.w, f.blend, 100, 0, true);
    auto r = f.queries.compareResourcePricesBySupplier(f.blend);
    assert(r.size() == 1
            && r[0].supplierId == f.x
            && qnear(r[0].weightedAveragePrice, 32.5));
}

void testP10_findCheapestSupplierForResource() {
    QFixture f;
    f.ship(f.x, f.blend, 20, 32.5, true);
    f.ship(f.x, f.blend, 10, 33, true);
    f.ship(f.w, f.blend, 15, 31, true);
    auto r = f.queries.findCheapestSupplierForResource(f.blend);
    assert(r.has_value()
            && r->supplierId == f.w
            && qnear(r->weightedAveragePrice, 31));
}

void testA15_findCheapestSupplierWithoutValidPrice() {
    QFixture f;
    f.ship(f.x, f.blend, 20, 0, true);
    f.ship(f.w, f.blend, 15, 31, false);
    assert(!f.queries.findCheapestSupplierForResource(f.blend).has_value());
}

void testP11_shipmentAcceptanceRates() {
    QFixture f;
    f.ship(f.x, f.blend, 1, 32.5, true);
    f.ship(f.x, f.blend, 1, 32.5, true);
    f.ship(f.x, f.blend, 1, 32.5, true);
    f.ship(f.x, f.blend, 1, 32.5, false);
    f.ship(f.y, f.bread, 1, 1.5, true);
    f.ship(f.y, f.bread, 1, 1.5, true);
    auto r = f.queries.getShipmentAcceptanceRates();
    assert(r.size() == 4
            && r[0].supplierId == f.x
            && r[0].registeredShipments == 4
            && r[0].acceptedShipments == 3
            && qnear(r[0].acceptanceRate, .75)
            && r[1].supplierId == f.y
            && r[1].registeredShipments == 2
            && r[1].acceptedShipments == 2
            && qnear(r[1].acceptanceRate, 1));
}

void testA16_supplierWithoutShipmentsHasZeroAcceptanceRate() {
    QFixture f;
    auto r = f.queries.getShipmentAcceptanceRates();
    auto i = find_if(r.begin(), r.end(), [&](const SupplierAcceptanceRateView& v) {
            return v.supplierId == f.z;
    });
    assert(i != r.end()
            && i->registeredShipments == 0
            && i->acceptedShipments == 0
            && qnear(i->acceptanceRate, 0));
}
