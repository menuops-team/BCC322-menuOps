/**
 * @file MainWindow.h
 * @brief Declares the Qt desktop window.
 */

#ifndef MENUOPS_MAINWINDOW_H
#define MENUOPS_MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <functional>

class IResourceCatalog;
class ISupplierRegistry;
class IReceiving;
class IStockMaintenance;
class IResourceQueries;
class ISupplierQueries;
class IShipmentQueries;
class IBatchQueries;
class ISupplierReports;
class QListWidget;
class QStackedWidget;

/** Qt desktop adapter. Each page receives only the application ports it needs. */
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(IResourceCatalog& catalog, ISupplierRegistry& suppliers,
               IReceiving& receiving, IStockMaintenance& stock,
               IResourceQueries& resourceQueries, ISupplierQueries& supplierQueries,
               IShipmentQueries& shipmentQueries, IBatchQueries& batchQueries,
               ISupplierReports& reports,
               QWidget* parent = nullptr);

private:
    QListWidget* navigation_;
    QStackedWidget* pages_;

    void addPage(const QString& title, QWidget* page, std::function<void()> refresh = {});
    QWidget* createPlaceholderPage(const QString& title, const QString& description);
};

#endif
