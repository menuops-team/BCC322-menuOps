/**
 * @file InventoryPage.h
 * @brief Implements the Qt presentation component for Inventory.
 */

#ifndef MENUOPS_INVENTORY_PAGE_H
#define MENUOPS_INVENTORY_PAGE_H

#include <QWidget>

class IResourceBatchService;
class IResourceBatchQueries;
class QComboBox;
class QStandardItemModel;
class QSpinBox;

class InventoryPage final : public QWidget {
public:
    InventoryPage(IResourceBatchService& commands, IResourceBatchQueries& queries,
                  QWidget* parent = nullptr);

public:
    void refresh();

private:
    IResourceBatchService& commands_;
    IResourceBatchQueries& queries_;
    QComboBox* resourceSelector_;
    QSpinBox* shelfLifeDays_;
    QStandardItemModel* model_;
    bool priorityOnly_ = false;

    void refreshResources();
    void refreshBatches();
};

#endif


