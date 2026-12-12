/**
 * @file ReceivingPage.cpp
 * @brief Implements the Qt presentation component for Receiving.
 */

#include "ReceivingPage.h"

#include "DateInput.h"
#include "IReceiving.h"
#include "IResourceQueries.h"
#include "IShipmentQueries.h"
#include "ISupplierQueries.h"
#include "OpenBatchesResult.h"
#include "ShipmentDraft.h"
#include "ShipmentInspection.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <exception>
#include <map>
#include <vector>

namespace {
constexpr int measuredQuantityColumn = 3;

QString formatDate(const Date& date) {
    return QStringLiteral("%1/%2/%3").arg(date.getDay(), 2, 10, QLatin1Char('0'))
        .arg(date.getMonth(), 2, 10, QLatin1Char('0')).arg(date.getYear());
}
}

ReceivingPage::ReceivingPage(IReceiving& commands, IResourceQueries& resourceQueries,
                             ISupplierQueries& supplierQueries, IShipmentQueries& shipmentQueries,
                             QWidget* parent)
    : QWidget(parent), commands_(commands), resourceQueries_(resourceQueries),
      supplierQueries_(supplierQueries), shipmentQueries_(shipmentQueries),
      supplierSelector_(new QComboBox(this)), receiptDate_(new QDateEdit(QDate::currentDate(), this)),
      declaredItems_(new QTableWidget(0, 3, this)), inspectionSelector_(new QComboBox(this)),
      measuredItems_(new QTableWidget(0, 4, this)),
      acceptedShipmentSelector_(new QComboBox(this)), shipmentsModel_(new QStandardItemModel(this)) {
    auto* pageLayout = new QVBoxLayout(this);
    auto* title = new QLabel(QStringLiteral("Recebimentos"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto* tabs = new QTabWidget(this);
    auto* createTab = new QWidget(tabs);
    auto* createLayout = new QVBoxLayout(createTab);
    auto* shipmentForm = new QFormLayout();
    receiptDate_->setCalendarPopup(true);
    shipmentForm->addRow(QStringLiteral("Fornecedor"), supplierSelector_);
    shipmentForm->addRow(QStringLiteral("Data de recebimento"), receiptDate_);
    declaredItems_->setHorizontalHeaderLabels({QStringLiteral("Recurso"),
        QStringLiteral("Quantidade declarada"), QStringLiteral("Preço unitário (R$)")});
    declaredItems_->horizontalHeader()->setStretchLastSection(true);
    auto* itemActions = new QHBoxLayout();
    auto* addItem = new QPushButton(QStringLiteral("Adicionar recurso"), this);
    auto* removeItem = new QPushButton(QStringLiteral("Remover linha"), this);
    itemActions->addWidget(addItem);
    itemActions->addWidget(removeItem);
    itemActions->addStretch();
    auto* create = new QPushButton(QStringLiteral("Registrar remessa"), this);
    createLayout->addLayout(shipmentForm);
    createLayout->addWidget(new QLabel(QStringLiteral("Itens declarados"), createTab));
    createLayout->addWidget(declaredItems_, 1);
    createLayout->addLayout(itemActions);
    createLayout->addWidget(create, 0, Qt::AlignRight);

    auto* inspectionTab = new QWidget(tabs);
    auto* inspectionLayout = new QVBoxLayout(inspectionTab);
    auto* inspectionForm = new QFormLayout();
    inspectionForm->addRow(QStringLiteral("Remessa pendente"), inspectionSelector_);
    measuredItems_->setHorizontalHeaderLabels({QStringLiteral("Recurso"),
        QStringLiteral("Declarado"), QStringLiteral("Preço unitário (R$)"), QStringLiteral("Medido")});
    measuredItems_->horizontalHeader()->setStretchLastSection(true);
    measuredItems_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    auto* accept = new QPushButton(QStringLiteral("Conferir e aceitar remessa"), this);
    auto* openForm = new QFormLayout();
    openForm->addRow(QStringLiteral("Remessa aceita"), acceptedShipmentSelector_);
    auto* open = new QPushButton(QStringLiteral("Abrir lotes no estoque"), this);
    inspectionLayout->addLayout(inspectionForm);
    inspectionLayout->addWidget(measuredItems_, 1);
    inspectionLayout->addWidget(accept, 0, Qt::AlignRight);
    inspectionLayout->addSpacing(12);
    inspectionLayout->addLayout(openForm);
    inspectionLayout->addWidget(open, 0, Qt::AlignRight);

    auto* historyTab = new QWidget(tabs);
    auto* historyLayout = new QVBoxLayout(historyTab);
    shipmentsModel_->setHorizontalHeaderLabels({QStringLiteral("ID"),
        QStringLiteral("Fornecedor"), QStringLiteral("Data"), QStringLiteral("Itens"),
        QStringLiteral("Situação")});
    auto* history = new QTableView(historyTab);
    history->setModel(shipmentsModel_);
    history->horizontalHeader()->setStretchLastSection(true);
    history->setSelectionBehavior(QAbstractItemView::SelectRows);
    history->setEditTriggers(QAbstractItemView::NoEditTriggers);
    historyLayout->addWidget(history);

    tabs->addTab(createTab, QStringLiteral("Nova remessa"));
    tabs->addTab(inspectionTab, QStringLiteral("Conferência"));
    tabs->addTab(historyTab, QStringLiteral("Histórico"));
    pageLayout->addWidget(title);
    pageLayout->addWidget(tabs, 1);

    connect(addItem, &QPushButton::clicked, this, [this]() { addDeclaredItemRow(); });
    connect(removeItem, &QPushButton::clicked, this, [this]() {
        const int row = declaredItems_->currentRow();
        if (row >= 0) declaredItems_->removeRow(row);
    });
    connect(create, &QPushButton::clicked, this, [this]() { createShipment(); });
    connect(inspectionSelector_, qOverload<int>(&QComboBox::currentIndexChanged),
            this, [this](int) { refreshInspectionItems(); });
    connect(accept, &QPushButton::clicked, this, [this]() { acceptShipment(); });
    connect(open, &QPushButton::clicked, this, [this]() { openBatches(); });

    addDeclaredItemRow();
    refreshData();
}

/**
 * @brief Adds an editable row for one declared shipment item.
 */
void ReceivingPage::addDeclaredItemRow() {
    const int row = declaredItems_->rowCount();
    declaredItems_->insertRow(row);
    auto* resource = new QComboBox(declaredItems_);
    for (const ResourceView& item : resourceQueries_.getResources()) {
        resource->addItem(QString::fromStdString(item.name), item.id);
    }
    auto* quantity = new QDoubleSpinBox(declaredItems_);
    quantity->setRange(0.001, 1000000000.0);
    quantity->setDecimals(3);
    quantity->setValue(1.0);
    auto* unitPrice = new QDoubleSpinBox(declaredItems_);
    unitPrice->setRange(0.0, 1000000000.0);
    unitPrice->setDecimals(2);
    unitPrice->setPrefix(QStringLiteral("R$ "));
    declaredItems_->setCellWidget(row, 0, resource);
    declaredItems_->setCellWidget(row, 1, quantity);
    declaredItems_->setCellWidget(row, 2, unitPrice);
}

/**
 * @brief Reloads supplier, resource, and shipment data for the receiving view.
 */
void ReceivingPage::refreshData(int selectShipmentId) {
    const int selectedSupplier = supplierSelector_->currentData().toInt();
    supplierSelector_->clear();
    for (const SupplierView& supplier : supplierQueries_.getSuppliers()) {
        if (supplier.active) {
            supplierSelector_->addItem(QString::fromStdString(supplier.name), supplier.id);
        }
    }
    const int supplierIndex = supplierSelector_->findData(selectedSupplier);
    if (supplierIndex >= 0) supplierSelector_->setCurrentIndex(supplierIndex);

    for (int row = 0; row < declaredItems_->rowCount(); ++row) {
        auto* combo = qobject_cast<QComboBox*>(declaredItems_->cellWidget(row, 0));
        if (!combo) continue;
        const int selectedResource = combo->currentData().toInt();
        combo->clear();
        for (const ResourceView& resource : resourceQueries_.getResources()) {
            combo->addItem(QString::fromStdString(resource.name), resource.id);
        }
        const int index = combo->findData(selectedResource);
        if (index >= 0) combo->setCurrentIndex(index);
    }

    const std::vector<SupplierView> suppliers = supplierQueries_.getSuppliers();
    const std::vector<ShipmentView> shipments = shipmentQueries_.getShipments();
    shipmentsModel_->removeRows(0, shipmentsModel_->rowCount());
    auto supplierName = [&suppliers](int supplierId) {
        for (const SupplierView& supplier : suppliers) {
            if (supplier.id == supplierId) return QString::fromStdString(supplier.name);
        }
        return QStringLiteral("Fornecedor %1").arg(supplierId);
    };
    for (const ShipmentView& shipment : shipments) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(shipment.id));
        row << new QStandardItem(supplierName(shipment.supplierId));
        row << new QStandardItem(formatDate(shipment.receiptDate));
        row << new QStandardItem(QString::number(shipment.resources.size()));
        row << new QStandardItem(shipment.accepted ? QStringLiteral("Aceita")
                                                   : QStringLiteral("Pendente"));
        shipmentsModel_->appendRow(row);
    }

    const int previousInspection = selectShipmentId != 0
        ? selectShipmentId : inspectionSelector_->currentData().toInt();
    const int previousAccepted = acceptedShipmentSelector_->currentData().toInt();
    inspectionSelector_->blockSignals(true);
    acceptedShipmentSelector_->blockSignals(true);
    inspectionSelector_->clear();
    acceptedShipmentSelector_->clear();
    for (const ShipmentView& shipment : shipments) {
        const QString label = QStringLiteral("Remessa %1 — %2")
            .arg(shipment.id).arg(supplierName(shipment.supplierId));
        if (!shipment.accepted && !shipment.resources.empty()) {
            inspectionSelector_->addItem(label, shipment.id);
        } else if (shipment.accepted) {
            acceptedShipmentSelector_->addItem(label, shipment.id);
        }
    }
    int index = inspectionSelector_->findData(previousInspection);
    if (index >= 0) inspectionSelector_->setCurrentIndex(index);
    else if (inspectionSelector_->count() > 0) inspectionSelector_->setCurrentIndex(0);
    index = acceptedShipmentSelector_->findData(previousAccepted);
    if (index >= 0) acceptedShipmentSelector_->setCurrentIndex(index);
    else if (acceptedShipmentSelector_->count() > 0) acceptedShipmentSelector_->setCurrentIndex(0);
    inspectionSelector_->blockSignals(false);
    acceptedShipmentSelector_->blockSignals(false);
    refreshInspectionItems();
}

/**
 * @brief Rebuilds the inspection controls from the selected shipment.
 */
void ReceivingPage::refreshInspectionItems() {
    measuredItems_->setRowCount(0);
    const int shipmentId = inspectionSelector_->currentData().toInt();
    if (inspectionSelector_->currentIndex() < 0) return;

    const std::vector<ShipmentView> shipments = shipmentQueries_.getShipments();
    const std::vector<ResourceView> resources = resourceQueries_.getResources();
    for (const ShipmentView& shipment : shipments) {
        if (shipment.id != shipmentId) continue;
        for (const auto& item : shipment.resources) {
            QString name = QStringLiteral("Recurso %1").arg(item.first);
            for (const ResourceView& resource : resources) {
                if (resource.id == item.first) {
                    name = QString::fromStdString(resource.name);
                    break;
                }
            }
            const int row = measuredItems_->rowCount();
            measuredItems_->insertRow(row);
            auto* resourceItem = new QTableWidgetItem(name);
            resourceItem->setData(Qt::UserRole, item.first);
            measuredItems_->setItem(row, 0, resourceItem);
            measuredItems_->setItem(row, 1, new QTableWidgetItem(QString::number(item.second)));
            const auto unitPrice = shipment.unitPurchasePrices.find(item.first);
            const double price = unitPrice != shipment.unitPurchasePrices.end() ? unitPrice->second : 0.0;
            measuredItems_->setItem(row, 2, new QTableWidgetItem(QString::number(price, 'f', 2)));
            auto* measured = new QDoubleSpinBox(measuredItems_);
            measured->setRange(0.0, 1000000000.0);
            measured->setDecimals(3);
            measured->setValue(item.second);
            measuredItems_->setCellWidget(row, measuredQuantityColumn, measured);
        }
        break;
    }
}

/**
 * @brief Creates a shipment using the values entered in the receiving form.
 */
void ReceivingPage::createShipment() {
    if (supplierSelector_->currentIndex() < 0) {
        QMessageBox::warning(this, QStringLiteral("Fornecedor necessário"),
                             QStringLiteral("Cadastre um fornecedor ativo antes de registrar a remessa."));
        return;
    }
    if (declaredItems_->rowCount() == 0) {
        QMessageBox::warning(this, QStringLiteral("Itens necessários"),
                             QStringLiteral("Adicione pelo menos um recurso à remessa."));
        return;
    }

    const QDate date = receiptDate_->date();
    ShipmentDraft draft(supplierSelector_->currentData().toInt(),
                        DateInput{date.day(), date.month(), date.year()});
    for (int row = 0; row < declaredItems_->rowCount(); ++row) {
        auto* resource = qobject_cast<QComboBox*>(declaredItems_->cellWidget(row, 0));
        auto* quantity = qobject_cast<QDoubleSpinBox*>(declaredItems_->cellWidget(row, 1));
        auto* unitPrice = qobject_cast<QDoubleSpinBox*>(declaredItems_->cellWidget(row, 2));
        if (!resource || resource->currentIndex() < 0 || !quantity || !unitPrice) {
            QMessageBox::warning(this, QStringLiteral("Recurso necessário"),
                                 QStringLiteral("Cadastre recursos antes de montar a remessa."));
            return;
        }
        const int resourceId = resource->currentData().toInt();
        const auto [price, inserted] = draft.unitPurchasePrices.try_emplace(resourceId, unitPrice->value());
        if (!inserted && price->second != unitPrice->value()) {
            QMessageBox::warning(this, QStringLiteral("Preços unitários diferentes"),
                QStringLiteral("Informe o mesmo preço unitário nas linhas de %1 nesta remessa.")
                    .arg(resource->currentText()));
            return;
        }
        draft.resources[resourceId] += quantity->value();
    }

    try {
        const int id = commands_.createShipment(draft);
        QMessageBox::information(this, QStringLiteral("Remessa registrada"),
                                 QStringLiteral("Remessa %1 registrada para conferência.").arg(id));
        refreshData(id);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, QStringLiteral("Não foi possível registrar"),
                             QString::fromUtf8(error.what()));
    }
}

/**
 * @brief Submits measured quantities for the selected shipment inspection.
 */
void ReceivingPage::acceptShipment() {
    if (inspectionSelector_->currentIndex() < 0) {
        QMessageBox::warning(this, QStringLiteral("Nenhuma remessa pendente"),
                             QStringLiteral("Registre uma remessa com itens antes da conferência."));
        return;
    }
    const int id = inspectionSelector_->currentData().toInt();
    ShipmentInspection inspection{id, {}};
    for (int row = 0; row < measuredItems_->rowCount(); ++row) {
        auto* value = qobject_cast<QDoubleSpinBox*>(measuredItems_->cellWidget(row, measuredQuantityColumn));
        const auto* resource = measuredItems_->item(row, 0);
        if (value && resource && resource->data(Qt::UserRole).isValid())
            inspection.measurements.emplace(resource->data(Qt::UserRole).toInt(), value->value());
    }
    try {
        if (commands_.acceptShipment(inspection)) {
            QMessageBox::information(this, QStringLiteral("Remessa aceita"),
                                     QStringLiteral("A remessa %1 foi aceita.").arg(id));
            refreshData();
        } else {
            QMessageBox::warning(this, QStringLiteral("Conferência não aprovada"),
                QStringLiteral("Confira as quantidades declaradas e se a remessa ainda está pendente."));
        }
    } catch (const std::exception& error) {
        QMessageBox::warning(this, QStringLiteral("Não foi possível aceitar a remessa"),
                             QString::fromUtf8(error.what()));
    }
}

/**
 * @brief Requests batch creation for the selected accepted shipment.
 */
void ReceivingPage::openBatches() {
    if (acceptedShipmentSelector_->currentIndex() < 0) {
        QMessageBox::warning(this, QStringLiteral("Nenhuma remessa aceita"),
                             QStringLiteral("Aceite uma remessa antes de abrir seus lotes."));
        return;
    }
    const int id = acceptedShipmentSelector_->currentData().toInt();
    try {
        const OpenBatchesResult result = commands_.openBatches(id);
        switch (result.status) {
        case OpenBatchesStatus::Opened:
            break;
        case OpenBatchesStatus::AlreadyOpened:
            QMessageBox::information(this, QStringLiteral("Lotes já abertos"),
                QStringLiteral("Os lotes desta remessa já foram abertos."));
            return;
        case OpenBatchesStatus::ShipmentNotFound:
            QMessageBox::warning(this, QStringLiteral("Remessa não encontrada"),
                QStringLiteral("A remessa selecionada não foi encontrada."));
            refreshData();
            return;
        case OpenBatchesStatus::ShipmentNotAccepted:
            QMessageBox::warning(this, QStringLiteral("Remessa não aceita"),
                QStringLiteral("Aceite a remessa antes de abrir os lotes."));
            refreshData();
            return;
        case OpenBatchesStatus::EmptyShipment:
            QMessageBox::warning(this, QStringLiteral("Remessa sem itens"),
                QStringLiteral("A remessa não contém recursos para abrir lotes."));
            return;
        case OpenBatchesStatus::MissingShelfLife:
            QMessageBox::warning(this, QStringLiteral("Validade não configurada"),
                QStringLiteral("Configure a validade dos recursos na tela Estoque antes de abrir os lotes."));
            return;
        case OpenBatchesStatus::ShelfLifeChanged:
            QMessageBox::warning(this, QStringLiteral("Validade alterada"),
                QStringLiteral("A validade dos recursos mudou durante a operação. Tente abrir os lotes novamente."));
            return;
        default:
            QMessageBox::warning(this, QStringLiteral("Lotes não abertos"),
                QStringLiteral("Não foi possível determinar o resultado da operação."));
            return;
        }
        QStringList ids;
        for (int batchId : result.batchIds) ids << QString::number(batchId);
        QMessageBox::information(this, QStringLiteral("Lotes abertos"),
            QStringLiteral("Lotes criados: %1").arg(ids.join(QStringLiteral(", "))));
        refreshData();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, QStringLiteral("Não foi possível abrir os lotes"),
                             QString::fromUtf8(error.what()));
    }
}

/**
 * @brief Reloads the data displayed by the page.
 */
void ReceivingPage::refresh() {
    refreshData();
}

