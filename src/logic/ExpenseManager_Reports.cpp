// ExpenseManager part 6: monthly reports (hash map + tree), categories and history.
#include "ExpenseManager.h"
#include "Sorting.h"
#include "Utils.h"

using std::string;


void ExpenseManager::buildTotals(const string& month, HashMap<double>& totals) const {
    for (int i = 0; i < expenses_.size(); ++i) {
        const Expense& e = expenses_[i];
        if (e.owner == current_ && util::monthOf(e.date) == month) totals.add(e.category, e.amount);
    }
}

double ExpenseManager::monthTotal(const string& month) const {
    double sum = 0;
    for (int i = 0; i < expenses_.size(); ++i)
        if (expenses_[i].owner == current_ && util::monthOf(expenses_[i].date) == month)
            sum += expenses_[i].amount;
    return sum;
}

double ExpenseManager::rollupReport(const string& month, DynamicArray<ReportRow>& rows) const {
    HashMap<double> totals;
    buildTotals(month, totals);
    return tree_.rollup(totals, rows);
}

DynamicArray<ReportRow> ExpenseManager::topCategories(const string& month, int n) const {
    HashMap<double> totals;
    buildTotals(month, totals);
    DynamicArray<ReportRow> rows;
    DynamicArray<string> keys = totals.keys();
    for (int i = 0; i < keys.size(); ++i) {
        ReportRow r;
        r.name = keys[i];
        r.amount = *totals.get(keys[i]);
        rows.push(r);
    }
    insertionSort(rows, [](const ReportRow& a, const ReportRow& b) { return a.amount > b.amount; });
    DynamicArray<ReportRow> top;
    for (int i = 0; i < rows.size() && i < n; ++i) top.push(rows[i]);
    return top;
}

// ------------------------------------------------------------------ categories / history

bool ExpenseManager::addCategory(const string& parent, const string& name, string& err) {
    string n = util::trim(name);
    if (n.empty() || n.find('|') != string::npos) { err = "Invalid category name"; return false; }
    if (tree_.contains(n)) { err = "Category already exists"; return false; }
    if (!tree_.add(parent, n)) { err = "Parent category not found"; return false; }
    log("Added category " + n + " under " + parent);
    save();
    return true;
}

DynamicArray<HistoryEntry> ExpenseManager::history() const {
    DynamicArray<HistoryEntry> out;
    bool admin = isAdmin();
    for (DoublyLinkedList<HistoryEntry>::Node* n = history_.head(); n; n = n->next)
        if (admin || n->data.owner == current_) out.push(n->data);
    return out;
}
