
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include "ExpenseManager.h"
using std::string;

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    std::filesystem::remove_all("test_data_logic");
    std::filesystem::create_directories("test_data_logic");
    string err, msg;
    {
        ExpenseManager m("test_data_logic/");
        CHECK(!m.login("admin", "wrong", err));
        CHECK(m.login("admin", "admin123", err));
        CHECK(m.isAdmin());
        CHECK(m.registerUser("sara", "pass1234", err));
        m.logout();

        CHECK(m.login("sara", "pass1234", err));
        CHECK(!m.isAdmin());
        CHECK(m.addExpense(250, "Groceries", "2026-11-03", "milk | eggs", err));
        CHECK(m.addExpense(1200, "Fuel", "2026-11-05", "petrol", err));
        CHECK(m.addExpense(90, "Dining Out", "2026-10-30", "lunch", err));
        CHECK(!m.addExpense(-5, "Fuel", "2026-11-05", "", err));
        CHECK(!m.addExpense(5, "Nope", "2026-11-05", "", err));
        CHECK(!m.addExpense(5, "Fuel", "2026-13-40", "", err));

        CHECK(m.search("", "", "", "", 0).size() == 3);
        CHECK(m.search("", "Food", "", "", 0).size() == 2);          // Groceries + Dining Out are under Food
        CHECK(m.search("petrol", "", "", "", 0).size() == 1);
        CHECK(m.search("", "", "2026-11-01", "2026-11-30", 0).size() == 2);
        DynamicArray<Expense> byAmount = m.search("", "", "", "", 2);
        CHECK(byAmount[0].amount == 1200 && byAmount[2].amount == 90);

        CHECK(m.monthTotal("2026-11") == 1450);
        DynamicArray<ReportRow> rows;
        CHECK(m.rollupReport("2026-11", rows) == 1450);
        DynamicArray<ReportRow> top = m.topCategories("2026-11", 5);
        CHECK(top.size() == 2 && top[0].name == "Fuel");

        // undo: delete then undo, edit then undo, add then undo
        CHECK(m.deleteExpense(2, err));
        CHECK(m.search("", "", "", "", 0).size() == 2);
        CHECK(m.undo(msg));
        CHECK(m.search("", "", "", "", 0).size() == 3);
        CHECK(m.editExpense(1, 300, "Groceries", "2026-11-03", "changed", err));
        CHECK(m.undo(msg));
        Expense e; CHECK(m.getExpense(1, e) && e.amount == 250);
        CHECK(m.addExpense(10, "Other", "2026-11-06", "x", err));
        CHECK(m.undo(msg));
        CHECK(m.search("", "", "", "", 0).size() == 3);

        // pending queue
        CHECK(m.addPending(500, "Bills", "internet", err));
        CHECK(m.addPending(60, "Health", "medicine", err));
        CHECK(m.pendingForCurrent().size() == 2);
        CHECK(m.processNextPending(msg));
        CHECK(m.pendingForCurrent().size() == 1 && m.pendingForCurrent()[0].category == "Health");

        // categories
        CHECK(m.addCategory("Food", "Snacks", err));
        CHECK(!m.addCategory("Food", "Snacks", err));
        CHECK(!m.addCategory("Missing", "X", err));

        m.setBudget(2000);
        CHECK(m.budget() == 2000);
        CHECK(!m.deleteUser("admin", err));      // not an admin
        m.logout();

        CHECK(m.login("admin", "admin123", err));
        CHECK(m.search("", "", "", "", 0).size() == 4);   // admin sees everyone's expenses
        CHECK(m.deleteUser("sara", err));
        CHECK(m.search("", "", "", "", 0).size() == 0);
        CHECK(m.history().size() > 5);
        // recreate sara's data for the reload test
        CHECK(m.registerUser("sara", "pass1234", err));
        m.logout();
        CHECK(m.login("sara", "pass1234", err));
        CHECK(m.addExpense(42, "Snacks", "2026-11-07", "chips", err));
        m.logout();
    }
    {   // files survive a restart
        ExpenseManager m2("test_data_logic/");
        CHECK(m2.login("sara", "pass1234", err));
        CHECK(m2.search("", "", "", "", 0).size() == 1);
        CHECK(m2.categories().contains("Snacks"));
        CHECK(m2.history().size() > 0);
    }
    std::printf(failed ? "%d test(s) FAILED\n" : "ALL TESTS PASSED\n", failed);
    return failed ? 1 : 0;
}
