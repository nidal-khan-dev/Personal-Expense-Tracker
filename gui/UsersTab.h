#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QTableWidget;

// Admin only: list of users and delete button.
class UsersTab : public QWidget {
    Q_OBJECT
public:
    explicit UsersTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

signals:
    void changed();

private slots:
    void onDelete();

private:
    ExpenseManager& mgr_;
    QTableWidget* table_;
};
