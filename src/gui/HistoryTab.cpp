#include "HistoryTab.h"
#include "GuiHelpers.h"
#include <QVBoxLayout>

HistoryTab::HistoryTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    table_ = ui::makeTable({"Time", "User", "Action"});
    table_->setColumnWidth(0, 140);
    table_->setColumnWidth(1, 120);
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(table_);
}

void HistoryTab::refresh() {
    DynamicArray<HistoryEntry> list = mgr_.history();
    table_->setRowCount(list.size());
    for (int i = 0; i < list.size(); ++i) {
        table_->setItem(i, 0, ui::cell(ui::q(list[i].time)));
        table_->setItem(i, 1, ui::cell(ui::q(list[i].owner)));
        table_->setItem(i, 2, ui::cell(ui::q(list[i].text)));
    }
}
