/**
 * @file ReportsPage.cpp
 * @brief Implements the Qt presentation component for Reports.
 */

#include "ReportsPage.h"

#include "IResourceBatchQueries.h"
#include "IResourceQueries.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTabWidget>
#include <QTableView>
#include <QVBoxLayout>

namespace {
QTableView* makeTable(QStandardItemModel* model, QWidget* parent) {
    auto* table = new QTableView(parent);
    table->setModel(model);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    return table;
}

QStandardItem* item(const QString& text) { return new QStandardItem(text); }
QString percent(double fraction) { return QStringLiteral("%1%").arg(fraction * 100.0, 0, 'f', 1); }
QString money(double value) { return QStringLiteral("R$ %1").arg(value, 0, 'f', 2); }
}

/**
 * @brief Constructs ReportsPage and initializes the object.
 */
ReportsPage::ReportsPage(IResourceQueries& resourceQueries, ISupplierReports& reports,
                         QWidget* parent)
    : QWidget(parent), resourceQueries_(resourceQueries), reports_(reports),
      resourceSelector_(new QComboBox(this)),
      cheapestSupplier_(new QLabel(this)), performanceModel_(new QStandardItemModel(this)),
      rankingModel_(new QStandardItemModel(this)), pricesModel_(new QStandardItemModel(this)),
      acceptanceModel_(new QStandardItemModel(this)) {
    auto* layout = new QVBoxLayout(this);
    auto* title = new QLabel(QStringLiteral("Relatórios"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);

    auto* tabs = new QTabWidget(this);
    performanceModel_->setHorizontalHeaderLabels({QStringLiteral("Fornecedor"), QStringLiteral("Remessas"),
        QStringLiteral("Aceitas"), QStringLiteral("Quantidade recebida"), QStringLiteral("Valor comprado"),
        QStringLiteral("Taxa de aceitação")});
    rankingModel_->setHorizontalHeaderLabels({QStringLiteral("Posição"), QStringLiteral("Fornecedor"),
        QStringLiteral("Valor comprado"), QStringLiteral("Participação")});
    pricesModel_->setHorizontalHeaderLabels({QStringLiteral("Fornecedor"), QStringLiteral("Quantidade"),
        QStringLiteral("Preço médio ponderado")});
    acceptanceModel_->setHorizontalHeaderLabels({QStringLiteral("Fornecedor"), QStringLiteral("Remessas"),
        QStringLiteral("Aceitas"), QStringLiteral("Taxa de aceitação")});
    tabs->addTab(makeTable(performanceModel_, tabs), QStringLiteral("Desempenho"));
    tabs->addTab(makeTable(rankingModel_, tabs), QStringLiteral("Ranking de compras"));

    auto* pricePage = new QWidget(tabs);
    auto* priceLayout = new QVBoxLayout(pricePage);
    auto* priceControls = new QHBoxLayout();
    auto* compare = new QPushButton(QStringLiteral("Comparar preços"), pricePage);
    priceControls->addWidget(new QLabel(QStringLiteral("Recurso:"), pricePage));
    priceControls->addWidget(resourceSelector_, 1);
    priceControls->addWidget(compare);
    priceLayout->addLayout(priceControls);
    cheapestSupplier_->setWordWrap(true);
    priceLayout->addWidget(cheapestSupplier_);
    priceLayout->addWidget(makeTable(pricesModel_, pricePage), 1);
    tabs->addTab(pricePage, QStringLiteral("Preços por recurso"));
    tabs->addTab(makeTable(acceptanceModel_, tabs), QStringLiteral("Aceitação de remessas"));
    layout->addWidget(tabs, 1);

    connect(compare, &QPushButton::clicked, this, [this]() { refreshResourcePrices(); });
    connect(resourceSelector_, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refreshResourcePrices(); });
    refresh();
}

/**
 * @brief Reloads the resource list shown by the page.
 */
void ReportsPage::refreshResources() {
    const int selected = resourceSelector_->currentData().toInt();
    resourceSelector_->clear();
    for (const ResourceView& resource : resourceQueries_.getResources())
        resourceSelector_->addItem(QString::fromStdString(resource.name), resource.id);
    const int index = resourceSelector_->findData(selected);
    if (index >= 0) resourceSelector_->setCurrentIndex(index);
}

/**
 * @brief Reloads the supplier price comparison for the selected resource.
 */
void ReportsPage::refreshResourcePrices() {
    pricesModel_->removeRows(0, pricesModel_->rowCount());
    if (resourceSelector_->currentIndex() < 0) {
        cheapestSupplier_->setText(QStringLiteral("Cadastre um recurso para consultar preços."));
        return;
    }
    const int resourceId = resourceSelector_->currentData().toInt();
    for (const SupplierResourcePriceView& price : reports_.compareResourcePricesBySupplier(resourceId)) {
        QList<QStandardItem*> row;
        row << item(QString::fromStdString(price.supplierName));
        row << item(QString::number(price.totalQuantity, 'f', 3));
        row << item(money(price.weightedAveragePrice));
        pricesModel_->appendRow(row);
    }
    const auto cheapest = reports_.findCheapestSupplierForResource(resourceId);
    if (cheapest) {
        cheapestSupplier_->setText(QStringLiteral("Fornecedor mais barato: %1 — %2 por unidade")
            .arg(QString::fromStdString(cheapest->supplierName), money(cheapest->weightedAveragePrice)));
    } else {
        cheapestSupplier_->setText(QStringLiteral("Ainda não há compras aceitas com preço registrado para este recurso."));
    }
}

/**
 * @brief Reloads the data displayed by the page.
 */
void ReportsPage::refresh() {
    refreshResources();
    performanceModel_->removeRows(0, performanceModel_->rowCount());
    for (const SupplierPerformanceView& report : reports_.getSupplierPerformanceReport()) {
        QList<QStandardItem*> row;
        row << item(QString::fromStdString(report.supplierName));
        row << item(QString::number(report.shipmentCount));
        row << item(QString::number(report.acceptedShipmentCount));
        row << item(QString::number(report.receivedQuantity, 'f', 3));
        row << item(money(report.purchasedValue));
        row << item(percent(report.acceptanceRate));
        performanceModel_->appendRow(row);
    }
    rankingModel_->removeRows(0, rankingModel_->rowCount());
    for (const SupplierRankingView& supplier : reports_.rankSuppliersByPurchasedValue()) {
        QList<QStandardItem*> row;
        row << item(QString::number(supplier.position));
        row << item(QString::fromStdString(supplier.supplierName));
        row << item(money(supplier.purchasedValue));
        row << item(percent(supplier.share));
        rankingModel_->appendRow(row);
    }
    acceptanceModel_->removeRows(0, acceptanceModel_->rowCount());
    for (const SupplierAcceptanceRateView& supplier : reports_.getShipmentAcceptanceRates()) {
        QList<QStandardItem*> row;
        row << item(QString::fromStdString(supplier.supplierName));
        row << item(QString::number(supplier.registeredShipments));
        row << item(QString::number(supplier.acceptedShipments));
        row << item(percent(supplier.acceptanceRate));
        acceptanceModel_->appendRow(row);
    }
    refreshResourcePrices();
}
