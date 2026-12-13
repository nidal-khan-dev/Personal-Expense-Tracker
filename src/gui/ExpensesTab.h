#pragma once
#include <QWidget>
#include "logic/ExpenseManager.h"

class QLineEdit;
class QComboBox;
class QCheckBox;
class QDateEdit;
class QTableWidget;
class QLabel;

// Expense list with search / filter / sort and Add, Edit, Delete, Undo buttons.
class ExpensesTab : public QWidget {
    Q_OBJECT
public:
    explicit ExpensesTab(ExpenseManager& mgr, QWidget* parent = nullptr);
    void refresh();

signals:
    void changed();

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onUndo();
    void refreshTable();

private:
    void reloadCategoryFilter();
    int selectedId() const;

    ExpenseManager& mgr_;
    QLineEdit* search_;
    QComboBox *catFilter_, *sort_;
    QCheckBox* useDates_;
    QDateEdit *from_, *to_;
    QTableWidget* table_;
    QLabel* totalLbl_;
};
