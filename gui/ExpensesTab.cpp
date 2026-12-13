#include "ExpensesTab.h"
#include "ExpenseDialog.h"
#include "GuiHelpers.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

ExpensesTab::ExpensesTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    search_ = new QLineEdit;
    search_->setPlaceholderText("Search note or category...");
    catFilter_ = new QComboBox;
    sort_ = new QComboBox;
    sort_->addItems({"Date: newest first", "Date: oldest first", "Amount: high to low",
                     "Amount: low to high", "Category A-Z"});
    useDates_ = new QCheckBox("Date range");
    from_ = new QDateEdit(QDate::currentDate().addMonths(-1));
    to_ = new QDateEdit(QDate::currentDate());
    for (QDateEdit* d : {from_, to_}) {
        d->setCalendarPopup(true);
        d->setDisplayFormat("yyyy-MM-dd");
    }

    QHBoxLayout* filters = new QHBoxLayout;
    filters->addWidget(search_, 2);
    filters->addWidget(catFilter_, 1);
    filters->addWidget(sort_, 1);
    QHBoxLayout* dates = new QHBoxLayout;
    dates->addWidget(useDates_);
    dates->addWidget(from_);
    dates->addWidget(new QLabel("to"));
    dates->addWidget(to_);
    dates->addStretch();

    table_ = ui::makeTable({"ID", "Date", "Category", "Amount", "Note", "Owner"});
    table_->setColumnWidth(0, 50);
    table_->setColumnWidth(1, 100);
    table_->setColumnWidth(2, 150);
    table_->setColumnWidth(3, 100);
    table_->setColumnWidth(4, 260);

    totalLbl_ = new QLabel;
    QPushButton* addBtn = ui::makeButton("Add");
    QPushButton* editBtn = ui::makeButton("Edit");
    QPushButton* delBtn = ui::makeButton("Delete", true);
    QPushButton* undoBtn = ui::makeButton("Undo");
    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(addBtn);
    buttons->addWidget(editBtn);
    buttons->addWidget(delBtn);
    buttons->addWidget(undoBtn);
    buttons->addStretch();
    buttons->addWidget(totalLbl_);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addLayout(filters);
    lay->addLayout(dates);
    lay->addWidget(table_, 1);
    lay->addLayout(buttons);

    connect(addBtn, &QPushButton::clicked, this, &ExpensesTab::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &ExpensesTab::onEdit);
    connect(delBtn, &QPushButton::clicked, this, &ExpensesTab::onDelete);
    connect(undoBtn, &QPushButton::clicked, this, &ExpensesTab::onUndo);
    connect(table_, &QTableWidget::cellDoubleClicked, this, [this]() { onEdit(); });
    connect(search_, &QLineEdit::textChanged, this, &ExpensesTab::refreshTable);
    connect(catFilter_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ExpensesTab::refreshTable);
    connect(sort_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ExpensesTab::refreshTable);
    connect(useDates_, &QCheckBox::toggled, this, &ExpensesTab::refreshTable);
    connect(from_, &QDateEdit::dateChanged, this, &ExpensesTab::refreshTable);
    connect(to_, &QDateEdit::dateChanged, this, &ExpensesTab::refreshTable);
}

void ExpensesTab::refresh() {
    reloadCategoryFilter();
    refreshTable();
}

void ExpensesTab::reloadCategoryFilter() {
    DynamicArray<ReportRow> rows;
    mgr_.categories().flatten(rows);
    QString current = catFilter_->currentData().toString();
    QSignalBlocker block(catFilter_);
    catFilter_->clear();
    catFilter_->addItem("All categories", "");
    for (int i = 1; i < rows.size(); ++i) {                  // skip the root "All"
        QString name = ui::q(rows[i].name);
        catFilter_->addItem(QString((rows[i].depth - 1) * 3, ' ') + name, name);
    }
    int idx = catFilter_->findData(current);
    catFilter_->setCurrentIndex(idx >= 0 ? idx : 0);
}

void ExpensesTab::refreshTable() {
    std::string cat = catFilter_->currentData().toString().toStdString();
    std::string from, to;
    if (useDates_->isChecked()) {
        from = from_->date().toString("yyyy-MM-dd").toStdString();
        to = to_->date().toString("yyyy-MM-dd").toStdString();
    }
    DynamicArray<Expense> list = mgr_.search(search_->text().toStdString(), cat, from, to, sort_->currentIndex());
    table_->setRowCount(list.size());
    double total = 0;
    for (int i = 0; i < list.size(); ++i) {
        const Expense& e = list[i];
        table_->setItem(i, 0, ui::cell(QString::number(e.id)));
        table_->setItem(i, 1, ui::cell(ui::q(e.date)));
        table_->setItem(i, 2, ui::cell(ui::q(e.category)));
        table_->setItem(i, 3, ui::cell(ui::money(e.amount), true));
        table_->setItem(i, 4, ui::cell(ui::q(e.note)));
        table_->setItem(i, 5, ui::cell(ui::q(e.owner)));
        total += e.amount;
    }
    totalLbl_->setText(QString::number(list.size()) + " expenses, total " + ui::money(total));
}

int ExpensesTab::selectedId() const {
    int row = table_->currentRow();
    if (row < 0 || !table_->item(row, 0)) return -1;
    return table_->item(row, 0)->text().toInt();
}

void ExpensesTab::onAdd() {
    ExpenseDialog dlg(mgr_.categories(), true, this);
    dlg.setWindowTitle("Add expense");
    if (dlg.exec() != QDialog::Accepted) return;
    std::string err;
    if (!mgr_.addExpense(dlg.amount(), dlg.category(), dlg.date(), dlg.note(), err)) {
        QMessageBox::warning(this, "Error", ui::q(err));
        return;
    }
    emit changed();
    ui::warnIfOverBudget(this, mgr_, dlg.date());
}

void ExpensesTab::onEdit() {
    int id = selectedId();
    Expense e;
    if (id < 0 || !mgr_.getExpense(id, e)) {
        QMessageBox::information(this, "Edit", "Select an expense first.");
        return;
    }
    ExpenseDialog dlg(mgr_.categories(), true, this);
    dlg.setWindowTitle("Edit expense");
    dlg.setExpense(e);
    if (dlg.exec() != QDialog::Accepted) return;
    std::string err;
    if (!mgr_.editExpense(id, dlg.amount(), dlg.category(), dlg.date(), dlg.note(), err)) {
        QMessageBox::warning(this, "Error", ui::q(err));
        return;
    }
    emit changed();
    ui::warnIfOverBudget(this, mgr_, dlg.date());
}

void ExpensesTab::onDelete() {
    int id = selectedId();
    if (id < 0) {
        QMessageBox::information(this, "Delete", "Select an expense first.");
        return;
    }
    if (QMessageBox::question(this, "Delete", "Delete expense #" + QString::number(id) +
                                                  "?\n(You can undo this.)") != QMessageBox::Yes) return;
    std::string err;
    if (!mgr_.deleteExpense(id, err)) QMessageBox::warning(this, "Error", ui::q(err));
    emit changed();
}

void ExpensesTab::onUndo() {
    std::string msg;
    if (!mgr_.undo(msg)) QMessageBox::information(this, "Undo", ui::q(msg));
    emit changed();
}
