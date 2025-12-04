/********************************************************************************
** Form generated from reading UI file 'subjectsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SUBJECTSDIALOG_H
#define UI_SUBJECTSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_SubjectsDialog
{
public:
    QGridLayout *gridLayout;
    QPushButton *btnDelete;
    QTableWidget *tableSubjects;
    QPushButton *btnAdd;
    QPushButton *btnEdit;

    void setupUi(QDialog *SubjectsDialog)
    {
        if (SubjectsDialog->objectName().isEmpty())
            SubjectsDialog->setObjectName("SubjectsDialog");
        SubjectsDialog->resize(563, 438);
        gridLayout = new QGridLayout(SubjectsDialog);
        gridLayout->setObjectName("gridLayout");
        btnDelete = new QPushButton(SubjectsDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 3, 2, 1, 1);

        tableSubjects = new QTableWidget(SubjectsDialog);
        tableSubjects->setObjectName("tableSubjects");

        gridLayout->addWidget(tableSubjects, 0, 0, 1, 3);

        btnAdd = new QPushButton(SubjectsDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 3, 0, 1, 1);

        btnEdit = new QPushButton(SubjectsDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 3, 1, 1, 1);


        retranslateUi(SubjectsDialog);

        QMetaObject::connectSlotsByName(SubjectsDialog);
    } // setupUi

    void retranslateUi(QDialog *SubjectsDialog)
    {
        SubjectsDialog->setWindowTitle(QCoreApplication::translate("SubjectsDialog", "Dialog", nullptr));
        btnDelete->setText(QCoreApplication::translate("SubjectsDialog", "\305\240alinti", nullptr));
        btnAdd->setText(QCoreApplication::translate("SubjectsDialog", "Prid\304\227ti ", nullptr));
        btnEdit->setText(QCoreApplication::translate("SubjectsDialog", "Redaguoti", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SubjectsDialog: public Ui_SubjectsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SUBJECTSDIALOG_H
