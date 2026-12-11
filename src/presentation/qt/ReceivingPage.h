/**
 * @file ReceivingPage.h
 * @brief Implements the Qt presentation component for Receiving.
 */

#ifndef MENUOPS_RECEIVING_PAGE_H
#define MENUOPS_RECEIVING_PAGE_H

#include <QWidget>

class IReceiving;
class IResourceQueries;
class ISupplierQueries;
class IShipmentQueries;
class QComboBox;
class QDateEdit;
class QStandardItemModel;
class QTableWidget;

class ReceivingPage final : public QWidget {
public:
    ReceivingPage(IReceiving& commands, IResourceQueries& resourceQueries,
                  ISupplierQueries& supplierQueries, IShipmentQueries& shipmentQueries,
                  QWidget* parent = nullptr);

public:
    void refresh();

private:
    IReceiving& commands_;
    IResourceQueries& resourceQueries_;
    ISupplierQueries& supplierQueries_;
    IShipmentQueries& shipmentQueries_;
    QComboBox* supplierSelector_;
    QDateEdit* receiptDate_;
    QTableWidget* declaredItems_;
    QComboBox* inspectionSelector_;
    QTableWidget* measuredItems_;
    QComboBox* acceptedShipmentSelector_;
    QStandardItemModel* shipmentsModel_;

    void addDeclaredItemRow();
    void refreshData(int selectShipmentId = 0);
    void refreshInspectionItems();
    void createShipment();
    void acceptShipment();
    void openBatches();
};

#endif


