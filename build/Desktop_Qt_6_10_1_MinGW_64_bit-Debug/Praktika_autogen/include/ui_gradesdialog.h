/********************************************************************************
** Form generated from reading UI file 'gradesdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GRADESDIALOG_H
#define UI_GRADESDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_GradesDialog
{
public:
    QGridLayout *gridLayout;
    QTableWidget *tableGrades;
    QPushButton *btnDelete;
    QPushButton *btnAdd;
    QPushButton *btnEdit;

    void setupUi(QDialog *GradesDialog)
    {
        if (GradesDialog->objectName().isEmpty())
            GradesDialog->setObjectName("GradesDialog");
        GradesDialog->resize(696, 555);
        gridLayout = new QGridLayout(GradesDialog);
        gridLayout->setObjectName("gridLayout");
        tableGrades = new QTableWidget(GradesDialog);
        if (tableGrades->columnCount() < 3)
            tableGrades->setColumnCount(3);
        tableGrades->setObjectName("tableGrades");
        tableGrades->setColumnCount(3);

        gridLayout->addWidget(tableGrades, 0, 0, 1, 3);

        btnDelete = new QPushButton(GradesDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 1, 2, 1, 1);

        btnAdd = new QPushButton(GradesDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 1, 0, 1, 1);

        btnEdit = new QPushButton(GradesDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 1, 1, 1, 1);


        retranslateUi(GradesDialog);

        QMetaObject::connectSlotsByName(GradesDialog);
    } // setupUi

    void retranslateUi(QDialog *GradesDialog)
    {
        GradesDialog->setWindowTitle(QCoreApplication::translate("GradesDialog", "Dialog", nullptr));
        btnDelete->setText(QCoreApplication::translate("GradesDialog", "\305\240alinti", nullptr));
        btnAdd->setText(QCoreApplication::translate("GradesDialog", "Prid\304\227ti", nullptr));
        btnEdit->setText(QCoreApplication::translate("GradesDialog", "Redaguoti", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GradesDialog: public Ui_GradesDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRADESDIALOG_H
