/**
 * @file MainWindow.h
 * @brief Implements the Qt presentation component for MainWindow.
 */

#ifndef MENUOPS_MAINWINDOW_H
#define MENUOPS_MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class IResourceBatchService;
class IResourceBatchQueries;
class QListWidget;
class QStackedWidget;
class QStandardItemModel;

/** @brief Adaptador Qt da interface desktop, ligado às portas da aplicação. */
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(IResourceBatchService& commands, IResourceBatchQueries& queries,
               QWidget* parent = nullptr);

private:
    IResourceBatchService& commands_;
    IResourceBatchQueries& queries_;
    QListWidget* navigation_;
    QStackedWidget* pages_;
    QStandardItemModel* resourcesModel_;

    void addPlaceholderPage(const QString& title, const QString& description);
    void addResourcesPage();
    void refreshResources();
};

#endif
