#pragma once
// Small helper functions shared by all windows (header only, pure C++ / Qt API).
// The look of the application is set with QStyle + QPalette + QFont only.
#include <QApplication>
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPalette>
#include <QProgressBar>
#include <QPushButton>
#include <QStyleFactory>
#include <QTableWidget>
#include <QTreeWidget>
#include <QVector>
#include <string>
#include "logic/ExpenseManager.h"
#include "logic/Utils.h"

namespace ui {

inline QString q(const std::string& s) { return QString::fromStdString(s); }
inline QString money(double v) { return QString::number(v, 'f', 2); }

// Light, clean look for the whole application.
inline void applyAppStyle(QApplication& app) {
    if (QStyle* fusion = QStyleFactory::create("Fusion")) app.setStyle(fusion);
    QPalette p;
    p.setColor(QPalette::Window, QColor(245, 247, 250));
    p.setColor(QPalette::WindowText, QColor(31, 41, 51));
    p.setColor(QPalette::Base, Qt::white);
    p.setColor(QPalette::AlternateBase, QColor(240, 244, 248));
    p.setColor(QPalette::Text, QColor(31, 41, 51));
    p.setColor(QPalette::Button, QColor(228, 235, 242));
    p.setColor(QPalette::ButtonText, QColor(31, 41, 51));
    p.setColor(QPalette::Highlight, QColor(47, 128, 237));
    p.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(p);
    QFont f = app.font();
    f.setPointSize(10);
    app.setFont(f);
}

inline void setTextColor(QWidget* w, const QColor& c) {
    QPalette p = w->palette();
    p.setColor(QPalette::WindowText, c);
    w->setPalette(p);
}

inline QLabel* titleLabel(const QString& text) {
    QLabel* l = new QLabel(text);
    QFont f = l->font();
    f.setPointSize(16);
    f.setBold(true);
    l->setFont(f);
    return l;
}

inline QLabel* sectionLabel(const QString& text) {
    QLabel* l = new QLabel(text);
    QFont f = l->font();
    f.setPointSize(11);
    f.setBold(true);
    l->setFont(f);
    return l;
}

inline QLabel* warnLabel() {
    QLabel* l = new QLabel;
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    setTextColor(l, QColor(235, 87, 87));
    return l;
}

inline QLabel* mutedLabel(const QString& text) {
    QLabel* l = new QLabel(text);
    setTextColor(l, QColor(130, 154, 177));
    return l;
}

// Blue button, or red when danger = true.
inline QPushButton* makeButton(const QString& text, bool danger = false) {
    QPushButton* b = new QPushButton(text);
    QPalette p = b->palette();
    p.setColor(QPalette::Button, danger ? QColor(235, 87, 87) : QColor(47, 128, 237));
    p.setColor(QPalette::ButtonText, Qt::white);
    b->setPalette(p);
    return b;
}

inline void setBarColor(QProgressBar* bar, const QColor& c) {
    QPalette p = bar->palette();
    p.setColor(QPalette::Highlight, c);
    bar->setPalette(p);
}

inline QTableWidget* makeTable(const QStringList& headers) {
    QTableWidget* t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->horizontalHeader()->setStretchLastSection(true);
    t->verticalHeader()->setVisible(false);
    t->setAlternatingRowColors(true);
    return t;
}

inline QTableWidgetItem* cell(const QString& text, bool right = false) {
    QTableWidgetItem* it = new QTableWidgetItem(text);
    if (right) it->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return it;
}

// Fills a tree widget from rows in pre-order (parent first, with depth).
inline void fillTree(QTreeWidget* tree, const DynamicArray<ReportRow>& rows, bool withAmount, double total) {
    tree->clear();
    QVector<QTreeWidgetItem*> path;
    for (int i = 0; i < rows.size(); ++i) {
        const ReportRow& r = rows[i];
        QTreeWidgetItem* it = (r.depth == 0) ? new QTreeWidgetItem(tree)
                                             : new QTreeWidgetItem(path[r.depth - 1]);
        it->setText(0, q(r.name));
        if (withAmount) {
            it->setText(1, money(r.amount));
            it->setText(2, total > 0 ? QString::number(r.amount / total * 100.0, 'f', 1) + " %" : "-");
            it->setTextAlignment(1, Qt::AlignRight);
            it->setTextAlignment(2, Qt::AlignRight);
        }
        if (path.size() <= r.depth) path.resize(r.depth + 1);
        path[r.depth] = it;
    }
    tree->expandAll();
}

// Shows a warning when this month's spending is above the monthly budget.
inline void warnIfOverBudget(QWidget* parent, const ExpenseManager& mgr, const std::string& expenseDate) {
    std::string month = util::monthOf(util::todayDate());
    if (util::monthOf(expenseDate) != month || mgr.budget() <= 0) return;
    double spent = mgr.monthTotal(month);
    if (spent > mgr.budget())
        QMessageBox::warning(parent, "Budget exceeded",
                             "You have spent " + money(spent) + " this month.\nYour budget is " +
                                 money(mgr.budget()) + ".");
}

}  // namespace ui
