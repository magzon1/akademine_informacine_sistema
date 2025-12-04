#include "gradesdialog.h"
#include "ui_gradesdialog.h"

#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

GradesDialog::GradesDialog(const QString &role,
                           const QString &userName,
                           QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GradesDialog)
    , role_(role)
    , userName_(userName)
{
    ui->setupUi(this);

    connect(ui->editFilter
        , &QLineEdit::textChanged,
            this, &GradesDialog::onSearchTextChanged);

    setWindowTitle("Pažymiai");

    ui->tableGrades->setColumnCount(3);
    ui->tableGrades->setHorizontalHeaderLabels({ "Studentas", "Dalykas", "Pažymys" });
    ui->tableGrades->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableGrades->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableGrades->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableGrades->setEditTriggers(QAbstractItemView::NoEditTriggers);

    if (role_.trimmed().toLower() == "student") {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }

    refreshTable();
}

GradesDialog::~GradesDialog()
{
    delete ui;
}

void GradesDialog::refreshTable()
{
    ui->tableGrades->setRowCount(0);

    QSqlQuery q("SELECT student, subject, grade FROM grades");
    int row = 0;

    while (q.next()) {
        ui->tableGrades->insertRow(row);
        ui->tableGrades->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        ui->tableGrades->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        ui->tableGrades->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        ++row;
    }
}



void GradesDialog::onFilterChanged()
{
    refreshTable();
}

void GradesDialog::onSearchTextChanged()
{
    QString filter = ui->editFilter->text().trimmed();
    QString fl = filter.toLower();

    if (filter.isEmpty()) {
        for (int row = 0; row < ui->tableGrades->rowCount(); ++row) {
            ui->tableGrades->setRowHidden(row, false);
        }
        return;
    }

    for (int row = 0; row < ui->tableGrades->rowCount(); ++row) {
        bool visible = false;

        if (QTableWidgetItem *it = ui->tableGrades->item(row, 0)) {
            if (it->text().toLower().contains(fl))
                visible = true;
        }

        if (!visible) {
            if (QTableWidgetItem *it = ui->tableGrades->item(row, 1)) {
                if (it->text().toLower().contains(fl))
                    visible = true;
            }
        }

        if (!visible) {
            if (QTableWidgetItem *it = ui->tableGrades->item(row, 2)) {
                if (it->text().toLower().contains(fl))
                    visible = true;
            }
        }

        ui->tableGrades->setRowHidden(row, !visible);
    }
}

void GradesDialog::on_btnAdd_clicked()
{
    bool ok1 = false, ok2 = false, ok3 = false;

    QString student = QInputDialog::getText(
        this, "Naujas pažymys",
        "Studentas:", QLineEdit::Normal,
        "", &ok1);
    if (!ok1 || student.trimmed().isEmpty())
        return;

    QString subject = QInputDialog::getText(
        this, "Naujas pažymys",
        "Dalykas:", QLineEdit::Normal,
        "", &ok2);
    if (!ok2 || subject.trimmed().isEmpty())
        return;

    int grade = QInputDialog::getInt(
        this, "Naujas pažymys",
        "Pažymys (1–10):",
        10, 1, 10, 1, &ok3);
    if (!ok3)
        return;

    QSqlQuery q;
    q.prepare(
        "INSERT INTO grades(student, subject, teacher, grade) "
        "VALUES(:student, :subject, :teacher, :grade)"
        );
    q.bindValue(":student", student.trimmed());
    q.bindValue(":subject", subject.trimmed());
    q.bindValue(":teacher", userName_);
    q.bindValue(":grade",   grade);

    if (!q.exec()) {
        QMessageBox::warning(
            this, "Klaida",
            "Nepavyko įrašyti pažymio į DB:\n" + q.lastError().text()
            );
        return;
    }

    refreshTable();
}


void GradesDialog::on_btnEdit_clicked()
{
    int row = ui->tableGrades->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Redagavimas",
                             "Pasirinkite pažymį iš sąrašo.");
        return;
    }

    // Pasiimam ID iš paslėpto UserRole
    QTableWidgetItem *itemStudent = ui->tableGrades->item(row, 0);
    if (!itemStudent) return;

    int id = itemStudent->data(Qt::UserRole).toInt();
    QString curStudent = itemStudent->text();
    QString curSubject = ui->tableGrades->item(row, 1)->text();
    int curGrade       = ui->tableGrades->item(row, 2)->text().toInt();

    bool ok1=false, ok2=false, ok3=false;

    QString student = QInputDialog::getText(
        this, "Redaguoti pažymį",
        "Studentas:", QLineEdit::Normal,
        curStudent, &ok1);
    if (!ok1 || student.trimmed().isEmpty())
        return;

    QString subject = QInputDialog::getText(
        this, "Redaguoti pažymį",
        "Dalykas:", QLineEdit::Normal,
        curSubject, &ok2);
    if (!ok2 || subject.trimmed().isEmpty())
        return;

    int grade = QInputDialog::getInt(
        this, "Redaguoti pažymį",
        "Pažymys (1–10):",
        curGrade, 1, 10, 1, &ok3);
    if (!ok3)
        return;

    QSqlQuery q;
    q.prepare(
        "UPDATE grades "
        "SET student = :s, subject = :subj, teacher = :t, grade = :g "
        "WHERE id = :id");
    q.bindValue(":s",    student.trimmed());
    q.bindValue(":subj", subject.trimmed());
    q.bindValue(":t",    userName_);   // arba koks pas tave teacher
    q.bindValue(":g",    grade);
    q.bindValue(":id",   id);

    if (!q.exec()) {
        QMessageBox::warning(this, "Klaida",
                             "Nepavyko atnaujinti pažymio DB:\n"
                                 + q.lastError().text());
        return;
    }

    refreshTable();
}

void GradesDialog::on_btnDelete_clicked()
{
    int row = ui->tableGrades->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Šalinimas",
                             "Pasirinkite pažymį iš sąrašo.");
        return;
    }

    QTableWidgetItem *itemStudent = ui->tableGrades->item(row, 0);
    if (!itemStudent) return;

    int id = itemStudent->data(Qt::UserRole).toInt();

    auto reply = QMessageBox::question(
        this, "Šalinimas",
        "Ar tikrai norite pašalinti pasirinktą pažymį?",
        QMessageBox::Yes | QMessageBox::No
        );
    if (reply != QMessageBox::Yes)
        return;

    QSqlQuery q;
    q.prepare("DELETE FROM grades WHERE id = :id");
    q.bindValue(":id", id);

    if (!q.exec()) {
        QMessageBox::warning(this, "Klaida",
                             "Nepavyko pašalinti pažymio iš DB:\n"
                                 + q.lastError().text());
        return;
    }

    refreshTable();
}


