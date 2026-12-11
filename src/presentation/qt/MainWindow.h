/**
 * @file MainWindow.h
 * @brief Declares the Qt desktop window.
 */

#ifndef MENUOPS_MAINWINDOW_H
#define MENUOPS_MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <functional>
#include <vector>

class QListWidget;
class QStackedWidget;

/** @brief A page prepared by the desktop composition root. */
struct MainWindowPage {
    QString title; ///< Navigation label for the page.
    QWidget* widget; ///< Page widget; ownership transfers to MainWindow.
    std::function<void()> refresh; ///< Optional action run when the page is selected.
};

/** Qt desktop adapter that presents prepared pages without knowing application ports. */
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(std::vector<MainWindowPage> pages, QWidget* parent = nullptr);

private:
    QListWidget* navigation_;
    QStackedWidget* pages_;

    void addPage(const QString& title, QWidget* page, std::function<void()> refresh = {});
    QWidget* createPlaceholderPage(const QString& title, const QString& description);
};

#endif
