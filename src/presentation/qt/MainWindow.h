/**
 * @file MainWindow.h
 * @brief Declares the Qt desktop window.
 */

#ifndef MENUOPS_MAINWINDOW_H
#define MENUOPS_MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <functional>
#include <memory>
#include <vector>

class QListWidget;
class QStackedWidget;

/** @brief A page prepared by the desktop composition root. */
struct MainWindowPage {
    QString title; ///< Navigation label for the page.
    std::unique_ptr<QWidget> widget; ///< Owned until adopted by MainWindow.
    std::function<void()> refresh; ///< Optional action run when the page is selected.
};

/** Qt desktop adapter that presents prepared pages without knowing application ports. */
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    /** Adopts the page widgets; refresh callbacks must remain valid for the window lifetime. */
    explicit MainWindow(std::vector<MainWindowPage> pages, QWidget* parent = nullptr);

private:
    QListWidget* navigation_;
    QStackedWidget* pages_;

    void addPage(const QString& title, std::unique_ptr<QWidget> page,
                 std::function<void()> refresh = {});
    std::unique_ptr<QWidget> createPlaceholderPage(const QString& title, const QString& description);
};

#endif
