/********************************************************************************
** Form generated from reading UI file 'studentsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STUDENTSDIALOG_H
#define UI_STUDENTSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_StudentsDialog
{
public:
    QGridLayout *gridLayout;
    QPushButton *btnEdit;
    QPushButton *btnAdd;
    QLineEdit *editSearch;
    QTableWidget *tableStudents;
    QPushButton *btnDelete;
    QLabel *label;

    void setupUi(QDialog *StudentsDialog)
    {
        if (StudentsDialog->objectName().isEmpty())
            StudentsDialog->setObjectName("StudentsDialog");
        StudentsDialog->resize(608, 530);
        gridLayout = new QGridLayout(StudentsDialog);
        gridLayout->setObjectName("gridLayout");
        btnEdit = new QPushButton(StudentsDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 2, 1, 1, 1);

        btnAdd = new QPushButton(StudentsDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 2, 0, 1, 1);

        editSearch = new QLineEdit(StudentsDialog);
        editSearch->setObjectName("editSearch");

        gridLayout->addWidget(editSearch, 0, 1, 1, 2);

        tableStudents = new QTableWidget(StudentsDialog);
        tableStudents->setObjectName("tableStudents");
        tableStudents->setColumnCount(0);

        gridLayout->addWidget(tableStudents, 1, 0, 1, 3);

        btnDelete = new QPushButton(StudentsDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 2, 2, 1, 1);

        label = new QLabel(StudentsDialog);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);


        retranslateUi(StudentsDialog);

        QMetaObject::connectSlotsByName(StudentsDialog);
    } // setupUi

    void retranslateUi(QDialog *StudentsDialog)
    {
        StudentsDialog->setWindowTitle(QCoreApplication::translate("StudentsDialog", "Studentai", nullptr));
        btnEdit->setText(QCoreApplication::translate("StudentsDialog", "Redaguoti", nullptr));
        btnAdd->setText(QCoreApplication::translate("StudentsDialog", "Prid\304\227ti", nullptr));
        btnDelete->setText(QCoreApplication::translate("StudentsDialog", "\305\240alinti", nullptr));
        label->setText(QCoreApplication::translate("StudentsDialog", "                                   Paie\305\241ka:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StudentsDialog: public Ui_StudentsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STUDENTSDIALOG_H
