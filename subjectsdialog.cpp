#include "subjectsdialog.h"
#include "ui_subjectsdialog.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>

SubjectsDialog::SubjectsDialog(const QString &role, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SubjectsDialog)
    , role_(role)
{
    ui->setupUi(this);
    setWindowTitle("Dalykai");

    if (role_ != "Admin") {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }

    ui->tableSubjects->setColumnCount(3);
    ui->tableSubjects->setHorizontalHeaderLabels(
        {"Pavadinimas", "Dėstytojas", "Grupės"}
        );
    ui->tableSubjects->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableSubjects->verticalHeader()->setVisible(false);
    ui->tableSubjects->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableSubjects->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableSubjects->setEditTriggers(QAbstractItemView::NoEditTriggers);

    subjects_.append(Subject{ "Matematika",    "Ona Petrauskienė", "FI22" });
    subjects_.append(Subject{ "Programavimas", "Petras Jonaitis", "FI12, FI05, FI21" });
    subjects_.append(Subject{ "Fizika",        "Asta Kazlauskaitė", "FI14, FI11" });

    refreshTable();
}

SubjectsDialog::~SubjectsDialog()
{
    delete ui;
}

void SubjectsDialog::refreshTable()
{
    ui->tableSubjects->setRowCount(subjects_.size());

    for (int i = 0; i < subjects_.size(); ++i) {
        ui->tableSubjects->setItem(i, 0, new QTableWidgetItem(subjects_[i].name));
        ui->tableSubjects->setItem(i, 1, new QTableWidgetItem(subjects_[i].teacher));
        ui->tableSubjects->setItem(i, 2, new QTableWidgetItem(subjects_[i].group));
    }
}

void SubjectsDialog::on_btnAdd_clicked()
{
    bool ok = false;

    // 1. Pavadinimas
    QString name = QInputDialog::getText(
        this,
        "Naujas dalykas",
        "Pavadinimas:",
        QLineEdit::Normal,
        "",
        &ok
        );

    if (!ok || name.trimmed().isEmpty())
        return;

    QString teacher = QInputDialog::getItem(
        this,
        "Pasirinkti dėstytoją",
        "Dėstytojas:",
        teachersList_,
        0,
        false,   // neleidžiam įrašyti naujo vardo (tik sąrašas)
        &ok
        );

    if (!ok || teacher.isEmpty())
        return;

    QStringList groups;

    while (true) {
        QString group = QInputDialog::getText(
            this,
            "Įveskite grupę",
            "Grupė (palikite tuščią, jei baigta):",
            QLineEdit::Normal,
            "",
            &ok
            );

        if (!ok) {
            return;
        }

        group = group.trimmed();

        if (group.isEmpty()) {
            break;
        }

        groups << group;
    }

    if (groups.isEmpty()) {
    }

    QString groupsText = groups.join(", ");

    subjects_.append(Subject{ name.trimmed(), teacher, groupsText });
    refreshTable();
}

void SubjectsDialog::on_btnEdit_clicked()
{
    int row = ui->tableSubjects->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Klaida", "Pasirink dalyką");
        return;
    }

    bool ok;
    QString name = QInputDialog::getText(
        this, "Redaguoti dalyką",
        "Pavadinimas:",
        QLineEdit::Normal,
        subjects_[row].name,
        &ok
        );
    if (!ok || name.trimmed().isEmpty())
        return;

    QString teacher = QInputDialog::getItem(
        this, "Redaguoti dėstytoją",
        "Dėstytojas:",
        teachersList_,
        teachersList_.indexOf(subjects_[row].teacher),
        false, &ok
        );
    if (!ok)
        return;

    QStringList groups;

    while (true) {
        QString group = QInputDialog::getText(
            this,
            "Įveskite grupę",
            "Grupė (palikite tuščią, jei baigta):",
            QLineEdit::Normal,
            "",
            &ok
            );

        if (!ok) {
            return;
        }

        group = group.trimmed();

        if (group.isEmpty()) {
            break;
        }

        groups << group;
    }

    if (groups.isEmpty()) {
    }

    QString groupsText = groups.join(", ");

    subjects_[row].name = name.trimmed();
    subjects_[row].teacher = teacher;
    subjects_[row].group = groupsText;

    refreshTable();
}

void SubjectsDialog::on_btnDelete_clicked()
{
    int row = ui->tableSubjects->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Klaida", "Pasirink dalyką");
        return;
    }

    if (QMessageBox::question(this, "Patvirtinimas",
                              "Ar tikrai šalinti?",
                              QMessageBox::Yes | QMessageBox::No)
        != QMessageBox::Yes)
        return;

    subjects_.removeAt(row);
    refreshTable();
}
