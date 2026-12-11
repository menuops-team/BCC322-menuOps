/**
 * @file qt_gui_tests.cpp
 * @brief GUI interaction tests for the main application window.
 */

#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"
#include "MainWindow.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"

#include <QAbstractItemModel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QTableView>
#include <QtTest>

class QtGuiInteractionTests final : public QObject {
    Q_OBJECT

private slots:
    /** @brief Registers a resource through the main window and checks the displayed result. */
    void registerResourceThroughMainWindow() {
        BurgerStore burger;
        InMemoryInventoryRepository repository(burger);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        MainWindow window(commands, queries);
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
        QTRY_COMPARE(navigation->currentRow(), 1);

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
};

QTEST_MAIN(QtGuiInteractionTests)
#include "qt_gui_tests.moc"
