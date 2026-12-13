#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include <QTimer>
#include <functional>

#include "gui/GuiHelpers.h"
#include "gui/LoginDialog.h"
#include "gui/MainWindow.h"
#include "logic/ExpenseManager.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("PersonalExpenseTracker");
    ui::applyAppStyle(app);
    app.setQuitOnLastWindowClosed(false);       // MainWindow::closeEvent quits explicitly

    // all data files are kept in the application data folder
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    ExpenseManager mgr((dir + "/").toStdString());

    MainWindow window(mgr);

    // Shows the login dialog; returns false if the user closed it.
    std::function<bool()> showLogin = [&]() {
        window.hide();
        LoginDialog dlg(mgr);
        if (dlg.exec() != QDialog::Accepted) return false;
        window.refreshForLogin();
        window.show();
        return true;
    };

    QObject::connect(&window, &MainWindow::loggedOut, &app, [&]() {
        QTimer::singleShot(0, &app, [&]() { if (!showLogin()) app.quit(); });
    });

    if (!showLogin()) return 0;
    return app.exec();
}
