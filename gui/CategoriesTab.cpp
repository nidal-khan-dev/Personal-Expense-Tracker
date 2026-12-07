#include "CategoriesTab.h"
#include "GuiHelpers.h"
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QTreeWidget>
#include <QVBoxLayout>

CategoriesTab::CategoriesTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    tree_ = new QTreeWidget;
    tree_->setHeaderLabels({"Categories"});
    parent_ = new QComboBox;
    name_ = new QLineEdit;
    name_->setPlaceholderText("New category name");
    QPushButton* addBtn = ui::makeButton("Add category");

    QHBoxLayout* row = new QHBoxLayout;
    row->addWidget(new QLabel("Under:"));
    row->addWidget(parent_, 1);
    row->addWidget(name_, 2);
    row->addWidget(addBtn);
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(tree_, 1);
    lay->addLayout(row);

    connect(addBtn, &QPushButton::clicked, this, &CategoriesTab::onAdd);
    connect(name_, &QLineEdit::returnPressed, this, &CategoriesTab::onAdd);
}

void CategoriesTab::refresh() {
    DynamicArray<ReportRow> rows;
    mgr_.categories().flatten(rows);
    ui::fillTree(tree_, rows, false, 0);

    QString current = parent_->currentData().toString();
    QSignalBlocker block(parent_);
    parent_->clear();
    for (int i = 0; i < rows.size(); ++i) {
        QString name = ui::q(rows[i].name);
        parent_->addItem(QString(rows[i].depth * 3, ' ') + name, name);
    }
    int idx = parent_->findData(current);
    parent_->setCurrentIndex(idx >= 0 ? idx : 0);
}

void CategoriesTab::onAdd() {
    std::string err;
    if (!mgr_.addCategory(parent_->currentData().toString().toStdString(), name_->text().toStdString(), err)) {
        QMessageBox::warning(this, "Error", ui::q(err));
        return;
    }
    name_->clear();
    emit changed();
}
