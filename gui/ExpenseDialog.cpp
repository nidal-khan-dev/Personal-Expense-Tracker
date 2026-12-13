#include "ExpenseDialog.h"
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QLineEdit>
#include <QFormLayout>
#include <QVBoxLayout>

ExpenseDialog::ExpenseDialog(const CategoryTree& tree, bool withDate, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Expense");
    setMinimumWidth(360);

    amount_ = new QDoubleSpinBox;
    amount_->setRange(0.01, 100000000.0);
    amount_->setDecimals(2);

    category_ = new QComboBox;
    DynamicArray<ReportRow> rows;
    tree.flatten(rows);
    for (int i = 1; i < rows.size(); ++i) {                  // skip the root "All"
        QString name = QString::fromStdString(rows[i].name);
        category_->addItem(QString((rows[i].depth - 1) * 3, ' ') + name, name);
    }

    date_ = new QDateEdit(QDate::currentDate());
    date_->setCalendarPopup(true);
    date_->setDisplayFormat("yyyy-MM-dd");

    note_ = new QLineEdit;
    note_->setMaxLength(100);
    note_->setPlaceholderText("Optional note");

    auto* form = new QFormLayout;
    form->addRow("Amount", amount_);
    form->addRow("Category", category_);
    if (withDate) form->addRow("Date", date_);
    form->addRow("Note", note_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* lay = new QVBoxLayout(this);
    lay->addLayout(form);
    lay->addWidget(buttons);
}

void ExpenseDialog::setExpense(const Expense& e) {
    amount_->setValue(e.amount);
    int idx = category_->findData(QString::fromStdString(e.category));
    if (idx >= 0) category_->setCurrentIndex(idx);
    if (!e.date.empty()) date_->setDate(QDate::fromString(QString::fromStdString(e.date), "yyyy-MM-dd"));
    note_->setText(QString::fromStdString(e.note));
}

double ExpenseDialog::amount() const { return amount_->value(); }
std::string ExpenseDialog::category() const { return category_->currentData().toString().toStdString(); }
std::string ExpenseDialog::date() const { return date_->date().toString("yyyy-MM-dd").toStdString(); }
std::string ExpenseDialog::note() const { return note_->text().toStdString(); }
