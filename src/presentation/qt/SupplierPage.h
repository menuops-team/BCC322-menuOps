/**
 * @file SupplierPage.h
 * @brief Implements the Qt presentation component for Supplier.
 */

#ifndef MENUOPS_SUPPLIER_PAGE_H
#define MENUOPS_SUPPLIER_PAGE_H

#include <QWidget>

class IResourceBatchService;
class IResourceBatchQueries;
class QStandardItemModel;

class SupplierPage final : public QWidget {
public:
    SupplierPage(IResourceBatchService& commands, IResourceBatchQueries& queries,
                 QWidget* parent = nullptr);

public:
    void refresh();

private:
    IResourceBatchService& commands_;
    IResourceBatchQueries& queries_;
    QStandardItemModel* model_;

    void refreshSuppliers();
};

#endif


