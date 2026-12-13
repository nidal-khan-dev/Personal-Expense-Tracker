// ExpenseManager part 3: add / edit / delete (dynamic array + binary search), search and sorting.
#include "ExpenseManager.h"
#include "Sorting.h"
#include "Utils.h"

using std::string;

namespace {

void sortExpenses(DynamicArray<Expense>& list, int mode) {
    switch (mode) {
    case 1:
        mergeSort(list, [](const Expense& a, const Expense& b) {
            return a.date != b.date ? a.date < b.date : a.id < b.id; });
        break;
    case 2:
        mergeSort(list, [](const Expense& a, const Expense& b) { return a.amount > b.amount; });
        break;
    case 3:
        mergeSort(list, [](const Expense& a, const Expense& b) { return a.amount < b.amount; });
        break;
    case 4:
        mergeSort(list, [](const Expense& a, const Expense& b) {
            return a.category != b.category ? a.category < b.category : a.id < b.id; });
        break;
    default:
        mergeSort(list, [](const Expense& a, const Expense& b) {
            return a.date != b.date ? a.date > b.date : a.id > b.id; });
    }
}

}  // namespace

// ------------------------------------------------------------------ expenses

int ExpenseManager::indexOfId(int id) const {                // binary search, O(log n)
    int lo = 0, hi = expenses_.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (expenses_[mid].id == id) return mid;
        if (expenses_[mid].id < id) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

void ExpenseManager::insertSorted(const Expense& e) {
    int lo = 0, hi = expenses_.size();
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (expenses_[mid].id < e.id) lo = mid + 1; else hi = mid;
    }
    expenses_.insertAt(lo, e);
}

bool ExpenseManager::canModify(const Expense& e) const { return isAdmin() || e.owner == current_; }

bool ExpenseManager::validate(double amount, const string& category, const string& date,
                              bool needDate, string& err) const {
    if (!loggedIn()) { err = "Not logged in"; return false; }
    if (amount <= 0) { err = "Amount must be greater than 0"; return false; }
    if (!tree_.contains(category)) { err = "Unknown category"; return false; }
    if (needDate && !util::isValidDate(date)) { err = "Date must be YYYY-MM-DD"; return false; }
    return true;
}

bool ExpenseManager::addExpense(double amount, const string& category, const string& date,
                                const string& note, string& err) {
    if (!validate(amount, category, date, true, err)) return false;
    Expense e;
    e.id = nextId_++;
    e.owner = current_;
    e.amount = amount;
    e.category = category;
    e.date = date;
    e.note = util::sanitize(note);
    expenses_.push(e);                                       // ids only grow, so the array stays sorted
    UndoAction a;
    a.type = UndoAction::Add;
    a.after = e;
    undo_.push(a);
    log("Added expense #" + std::to_string(e.id) + " (" + category + ", " + util::money(amount) + ")");
    save();
    return true;
}

bool ExpenseManager::editExpense(int id, double amount, const string& category, const string& date,
                                 const string& note, string& err) {
    int idx = indexOfId(id);
    if (idx < 0) { err = "Expense not found"; return false; }
    if (!canModify(expenses_[idx])) { err = "You can only edit your own expenses"; return false; }
    if (!validate(amount, category, date, true, err)) return false;
    UndoAction a;
    a.type = UndoAction::Edit;
    a.before = expenses_[idx];
    Expense& e = expenses_[idx];
    e.amount = amount;
    e.category = category;
    e.date = date;
    e.note = util::sanitize(note);
    a.after = e;
    undo_.push(a);
    log("Edited expense #" + std::to_string(id));
    save();
    return true;
}

bool ExpenseManager::deleteExpense(int id, string& err) {
    int idx = indexOfId(id);
    if (idx < 0) { err = "Expense not found"; return false; }
    if (!canModify(expenses_[idx])) { err = "You can only delete your own expenses"; return false; }
    UndoAction a;
    a.type = UndoAction::Delete;
    a.before = expenses_[idx];
    undo_.push(a);
    expenses_.removeAt(idx);
    log("Deleted expense #" + std::to_string(id));
    save();
    return true;
}

bool ExpenseManager::getExpense(int id, Expense& out) const {
    int idx = indexOfId(id);
    if (idx < 0) return false;
    out = expenses_[idx];
    return true;
}

DynamicArray<Expense> ExpenseManager::search(const string& keyword, const string& category,
                                             const string& from, const string& to, int sortMode) const {
    DynamicArray<Expense> result;
    DynamicArray<string> cats;
    bool filterCat = !category.empty();
    if (filterCat) tree_.subtreeNames(category, cats);       // category + all sub-categories
    bool admin = isAdmin();
    for (int i = 0; i < expenses_.size(); ++i) {
        const Expense& e = expenses_[i];
        if (!admin && e.owner != current_) continue;
        if (!util::containsNoCase(e.note + " " + e.category, keyword)) continue;
        if (filterCat) {
            bool ok = false;
            for (int k = 0; k < cats.size() && !ok; ++k) ok = (cats[k] == e.category);
            if (!ok) continue;
        }
        if (!from.empty() && e.date < from) continue;
        if (!to.empty() && e.date > to) continue;
        result.push(e);
    }
    sortExpenses(result, sortMode);
    return result;
}
