#include "BurgerStore.h"
#include "ResourceBatchService.h"
#include "ResourceBatchQueryService.h"
#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MenuOps"));

    // Composition root: the desktop app selects concrete framework services.
    BurgerStore store;
    ResourceBatchService commands(store);
    ResourceBatchQueryService queries(store);
    MainWindow window(commands, queries);
    window.show();

    return app.exec();
}

