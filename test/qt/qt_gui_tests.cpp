/**
 * @file qt_gui_tests.cpp
 * @brief GUI interaction tests for the main application window.
 */

#include "BurgerStore.h"
#include "IBatchQueries.h"
#include "IReceiving.h"
#include "IResourceBatchQueries.h"
#include "IResourceCatalog.h"
#include "IResourceQueries.h"
#include "IShipmentQueries.h"
#include "IStockMaintenance.h"
#include "ISupplierQueries.h"
#include "ISupplierRegistry.h"
#include "InMemoryInventoryRepository.h"
#include "MainWindow.h"
#include "MainWindowComposition.h"
#include "ReceivingPage.h"
#include "ReportsPage.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "ResourcesPage.h"

#include <QAbstractItemModel>
#include <QApplication>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QPointer>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableView>
#include <QTableWidget>
#include <QTimer>
#include <QtTest>
#include <optional>
#include <stdexcept>
#include <utility>

namespace {
struct ResourcePorts final : IResourceCatalog, IResourceQueries {
    std::vector<ResourceView> resources;
    int createResource(const std::string& name) override {
        const int id = static_cast<int>(resources.size()) + 1;
        resources.push_back({id, name});
        return id;
    }
    std::vector<ResourceView> getResources() const override { return resources; }
};

struct ThrowingResourceQueries final : IResourceQueries {
    std::vector<ResourceView> getResources() const override {
        throw std::runtime_error("resource lookup failed");
    }
};

struct SupplierPorts final : ISupplierRegistry, ISupplierQueries {
    std::vector<SupplierView> suppliers;
    int createSupplier(const std::string&, const std::string&, const std::string&,
                       const std::string&) override { return 1; }
    std::vector<SupplierView> getSuppliers() const override { return suppliers; }
};

struct ShipmentQueries final : IShipmentQueries {
    std::vector<ShipmentView> shipments;
    std::vector<ShipmentView> getShipments() const override { return shipments; }
};

struct BatchQueries final : IBatchQueries {
    std::vector<BatchView> getBatches() const override { return {}; }
    std::vector<BatchView> getPriorityBatches() const override { return {}; }
};

struct SupplierReports final : ISupplierReports {
    std::vector<SupplierPerformanceView> performance;
    std::vector<SupplierRankingView> ranking;
    std::vector<SupplierResourcePriceView> prices;
    std::vector<SupplierAcceptanceRateView> acceptance;

    std::vector<SupplierPerformanceView> getSupplierPerformanceReport() const override {
        return performance;
    }
    std::vector<SupplierRankingView> rankSuppliersByPurchasedValue() const override {
        return ranking;
    }
    std::vector<SupplierResourcePriceView> compareResourcePricesBySupplier(int resourceId) const override {
        std::vector<SupplierResourcePriceView> matches;
        for (const auto& price : prices)
            if (price.resourceId == resourceId) matches.push_back(price);
        return matches;
    }
    std::optional<SupplierResourcePriceView> findCheapestSupplierForResource(int resourceId) const override {
        const auto matches = compareResourcePricesBySupplier(resourceId);
        return matches.empty() ? std::nullopt : std::optional<SupplierResourcePriceView>(matches.front());
    }
    std::vector<SupplierAcceptanceRateView> getShipmentAcceptanceRates() const override {
        return acceptance;
    }
};

struct StockMaintenance final : IStockMaintenance {
    void setShelfLife(int, int) override {}
    void reevaluateBatchStatus(const DateInput&) override {}
};

struct Receiving final : IReceiving {
    OpenBatchesStatus status = OpenBatchesStatus::Opened;
    int openedShipment = 0;
    std::optional<ShipmentDraft> lastDraft;
    std::optional<ShipmentInspection> lastInspection;
    int createShipment(const ShipmentDraft& draft) override {
        lastDraft = draft;
        return 1;
    }
    bool acceptShipment(const ShipmentInspection& inspection) override {
        lastInspection = inspection;
        return true;
    }
    OpenBatchesResult openBatches(int shipmentId) override {
        openedShipment = shipmentId;
        return {status, status == OpenBatchesStatus::Opened ? std::vector<int>{91, 92}
                                                            : std::vector<int>{}};
    }
};

QPushButton* findButton(QWidget& page, const QString& text) {
    for (QPushButton* button : page.findChildren<QPushButton*>()) {
        if (button->text() == text) return button;
    }
    return nullptr;
}
}

class QtGuiInteractionTests final : public QObject {
    Q_OBJECT

private slots:
    void preparedPagesAreDestroyedWhenCompositionThrows() {
        QPointer<QWidget> page;
        try {
            std::vector<MainWindowPage> prepared;
            auto custom = std::make_unique<QWidget>();
            page = custom.get();
            prepared.push_back({QStringLiteral("Personalizada"), std::move(custom), {}});
            ResourcePorts catalog;
            ThrowingResourceQueries queries;
            prepared.push_back(makeResourcesPage(catalog, queries));
            QFAIL("Expected page construction to throw");
        } catch (const std::runtime_error&) {
        }
        QVERIFY(page.isNull());
    }

    void customPageIsAdoptedAndRefreshed() {
        QPointer<QWidget> page;
        int refreshCount = 0;
        {
            std::vector<MainWindowPage> prepared;
            auto custom = std::make_unique<QWidget>();
            page = custom.get();
            prepared.push_back({QStringLiteral("Personalizada"), std::move(custom),
                                [&refreshCount]() { ++refreshCount; }});
            MainWindow window(std::move(prepared));
            auto* navigation = window.findChild<QListWidget*>();
            QVERIFY(navigation != nullptr);
            const auto items = navigation->findItems(QStringLiteral("Personalizada"), Qt::MatchExactly);
            QCOMPARE(items.size(), 1);
            navigation->setCurrentItem(items.front());
            QCOMPARE(refreshCount, 1);
            QVERIFY(!page.isNull());
            QVERIFY(page->parent() != nullptr);
        }
        QVERIFY(page.isNull());
    }

    /** @brief Registers a resource through the main window and checks the displayed result. */
    void registerResourceThroughMainWindow() {
        BurgerStore burger;
        InMemoryInventoryRepository repository(burger);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        std::vector<MainWindowPage> pages;
        pages.push_back(makeResourcesPage(commands, queries));
        pages.push_back(makeInventoryPage(commands, queries, queries));
        pages.push_back(makeSupplierPage(commands, queries));
        pages.push_back(makeReceivingPage(commands, queries, queries, queries));
        pages.push_back(makeReportsPage(queries, queries));
        MainWindow window(std::move(pages));
        window.show();

        QListWidget* navigation = window.findChild<QListWidget*>();
        QVERIFY(navigation != nullptr);

        const QList<QListWidgetItem*> resourceItems =
            navigation->findItems(QStringLiteral("Recursos"), Qt::MatchExactly);
        QVERIFY(!resourceItems.isEmpty());

        const QRect itemRect = navigation->visualItemRect(resourceItems.front());
        QVERIFY(itemRect.isValid());
        QTest::mouseClick(navigation->viewport(), Qt::LeftButton, Qt::NoModifier,
                          itemRect.center());
        QTRY_COMPARE(navigation->currentItem(), resourceItems.front());

        QLineEdit* resourceName = nullptr;
        const QList<QLineEdit*> inputs = window.findChildren<QLineEdit*>();
        for (QLineEdit* input : inputs) {
            if (input->placeholderText() == QStringLiteral("Nome do recurso")) {
                resourceName = input;
                break;
            }
        }
        QVERIFY(resourceName != nullptr);

        QPushButton* registerButton = nullptr;
        const QList<QPushButton*> buttons = window.findChildren<QPushButton*>();
        for (QPushButton* button : buttons) {
            if (button->text() == QStringLiteral("Cadastrar")) {
                registerButton = button;
                break;
            }
        }
        QVERIFY(registerButton != nullptr);

        QTableView* resourcesTable = nullptr;
        const QList<QTableView*> tables = window.findChildren<QTableView*>();
        for (QTableView* table : tables) {
            const QAbstractItemModel* model = table->model();
            if (model != nullptr && model->columnCount() == 2 &&
                model->headerData(0, Qt::Horizontal).toString() == QStringLiteral("ID") &&
                model->headerData(1, Qt::Horizontal).toString() == QStringLiteral("Nome")) {
                resourcesTable = table;
                break;
            }
        }
        QVERIFY(resourcesTable != nullptr);

        resourceName->setFocus();
        QTest::keyClicks(resourceName, QStringLiteral("Blend"));
        QTest::mouseClick(registerButton, Qt::LeftButton);

        QTRY_COMPARE(resourcesTable->model()->rowCount(), 1);
        QCOMPARE(resourcesTable->model()->index(0, 1).data().toString(),
                 QStringLiteral("Blend"));
        QCOMPARE(resourceName->text(), QString());
    }

    void navigationFollowsPagesAfterReorderingAndRefreshesResources() {
        ResourcePorts resources;
        SupplierPorts suppliers;
        Receiving receiving;
        StockMaintenance stock;
        ShipmentQueries shipments;
        BatchQueries batches;
        SupplierReports reports;
        std::vector<MainWindowPage> prepared;
        prepared.push_back(makeResourcesPage(resources, resources));
        prepared.push_back(makeInventoryPage(stock, resources, batches));
        prepared.push_back(makeSupplierPage(suppliers, suppliers));
        prepared.push_back(makeReceivingPage(receiving, resources, suppliers, shipments));
        prepared.push_back(makeReportsPage(resources, reports));
        MainWindow window(std::move(prepared));

        auto* navigation = window.findChild<QListWidget*>();
        QVERIFY(navigation != nullptr);
        const auto resourceItems = navigation->findItems(QStringLiteral("Recursos"), Qt::MatchExactly);
        const auto supplierItems = navigation->findItems(QStringLiteral("Fornecedores"), Qt::MatchExactly);
        QCOMPARE(resourceItems.size(), 1);
        QCOMPARE(supplierItems.size(), 1);

        QStackedWidget* pages = nullptr;
        ResourcesPage* resourcePage = nullptr;
        for (QStackedWidget* candidate : window.findChildren<QStackedWidget*>()) {
            for (int i = 0; i < candidate->count(); ++i) {
                if (auto* page = dynamic_cast<ResourcesPage*>(candidate->widget(i))) {
                    pages = candidate;
                    resourcePage = page;
                }
            }
        }
        QVERIFY(pages != nullptr);
        QVERIFY(resourcePage != nullptr);
        auto* table = resourcePage->findChild<QTableView*>();
        QVERIFY(table != nullptr);

        auto* resourceItem = navigation->takeItem(navigation->row(resourceItems.front()));
        navigation->insertItem(navigation->count(), resourceItem);
        navigation->setCurrentItem(resourceItem);
        QCOMPARE(pages->currentWidget(), static_cast<QWidget*>(resourcePage));
        QCOMPARE(table->model()->rowCount(), 0);

        navigation->setCurrentItem(supplierItems.front());
        resources.createResource("Recurso externo");
        navigation->setCurrentItem(resourceItem);
        QCOMPARE(pages->currentWidget(), static_cast<QWidget*>(resourcePage));
        QCOMPARE(table->model()->rowCount(), 1);
        QCOMPARE(table->model()->index(0, 1).data().toString(), QStringLiteral("Recurso externo"));
    }

    void reportsRefreshAndFilterByResourceThroughNavigation() {
        ResourcePorts resources;
        SupplierPorts suppliers;
        Receiving receiving;
        StockMaintenance stock;
        ShipmentQueries shipments;
        BatchQueries batches;
        SupplierReports reports;
        std::vector<MainWindowPage> prepared;
        prepared.push_back(makeResourcesPage(resources, resources));
        prepared.push_back(makeInventoryPage(stock, resources, batches));
        prepared.push_back(makeSupplierPage(suppliers, suppliers));
        prepared.push_back(makeReceivingPage(receiving, resources, suppliers, shipments));
        prepared.push_back(makeReportsPage(resources, reports));
        MainWindow window(std::move(prepared));

        auto* navigation = window.findChild<QListWidget*>();
        QVERIFY(navigation != nullptr);
        const auto reportItems = navigation->findItems(QStringLiteral("Relatórios"), Qt::MatchExactly);
        const auto overviewItems = navigation->findItems(QStringLiteral("Visão geral"), Qt::MatchExactly);
        QCOMPARE(reportItems.size(), 1);
        QCOMPARE(overviewItems.size(), 1);

        ReportsPage* reportsPage = nullptr;
        QStackedWidget* pages = nullptr;
        for (QStackedWidget* candidate : window.findChildren<QStackedWidget*>()) {
            for (int i = 0; i < candidate->count(); ++i) {
                if (auto* page = dynamic_cast<ReportsPage*>(candidate->widget(i))) {
                    reportsPage = page;
                    pages = candidate;
                }
            }
        }
        QVERIFY(reportsPage != nullptr);
        QVERIFY(pages != nullptr);

        resources.resources = {{3, "Pão"}, {5, "Queijo"}};
        reports.performance = {{7, "Padaria", 4, 3, 10.0, 50.0, 0.75}};
        reports.ranking = {{1, 7, "Padaria", 50.0, 1.0}};
        reports.prices = {{7, "Padaria", 3, 10.0, 5.0},
                          {8, "Laticínio", 5, 4.0, 12.0}};
        reports.acceptance = {{7, "Padaria", 4, 3, 0.75}};

        auto* reportItem = navigation->takeItem(navigation->row(reportItems.front()));
        navigation->insertItem(1, reportItem);
        navigation->setCurrentItem(reportItem);
        QCOMPARE(pages->currentWidget(), static_cast<QWidget*>(reportsPage));

        auto* tabs = reportsPage->findChild<QTabWidget*>();
        QVERIFY(tabs != nullptr);
        QCOMPARE(tabs->count(), 4);
        auto* performance = qobject_cast<QTableView*>(tabs->widget(0));
        auto* ranking = qobject_cast<QTableView*>(tabs->widget(1));
        auto* prices = tabs->widget(2)->findChild<QTableView*>();
        auto* acceptance = qobject_cast<QTableView*>(tabs->widget(3));
        QVERIFY(performance != nullptr);
        QVERIFY(ranking != nullptr);
        QVERIFY(prices != nullptr);
        QVERIFY(acceptance != nullptr);
        QCOMPARE(performance->model()->index(0, 0).data().toString(), QStringLiteral("Padaria"));
        QCOMPARE(ranking->model()->index(0, 1).data().toString(), QStringLiteral("Padaria"));
        QCOMPARE(prices->model()->index(0, 0).data().toString(), QStringLiteral("Padaria"));
        QCOMPARE(acceptance->model()->index(0, 3).data().toString(), QStringLiteral("75.0%"));

        auto* resourceSelector = reportsPage->findChild<QComboBox*>();
        QVERIFY(resourceSelector != nullptr);
        QCOMPARE(resourceSelector->count(), 2);
        resourceSelector->setCurrentIndex(resourceSelector->findData(5));
        QCOMPARE(prices->model()->index(0, 0).data().toString(), QStringLiteral("Laticínio"));
        bool cheapestDisplayed = false;
        for (QLabel* label : reportsPage->findChildren<QLabel*>())
            cheapestDisplayed |= label->text().contains(QStringLiteral("Fornecedor mais barato: Laticínio"));
        QVERIFY(cheapestDisplayed);

        navigation->setCurrentItem(overviewItems.front());
        navigation->setCurrentItem(reportItem);
        QCOMPARE(resourceSelector->currentData().toInt(), 5);
        QCOMPARE(prices->model()->index(0, 0).data().toString(), QStringLiteral("Laticínio"));
    }

    void openBatchesReportsSpecificOutcome_data() {
        QTest::addColumn<int>("status");
        QTest::addColumn<QString>("title");
        QTest::newRow("opened") << static_cast<int>(OpenBatchesStatus::Opened) << QStringLiteral("Lotes abertos");
        QTest::newRow("already opened") << static_cast<int>(OpenBatchesStatus::AlreadyOpened) << QStringLiteral("Lotes já abertos");
        QTest::newRow("shipment missing") << static_cast<int>(OpenBatchesStatus::ShipmentNotFound) << QStringLiteral("Remessa não encontrada");
        QTest::newRow("shipment not accepted") << static_cast<int>(OpenBatchesStatus::ShipmentNotAccepted) << QStringLiteral("Remessa não aceita");
        QTest::newRow("empty shipment") << static_cast<int>(OpenBatchesStatus::EmptyShipment) << QStringLiteral("Remessa sem itens");
        QTest::newRow("shelf life missing") << static_cast<int>(OpenBatchesStatus::MissingShelfLife) << QStringLiteral("Validade não configurada");
        QTest::newRow("shelf life changed") << static_cast<int>(OpenBatchesStatus::ShelfLifeChanged) << QStringLiteral("Validade alterada");
    }

    void openBatchesReportsSpecificOutcome() {
        QFETCH(int, status);
        QFETCH(QString, title);
        ResourcePorts resources;
        SupplierPorts suppliers;
        ShipmentQueries shipments;
        shipments.shipments.push_back({42, 7, Date(1, 1, 2026), true, {{3, 2.0}}, {}});
        Receiving receiving;
        receiving.status = static_cast<OpenBatchesStatus>(status);
        ReceivingPage page(receiving, resources, suppliers, shipments);
        auto* button = findButton(page, QStringLiteral("Abrir lotes no estoque"));
        QVERIFY(button != nullptr);

        QString observedTitle;
        QString observedText;
        QTimer::singleShot(0, &page, [&]() {
            if (auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) {
                observedTitle = dialog->windowTitle();
                observedText = dialog->text();
                dialog->accept();
            }
        });
        button->click();
        QCoreApplication::processEvents();
        QCOMPARE(receiving.openedShipment, 42);
        QCOMPARE(observedTitle, title);
        if (receiving.status == OpenBatchesStatus::Opened)
            QVERIFY(observedText.contains(QStringLiteral("91, 92")));
    }

    void inspectionSubmitsMeasurementsByResource() {
        ResourcePorts resources;
        resources.resources = {{3, "Pão"}, {5, "Queijo"}};
        SupplierPorts suppliers;
        ShipmentQueries shipments;
        shipments.shipments.push_back({42, 7, Date(1, 1, 2026), false,
                                       {{3, 2.0}, {5, 4.0}}, {}});
        Receiving receiving;
        ReceivingPage page(receiving, resources, suppliers, shipments);

        QTableWidget* measuredItems = nullptr;
        for (QTableWidget* table : page.findChildren<QTableWidget*>()) {
            if (table->columnCount() == 4) measuredItems = table;
        }
        QVERIFY(measuredItems != nullptr);
        QCOMPARE(measuredItems->rowCount(), 2);
        auto* measured = qobject_cast<QDoubleSpinBox*>(measuredItems->cellWidget(1, 3));
        QVERIFY(measured != nullptr);
        measured->setValue(3.5);
        auto* button = findButton(page, QStringLiteral("Conferir e aceitar remessa"));
        QVERIFY(button != nullptr);
        QTimer::singleShot(0, &page, []() {
            if (auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                dialog->accept();
        });
        button->click();
        QCoreApplication::processEvents();
        QVERIFY(receiving.lastInspection.has_value());
        QCOMPARE(receiving.lastInspection->shipmentId, 42);
        QCOMPARE(receiving.lastInspection->measurements.size(), std::size_t(2));
        QCOMPARE(receiving.lastInspection->measurements.at(3), 2.0);
        QCOMPARE(receiving.lastInspection->measurements.at(5), 3.5);
    }

    void shipmentSubmitsDateAndDeclaredItems() {
        ResourcePorts resources;
        resources.resources = {{3, "Pão"}};
        SupplierPorts suppliers;
        suppliers.suppliers = {{7, "Padaria", "123", "", "", true}};
        ShipmentQueries shipments;
        Receiving receiving;
        ReceivingPage page(receiving, resources, suppliers, shipments);

        auto* date = page.findChild<QDateEdit*>();
        QVERIFY(date != nullptr);
        date->setDate(QDate(2026, 12, 11));
        QTableWidget* declaredItems = nullptr;
        for (QTableWidget* table : page.findChildren<QTableWidget*>()) {
            if (table->columnCount() == 3) declaredItems = table;
        }
        QVERIFY(declaredItems != nullptr);
        auto* quantity = qobject_cast<QDoubleSpinBox*>(declaredItems->cellWidget(0, 1));
        auto* price = qobject_cast<QDoubleSpinBox*>(declaredItems->cellWidget(0, 2));
        QVERIFY(quantity != nullptr);
        QVERIFY(price != nullptr);
        quantity->setValue(2.5);
        price->setValue(7.25);
        auto* button = findButton(page, QStringLiteral("Registrar remessa"));
        QVERIFY(button != nullptr);
        QTimer::singleShot(0, &page, []() {
            if (auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                dialog->accept();
        });
        button->click();
        QCoreApplication::processEvents();
        QVERIFY(receiving.lastDraft.has_value());
        QCOMPARE(receiving.lastDraft->supplierId, 7);
        QCOMPARE(receiving.lastDraft->receiptDate.day, 11);
        QCOMPARE(receiving.lastDraft->receiptDate.month, 12);
        QCOMPARE(receiving.lastDraft->receiptDate.year, 2026);
        QCOMPARE(receiving.lastDraft->resources.at(3), 2.5);
        QCOMPARE(receiving.lastDraft->unitPurchasePrices.at(3), 7.25);
    }
};

QTEST_MAIN(QtGuiInteractionTests)
#include "qt_gui_tests.moc"
