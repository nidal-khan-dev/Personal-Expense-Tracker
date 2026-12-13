#include "ReportsTab.h"
#include "GuiHelpers.h"
#include <QDateEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QTreeWidget>
#include <QVBoxLayout>

ReportsTab::ReportsTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    month_ = new QDateEdit(QDate::currentDate());
    month_->setDisplayFormat("MMMM yyyy");
    month_->setCalendarPopup(true);

    tree_ = new QTreeWidget;
    tree_->setColumnCount(3);
    tree_->setHeaderLabels({"Category", "Total", "Share"});
    tree_->setColumnWidth(0, 300);

    QHBoxLayout* row = new QHBoxLayout;
    row->addWidget(new QLabel("Month:"));
    row->addWidget(month_);
    row->addStretch();
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addLayout(row);
    lay->addWidget(tree_, 1);

    connect(month_, &QDateEdit::dateChanged, this, &ReportsTab::refresh);
}

void ReportsTab::showCurrentMonth() { month_->setDate(QDate::currentDate()); }

void ReportsTab::refresh() {
    std::string month = month_->date().toString("yyyy-MM").toStdString();
    DynamicArray<ReportRow> rows;
    double total = mgr_.rollupReport(month, rows);
    ui::fillTree(tree_, rows, true, total);
}
