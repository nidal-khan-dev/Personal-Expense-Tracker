#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QTableWidget;

// Action history (from the doubly linked list, newest first).
class HistoryTab : public QWidget {
    Q_OBJECT
public:
    explicit HistoryTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

private:
    ExpenseManager& mgr_;
    QTableWidget* table_;
};
