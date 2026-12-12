/**
 * @file SupplierPage.h
 * @brief Implements the Qt presentation component for Supplier.
 */

#ifndef MENUOPS_SUPPLIER_PAGE_H
#define MENUOPS_SUPPLIER_PAGE_H

#include <QWidget>

class ISupplierRegistry;
class ISupplierQueries;
class QStandardItemModel;

class SupplierPage final : public QWidget {
public:
    SupplierPage(ISupplierRegistry& commands, ISupplierQueries& queries,
                 QWidget* parent = nullptr);

public:
    void refresh();

private:
    ISupplierRegistry& commands_;
    ISupplierQueries& queries_;
    QStandardItemModel* model_;

    void refreshSuppliers();
};

#endif


