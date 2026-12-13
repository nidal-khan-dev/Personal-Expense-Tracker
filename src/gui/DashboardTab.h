#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QLabel;
class QProgressBar;
class QListWidget;

// Overview: spending this month, budget bar, top categories, recent expenses.
class DashboardTab : public QWidget {
    Q_OBJECT
public:
    explicit DashboardTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

signals:
    void changed();

private slots:
    void onSetBudget();

private:
    ExpenseManager& mgr_;
    QLabel *welcome_, *spentLbl_, *budgetLbl_, *warnLbl_;
    QProgressBar* bar_;
    QListWidget *topList_, *recentList_;
};
