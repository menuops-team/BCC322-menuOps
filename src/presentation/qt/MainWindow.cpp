/**
 * @file MainWindow.cpp
 * @brief Implements the Qt desktop window.
 */

#include "MainWindow.h"

#include "InventoryPage.h"
#include "ReceivingPage.h"
#include "ReportsPage.h"
#include "ResourcesPage.h"
#include "SupplierPage.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <utility>

MainWindow::MainWindow(IResourceCatalog& catalog, ISupplierRegistry& suppliers,
                       IReceiving& receiving, IStockMaintenance& stock,
                       IResourceQueries& resourceQueries, ISupplierQueries& supplierQueries,
                       IShipmentQueries& shipmentQueries, IBatchQueries& batchQueries,
                       ISupplierReports& reports,
                       QWidget* parent)
    : QMainWindow(parent), navigation_(new QListWidget(this)),
      pages_(new QStackedWidget(this)) {
    setWindowTitle(QStringLiteral("MenuOps"));
    resize(1000, 650);

    auto* central = new QWidget(this);
    auto* layout = new QHBoxLayout(central);
    navigation_->setFixedWidth(190);

    addPage(QStringLiteral("Visão geral"), createPlaceholderPage(QStringLiteral("Visão geral"),
        QStringLiteral("Indicadores e alertas serão implementados aqui.")));
    auto* resourcesPage = new ResourcesPage(catalog, resourceQueries, pages_);
    addPage(QStringLiteral("Recursos"), resourcesPage, [resourcesPage]() { resourcesPage->refresh(); });
    auto* inventoryPage = new InventoryPage(stock, resourceQueries, batchQueries, pages_);
    addPage(QStringLiteral("Estoque"), inventoryPage, [inventoryPage]() { inventoryPage->refresh(); });
    auto* supplierPage = new SupplierPage(suppliers, supplierQueries, pages_);
    addPage(QStringLiteral("Fornecedores"), supplierPage, [supplierPage]() { supplierPage->refresh(); });
    auto* receivingPage = new ReceivingPage(receiving, resourceQueries, supplierQueries,
                                           shipmentQueries, pages_);
    addPage(QStringLiteral("Recebimentos"), receivingPage, [receivingPage]() { receivingPage->refresh(); });
    auto* reportsPage = new ReportsPage(resourceQueries, reports, pages_);
    addPage(QStringLiteral("Relatórios"), reportsPage, [reportsPage]() { reportsPage->refresh(); });

    layout->addWidget(navigation_);
    layout->addWidget(pages_, 1);
    setCentralWidget(central);
    navigation_->setCurrentRow(0);
}

void MainWindow::addPage(const QString& title, QWidget* page, std::function<void()> refresh) {
    auto* item = new QListWidgetItem(title, navigation_);
    pages_->addWidget(page);
    connect(navigation_, &QListWidget::currentItemChanged, page,
        [this, item, page, refresh = std::move(refresh)](QListWidgetItem* current, QListWidgetItem*) {
            if (current != item) return;
            pages_->setCurrentWidget(page);
            if (refresh) refresh();
        });
}

QWidget* MainWindow::createPlaceholderPage(const QString& title, const QString& description) {
    auto* page = new QWidget(pages_);
    auto* layout = new QVBoxLayout(page);
    auto* heading = new QLabel(title, page);
    QFont headingFont = heading->font();
    headingFont.setPointSize(20);
    headingFont.setBold(true);
    heading->setFont(headingFont);
    auto* body = new QLabel(description, page);
    body->setWordWrap(true);
    layout->addWidget(heading);
    layout->addWidget(body);
    layout->addStretch();
    return page;
}
