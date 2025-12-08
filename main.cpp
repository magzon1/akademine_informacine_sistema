#include "mainwindow.h"
#include "login_dialog.h"
#include "database.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if (!Database::init()) {
        return -1;
    }

    login_dialog dlg;
    if (dlg.exec() != QDialog::Accepted) {
        return 0;
    }

    QString role = dlg.role();
    QString userName = dlg.userName();

    MainWindow w(userName, role);
    w.show();

    return a.exec();
}

