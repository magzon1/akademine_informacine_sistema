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
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_GradesDialog
{
public:
    QGridLayout *gridLayout;
    QPushButton *btnAdd;
    QLineEdit *editFilter;
    QPushButton *btnDelete;
    QTableWidget *tableGrades;
    QLabel *labelGradeFilter;
    QPushButton *btnEdit;

    void setupUi(QDialog *GradesDialog)
    {
        if (GradesDialog->objectName().isEmpty())
            GradesDialog->setObjectName("GradesDialog");
        GradesDialog->resize(696, 555);
        gridLayout = new QGridLayout(GradesDialog);
        gridLayout->setObjectName("gridLayout");
        btnAdd = new QPushButton(GradesDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 2, 0, 1, 1);

        editFilter = new QLineEdit(GradesDialog);
        editFilter->setObjectName("editFilter");

        gridLayout->addWidget(editFilter, 0, 1, 1, 2);

        btnDelete = new QPushButton(GradesDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 2, 2, 1, 1);

        tableGrades = new QTableWidget(GradesDialog);
        if (tableGrades->columnCount() < 3)
            tableGrades->setColumnCount(3);
        tableGrades->setObjectName("tableGrades");
        tableGrades->setColumnCount(3);

        gridLayout->addWidget(tableGrades, 1, 0, 1, 3);

        labelGradeFilter = new QLabel(GradesDialog);
        labelGradeFilter->setObjectName("labelGradeFilter");

        gridLayout->addWidget(labelGradeFilter, 0, 0, 1, 1);

        btnEdit = new QPushButton(GradesDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 2, 1, 1, 1);


        retranslateUi(GradesDialog);

        QMetaObject::connectSlotsByName(GradesDialog);
    } // setupUi

    void retranslateUi(QDialog *GradesDialog)
    {
        GradesDialog->setWindowTitle(QCoreApplication::translate("GradesDialog", "Dialog", nullptr));
        btnAdd->setText(QCoreApplication::translate("GradesDialog", "Prid\304\227ti", nullptr));
        btnDelete->setText(QCoreApplication::translate("GradesDialog", "\305\240alinti", nullptr));
        labelGradeFilter->setText(QCoreApplication::translate("GradesDialog", "                                          Paie\305\241ka:", nullptr));
        btnEdit->setText(QCoreApplication::translate("GradesDialog", "Redaguoti", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GradesDialog: public Ui_GradesDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRADESDIALOG_H
