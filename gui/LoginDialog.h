#pragma once
#include <QDialog>
#include "logic/ExpenseManager.h"

class QLineEdit;
class QLabel;

// Login / register window shown at start-up and after logout.
class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(ExpenseManager& mgr, QWidget* parent = nullptr);

private slots:
    void doLogin();
    void doRegister();

private:
    ExpenseManager& mgr_;
    QLineEdit* user_;
    QLineEdit* pass_;
    QLabel* msg_;
};
