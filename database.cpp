#include "database.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVector>
#include <QString>

bool Database::init()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("praktika.db");

    if (!db.open()) {
        qDebug() << "DB open error:" << db.lastError();
        return false;
    }

    QSqlQuery q;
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

    qDebug() << "Database ready.";
    return true;
}
