#include "UsersTab.h"
#include "GuiHelpers.h"
#include <QPushButton>
#include <QVBoxLayout>

UsersTab::UsersTab(ExpenseManager& mgr, QWidget* parent) : QWidget(parent), mgr_(mgr) {
    table_ = ui::makeTable({"Username", "Role", "Monthly budget"});
    table_->setColumnWidth(0, 200);
    table_->setColumnWidth(1, 120);
    QPushButton* delBtn = ui::makeButton("Delete selected user", true);
    connect(delBtn, &QPushButton::clicked, this, &UsersTab::onDelete);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(table_, 1);
    lay->addWidget(delBtn, 0, Qt::AlignLeft);
}

void UsersTab::refresh() {
    DynamicArray<User> list = mgr_.users();
    table_->setRowCount(list.size());
    for (int i = 0; i < list.size(); ++i) {
        table_->setItem(i, 0, ui::cell(ui::q(list[i].username)));
        table_->setItem(i, 1, ui::cell(list[i].isAdmin ? "Admin" : "User"));
        table_->setItem(i, 2, ui::cell(list[i].budget > 0 ? ui::money(list[i].budget) : "-", true));
    }
}

void UsersTab::onDelete() {
    int row = table_->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Users", "Select a user first.");
        return;
    }
    QString name = table_->item(row, 0)->text();
    if (QMessageBox::question(this, "Delete user", "Delete \"" + name + "\" and all of their expenses?")
        != QMessageBox::Yes) return;
    std::string err;
    if (!mgr_.deleteUser(name.toStdString(), err)) QMessageBox::warning(this, "Error", ui::q(err));
    emit changed();
}
