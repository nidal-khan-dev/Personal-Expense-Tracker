
#include <QApplication>
#include <QDir>
#include <QImage>
#include <cstdio>
#include <filesystem>

#include "gui/GuiHelpers.h"
#include "gui/MainWindow.h"
#include "logic/ExpenseManager.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    ui::applyAppStyle(app);
    std::filesystem::remove_all("test_data_gui");
    std::filesystem::create_directories("test_data_gui");
    ExpenseManager mgr("test_data_gui/");
    std::string err, msg;

    // an admin with some data
    CHECK(mgr.login("admin", "admin123", err));
    CHECK(mgr.registerUser("sara", "pass1234", err));
    CHECK(mgr.addExpense(1500, "Groceries", util::todayDate(), "weekly shop", err));
    CHECK(mgr.addExpense(800, "Fuel", util::todayDate(), "petrol", err));
    CHECK(mgr.addPending(900, "Bills", "internet", err));
    mgr.setBudget(2000);

    MainWindow window(mgr);
    window.refreshForLogin();
    window.show();
    CHECK(window.tabCount() == 7);                       // the admin sees the Users tab
    for (int i = 0; i < window.tabCount(); ++i) {
        window.showTab(i);
        app.processEvents();
        QImage img = window.grab().toImage();
        CHECK(!img.isNull() && img.width() > 100);
        if (i == 0) img.save("gui_dashboard.png");
        if (i == 1) img.save("gui_expenses.png");
    }

    // a normal user does not get the Users tab
    mgr.logout();
    CHECK(mgr.login("sara", "pass1234", err));
    window.refreshForLogin();
    CHECK(window.tabCount() == 6);

    mgr.logout();
    std::printf(failed ? "%d check(s) FAILED\n" : "test_gui_smoke: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
