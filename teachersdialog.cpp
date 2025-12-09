#include "teachersdialog.h"
#include "ui_teachersdialog.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QDebug>
#include <QTableWidgetItem>

TeachersDialog::TeachersDialog(const QString &role, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TeachersDialog)
    , role_(role)
{
    ui->setupUi(this);
    setWindowTitle("Dėstytojai");

    if (role_ != "Admin") {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }

    ui->tableTeachers->setColumnCount(3);
    ui->tableTeachers->setHorizontalHeaderLabels(
        { "Vardas", "Pavardė", "Dėstomas dalykas" }
        );
    ui->tableTeachers->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableTeachers->verticalHeader()->setVisible(false);
    ui->tableTeachers->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableTeachers->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableTeachers->setEditTriggers(QAbstractItemView::NoEditTriggers);

    refreshTable();
}

TeachersDialog::~TeachersDialog()
{
    delete ui;
}

void TeachersDialog::refreshTable()
{
    ui->tableTeachers->setRowCount(0);

    QSqlQuery q("SELECT id, first_name, last_name, subject FROM teachers");
    int row = 0;

    while (q.next()) {
        ui->tableTeachers->insertRow(row);

        QTableWidgetItem *firstItem = new QTableWidgetItem(q.value(1).toString());
        firstItem->setData(Qt::UserRole, q.value(0).toInt());

        ui->tableTeachers->setItem(row, 0, firstItem);
        ui->tableTeachers->setItem(row, 1, new QTableWidgetItem(q.value(2).toString()));
        ui->tableTeachers->setItem(row, 2, new QTableWidgetItem(q.value(3).toString()));
        ++row;
    }
}

void TeachersDialog::on_btnAdd_clicked()
{
    bool ok1 = false, ok2 = false, ok3 = false;

    QString first = QInputDialog::getText(
        this, "Naujas dėstytojas",
        "Vardas:", QLineEdit::Normal,
        "", &ok1);
    if (!ok1 || first.trimmed().isEmpty())
        return;

    QString last = QInputDialog::getText(
        this, "Naujas dėstytojas",
        "Pavardė:", QLineEdit::Normal,
        "", &ok2);
    if (!ok2 || last.trimmed().isEmpty())
        return;

    QString subject = QInputDialog::getText(
        this, "Naujas dėstytojas",
        "Dėstomas dalykas:", QLineEdit::Normal,
        "", &ok3);
    if (!ok3 || subject.trimmed().isEmpty())
        return;

    QSqlQuery q;
    q.prepare("INSERT INTO teachers(first_name, last_name, subject) "
              "VALUES(?, ?, ?)");
    q.addBindValue(first.trimmed());
    q.addBindValue(last.trimmed());
    q.addBindValue(subject.trimmed());

    if (!q.exec()) {
        QMessageBox::warning(
            this, "Klaida",
            "Nepavyko įrašyti dėstytojo į DB:\n" + q.lastError().text()
            );
        return;
    }

    refreshTable();
}

void TeachersDialog::on_btnEdit_clicked()
{
    int id = currentTeacherId();
    if (id < 0) {
        QMessageBox::warning(this, "Redagavimas",
                             "Pasirinkite dėstytoją iš sąrašo.");
        return;
    }

    int row = ui->tableTeachers->currentRow();

    if (!ui->tableTeachers->item(row, 0) ||
        !ui->tableTeachers->item(row, 1) ||
        !ui->tableTeachers->item(row, 2)) {
        QMessageBox::warning(this, "Klaida", "Nepavyko nuskaityti duomenų.");
        return;
    }

    QString curFirst = ui->tableTeachers->item(row, 0)->text();
    QString curLast  = ui->tableTeachers->item(row, 1)->text();
    QString curSubject = ui->tableTeachers->item(row, 2)->text();

    bool ok1 = false, ok2 = false, ok3 = false;

    QString first = QInputDialog::getText(
        this, "Redaguoti dėstytoją",
        "Vardas:", QLineEdit::Normal,
        curFirst, &ok1);
    if (!ok1 || first.trimmed().isEmpty())
        return;

    QString last = QInputDialog::getText(
        this, "Redaguoti dėstytoją",
        "Pavardė:", QLineEdit::Normal,
        curLast, &ok2);
    if (!ok2 || last.trimmed().isEmpty())
        return;

    QString subject = QInputDialog::getText(
        this, "Redaguoti dėstytoją",
        "Dėstomas dalykas:", QLineEdit::Normal,
        curSubject, &ok3);
    if (!ok3 || subject.trimmed().isEmpty())
        return;

    QSqlQuery q;
    q.prepare("UPDATE teachers "
              "SET first_name = :f, last_name = :l, subject = :s "
              "WHERE id = :id");
    q.bindValue(":f", first.trimmed());
    q.bindValue(":l", last.trimmed());
    q.bindValue(":s", subject.trimmed());
    q.bindValue(":id", id);

    if (!q.exec()) {
        QMessageBox::warning(this, "Klaida",
                             "Nepavyko atnaujinti dėstytojo DB:\n"
                                 + q.lastError().text());
        return;
    }

    refreshTable();
}

void TeachersDialog::on_btnDelete_clicked()
{
    int id = currentTeacherId();
    if (id < 0) {
        QMessageBox::warning(
            this, "Šalinimas",
            "Pasirinkite dėstytoją iš sąrašo.");
        return;
    }

    auto reply = QMessageBox::question(
        this, "Šalinimas",
        "Ar tikrai norite pašalinti pasirinktą dėstytoją?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes)
        return;

    QSqlQuery q;
    q.prepare("DELETE FROM teachers WHERE id = :id");
    q.bindValue(":id", id);

    if (!q.exec()) {
        QMessageBox::warning(
            this, "Klaida",
            "Nepavyko pašalinti dėstytojo iš DB:\n"
                + q.lastError().text()
            );
        return;
    }

    refreshTable();
}

int TeachersDialog::currentTeacherId() const
{
    if (!ui || !ui->tableTeachers)
        return -1;

    int row = ui->tableTeachers->currentRow();
    if (row < 0)
        return -1;

    QTableWidgetItem *item = ui->tableTeachers->item(row, 0);
    if (!item)
        return -1;

    int id = item->data(Qt::UserRole).toInt();

    qDebug() << "currentTeacherId: row =" << row << ", id =" << id;

    return id;
}

void TeachersDialog::applyRolePermissions()
{
    const bool isAdmin =
        role_.trimmed().compare("Admin", Qt::CaseInsensitive) == 0;

    if (!isAdmin) {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }
}
