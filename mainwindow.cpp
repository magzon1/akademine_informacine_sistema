#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "studentsdialog.h"
#include "teachersdialog.h"
#include "groupsdialog.h"
#include "subjectsdialog.h"
#include "gradesdialog.h"

#include <QMessageBox>


MainWindow::MainWindow(const QString &userName,
                       const QString &role,
                       QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , userName_(userName)
    , role_(role)
{
    ui->setupUi(this);

    setWindowTitle("Akademinė informacinė sistema (" + role_ + ")");

    setupMenusForRole();
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupMenusForRole()
{
    if (role_ == "Admin") {
        // Admin viską mato – nieko neslepiam.
        return;
    }

    if (role_ == "Teacher") {
        if (ui->menuDestytojai)
            ui->menuDestytojai->menuAction()->setVisible(false);
        if (ui->menuAdmin)
            ui->menuAdmin->menuAction()->setVisible(false);
    }

    if (role_ == "Student") {
        if (ui->menuStudentai)
            ui->menuStudentai->menuAction()->setVisible(false);
        if (ui->menuDestytojai)
            ui->menuDestytojai->menuAction()->setVisible(false);
        if (ui->menuAdmin)
            ui->menuAdmin->menuAction()->setVisible(false);
    }
}

void MainWindow::on_actionStudentai_triggered()
{
    StudentsDialog dlg(role_, this);
    dlg.exec();
}

void MainWindow::on_actionDestytojai_triggered()
{
    TeachersDialog dlg(role_, this);
    dlg.exec();
}

void MainWindow::on_actionGrupes_triggered()
{
    GroupsDialog dlg(role_, this);
    dlg.exec();
}

void MainWindow::on_actionDalykai_triggered()
{
    SubjectsDialog dlg(role_, this);
    dlg.exec();
}


void MainWindow::on_actionPazymiai_triggered()
{
    GradesDialog dlg(role_, userName_, this);
    dlg.exec();
}

void MainWindow::on_actionApie_triggered()
{
    QMessageBox::information(
        this,
        "Apie programą",
        "Akademinė informacinė sistema\n"
        "Autorius: Maksim Ambrosevič\n"
        "Versija: 1.0");
}


void MainWindow::on_actionBaigti_triggered()
{
    close();
}
