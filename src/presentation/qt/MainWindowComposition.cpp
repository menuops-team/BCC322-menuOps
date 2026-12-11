/**
 * @file MainWindowComposition.cpp
 * @brief Builds the desktop pages from application interfaces.
 */

#include "MainWindowComposition.h"

#include "InventoryPage.h"
#include "ReceivingPage.h"
#include "ReportsPage.h"
#include "ResourcesPage.h"
#include "SupplierPage.h"

std::vector<MainWindowPage> createMainWindowPages(const MainWindowPorts& ports) {
    auto* resourcesPage = new ResourcesPage(ports.catalog, ports.resourceQueries);
    auto* inventoryPage = new InventoryPage(ports.stock, ports.resourceQueries, ports.batchQueries);
    auto* supplierPage = new SupplierPage(ports.suppliers, ports.supplierQueries);
    auto* receivingPage = new ReceivingPage(ports.receiving, ports.resourceQueries,
                                            ports.supplierQueries, ports.shipmentQueries);
    auto* reportsPage = new ReportsPage(ports.resourceQueries, ports.reports);

    return {
        {QStringLiteral("Recursos"), resourcesPage, [resourcesPage]() { resourcesPage->refresh(); }},
        {QStringLiteral("Estoque"), inventoryPage, [inventoryPage]() { inventoryPage->refresh(); }},
        {QStringLiteral("Fornecedores"), supplierPage, [supplierPage]() { supplierPage->refresh(); }},
        {QStringLiteral("Recebimentos"), receivingPage, [receivingPage]() { receivingPage->refresh(); }},
        {QStringLiteral("Relatórios"), reportsPage, [reportsPage]() { reportsPage->refresh(); }}
    };
}
