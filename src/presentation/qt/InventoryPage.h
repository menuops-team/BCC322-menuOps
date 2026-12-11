/**
 * @file InventoryPage.h
 * @brief Implements the Qt presentation component for Inventory.
 */

#ifndef MENUOPS_INVENTORY_PAGE_H
#define MENUOPS_INVENTORY_PAGE_H

#include <QWidget>

class IStockMaintenance;
class IResourceQueries;
class IBatchQueries;
class QComboBox;
class QStandardItemModel;
class QSpinBox;

class InventoryPage final : public QWidget {
public:
    InventoryPage(IStockMaintenance& commands, IResourceQueries& resourceQueries,
                  IBatchQueries& batchQueries,
                  QWidget* parent = nullptr);

public:
    void refresh();

private:
    IStockMaintenance& commands_;
    IResourceQueries& resourceQueries_;
    IBatchQueries& batchQueries_;
    QComboBox* resourceSelector_;
    QSpinBox* shelfLifeDays_;
    QStandardItemModel* model_;
    bool priorityOnly_ = false;

    void refreshResources();
    void refreshBatches();
};

#endif


