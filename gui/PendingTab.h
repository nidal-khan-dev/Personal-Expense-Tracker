#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QTableWidget;

// Queue of planned expenses (first in, first out) with "Pay next".
class PendingTab : public QWidget {
    Q_OBJECT
public:
    explicit PendingTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

signals:
    void changed();

private slots:
    void onAdd();
    void onPayNext();

private:
    ExpenseManager& mgr_;
    QTableWidget* table_;
};
