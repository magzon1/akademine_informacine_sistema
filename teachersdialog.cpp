#include "teachersdialog.h"
#include "ui_teachersdialog.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QDebug>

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

    QSqlQuery q("SELECT first_name, last_name, subject FROM teachers");
    int row = 0;

    while (q.next()) {
        ui->tableTeachers->insertRow(row);
        ui->tableTeachers->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        ui->tableTeachers->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        ui->tableTeachers->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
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

    QString firstEsc   = first.trimmed().replace("'", "''");
    QString lastEsc    = last.trimmed().replace("'", "''");
    QString subjectEsc = subject.trimmed().replace("'", "''");

    QString sql = QString(
                      "INSERT INTO teachers(first_name, last_name, subject) "
                      "VALUES('%1', '%2', '%3')")
                      .arg(firstEsc, lastEsc, subjectEsc);

    QSqlQuery q;
    if (!q.exec(sql)) {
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

}

void TeachersDialog::on_btnDelete_clicked()
{
    int row = ui->tableTeachers->currentRow();
    if (row < 0) {
        QMessageBox::warning(
            this, "Šalinimas",
            "Pasirinkite dėstytoją iš sąrašo.");
        return;
    }

    QString firstName = ui->tableTeachers->item(row, 0)->text();
    QString lastName  = ui->tableTeachers->item(row, 1)->text();
    QString subject   = ui->tableTeachers->item(row, 2)->text();

    QSqlQuery q;
    q.prepare(
        "DELETE FROM teachers "
        "WHERE first_name = :first_name "
        "  AND last_name  = :last_name "
        "  AND subject    = :subject"
        );
    q.bindValue(":first_name", firstName);
    q.bindValue(":last_name",  lastName);
    q.bindValue(":subject",    subject);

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
