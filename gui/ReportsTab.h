#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QDateEdit;
class QTreeWidget;

// Monthly report: totals per category, rolled up through the category tree.
class ReportsTab : public QWidget {
    Q_OBJECT
public:
    explicit ReportsTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();
    void showCurrentMonth();

private:
    ExpenseManager& mgr_;
    QDateEdit* month_;
    QTreeWidget* tree_;
};
