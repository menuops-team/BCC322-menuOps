/**
 * @file ReportsPage.h
 * @brief Implements the Qt presentation component for Reports.
 */

#ifndef MENUOPS_REPORTS_PAGE_H
#define MENUOPS_REPORTS_PAGE_H

#include <QWidget>

class IResourceQueries;
class ISupplierReports;
class QComboBox;
class QLabel;
class QStandardItemModel;

class ReportsPage final : public QWidget {
public:
    ReportsPage(IResourceQueries& resourceQueries, ISupplierReports& reports,
                QWidget* parent = nullptr);
    void refresh();

private:
    IResourceQueries& resourceQueries_;
    ISupplierReports& reports_;
    QComboBox* resourceSelector_;
    QLabel* cheapestSupplier_;
    QStandardItemModel* performanceModel_;
    QStandardItemModel* rankingModel_;
    QStandardItemModel* pricesModel_;
    QStandardItemModel* acceptanceModel_;

    void refreshResources();
    void refreshResourcePrices();
};

#endif
