#include "ResourceBatchService.h"
#include "ResourceBatchQueryService.h"
#include "SqliteInventoryRepository.h"
#include "MainWindow.h"
#include "MainWindowComposition.h"

#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>
#include <exception>
#include <stdexcept>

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
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        MainWindow window(createMainWindowPages(
            {commands, commands, commands, commands, queries, queries, queries, queries, queries}));
        window.show();

        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, QStringLiteral("Não foi possível abrir o MenuOps"),
                              QString::fromUtf8(error.what()));
        return 1;
    }
}

