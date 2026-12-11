/**
 * @file SupplierPage.cpp
 * @brief Implements the Qt presentation component for Supplier.
 */

#include "SupplierPage.h"

#include "IResourceBatchQueries.h"
#include "IResourceBatchService.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <exception>

/**
 * @brief Constructs SupplierPage and initializes the object.
 */
SupplierPage::SupplierPage(IResourceBatchService& commands, IResourceBatchQueries& queries,
                           QWidget* parent)
    : QWidget(parent), commands_(commands), queries_(queries),
      model_(new QStandardItemModel(this)) {
    auto* layout = new QVBoxLayout(this);
    auto* title = new QLabel(QStringLiteral("Fornecedores"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto* form = new QFormLayout();
    auto* name = new QLineEdit(this);
    auto* cnpj = new QLineEdit(this);
    auto* contact = new QLineEdit(this);
    auto* terms = new QLineEdit(this);
    name->setPlaceholderText(QStringLiteral("Razão social ou nome"));
    cnpj->setPlaceholderText(QStringLiteral("CNPJ"));
    contact->setPlaceholderText(QStringLiteral("Telefone ou e-mail (opcional)"));
    terms->setPlaceholderText(QStringLiteral("Condições de entrega (opcional)"));
    form->addRow(QStringLiteral("Nome *"), name);
    form->addRow(QStringLiteral("CNPJ *"), cnpj);
    form->addRow(QStringLiteral("Contato"), contact);
    form->addRow(QStringLiteral("Entrega"), terms);

    auto* create = new QPushButton(QStringLiteral("Cadastrar fornecedor"), this);
    auto* top = new QHBoxLayout();
    top->addLayout(form, 1);
    top->addWidget(create, 0, Qt::AlignBottom);

    model_->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Nome"),
        QStringLiteral("CNPJ"), QStringLiteral("Contato"), QStringLiteral("Entrega"),
        QStringLiteral("Situação")});
    auto* table = new QTableView(this);
    table->setModel(model_);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(title);
    layout->addLayout(top);
    layout->addWidget(table, 1);
    connect(create, &QPushButton::clicked, this, [this, name, cnpj, contact, terms]() {
        try {
            commands_.createSupplier(name->text().trimmed().toStdString(),
                cnpj->text().trimmed().toStdString(), contact->text().trimmed().toStdString(),
                terms->text().trimmed().toStdString());
            name->clear();
            cnpj->clear();
            contact->clear();
            terms->clear();
            refreshSuppliers();
        } catch (const std::exception& error) {
            QMessageBox::warning(this, QStringLiteral("Não foi possível cadastrar"),
                                 QString::fromUtf8(error.what()));
        }
    });
    refreshSuppliers();
}

/**
 * @brief Reloads the supplier list shown by the page.
 */
void SupplierPage::refreshSuppliers() {
    model_->removeRows(0, model_->rowCount());
    for (const SupplierView& supplier : queries_.getSuppliers()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(supplier.id));
        row << new QStandardItem(QString::fromStdString(supplier.name));
        row << new QStandardItem(QString::fromStdString(supplier.cnpj));
        row << new QStandardItem(QString::fromStdString(supplier.contact));
        row << new QStandardItem(QString::fromStdString(supplier.deliveryTerms));
        row << new QStandardItem(supplier.active ? QStringLiteral("Ativo")
                                                 : QStringLiteral("Inativo"));
        model_->appendRow(row);
    }
}

/**
 * @brief Reloads the data displayed by the page.
 */
void SupplierPage::refresh() {
    refreshSuppliers();
}

