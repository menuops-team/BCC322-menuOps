/**
 * @file unit_ResourceBatchQueryService.cpp
 * @brief Implements the unit tests of the supplier analysis queries.
 */

#include "unit_ResourceBatchQueryService.h"

#include <cassert>
#include <cmath>
#include <string>
#include <vector>

#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"
#include "Date.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "Shipment.h"
#include "ShipmentDraft.h"

using namespace std;

namespace {

bool near(double a, double b) { return fabs(a - b) < 1e-9; }

/**
 * @brief Store with two suppliers and two resources, plus helpers to register shipments.
 * @details Alfa (id 1) and Beta (id 2); Carne (id 1) and Pao (id 2).
 */
struct Fixture {
    BurgerStore burger;
    InMemoryInventoryRepository repository;
    ResourceBatchService service;
    ResourceBatchQueryService queries;
    int alfa, beta, gama, carne, pao;

    Fixture() : burger(), repository(burger), service(repository), queries(repository) {
        alfa = service.createSupplier("Alfa", "11.111.111/0001-11", "a@mail.com", "48h");
        beta = service.createSupplier("Beta", "22.222.222/0001-22", "b@mail.com", "24h");
        gama = service.createSupplier("Gama", "33.333.333/0001-33", "g@mail.com", "72h");
        carne = service.createResource("Carne");
        pao = service.createResource("Pao");
        burger.getShelfLifeTable().setShelfLife(carne, 10);
        burger.getShelfLifeTable().setShelfLife(pao, 3);
    }

    /** Registers a shipment with one item and optionally accepts it. */
    int ship(int supplierId, int resourceId, double quantity, double price, bool accept) {
        ShipmentDraft draft(supplierId, Date(1, 6, 2026));
        draft.resources[resourceId] = quantity;
        draft.unitPurchasePrices[resourceId] = price;
        int id = service.createShipment(draft);
        if (accept) {
            bool ok = service.acceptShipment({id, {{resourceId, quantity}}});
            assert(ok);
        }
        return id;
    }
};

} // namespace

void UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_getSupplierPerformanceReport() {
    Fixture fx;

    // Sem cargas: todos os fornecedores aparecem zerados
    auto empty = fx.queries.getSupplierPerformanceReport();
    assert(empty.size() == 3);
    assert(empty[0].shipmentCount == 0 && near(empty[0].purchasedValue, 0.0) && near(empty[0].acceptanceRate, 0.0));

    fx.ship(fx.alfa, fx.carne, 10, 20.0, true);   // 200
    fx.ship(fx.alfa, fx.pao, 5, 4.0, true);       // 20
    fx.ship(fx.alfa, fx.carne, 100, 1.0, false);  // pendente: nao conta em valor/quantidade
    fx.ship(fx.beta, fx.carne, 4, 25.0, true);    // 100

    auto report = fx.queries.getSupplierPerformanceReport();
    assert(report.size() == 3);

    assert(report[0].supplierId == fx.alfa && report[0].supplierName == "Alfa");
    assert(report[0].shipmentCount == 3);
    assert(report[0].acceptedShipmentCount == 2);
    assert(near(report[0].receivedQuantity, 15.0));
    assert(near(report[0].purchasedValue, 220.0));
    assert(near(report[0].acceptanceRate, 2.0 / 3.0));

    assert(report[1].shipmentCount == 1 && report[1].acceptedShipmentCount == 1);
    assert(near(report[1].receivedQuantity, 4.0) && near(report[1].purchasedValue, 100.0));
    assert(near(report[1].acceptanceRate, 1.0));

    // Fornecedor sem cargas continua no relatorio, zerado
    assert(report[2].supplierId == fx.gama && report[2].shipmentCount == 0);
}

void UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_rankSuppliersByPurchasedValue() {
    Fixture fx;
    fx.ship(fx.alfa, fx.carne, 10, 10.0, true);   // 100
    fx.ship(fx.beta, fx.carne, 10, 30.0, true);   // 300
    fx.ship(fx.gama, fx.carne, 10, 90.0, false);  // pendente: nao conta

    auto ranking = fx.queries.rankSuppliersByPurchasedValue();
    assert(ranking.size() == 3);
    assert(ranking[0].position == 1 && ranking[0].supplierId == fx.beta);
    assert(near(ranking[0].purchasedValue, 300.0) && near(ranking[0].share, 0.75));
    assert(ranking[1].position == 2 && ranking[1].supplierId == fx.alfa);
    assert(near(ranking[1].share, 0.25));
    assert(ranking[2].position == 3 && ranking[2].supplierId == fx.gama);
    assert(near(ranking[2].purchasedValue, 0.0) && near(ranking[2].share, 0.0));

    // Sem compras aceitas: empate desempata por id, participacao 0
    Fixture none;
    auto flat = none.queries.rankSuppliersByPurchasedValue();
    assert(flat.size() == 3 && flat[0].supplierId == none.alfa && near(flat[0].share, 0.0));
}

void UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_compareResourcePricesBySupplier() {
    Fixture fx;
    // Alfa: (10*20 + 30*10) / 40 = 12.5 ; Beta: 8 ; Gama: so carga pendente
    fx.ship(fx.alfa, fx.carne, 10, 20.0, true);
    fx.ship(fx.alfa, fx.carne, 30, 10.0, true);
    fx.ship(fx.beta, fx.carne, 5, 8.0, true);
    fx.ship(fx.gama, fx.carne, 5, 1.0, false);
    fx.ship(fx.alfa, fx.pao, 5, 4.0, true);       // outro insumo: nao entra

    auto prices = fx.queries.compareResourcePricesBySupplier(fx.carne);
    assert(prices.size() == 2);
    assert(prices[0].supplierId == fx.beta && near(prices[0].weightedAveragePrice, 8.0));
    assert(near(prices[0].totalQuantity, 5.0) && prices[0].resourceId == fx.carne);
    assert(prices[1].supplierId == fx.alfa && near(prices[1].weightedAveragePrice, 12.5));
    assert(near(prices[1].totalQuantity, 40.0));

    // Insumo nunca comprado / inexistente
    assert(fx.queries.compareResourcePricesBySupplier(999).empty());

    // Item sem preco registrado (0) nao puxa a media para baixo
    fx.ship(fx.gama, fx.carne, 100, 0.0, true);
    prices = fx.queries.compareResourcePricesBySupplier(fx.carne);
    assert(prices.size() == 2);
}

void UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_findCheapestSupplierForResource() {
    Fixture fx;
    assert(!fx.queries.findCheapestSupplierForResource(fx.carne).has_value());

    fx.ship(fx.alfa, fx.carne, 10, 20.0, true);
    fx.ship(fx.beta, fx.carne, 5, 8.0, true);
    fx.ship(fx.gama, fx.carne, 5, 1.0, false);   // pendente: nao pode ser o mais barato

    auto cheapest = fx.queries.findCheapestSupplierForResource(fx.carne);
    assert(cheapest.has_value());
    assert(cheapest->supplierId == fx.beta && cheapest->supplierName == "Beta");
    assert(near(cheapest->weightedAveragePrice, 8.0));

    // Insumo sem compras aceitas
    assert(!fx.queries.findCheapestSupplierForResource(fx.pao).has_value());
}

void UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_getShipmentAcceptanceRates() {
    Fixture fx;
    fx.ship(fx.alfa, fx.carne, 1, 1.0, true);
    fx.ship(fx.alfa, fx.carne, 1, 1.0, false);
    fx.ship(fx.alfa, fx.carne, 1, 1.0, false);
    fx.ship(fx.alfa, fx.carne, 1, 1.0, true);
    fx.ship(fx.beta, fx.carne, 1, 1.0, true);

    auto rates = fx.queries.getShipmentAcceptanceRates();
    assert(rates.size() == 3);
    assert(rates[0].registeredShipments == 4 && rates[0].acceptedShipments == 2);
    assert(near(rates[0].acceptanceRate, 0.5));
    assert(rates[1].registeredShipments == 1 && near(rates[1].acceptanceRate, 1.0));
    // Sem cargas registradas: taxa 0, sem divisao por zero
    assert(rates[2].registeredShipments == 0 && near(rates[2].acceptanceRate, 0.0));
}

void run_unit_test_ResourceBatchQueryService() {
    UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_getSupplierPerformanceReport();
    UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_rankSuppliersByPurchasedValue();
    UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_compareResourcePricesBySupplier();
    UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_findCheapestSupplierForResource();
    UnitResourceBatchQueryServiceTests::unit_ResourceBatchQueryService_getShipmentAcceptanceRates();
}
