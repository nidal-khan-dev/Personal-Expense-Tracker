#include "DashboardTab.h"
#include "GuiHelpers.h"
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>

DashboardTab::DashboardTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    welcome_ = ui::titleLabel("");
    spentLbl_ = new QLabel;
    budgetLbl_ = new QLabel;
    warnLbl_ = ui::warnLabel();
    bar_ = new QProgressBar;
    bar_->setRange(0, 100);
    QPushButton* budgetBtn = ui::makeButton("Set monthly budget");
    connect(budgetBtn, &QPushButton::clicked, this, &DashboardTab::onSetBudget);

    topList_ = new QListWidget;
    recentList_ = new QListWidget;

    QHBoxLayout* head = new QHBoxLayout;
    head->addWidget(welcome_, 1);
    head->addWidget(budgetBtn);

    QVBoxLayout* left = new QVBoxLayout;
    left->addWidget(ui::sectionLabel("Top categories this month"));
    left->addWidget(topList_);
    QVBoxLayout* right = new QVBoxLayout;
    right->addWidget(ui::sectionLabel("Recent expenses"));
    right->addWidget(recentList_);
    QHBoxLayout* lists = new QHBoxLayout;
    lists->addLayout(left);
    lists->addLayout(right);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addLayout(head);
    lay->addWidget(spentLbl_);
    lay->addWidget(budgetLbl_);
    lay->addWidget(bar_);
    lay->addWidget(warnLbl_);
    lay->addLayout(lists, 1);
}

void DashboardTab::refresh() {
    std::string month = util::monthOf(util::todayDate());
    double spent = mgr_.monthTotal(month);
    double budget = mgr_.budget();

    welcome_->setText("Welcome, " + ui::q(mgr_.currentUser()) + (mgr_.isAdmin() ? "  (Admin)" : ""));
    spentLbl_->setText("Spent this month: " + ui::money(spent));
    warnLbl_->clear();
    ui::setBarColor(bar_, QColor(39, 174, 96));
    if (budget > 0) {
        budgetLbl_->setText("Monthly budget: " + ui::money(budget) + "     Remaining: " + ui::money(budget - spent));
        int pct = (int)std::min(100.0, spent / budget * 100.0);
        bar_->setValue(pct);
        bar_->setVisible(true);
        if (spent > budget) {
            warnLbl_->setText("Over budget by " + ui::money(spent - budget));
            ui::setBarColor(bar_, QColor(235, 87, 87));
        } else if (spent >= budget * 0.8) {
            warnLbl_->setText("You have used " + QString::number(pct) + "% of your budget");
            ui::setBarColor(bar_, QColor(242, 153, 74));
        }
    } else {
        budgetLbl_->setText("No monthly budget set");
        bar_->setVisible(false);
    }

    topList_->clear();
    DynamicArray<ReportRow> top = mgr_.topCategories(month, 5);
    for (int i = 0; i < top.size(); ++i)
        topList_->addItem(ui::q(top[i].name) + "  -  " + ui::money(top[i].amount));
    if (top.empty()) topList_->addItem("No expenses this month");

    recentList_->clear();
    DynamicArray<Expense> recent = mgr_.search("", "", "", "", 0);
    for (int i = 0; i < recent.size() && i < 6; ++i)
        recentList_->addItem(ui::q(recent[i].date) + "   " + ui::q(recent[i].category) + "   " +
                             ui::money(recent[i].amount));
    if (recent.empty()) recentList_->addItem("Nothing yet - add your first expense");
}

void DashboardTab::onSetBudget() {
    bool ok = false;
    double v = QInputDialog::getDouble(this, "Monthly budget", "Amount (0 = no budget):",
                                       mgr_.budget(), 0, 1e9, 2, &ok);
    if (!ok) return;
    mgr_.setBudget(v);
    emit changed();
}
