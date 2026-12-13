#include "LoginDialog.h"
#include "GuiHelpers.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(ExpenseManager& mgr, QWidget* parent) : QDialog(parent), mgr_(mgr) {
    setWindowTitle("Personal Expense Tracker");
    setMinimumWidth(340);

    user_ = new QLineEdit;
    user_->setPlaceholderText("Username");
    pass_ = new QLineEdit;
    pass_->setPlaceholderText("Password");
    pass_->setEchoMode(QLineEdit::Password);
    msg_ = ui::warnLabel();

    QPushButton* loginBtn = ui::makeButton("Login");
    QPushButton* regBtn = ui::makeButton("Register");
    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::doLogin);
    connect(regBtn, &QPushButton::clicked, this, &LoginDialog::doRegister);
    connect(pass_, &QLineEdit::returnPressed, this, &LoginDialog::doLogin);

    QHBoxLayout* row = new QHBoxLayout;
    row->addWidget(loginBtn);
    row->addWidget(regBtn);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(ui::titleLabel("Personal Expense Tracker"));
    lay->addWidget(ui::mutedLabel("Default admin: admin / admin123"));
    lay->addSpacing(8);
    lay->addWidget(user_);
    lay->addWidget(pass_);
    lay->addWidget(msg_);
    lay->addLayout(row);
}

void LoginDialog::doLogin() {
    std::string err;
    if (mgr_.login(user_->text().toStdString(), pass_->text().toStdString(), err)) accept();
    else msg_->setText(ui::q(err));
}

void LoginDialog::doRegister() {
    std::string err;
    std::string u = user_->text().toStdString(), p = pass_->text().toStdString();
    if (mgr_.registerUser(u, p, err) && mgr_.login(u, p, err)) accept();
    else msg_->setText(ui::q(err));
}
