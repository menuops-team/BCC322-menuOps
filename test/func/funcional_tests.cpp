/**
 * @file funcional_tests.cpp
 * @brief Implements the functional tests for the inventory and logistics domain.
 *
 * Each test follows a Given/When/Then scenario (DADO QUE / QUANDO / ENTAO) taken from the
 * requirements specification. Principal scenarios are named P<n> and alternative
 * scenarios are named A<n>, matching the identifiers used in the document.
 */

#include <cassert>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>
#include "BurgerStore.h"
#include "BurgerFactory.h"
#include "Resource.h"
#include "Supplier.h"
#include "Shipment.h"
#include "Batch.h"
#include "BatchStatus.h"
#include "Date.h"
#include "ResourceBatchService.h"

using namespace std;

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
    ResourceBatchService service(burger);

    // DADO QUE blend e pao ja estao cadastrados
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 365);

    int breadId = service.createResource("Pao");
    burger.getShelfLifeTable().setShelfLife(breadId, 1);

    // QUANDO o estoquista cadastrar o tomate
    int tomatoId = service.createResource("Tomate");
    burger.getShelfLifeTable().setShelfLife(tomatoId, 7);

    // ENTAO os insumos serao blend, pao e tomate
    const vector<Resource*>& resources = burger.getResources();
    assert(resources.size() == 3);
    assert(resources[0]->getName() == "Blend");
    assert(resources[1]->getName() == "Pao");
    assert(resources[2]->getName() == "Tomate");
    assert(burger.searchResource(tomatoId) == resources[2]);
    assert(burger.getShelfLifeTable().getShelfLife(tomatoId) == 7);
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
    ResourceBatchService service(burger);

    // DADO QUE Frigorifico X e Padaria Y ja estao cadastrados
    service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    service.createSupplier("Padaria Y", "11.444.777/0001-61", "contato", "CIF");

    // QUANDO o gestor cadastrar Hortifruti Z
    int greengrocerId = service.createSupplier("Hortifruti Z", "12.345.678/0001-95", "(31) 3555-0100", "FOB");

    // ENTAO os fornecedores serao X, Y e Z, e Z ficara ativo
    const vector<Supplier*>& suppliers = burger.getSuppliers();
    assert(suppliers.size() == 3);
    assert(suppliers[0]->getName() == "Frigorifico X");
    assert(suppliers[1]->getName() == "Padaria Y");
    assert(suppliers[2]->getName() == "Hortifruti Z");

    Supplier* greengrocer = burger.searchSupplier(greengrocerId);
    assert(greengrocer != nullptr);
    assert(greengrocer->isActive());
    assert(greengrocer->getCnpj() == "12.345.678/0001-95");
    assert(greengrocer->getContact() == "(31) 3555-0100");
    assert(greengrocer->getDeliveryTerms() == "FOB");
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
    ResourceBatchService service(burger);

    // DADO QUE o Frigorifico X esta cadastrado e ha 20 kg de blend na doca
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");

    // QUANDO o estoquista registrar a carga conferida com a NF
    Shipment shipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment.addResource(blendId, 20.0);
    shipment.setAccepted(true);
    int shipmentId = service.createShipment(shipment);

    // ENTAO a carga fica Aceita e vinculada ao Frigorifico X
    Shipment* registered = burger.searchShipment(shipmentId);
    assert(registered != nullptr);
    assert(registered->isAccepted());
    assert(registered->getSupplierId() == supplierId);
    assert(registered->getReceiptDate() == Date(28, 10, 2026));

    const std::map<int, double>& shipmentResources = registered->getResources();
    assert(shipmentResources.size() == 1);
    assert(shipmentResources.count(blendId) == 1);
    assert(shipmentResources.at(blendId) == 20.0);

    assert(burger.getShipments().size() == 1);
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
    ResourceBatchService service(burger);

    // DADO QUE existe uma carga aceita de 20 kg de blend (validade 7 dias)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);

    Shipment shipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment.addResource(blendId, 20.0);
    shipment.setUnitPurchasePrice(blendId, 22.75);
    shipment.setAccepted(true);
    int shipmentId = service.createShipment(shipment);

    // ...e sem lotes registrados
    assert(burger.getInventory().isEmpty());

    // QUANDO o estoquista abrir os lotes
    vector<int> ids = service.openBatches(shipmentId);

    // ENTAO sera criado um lote de 20 kg, vencendo em 04/11/2026, AVAILABLE
    assert(ids.size() == 1);
    assert(burger.getInventory().getBatchCount() == 1);

    const Batch& batch = burger.getInventory().getBatches()[0];
    assert(batch.getId() == ids[0]);
    assert(batch.getResourceId() == blendId);
    assert(batch.getShipmentId() == shipmentId);
    assert(batch.getQuantity() == 20.0);
    assert(batch.getPurchasePrice() == 22.75);
    assert(batch.getExpirationDate() == Date(4, 11, 2026));
    assert(batch.getStatus() == BatchStatus::AVAILABLE);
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
    ResourceBatchService service(burger);

    // DADO QUE existem lote 1 (blend, 20 kg, vence 04/11), lote 2 (blend, 10 kg, vence 07/11)
    // e lote 3 (pao, 10 un, vence 01/11), todos AVAILABLE
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    burger.getShelfLifeTable().setShelfLife(breadId, 1);

    Shipment shipment1 = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment1.addResource(blendId, 20.0);
    shipment1.setAccepted(true);
    int shipment1Id = service.createShipment(shipment1);

    Shipment shipment2 = BurgerFactory::createShipmentDraft(0, supplierId, Date(31, 10, 2026));
    shipment2.addResource(blendId, 10.0);
    shipment2.setAccepted(true);
    int shipment2Id = service.createShipment(shipment2);

    Shipment shipment3 = BurgerFactory::createShipmentDraft(0, supplierId, Date(31, 10, 2026));
    shipment3.addResource(breadId, 10.0);
    shipment3.setAccepted(true);
    int shipment3Id = service.createShipment(shipment3);

    service.openBatches(shipment1Id);
    service.openBatches(shipment2Id);
    service.openBatches(shipment3Id);

    // QUANDO o estoquista reavaliar o status dos lotes em 02/11/2026
    service.reevaluateBatchStatus(Date(2, 11, 2026));

    // ENTAO lote 1 NEAR_EXPIRATION, lote 2 AVAILABLE, lote 3 EXPIRED, sem remover nenhum
    const vector<Batch>& batches = burger.getInventory().getBatches();
    assert(batches.size() == 3);
    assert(batches[0].getStatus() == BatchStatus::NEAR_EXPIRATION);
    assert(batches[1].getStatus() == BatchStatus::AVAILABLE);
    assert(batches[2].getStatus() == BatchStatus::EXPIRED);
    assert(burger.getInventory().getBatchCount() == 3);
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
    ResourceBatchService service(burger);

    // DADO QUE existem dois lotes de blend (20 kg vence 04/11, 10 kg vence 07/11)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);

    Shipment shipment1 = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment1.addResource(blendId, 20.0);
    shipment1.setAccepted(true);
    int shipment1Id = service.createShipment(shipment1);

    Shipment shipment2 = BurgerFactory::createShipmentDraft(0, supplierId, Date(31, 10, 2026));
    shipment2.addResource(blendId, 10.0);
    shipment2.setAccepted(true);
    int shipment2Id = service.createShipment(shipment2);

    // Abertura na ordem inversa, para o teste realmente exigir a ordenacao
    int batch2Id = service.openBatches(shipment2Id)[0];
    int batch1Id = service.openBatches(shipment1Id)[0];

    // QUANDO o chef consultar os lotes em 02/11/2026
    std::vector<Batch> priorityBatches = service.getPriorityBatches();

    // ENTAO [lote 1, lote 2], lote 1 NEAR_EXPIRATION e lote 2 AVAILABLE
    assert(priorityBatches.size() == 2);

    assert(priorityBatches[0].getId() == batch1Id);
    assert(priorityBatches[0].getQuantity() == 20.0);
    assert(priorityBatches[0].getExpirationDate() == Date(4, 11, 2026));
    assert(priorityBatches[0].getStatus() == BatchStatus::AVAILABLE);

    assert(priorityBatches[1].getId() == batch2Id);
    assert(priorityBatches[1].getQuantity() == 10.0);
    assert(priorityBatches[1].getExpirationDate() == Date(7, 11, 2026));
    assert(priorityBatches[1].getStatus() == BatchStatus::AVAILABLE);

    // a consulta nao altera o dominio
    assert(burger.getInventory().getBatchCount() == 2);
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
    ResourceBatchService service(burger);

    // DADO QUE blend e pao ja estao cadastrados
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    burger.getShelfLifeTable().setShelfLife(breadId, 1);

    // QUANDO o estoquista tentar cadastrar outro insumo chamado blend
    bool threw = false;
    try {
        service.createResource("Blend");
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "Resource already exists.");
    }

    // ENTAO o cadastro e recusado e continuam blend e pao
    assert(threw);
    const vector<Resource*>& resources = burger.getResources();
    assert(resources.size() == 2);
    assert(resources[0]->getName() == "Blend");
    assert(resources[1]->getName() == "Pao");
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
    ResourceBatchService service(burger);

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
    const vector<Supplier*>& suppliers = burger.getSuppliers();
    assert(suppliers.size() == 2);
    assert(suppliers[0]->getName() == "Frigorifico X");
    assert(suppliers[1]->getName() == "Padaria Y");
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
    ResourceBatchService service(burger);

    // DADO QUE ha na doca uma carga de 20 kg de blend do Frigorifico X
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);

    Shipment shipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment.addResource(blendId, 20.0);

    int shipmentId = service.createShipment(shipment);

    // QUANDO o estoquista conferir e a pesagem mostrar 18 kg
    bool accepted = service.acceptShipment(shipmentId, {18.0});

    // ENTAO a carga nao e aceita e nao e possivel abrir lotes dela
    assert(!accepted);
    assert(!burger.searchShipment(shipmentId)->isAccepted());

    bool threw = false;
    try {
        service.openBatches(shipmentId);
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "Shipment has not been accepted.");
    }
    assert(threw);
    assert(burger.getInventory().isEmpty());
}

// ---------------------------------------------------------------
// A4: Abrir lotes de carga nao aceita (UC4)
// ---------------------------------------------------------------
/**
 * @brief A4 (UC4) - Refuses to open batches of a shipment that was not accepted.
 *
 * @details Given a 20 kg blend shipment that was not accepted, when the stock clerk
 * tries to open its batches, then "Shipment has not been accepted." is thrown and no
 * batch is created.
 */
void testA4_openBatchesOfUnacceptedShipment() {
    BurgerStore burger = BurgerStore();
    ResourceBatchService service(burger);

    // DADO QUE existe uma carga de 20 kg de blend que nao foi aceita
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);

    Shipment shipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    shipment.addResource(blendId, 20.0);

    int shipmentId = service.createShipment(shipment);   // sem acceptShipment

    // QUANDO o estoquista tentar abrir os lotes
    bool threw = false;
    try {
        service.openBatches(shipmentId);
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "Shipment has not been accepted.");
    }

    // ENTAO a excecao e lancada e nenhum lote e criado
    assert(threw);
    assert(burger.getInventory().isEmpty());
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
    ResourceBatchService service(burger);

    // DADO QUE o inventario tem blend (vence 04/11) e pao (venceu 01/11)
    int supplierId = service.createSupplier("Frigorifico X", "11.222.333/0001-81", "contato", "FOB");
    int blendId = service.createResource("Blend");
    burger.getShelfLifeTable().setShelfLife(blendId, 7);
    int breadId = service.createResource("Pao");
    burger.getShelfLifeTable().setShelfLife(breadId, 1);

    Shipment blendShipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(28, 10, 2026));
    blendShipment.addResource(blendId, 20.0);
    int blendShipmentId = service.createShipment(blendShipment);

    service.acceptShipment(blendShipmentId, {20.0});

    Shipment breadShipment = BurgerFactory::createShipmentDraft(0, supplierId, Date(31, 10, 2026));
    breadShipment.addResource(breadId, 10.0);
    int breadShipmentId = service.createShipment(breadShipment);

    service.acceptShipment(breadShipmentId, {10.0});

    int batch1Id = service.openBatches(blendShipmentId)[0];
    int batch3Id = service.openBatches(breadShipmentId)[0];

    // QUANDO o chef consultar os lotes em 02/11/2026
    service.reevaluateBatchStatus(Date(2, 11, 2026));
    vector<Batch> priorityBatches = service.getPriorityBatches();

    // ENTAO o lote vencido nao aparece e a lista e [lote 1]
    assert(priorityBatches.size() == 1);
    assert(priorityBatches[0].getId() == batch1Id);
    assert(priorityBatches[0].getId() != batch3Id);

    // o lote vencido continua no inventario, marcado como EXPIRED
    assert(burger.getInventory().getBatchCount() == 2);
}
