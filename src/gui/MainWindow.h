#pragma once
#include <QMainWindow>
#include "logic/ExpenseManager.h"

class QTabWidget;
class QCloseEvent;
class DashboardTab;
class ExpensesTab;
class PendingTab;
class ReportsTab;
class CategoriesTab;
class HistoryTab;
class UsersTab;

// Main window: one tab per feature. Every tab tells the window when data changed.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refreshForLogin();          // call after a successful login
    int tabCount() const;
    void showTab(int index);

signals:
    void loggedOut();

protected:
    void closeEvent(QCloseEvent* e) override;

private slots:
    void refreshAll();
    void onLogout();

private:
    ExpenseManager& mgr_;
    QTabWidget* tabs_;
    DashboardTab* dashboard_;
    ExpensesTab* expenses_;
    PendingTab* pending_;
    ReportsTab* reports_;
    CategoriesTab* categories_;
    HistoryTab* history_;
    UsersTab* users_;                // shown only for the admin
};
