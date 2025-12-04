/********************************************************************************
** Form generated from reading UI file 'teachersdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEACHERSDIALOG_H
#define UI_TEACHERSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_TeachersDialog
{
public:
    QGridLayout *gridLayout;
    QPushButton *btnDelete;
    QPushButton *btnEdit;
    QPushButton *btnAdd;
    QTableWidget *tableTeachers;

    void setupUi(QDialog *TeachersDialog)
    {
        if (TeachersDialog->objectName().isEmpty())
            TeachersDialog->setObjectName("TeachersDialog");
        TeachersDialog->resize(619, 534);
        gridLayout = new QGridLayout(TeachersDialog);
        gridLayout->setObjectName("gridLayout");
        btnDelete = new QPushButton(TeachersDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 1, 2, 1, 1);

        btnEdit = new QPushButton(TeachersDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 1, 1, 1, 1);

        btnAdd = new QPushButton(TeachersDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 1, 0, 1, 1);

        tableTeachers = new QTableWidget(TeachersDialog);
        tableTeachers->setObjectName("tableTeachers");

        gridLayout->addWidget(tableTeachers, 0, 0, 1, 3);


        retranslateUi(TeachersDialog);

        QMetaObject::connectSlotsByName(TeachersDialog);
    } // setupUi

    void retranslateUi(QDialog *TeachersDialog)
    {
        TeachersDialog->setWindowTitle(QCoreApplication::translate("TeachersDialog", "Dialog", nullptr));
        btnDelete->setText(QCoreApplication::translate("TeachersDialog", "\305\240alinti", nullptr));
        btnEdit->setText(QCoreApplication::translate("TeachersDialog", "Redaguoti", nullptr));
        btnAdd->setText(QCoreApplication::translate("TeachersDialog", "Prid\304\227ti", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TeachersDialog: public Ui_TeachersDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEACHERSDIALOG_H
