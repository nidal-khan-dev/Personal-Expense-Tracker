#include "PendingTab.h"
#include "ExpenseDialog.h"
#include "GuiHelpers.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

PendingTab::PendingTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    table_ = ui::makeTable({"#", "Category", "Amount", "Note"});
    table_->setColumnWidth(0, 40);
    table_->setColumnWidth(1, 180);
    table_->setColumnWidth(2, 110);

    QPushButton* addBtn = ui::makeButton("Add to queue");
    QPushButton* payBtn = ui::makeButton("Pay next");
    connect(addBtn, &QPushButton::clicked, this, &PendingTab::onAdd);
    connect(payBtn, &QPushButton::clicked, this, &PendingTab::onPayNext);

    QHBoxLayout* row = new QHBoxLayout;
    row->addWidget(addBtn);
    row->addWidget(payBtn);
    row->addStretch();

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(new QLabel("Planned expenses wait here in order (first in, first out).\n"
                              "\"Pay next\" turns the first one into a real expense dated today."));
    lay->addWidget(table_, 1);
    lay->addLayout(row);
}

void PendingTab::refresh() {
    DynamicArray<Expense> list = mgr_.pendingForCurrent();
    table_->setRowCount(list.size());
    for (int i = 0; i < list.size(); ++i) {
        table_->setItem(i, 0, ui::cell(QString::number(i + 1)));
        table_->setItem(i, 1, ui::cell(ui::q(list[i].category)));
        table_->setItem(i, 2, ui::cell(ui::money(list[i].amount), true));
        table_->setItem(i, 3, ui::cell(ui::q(list[i].note)));
    }
}

void PendingTab::onAdd() {
    ExpenseDialog dlg(mgr_.categories(), false, this);
    dlg.setWindowTitle("Add pending expense");
    if (dlg.exec() != QDialog::Accepted) return;
    std::string err;
    if (!mgr_.addPending(dlg.amount(), dlg.category(), dlg.note(), err))
        QMessageBox::warning(this, "Error", ui::q(err));
    emit changed();
}

void PendingTab::onPayNext() {
    std::string msg;
    bool paid = mgr_.processNextPending(msg);
    if (!paid) QMessageBox::information(this, "Pending", ui::q(msg));
    emit changed();
    if (paid) ui::warnIfOverBudget(this, mgr_, util::todayDate());
}
