#include "mainwindow.h"
#include "login_dialog.h"
#include "database.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QApplication>

void initDatabase()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "DB not open in initDatabase()";
        return;
    }

    QSqlQuery q;

    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS users ("
            "    id       INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    username TEXT UNIQUE,"
            "    password TEXT,"
            "    role     TEXT"
            ")"))
    {
        qDebug() << "CREATE TABLE users error:" << q.lastError();
    }

    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS students ("
            "    id         INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    first_name TEXT,"
            "    last_name  TEXT,"
            "    group_name TEXT"
            ")"))
    {
        qDebug() << "CREATE TABLE students error:" << q.lastError();
    }

    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS teachers ("
            "    id         INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    first_name TEXT,"
            "    last_name  TEXT,"
            "    subject    TEXT"
            ")"
            ))
    {
        qDebug() << "CREATE TABLE teachers error:" << q.lastError();
    }

    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS grades ("
            "    id      INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    student TEXT,"
            "    subject TEXT,"
            "    teacher TEXT,"
            "    grade   INTEGER"
            ")"))
    {
        qDebug() << "CREATE TABLE grades error:" << q.lastError();
    }

    qDebug() << "Database schema ready.";
}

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

