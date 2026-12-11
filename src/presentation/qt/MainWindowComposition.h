/**
 * @file MainWindowComposition.h
 * @brief Declares the desktop page composition root.
 */

#ifndef MENUOPS_MAINWINDOWCOMPOSITION_H
#define MENUOPS_MAINWINDOWCOMPOSITION_H

#include "MainWindow.h"

class IResourceCatalog;
class ISupplierRegistry;
class IReceiving;
class IStockMaintenance;
class IResourceQueries;
class ISupplierQueries;
class IShipmentQueries;
class IBatchQueries;
class ISupplierReports;

/** @brief Application interfaces needed to construct the desktop pages. */
struct MainWindowPorts {
    IResourceCatalog& catalog;
    ISupplierRegistry& suppliers;
    IReceiving& receiving;
    IStockMaintenance& stock;
    IResourceQueries& resourceQueries;
    ISupplierQueries& supplierQueries;
    IShipmentQueries& shipmentQueries;
    IBatchQueries& batchQueries;
    ISupplierReports& reports;
};

/**
 * @brief Constructs the desktop pages from their application ports.
 * @param ports References to the application interfaces used by the pages.
 * @return Prepared page widgets and their navigation refresh actions.
 */
std::vector<MainWindowPage> createMainWindowPages(const MainWindowPorts& ports);

#endif
