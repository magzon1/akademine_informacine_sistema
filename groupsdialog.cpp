#include "groupsdialog.h"
#include "ui_groupsdialog.h"

#include <QTableWidgetItem>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>

GroupsDialog::GroupsDialog(const QString &role, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GroupsDialog)
    , role_(role)
{
    ui->setupUi(this);
    setWindowTitle("Grupės");

    if (role_ != "Admin") {
        ui->btnAdd->setVisible(false);
        ui->btnEdit->setVisible(false);
        ui->btnDelete->setVisible(false);
    }

    groups_ << "IF-1" << "IF-2" << "IF-3";

    ui->tableGroups->setColumnCount(1);
    ui->tableGroups->setHorizontalHeaderLabels(QStringList() << "Grupė");
    ui->tableGroups->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableGroups->verticalHeader()->setVisible(false);
    ui->tableGroups->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableGroups->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableGroups->setEditTriggers(QAbstractItemView::NoEditTriggers);

    refreshTable();
}

GroupsDialog::~GroupsDialog()
{
    delete ui;
}

void GroupsDialog::refreshTable()
{
    ui->tableGroups->setRowCount(groups_.size());

    for (int i = 0; i < groups_.size(); ++i) {
        ui->tableGroups->setItem(
            i, 0,
            new QTableWidgetItem(groups_.at(i))
            );
    }
}

void GroupsDialog::on_btnAdd_clicked()
{
    bool ok = false;
    QString name = QInputDialog::getText(
        this,
        "Nauja grupė",
        "Grupės pavadinimas:",
        QLineEdit::Normal,
        "",
        &ok
        );

    if (!ok || name.trimmed().isEmpty())
        return;

    groups_.push_back(name.trimmed());
    refreshTable();
}

void GroupsDialog::on_btnEdit_clicked()
{
    int row = ui->tableGroups->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Klaida", "Pasirink grupę iš sąrašo.");
        return;
    }

    bool ok = false;
    QString currentName = groups_.at(row);

    QString name = QInputDialog::getText(
        this,
        "Redaguoti grupę",
        "Grupės pavadinimas:",
        QLineEdit::Normal,
        currentName,
        &ok
        );

    if (!ok || name.trimmed().isEmpty())
        return;

    groups_[row] = name.trimmed();
    refreshTable();
}

void GroupsDialog::on_btnDelete_clicked()
{
    int row = ui->tableGroups->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Klaida", "Pasirink grupę iš sąrašo.");
        return;
    }

    auto reply = QMessageBox::question(
        this,
        "Patvirtinimas",
        "Ar tikrai nori pašalinti šią grupę?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply != QMessageBox::Yes)
        return;

    groups_.removeAt(row);
    refreshTable();
}
