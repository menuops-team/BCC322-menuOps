/**
 * @file MainWindow.cpp
 * @brief Implements the Qt presentation component for MainWindow.
 */

#include "MainWindow.h"

#include "IResourceBatchQueries.h"
#include "IResourceBatchService.h"
#include "InventoryPage.h"
#include "ReceivingPage.h"
#include "ReportsPage.h"
#include "SupplierPage.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>
#include <exception>

/**
 * @brief Constructs MainWindow and initializes the object.
 */
MainWindow::MainWindow(IResourceBatchService& commands, IResourceBatchQueries& queries,
                       QWidget* parent)
    : QMainWindow(parent), commands_(commands), queries_(queries),
      navigation_(new QListWidget(this)), pages_(new QStackedWidget(this)),
      resourcesModel_(new QStandardItemModel(this)) {
    setWindowTitle(QStringLiteral("MenuOps"));
    resize(1000, 650);

    auto* central = new QWidget(this);
    auto* layout = new QHBoxLayout(central);
    navigation_->setFixedWidth(190);
    navigation_->addItems({QStringLiteral("Visão geral"), QStringLiteral("Recursos"),
                           QStringLiteral("Estoque"), QStringLiteral("Fornecedores"),
                           QStringLiteral("Recebimentos"), QStringLiteral("Relatórios")});

    addPlaceholderPage(QStringLiteral("Visão geral"),
                       QStringLiteral("Indicadores e alertas serão implementados aqui."));
    addResourcesPage();
    auto* inventoryPage = new InventoryPage(commands_, queries_, pages_);
    pages_->addWidget(inventoryPage);
    auto* supplierPage = new SupplierPage(commands_, queries_, pages_);
    pages_->addWidget(supplierPage);
    auto* receivingPage = new ReceivingPage(commands_, queries_, pages_);
    pages_->addWidget(receivingPage);
    auto* reportsPage = new ReportsPage(queries_, pages_);
    pages_->addWidget(reportsPage);

    layout->addWidget(navigation_);
    layout->addWidget(pages_, 1);
    setCentralWidget(central);
    connect(navigation_, &QListWidget::currentRowChanged, this,
        [this, inventoryPage, supplierPage, receivingPage, reportsPage](int row) {
            pages_->setCurrentIndex(row);
            if (row == 2) inventoryPage->refresh();
            else if (row == 3) supplierPage->refresh();
            else if (row == 4) receivingPage->refresh();
            else if (row == 5) reportsPage->refresh();
        });
    navigation_->setCurrentRow(0);
}

/**
 * @brief Adds a placeholder page with the supplied title and description.
 */
void MainWindow::addPlaceholderPage(const QString& title, const QString& description) {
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
    pages_->addWidget(page);
}

/**
 * @brief Builds the resource registration page and connects its actions.
 */
void MainWindow::addResourcesPage() {
    auto* page = new QWidget(pages_);
    auto* layout = new QVBoxLayout(page);
    auto* heading = new QLabel(QStringLiteral("Recursos"), page);
    QFont headingFont = heading->font();
    headingFont.setPointSize(20);
    headingFont.setBold(true);
    heading->setFont(headingFont);

    auto* form = new QHBoxLayout();
    auto* nameInput = new QLineEdit(page);
    nameInput->setPlaceholderText(QStringLiteral("Nome do recurso"));
    auto* createButton = new QPushButton(QStringLiteral("Cadastrar"), page);
    form->addWidget(nameInput, 1);
    form->addWidget(createButton);

    resourcesModel_->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Nome")});
    auto* table = new QTableView(page);
    table->setModel(resourcesModel_);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(heading);
    layout->addLayout(form);
    layout->addWidget(table, 1);
    pages_->addWidget(page);

    connect(createButton, &QPushButton::clicked, this, [this, nameInput, page]() {
        try {
            commands_.createResource(nameInput->text().trimmed().toStdString());
            nameInput->clear();
            refreshResources();
        } catch (const std::exception& error) {
            QMessageBox::warning(page, QStringLiteral("Não foi possível cadastrar"),
                                 QString::fromUtf8(error.what()));
        }
    });
    connect(nameInput, &QLineEdit::returnPressed, createButton, &QPushButton::click);
    refreshResources();
}

/**
 * @brief Reloads the resource list shown by the page.
 */
void MainWindow::refreshResources() {
    resourcesModel_->removeRows(0, resourcesModel_->rowCount());
    const std::vector<ResourceView> resources = queries_.getResources();
    for (const ResourceView& resource : resources) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(resource.id));
        row << new QStandardItem(QString::fromStdString(resource.name));
        resourcesModel_->appendRow(row);
    }
}
