#include "login_dialog.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

login_dialog::login_dialog(QWidget *parent)
    : QDialog(parent),
    userEdit_(new QLineEdit(this)),
    passEdit_(new QLineEdit(this)),
    errorLabel_(new QLabel(this))
{
    setWindowTitle("Prisijungimas");

    userEdit_->setPlaceholderText("Vartotojo vardas");
    passEdit_->setPlaceholderText("Slaptažodis");
    passEdit_->setEchoMode(QLineEdit::Password);

    errorLabel_->setStyleSheet("color: red;");

    auto btnLogin = new QPushButton("Prisijungti", this);

    auto layout = new QVBoxLayout(this);
    layout->addWidget(userEdit_);
    layout->addWidget(passEdit_);
    layout->addWidget(btnLogin);
    layout->addWidget(errorLabel_);

    setLayout(layout);

    connect(btnLogin, &QPushButton::clicked,
            this, &login_dialog::onLogin);
}

void login_dialog::onLogin()
{
    QString username = userEdit_->text().trimmed().toLower();
    QString password = passEdit_->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        errorLabel_->setText("Įveskite prisijungimo duomenis");
        return;
    }

    QSqlQuery q;
    q.prepare("SELECT role FROM users WHERE username = :u AND password = :p");
    q.bindValue(":u", username);
    q.bindValue(":p", password);

    if (!q.exec()) {
        qDebug() << "DB klaida:" << q.lastError().text();
        errorLabel_->setText("Klaida vykdant užklausą į DB");
        return;
    }

    if (q.next()) {
        role_     = q.value(0).toString();
        userName_ = username;
        accept();
    } else {
        errorLabel_->setText("Neteisingas prisijungimo vardas arba slaptažodis");
    }
}
