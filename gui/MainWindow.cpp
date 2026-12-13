#include "MainWindow.h"
#include "CategoriesTab.h"
#include "DashboardTab.h"
#include "ExpensesTab.h"
#include "GuiHelpers.h"
#include "HistoryTab.h"
#include "PendingTab.h"
#include "ReportsTab.h"
#include "UsersTab.h"
#include <QApplication>
#include <QCloseEvent>
#include <QPushButton>
#include <QTabWidget>

MainWindow::MainWindow(ExpenseManager& mgr, QWidget* parent) : QMainWindow(parent), mgr_(mgr) {
    resize(980, 640);
    dashboard_ = new DashboardTab(mgr_);
    expenses_ = new ExpensesTab(mgr_);
    pending_ = new PendingTab(mgr_);
    reports_ = new ReportsTab(mgr_);
    categories_ = new CategoriesTab(mgr_);
    history_ = new HistoryTab(mgr_);
    users_ = new UsersTab(mgr_);

    tabs_ = new QTabWidget;
    tabs_->addTab(dashboard_, "Dashboard");
    tabs_->addTab(expenses_, "Expenses");
    tabs_->addTab(pending_, "Pending");
    tabs_->addTab(reports_, "Reports");
    tabs_->addTab(categories_, "Categories");
    tabs_->addTab(history_, "History");
    tabs_->addTab(users_, "Users");

    QPushButton* logoutBtn = ui::makeButton("Logout", true);
    tabs_->setCornerWidget(logoutBtn, Qt::TopRightCorner);
    setCentralWidget(tabs_);

    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogout);
    connect(dashboard_, &DashboardTab::changed, this, &MainWindow::refreshAll);
    connect(expenses_, &ExpensesTab::changed, this, &MainWindow::refreshAll);
    connect(pending_, &PendingTab::changed, this, &MainWindow::refreshAll);
    connect(categories_, &CategoriesTab::changed, this, &MainWindow::refreshAll);
    connect(users_, &UsersTab::changed, this, &MainWindow::refreshAll);
}

void MainWindow::refreshForLogin() {
    setWindowTitle("Personal Expense Tracker - " + ui::q(mgr_.currentUser()));
    int idx = tabs_->indexOf(users_);                     // the Users tab is for admins only
    if (mgr_.isAdmin() && idx < 0) tabs_->addTab(users_, "Users");
    if (!mgr_.isAdmin() && idx >= 0) tabs_->removeTab(idx);
    reports_->showCurrentMonth();
    tabs_->setCurrentIndex(0);
    refreshAll();
}

void MainWindow::refreshAll() {
    dashboard_->refresh();
    expenses_->refresh();
    pending_->refresh();
    reports_->refresh();
    categories_->refresh();
    history_->refresh();
    if (mgr_.isAdmin()) users_->refresh();
}

int MainWindow::tabCount() const { return tabs_->count(); }
void MainWindow::showTab(int index) { tabs_->setCurrentIndex(index); }

void MainWindow::onLogout() {
    mgr_.logout();
    emit loggedOut();
}

void MainWindow::closeEvent(QCloseEvent* e) {
    if (mgr_.loggedIn()) mgr_.logout();
    e->accept();
    QApplication::quit();
}
