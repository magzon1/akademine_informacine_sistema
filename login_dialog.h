#pragma once

#include <QDialog>

class QLineEdit;
class QLabel;

class login_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit login_dialog(QWidget *parent = nullptr);

    QString role() const { return role_; }
    QString userName() const { return userName_; }

private slots:
    void onLogin();

private:
    QLineEdit *userEdit_;
    QLineEdit *passEdit_;
    QLabel    *errorLabel_;

    QString userName_;
    QString role_;
};
