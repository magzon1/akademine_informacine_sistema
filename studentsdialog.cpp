#include "studentsdialog.h"
#include "ui_studentsdialog.h"

#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QTableWidgetItem>

StudentsDialog::StudentsDialog(const QString &role,
                               QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::StudentsDialog)
    , role_(role)
{
    ui->setupUi(this);
    setWindowTitle("Studentai");

    if (role_ != "Admin") {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }

    ui->tableStudents->setColumnCount(3);
    ui->tableStudents->setHorizontalHeaderLabels(
        { "Vardas", "Pavardė", "Grupė" }
        );
    ui->tableStudents->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableStudents->verticalHeader()->setVisible(false);
    ui->tableStudents->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableStudents->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableStudents->setEditTriggers(QAbstractItemView::NoEditTriggers);

    refreshTable();
}

StudentsDialog::~StudentsDialog()
{
    delete ui;
}

void StudentsDialog::applyRolePermissions()
{
    const bool isAdmin =
        role_.trimmed().compare("Admin", Qt::CaseInsensitive) == 0;

    if (!isAdmin) {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }
}

void StudentsDialog::refreshTable()
{
    ui->tableStudents->setRowCount(0);

    QSqlQuery q("SELECT id, first_name, last_name, group_name FROM students");
    int row = 0;

    while (q.next()) {
        ui->tableStudents->insertRow(row);

        QTableWidgetItem *firstItem = new QTableWidgetItem(q.value(1).toString());
        firstItem->setData(Qt::UserRole, q.value(0).toInt());  // сохраняем ID

        ui->tableStudents->setItem(row, 0, firstItem);
        ui->tableStudents->setItem(row, 1, new QTableWidgetItem(q.value(2).toString()));
        ui->tableStudents->setItem(row, 2, new QTableWidgetItem(q.value(3).toString()));
        ++row;
    }
}

void StudentsDialog::on_btnAdd_clicked()
{
    bool ok1 = false, ok2 = false, ok3 = false;

    QString first = QInputDialog::getText(
        this, "Naujas studentas",
        "Vardas:", QLineEdit::Normal, "", &ok1);
    if (!ok1 || first.trimmed().isEmpty())
        return;

    QString last = QInputDialog::getText(
        this, "Naujas studentas",
        "Pavardė:", QLineEdit::Normal, "", &ok2);
    if (!ok2 || last.trimmed().isEmpty())
        return;

    QString group = QInputDialog::getText(
        this, "Naujas studentas",
        "Grupė:", QLineEdit::Normal, "", &ok3);
    if (!ok3 || group.trimmed().isEmpty())
        return;

    QSqlQuery q;
    q.prepare("INSERT INTO students(first_name, last_name, group_name) "
              "VALUES(?, ?, ?)");
    q.addBindValue(first.trimmed());
    q.addBindValue(last.trimmed());
    q.addBindValue(group.trimmed());

    if (!q.exec()) {
        QMessageBox::warning(
            this, "Klaida",
            "Nepavyko įrašyti studento į DB:\n" + q.lastError().text());
        return;
    }

    refreshTable();
}


void StudentsDialog::on_btnEdit_clicked()
{
    int id = currentStudentId();
    if (id < 0) {
        QMessageBox::warning(this, "Redagavimas",
                             "Pasirinkite studentą iš sąrašo.");
        return;
    }

    int row = ui->tableStudents->currentRow();
    QString curFirst = ui->tableStudents->item(row, 0)->text();
    QString curLast  = ui->tableStudents->item(row, 1)->text();
    QString curGroup = ui->tableStudents->item(row, 2)->text();

    bool ok1=false, ok2=false, ok3=false;

    QString first = QInputDialog::getText(
        this, "Redaguoti studentą",
        "Vardas:", QLineEdit::Normal,
        curFirst, &ok1);
    if (!ok1 || first.trimmed().isEmpty())
        return;

    QString last = QInputDialog::getText(
        this, "Redaguoti studentą",
        "Pavardė:", QLineEdit::Normal,
        curLast, &ok2);
    if (!ok2 || last.trimmed().isEmpty())
        return;

    QString group = QInputDialog::getText(
        this, "Redaguoti studentą",
        "Grupė:", QLineEdit::Normal,
        curGroup, &ok3);
    if (!ok3 || group.trimmed().isEmpty())
        return;

    QSqlQuery q;
    q.prepare("UPDATE students "
              "SET first_name = :f, last_name = :l, group_name = :g "
              "WHERE id = :id");
    q.bindValue(":f", first.trimmed());
    q.bindValue(":l", last.trimmed());
    q.bindValue(":g", group.trimmed());
    q.bindValue(":id", id);  // теперь использует правильный ID

    if (!q.exec()) {
        QMessageBox::warning(this, "Klaida",
                             "Nepavyko atnaujinti studento DB:\n"
                                 + q.lastError().text());
        return;
    }

    refreshTable();
}

void StudentsDialog::on_btnDelete_clicked()
{
    int id = currentStudentId();
    if (id < 0) {
        QMessageBox::warning(this, "Šalinimas",
                             "Pasirinkite studentą, kurį norite pašalinti.");
        return;
    }

    auto reply = QMessageBox::question(
        this, "Šalinimas",
        "Ar tikrai norite pašalinti pasirinktą studentą?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes)
        return;

    QSqlQuery q;
    q.prepare("DELETE FROM students WHERE id = :id");
    q.bindValue(":id", id);

    if (!q.exec()) {
        QMessageBox::warning(this, "Klaida",
                             "Nepavyko pašalinti studento iš DB:\n"
                                 + q.lastError().text());
        return;
    }

    refreshTable();
}

int StudentsDialog::currentStudentId() const
{
    if (!ui || !ui->tableStudents)
        return -1;

    int row = ui->tableStudents->currentRow();
    if (row < 0)
        return -1;

    // ИЗМЕНЕНО: теперь берём реальный ID из UserRole
    QTableWidgetItem *item = ui->tableStudents->item(row, 0);
    if (!item)
        return -1;

    return item->data(Qt::UserRole).toInt();
}

