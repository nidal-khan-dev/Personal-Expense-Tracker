 // ExpenseManager part 1: constructor, file loading / saving and the history log.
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

// id|owner|amount|category|date|note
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

}  // namespace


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
