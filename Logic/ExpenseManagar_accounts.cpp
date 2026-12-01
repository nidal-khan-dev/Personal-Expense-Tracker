// ExpenseManager part 2: user accounts (hash map), login, roles, budget.
#include "ExpenseManager.h"
#include "Sorting.h"
#include "Utils.h"

using std::string;

// ------------------------------------------------------------------ accounts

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
