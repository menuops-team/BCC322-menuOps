/**
 * @file InventoryPage.cpp
 * @brief Implements the Qt presentation component for Inventory.
 */

#include "InventoryPage.h"

#include "DateInput.h"
#include "IBatchQueries.h"
#include "IResourceQueries.h"
#include "IStockMaintenance.h"

#include <QComboBox>
#include <QDate>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <exception>

namespace {
QString formatDate(const Date& date) {
    return QStringLiteral("%1/%2/%3").arg(date.getDay(), 2, 10, QLatin1Char('0'))
        .arg(date.getMonth(), 2, 10, QLatin1Char('0')).arg(date.getYear());
}

QString statusText(BatchStatus status) {
    switch (status) {
    case BatchStatus::AVAILABLE: return QStringLiteral("Disponível");
    case BatchStatus::NEAR_EXPIRATION: return QStringLiteral("Próximo do vencimento");
    case BatchStatus::EXPIRED: return QStringLiteral("Vencido");
    case BatchStatus::DEPLETED: return QStringLiteral("Esgotado");
    }
    return QStringLiteral("Desconhecido");
}
}

/**
 * @brief Constructs InventoryPage and initializes the object.
 */
InventoryPage::InventoryPage(IStockMaintenance& commands, IResourceQueries& resourceQueries,
                             IBatchQueries& batchQueries, QWidget* parent)
    : QWidget(parent), commands_(commands), resourceQueries_(resourceQueries),
      batchQueries_(batchQueries), resourceSelector_(new QComboBox(this)),
      shelfLifeDays_(new QSpinBox(this)),
      model_(new QStandardItemModel(this)) {
    auto* layout = new QVBoxLayout(this);
    auto* title = new QLabel(QStringLiteral("Estoque"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto* shelfLifeForm = new QHBoxLayout();
    shelfLifeDays_->setRange(1, 36500);
    shelfLifeDays_->setSuffix(QStringLiteral(" dias"));
    auto* saveShelfLife = new QPushButton(QStringLiteral("Salvar validade"), this);
    shelfLifeForm->addWidget(new QLabel(QStringLiteral("Recurso:"), this));
    shelfLifeForm->addWidget(resourceSelector_, 1);
    shelfLifeForm->addWidget(shelfLifeDays_);
    shelfLifeForm->addWidget(saveShelfLife);

    auto* actions = new QHBoxLayout();
    auto* showAll = new QPushButton(QStringLiteral("Todos os lotes"), this);
    auto* showPriority = new QPushButton(QStringLiteral("Prioridade de consumo"), this);
    auto* reevaluate = new QPushButton(QStringLiteral("Reavaliar validade hoje"), this);
    actions->addWidget(showAll);
    actions->addWidget(showPriority);
    actions->addStretch();
    actions->addWidget(reevaluate);

    model_->setHorizontalHeaderLabels({QStringLiteral("Lote"), QStringLiteral("Recurso"),
        QStringLiteral("Remessa"), QStringLiteral("Quantidade"), QStringLiteral("Preço unitário (R$)"),
        QStringLiteral("Validade"), QStringLiteral("Situação")});
    auto* table = new QTableView(this);
    table->setModel(model_);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(title);
    layout->addLayout(shelfLifeForm);
    layout->addLayout(actions);
    layout->addWidget(table, 1);

    connect(saveShelfLife, &QPushButton::clicked, this, [this]() {
        if (resourceSelector_->currentIndex() < 0) return;
        try {
            commands_.setShelfLife(resourceSelector_->currentData().toInt(),
                                   shelfLifeDays_->value());
            QMessageBox::information(this, QStringLiteral("Validade salva"),
                QStringLiteral("Prazo de validade atualizado para o recurso."));
        } catch (const std::exception& error) {
            QMessageBox::warning(this, QStringLiteral("Não foi possível salvar"),
                                 QString::fromUtf8(error.what()));
        }
    });
    connect(showAll, &QPushButton::clicked, this, [this]() {
        priorityOnly_ = false;
        refreshBatches();
    });
    connect(showPriority, &QPushButton::clicked, this, [this]() {
        priorityOnly_ = true;
        refreshBatches();
    });
    connect(reevaluate, &QPushButton::clicked, this, [this]() {
        const QDate today = QDate::currentDate();
        try {
            commands_.reevaluateBatchStatus(DateInput{today.day(), today.month(), today.year()});
            refreshBatches();
        } catch (const std::exception& error) {
            QMessageBox::warning(this, QStringLiteral("Não foi possível reavaliar"),
                                 QString::fromUtf8(error.what()));
        }
    });

    refreshResources();
    refreshBatches();
}

/**
 * @brief Reloads the resource list shown by the page.
 */
void InventoryPage::refreshResources() {
    const int selected = resourceSelector_->currentData().toInt();
    resourceSelector_->clear();
    for (const ResourceView& resource : resourceQueries_.getResources()) {
        resourceSelector_->addItem(QString::fromStdString(resource.name), resource.id);
    }
    const int index = resourceSelector_->findData(selected);
    if (index >= 0) resourceSelector_->setCurrentIndex(index);
}

/**
 * @brief Reloads the inventory batch list shown by the page.
 */
void InventoryPage::refreshBatches() {
    model_->removeRows(0, model_->rowCount());
    const std::vector<BatchView> batches = priorityOnly_
        ? batchQueries_.getPriorityBatches() : batchQueries_.getBatches();
    for (const BatchView& batch : batches) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(batch.id));
        row << new QStandardItem(QString::number(batch.resourceId));
        row << new QStandardItem(QString::number(batch.shipmentId));
        row << new QStandardItem(QString::number(batch.quantity));
        row << new QStandardItem(QString::number(batch.purchasePrice, 'f', 2));
        row << new QStandardItem(formatDate(batch.expirationDate));
        row << new QStandardItem(statusText(batch.status));
        model_->appendRow(row);
    }
}

/**
 * @brief Reloads the data displayed by the page.
 */
void InventoryPage::refresh() {
    refreshResources();
    refreshBatches();
}

