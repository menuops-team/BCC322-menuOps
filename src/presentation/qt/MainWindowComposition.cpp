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
#include <memory>
#include <utility>

namespace {
template <typename Page, typename... Args>
MainWindowPage makePage(const QString& title, Args&... args) {
    auto page = std::make_unique<Page>(args...);
    auto* pagePtr = page.get();
    return {title, std::move(page), [pagePtr]() { pagePtr->refresh(); }};
}
}

MainWindowPage makeResourcesPage(IResourceCatalog& catalog, IResourceQueries& queries) {
    return makePage<ResourcesPage>(QStringLiteral("Recursos"), catalog, queries);
}
MainWindowPage makeInventoryPage(IStockMaintenance& stock, IResourceQueries& resources,
                                 IBatchQueries& batches) {
    return makePage<InventoryPage>(QStringLiteral("Estoque"), stock, resources, batches);
}
MainWindowPage makeSupplierPage(ISupplierRegistry& suppliers, ISupplierQueries& queries) {
    return makePage<SupplierPage>(QStringLiteral("Fornecedores"), suppliers, queries);
}
MainWindowPage makeReceivingPage(IReceiving& receiving, IResourceQueries& resources,
                                 ISupplierQueries& suppliers, IShipmentQueries& shipments) {
    return makePage<ReceivingPage>(QStringLiteral("Recebimentos"), receiving, resources,
                                   suppliers, shipments);
}
MainWindowPage makeReportsPage(IResourceQueries& resources, ISupplierReports& reports) {
    return makePage<ReportsPage>(QStringLiteral("Relatórios"), resources, reports);
}
