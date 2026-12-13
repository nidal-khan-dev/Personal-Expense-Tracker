// ExpenseManager part 4: undo (stack).
#include "ExpenseManager.h"
#include "Utils.h"

using std::string;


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
