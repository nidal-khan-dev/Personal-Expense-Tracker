#pragma once
#include <QDialog>
#include <string>
#include "logic/Models.h"
#include "logic/CategoryTree.h"

class QDoubleSpinBox;
class QComboBox;
class QDateEdit;
class QLineEdit;

// Add / edit form. withDate = false is used for pending expenses (date = day they are paid).
class ExpenseDialog : public QDialog {
    Q_OBJECT
public:
    ExpenseDialog(const CategoryTree& tree, bool withDate, QWidget* parent = nullptr);
    void setExpense(const Expense& e);
    double amount() const;
    std::string category() const;
    std::string date() const;
    std::string note() const;

private:
    QDoubleSpinBox* amount_;
    QComboBox* category_;
    QDateEdit* date_;
    QLineEdit* note_;
};
