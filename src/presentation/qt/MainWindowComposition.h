/**
 * @file MainWindowComposition.h
 * @brief Declares factories for the desktop pages.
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

/** Page factories borrow their application roles; those roles must outlive the pages.
 * The returned page owns its widget until MainWindow adopts it.
 */
MainWindowPage makeResourcesPage(IResourceCatalog& catalog, IResourceQueries& queries);
MainWindowPage makeInventoryPage(IStockMaintenance& stock, IResourceQueries& resources,
                                 IBatchQueries& batches);
MainWindowPage makeSupplierPage(ISupplierRegistry& suppliers, ISupplierQueries& queries);
MainWindowPage makeReceivingPage(IReceiving& receiving, IResourceQueries& resources,
                                 ISupplierQueries& suppliers, IShipmentQueries& shipments);
MainWindowPage makeReportsPage(IResourceQueries& resources, ISupplierReports& reports);

#endif
