#include "database.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVector>
#include <QString>

bool Database::init()
{
    // Atidarome SQLite duomenų bazę
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("praktika.db");

    if (!db.open()) {
        qDebug() << "DB open error:" << db.lastError();
        return false;
    }

    QSqlQuery q;

    // ============== USERS lentelė ==============
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS users ("
            "    id       INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    username TEXT UNIQUE,"
            "    password TEXT,"
            "    role     TEXT"
            ")"
            )) {
        qDebug() << "CREATE TABLE users error:" << q.lastError();
        return false;
    }

    // ============== STUDENTS lentelė ==============
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS students ("
            "    id         INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    first_name TEXT NOT NULL,"
            "    last_name  TEXT NOT NULL,"
            "    group_name TEXT NOT NULL"
            ")"
            )) {
        qDebug() << "CREATE TABLE students error:" << q.lastError();
        return false;
    }

    // ============== TEACHERS lentelė ==============
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS teachers ("
            "    id         INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    first_name TEXT NOT NULL,"
            "    last_name  TEXT NOT NULL,"
            "    subject    TEXT NOT NULL"
            ")"
            )) {
        qDebug() << "CREATE TABLE teachers error:" << q.lastError();
        return false;
    }

    // ============== GRADES lentelė ==============
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS grades ("
            "    id      INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    student TEXT NOT NULL,"
            "    subject TEXT NOT NULL,"
            "    teacher TEXT NOT NULL,"
            "    grade   INTEGER NOT NULL"
            ")"
            )) {
        qDebug() << "CREATE TABLE grades error:" << q.lastError();
        return false;
    }

    // ============== Default vartotojai ==============
    struct UserRow {
        QString username;
        QString password;
        QString role;
    };

    const QVector<UserRow> initialUsers = {
        { "admin",   "admin",   "Admin"   },
        { "teacher", "teacher", "Teacher" },
        { "student", "student", "Student" }
    };

    for (const auto &u : initialUsers) {
        QSqlQuery ins;
        ins.prepare(
            "INSERT OR IGNORE INTO users(username, password, role) "
            "VALUES(:u, :p, :r)"
            );
        ins.bindValue(":u", u.username);
        ins.bindValue(":p", u.password);
        ins.bindValue(":r", u.role);

        if (!ins.exec()) {
            qDebug() << "Insert user error:" << ins.lastError();
        }
    }

    qDebug() << "Database schema created successfully!";
    qDebug() << "Default users:";
    qDebug() << "  - admin/admin (Admin)";
    qDebug() << "  - teacher/teacher (Teacher)";
    qDebug() << "  - student/student (Student)";

    return true;
}
