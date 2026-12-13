#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QTreeWidget;
class QComboBox;
class QLineEdit;

// Shows the category tree and lets the user add new (sub-)categories.
class CategoriesTab : public QWidget {
    Q_OBJECT
public:
    explicit CategoriesTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

signals:
    void changed();

private slots:
    void onAdd();

private:
    ExpenseManager& mgr_;
    QTreeWidget* tree_;
    QComboBox* parent_;
    QLineEdit* name_;
};

