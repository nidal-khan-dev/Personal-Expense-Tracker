// ExpenseManager part 5: pending (planned) expenses (queue).
#include "ExpenseManager.h"
#include "Utils.h"

using std::string;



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
