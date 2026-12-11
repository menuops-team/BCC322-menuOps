#include "ResourcesPage.h"

#include "IResourceCatalog.h"
#include "IResourceQueries.h"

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

ResourcesPage::ResourcesPage(IResourceCatalog& catalog, IResourceQueries& queries,
                             QWidget* parent)
    : QWidget(parent), catalog_(catalog), queries_(queries),
      model_(new QStandardItemModel(this)) {
    auto* layout = new QVBoxLayout(this);
    auto* heading = new QLabel(QStringLiteral("Recursos"), this);
    QFont headingFont = heading->font();
    headingFont.setPointSize(20);
    headingFont.setBold(true);
    heading->setFont(headingFont);

    auto* form = new QHBoxLayout();
    auto* nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText(QStringLiteral("Nome do recurso"));
    auto* createButton = new QPushButton(QStringLiteral("Cadastrar"), this);
    form->addWidget(nameInput, 1);
    form->addWidget(createButton);

    model_->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Nome")});
    auto* table = new QTableView(this);
    table->setModel(model_);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(heading);
    layout->addLayout(form);
    layout->addWidget(table, 1);

    connect(createButton, &QPushButton::clicked, this, [this, nameInput]() {
        try {
            catalog_.createResource(nameInput->text().trimmed().toStdString());
            nameInput->clear();
            refresh();
        } catch (const std::exception& error) {
            QMessageBox::warning(this, QStringLiteral("Não foi possível cadastrar"),
                                 QString::fromUtf8(error.what()));
        }
    });
    connect(nameInput, &QLineEdit::returnPressed, createButton, &QPushButton::click);
    refresh();
}

void ResourcesPage::refresh() {
    model_->removeRows(0, model_->rowCount());
    for (const ResourceView& resource : queries_.getResources()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(resource.id));
        row << new QStandardItem(QString::fromStdString(resource.name));
        model_->appendRow(row);
    }
}
