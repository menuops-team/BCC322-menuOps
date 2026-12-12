#include "ReceivingService.h"
#include "ResourceCatalogService.h"
#include "StockMaintenanceService.h"
#include "SupplierRegistryService.h"
#include "ResourceBatchQueryService.h"
#include "SqliteInventoryRepository.h"
#include "MainWindow.h"
#include "MainWindowComposition.h"
#include "BatchOrderingPolicy.h"

#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>
#include <exception>
#include <stdexcept>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MenuOps"));

    try {
        const QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
        if (dataPath.isEmpty() || !QDir().mkpath(dataPath)) {
            throw std::runtime_error("Não foi possível criar a pasta de dados do MenuOps.");
        }

        const QString databasePath = QDir(dataPath).filePath(QStringLiteral("menuops.sqlite3"));
        SqliteInventoryRepository repository(databasePath.toStdString());
        ResourceCatalogService catalog(repository);
        SupplierRegistryService suppliers(repository);
        ReceivingService receiving(repository);
        StockMaintenanceService stock(repository);
        FefoBatchOrderingPolicy orderingPolicy;
        ResourceBatchQueryService queries(repository, orderingPolicy);
        std::vector<MainWindowPage> pages;
        pages.push_back(makeResourcesPage(catalog, queries));
        pages.push_back(makeInventoryPage(stock, queries, queries));
        pages.push_back(makeSupplierPage(suppliers, queries));
        pages.push_back(makeReceivingPage(receiving, queries, queries, queries));
        pages.push_back(makeReportsPage(queries, queries));
        MainWindow window(std::move(pages));
        window.show();

        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, QStringLiteral("Não foi possível abrir o MenuOps"),
                              QString::fromUtf8(error.what()));
        return 1;
    }
}

