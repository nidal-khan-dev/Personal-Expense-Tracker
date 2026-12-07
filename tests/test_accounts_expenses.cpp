
#include <cstdio>
#include <filesystem>
#include "ExpenseManager.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    std::filesystem::remove_all("test_data_accounts");
    std::filesystem::create_directories("test_data_accounts");
    std::string err;
    ExpenseManager m("test_data_accounts/");

    // accounts
    CHECK(!m.login("admin", "wrong", err));
    CHECK(m.login("admin", "admin123", err) && m.isAdmin());
    CHECK(m.registerUser("sara", "pass1234", err));
    CHECK(!m.registerUser("sara", "other123", err));    // already taken
    CHECK(!m.registerUser("bad name", "pass1234", err));
    CHECK(!m.registerUser("tom", "123", err));          // password too short
    m.logout();
    CHECK(m.login("sara", "pass1234", err) && !m.isAdmin());
    m.setBudget(2000);
    CHECK(m.budget() == 2000);

    // add / validate
    CHECK(m.addExpense(250, "Groceries", "2026-11-03", "milk | eggs", err));
    CHECK(m.addExpense(1200, "Fuel", "2026-11-05", "petrol", err));
    CHECK(m.addExpense(90, "Dining Out", "2026-10-30", "lunch", err));
    CHECK(!m.addExpense(-5, "Fuel", "2026-11-05", "", err));
    CHECK(!m.addExpense(5, "Nope", "2026-11-05", "", err));
    CHECK(!m.addExpense(5, "Fuel", "2026-13-40", "", err));

    // search / filter / sort
    CHECK(m.search("", "", "", "", 0).size() == 3);
    CHECK(m.search("", "Food", "", "", 0).size() == 2);             // Groceries + Dining Out
    CHECK(m.search("petrol", "", "", "", 0).size() == 1);
    CHECK(m.search("", "", "2026-11-01", "2026-11-30", 0).size() == 2);
    DynamicArray<Expense> byAmount = m.search("", "", "", "", 2);
    CHECK(byAmount[0].amount == 1200 && byAmount[2].amount == 90);
    DynamicArray<Expense> byDate = m.search("", "", "", "", 1);
    CHECK(byDate[0].date == "2026-10-30");

    // edit / delete
    CHECK(m.editExpense(1, 300, "Groceries", "2026-11-03", "changed", err));
    Expense e;
    CHECK(m.getExpense(1, e) && e.amount == 300 && e.note == "changed");
    CHECK(m.deleteExpense(2, err));
    CHECK(m.search("", "", "", "", 0).size() == 2);
    CHECK(!m.deleteExpense(99, err));

    // roles: the admin sees everything and can delete users
    CHECK(!m.deleteUser("admin", err));                 // a normal user cannot
    m.logout();
    CHECK(m.login("admin", "admin123", err));
    CHECK(m.search("", "", "", "", 0).size() == 2);
    CHECK(!m.deleteUser("admin", err));                 // not yourself
    CHECK(m.deleteUser("sara", err));
    CHECK(m.search("", "", "", "", 0).size() == 0);     // her expenses are gone too

    std::printf(failed ? "%d check(s) FAILED\n" : "test_accounts_expenses: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
