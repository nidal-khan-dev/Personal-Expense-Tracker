#include "ExpenseManager.h"
#include "Sorting.h"
#include "Utils.h"
#include <fstream>

using std::string;

namespace {

bool readLines(const string& path, DynamicArray<string>& out) {
    std::ifstream in(path.c_str());
    if (!in) return false;
    string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) out.push(line);
    }
    return true;
}

bool parseExpense(const string& line, Expense& e) {
    DynamicArray<string> p = util::split(line, '|');
    if (p.size() < 6) return false;
    try {
        e.id = std::stoi(p[0]);
        e.owner = p[1];
        e.amount = std::stod(p[2]);
    } catch (...) { return false; }
    e.category = p[3];
    e.date = p[4];
    e.note = p[5];
    return true;
}

string expenseLine(const Expense& e) {
    return std::to_string(e.id) + "|" + e.owner + "|" + util::money(e.amount) + "|" +
           e.category + "|" + e.date + "|" + e.note;
}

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

}  


ExpenseManager::ExpenseManager(const string& dataDir) : dir_(dataDir), nextId_(1) { load(); }

void ExpenseManager::load() {
    DynamicArray<string> lines;

    // users: username|passHash|isAdmin|budget
    if (readLines(dir_ + "users.txt", lines)) {
        for (int i = 0; i < lines.size(); ++i) {
            DynamicArray<string> p = util::split(lines[i], '|');
            if (p.size() < 4) continue;
            User u;
            u.username = p[0];
            u.passHash = p[1];
            u.isAdmin = (p[2] == "1");
            try { u.budget = std::stod(p[3]); } catch (...) {}
            users_.put(u.username, u);
        }
    }
    if (users_.size() == 0) {                    // first run: default admin
        User a;
        a.username = "admin";
        a.passHash = util::hashPassword("admin123");
        a.isAdmin = true;
        users_.put(a.username, a);
    }

    // categories: parent|child
    lines.clear();
    if (readLines(dir_ + "categories.txt", lines) && lines.size() > 0) {
        tree_.clearToRoot();
        for (int i = 0; i < lines.size(); ++i) {
            DynamicArray<string> p = util::split(lines[i], '|');
            if (p.size() >= 2) tree_.add(p[0], p[1]);
        }
    }

    // expenses
    lines.clear();
    readLines(dir_ + "expenses.txt", lines);
    for (int i = 0; i < lines.size(); ++i) {
        Expense e;
        if (parseExpense(lines[i], e)) {
            expenses_.push(e);
            if (e.id >= nextId_) nextId_ = e.id + 1;
        }
    }
    mergeSort(expenses_, [](const Expense& a, const Expense& b) { return a.id < b.id; });

    // pending queue
    lines.clear();
    readLines(dir_ + "pending.txt", lines);
    for (int i = 0; i < lines.size(); ++i) {
        Expense e;
        if (parseExpense(lines[i], e)) pending_.enqueue(e);
    }

    // history: time|owner|text   (file is oldest first, list is newest first)
    lines.clear();
    readLines(dir_ + "history.txt", lines);
    for (int i = 0; i < lines.size(); ++i) {
        DynamicArray<string> p = util::split(lines[i], '|');
        if (p.size() < 3) continue;
        HistoryEntry h;
        h.time = p[0]; h.owner = p[1]; h.text = p[2];
        history_.pushFront(h);
    }
}

void ExpenseManager::save() const {
    {
        std::ofstream out((dir_ + "users.txt").c_str());
        DynamicArray<string> keys = users_.keys();
        for (int i = 0; i < keys.size(); ++i) {
            const User* u = users_.get(keys[i]);
            out << u->username << '|' << u->passHash << '|' << (u->isAdmin ? 1 : 0) << '|'
                << util::money(u->budget) << '\n';
        }
    }
    {
        std::ofstream out((dir_ + "categories.txt").c_str());
        DynamicArray<string> lines;
        tree_.toLines(lines);
        for (int i = 0; i < lines.size(); ++i) out << lines[i] << '\n';
    }
    {
        std::ofstream out((dir_ + "expenses.txt").c_str());
        for (int i = 0; i < expenses_.size(); ++i) out << expenseLine(expenses_[i]) << '\n';
    }
    {
        std::ofstream out((dir_ + "pending.txt").c_str());
        for (int i = 0; i < pending_.size(); ++i) out << expenseLine(pending_.at(i)) << '\n';
    }
    {
        std::ofstream out((dir_ + "history.txt").c_str());
        for (DoublyLinkedList<HistoryEntry>::Node* n = history_.tail(); n; n = n->prev)   // oldest first
            out << n->data.time << '|' << n->data.owner << '|' << n->data.text << '\n';
    }
}

void ExpenseManager::log(const string& text) {
    HistoryEntry h;
    h.time = util::nowStamp();
    h.owner = current_;
    h.text = util::sanitize(text);
    history_.pushFront(h);
}



bool ExpenseManager::registerUser(const string& name, const string& pass, string& err) {
    string n = util::trim(name);
    if (n.empty() || n.find('|') != string::npos || n.find(' ') != string::npos) {
        err = "Username must not be empty or contain spaces or '|'";
        return false;
    }
    if (pass.size() < 4) { err = "Password must be at least 4 characters"; return false; }
    if (users_.contains(n)) { err = "Username already taken"; return false; }
    User u;
    u.username = n;
    u.passHash = util::hashPassword(pass);
    users_.put(n, u);
    string prev = current_;
    current_ = n;
    log("Account created");
    current_ = prev;
    save();
    return true;
}

bool ExpenseManager::login(const string& name, const string& pass, string& err) {
    const User* u = users_.get(util::trim(name));
    if (!u || u->passHash != util::hashPassword(pass)) {
        err = "Wrong username or password";
        return false;
    }
    current_ = u->username;
    undo_.clear();
    log("Logged in");
    save();
    return true;
}

void ExpenseManager::logout() {
    if (!loggedIn()) return;
    log("Logged out");
    save();
    current_.clear();
    undo_.clear();
}

bool ExpenseManager::isAdmin() const {
    const User* u = users_.get(current_);
    return u && u->isAdmin;
}

double ExpenseManager::budget() const {
    const User* u = users_.get(current_);
    return u ? u->budget : 0;
}

void ExpenseManager::setBudget(double b) {
    User* u = users_.get(current_);
    if (!u) return;
    u->budget = b < 0 ? 0 : b;
    log("Monthly budget set to " + util::money(u->budget));
    save();
}

DynamicArray<User> ExpenseManager::users() const {
    DynamicArray<User> list;
    DynamicArray<string> keys = users_.keys();
    for (int i = 0; i < keys.size(); ++i) list.push(*users_.get(keys[i]));
    mergeSort(list, [](const User& a, const User& b) { return a.username < b.username; });
    return list;
}

bool ExpenseManager::deleteUser(const string& name, string& err) {
    if (!isAdmin()) { err = "Only an admin can delete users"; return false; }
    if (name == current_) { err = "You cannot delete your own account"; return false; }
    if (!users_.contains(name)) { err = "User not found"; return false; }
    for (int i = expenses_.size() - 1; i >= 0; --i)          // remove their expenses
        if (expenses_[i].owner == name) expenses_.removeAt(i);
    int n = pending_.size();                                  // and their pending items
    for (int i = 0; i < n; ++i) {
        Expense e;
        pending_.dequeue(e);
        if (e.owner != name) pending_.enqueue(e);
    }
    users_.remove(name);
    log("Deleted user " + name);
    save();
    return true;
}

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

// ------------------------------------------------------------------ undo

bool ExpenseManager::undo(string& msg) {
    UndoAction a;
    if (!undo_.pop(a)) { msg = "Nothing to undo"; return false; }
    switch (a.type) {
    case UndoAction::Add: {
        int idx = indexOfId(a.after.id);
        if (idx >= 0) expenses_.removeAt(idx);
        msg = "Undid: add expense #" + std::to_string(a.after.id);
        break;
    }
    case UndoAction::Delete:
        insertSorted(a.before);
        msg = "Undid: delete expense #" + std::to_string(a.before.id);
        break;
    case UndoAction::Edit: {
        int idx = indexOfId(a.before.id);
        if (idx >= 0) expenses_[idx] = a.before;
        msg = "Undid: edit expense #" + std::to_string(a.before.id);
        break;
    }
    }
    log(msg);
    save();
    return true;
}

// ------------------------------------------------------------------ pending queue

bool ExpenseManager::addPending(double amount, const string& category, const string& note, string& err) {
    if (!validate(amount, category, "", false, err)) return false;
    Expense e;
    e.id = 0;
    e.owner = current_;
    e.amount = amount;
    e.category = category;
    e.note = util::sanitize(note);
    pending_.enqueue(e);
    log("Queued pending expense (" + category + ", " + util::money(amount) + ")");
    save();
    return true;
}

DynamicArray<Expense> ExpenseManager::pendingForCurrent() const {
    DynamicArray<Expense> list;
    for (int i = 0; i < pending_.size(); ++i)
        if (pending_.at(i).owner == current_) list.push(pending_.at(i));
    return list;
}

bool ExpenseManager::processNextPending(string& msg) {
    // Rotate the queue until the first item of the current user shows up;
    // items of other users are put back at the end, so the order is never lost.
    int n = pending_.size();
    for (int i = 0; i < n; ++i) {
        Expense e;
        pending_.dequeue(e);
        if (e.owner == current_) {
            e.id = nextId_++;
            e.date = util::todayDate();
            expenses_.push(e);
            UndoAction a;
            a.type = UndoAction::Add;
            a.after = e;
            undo_.push(a);
            log("Paid pending expense #" + std::to_string(e.id) + " (" + e.category + ", " + util::money(e.amount) + ")");
            msg = "Added " + e.category + " " + util::money(e.amount) + " as today's expense";
            save();
            return true;
        }
        pending_.enqueue(e);
    }
    msg = "No pending expenses";
    return false;
}

// ------------------------------------------------------------------ reports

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
