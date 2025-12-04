/********************************************************************************
** Form generated from reading UI file 'groupsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GROUPSDIALOG_H
#define UI_GROUPSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_GroupsDialog
{
public:
    QGridLayout *gridLayout;
    QPushButton *btnAdd;
    QPushButton *btnDelete;
    QPushButton *btnEdit;
    QTableWidget *tableGroups;

    void setupUi(QDialog *GroupsDialog)
    {
        if (GroupsDialog->objectName().isEmpty())
            GroupsDialog->setObjectName("GroupsDialog");
        GroupsDialog->resize(645, 562);
        gridLayout = new QGridLayout(GroupsDialog);
        gridLayout->setObjectName("gridLayout");
        btnAdd = new QPushButton(GroupsDialog);
        btnAdd->setObjectName("btnAdd");

        gridLayout->addWidget(btnAdd, 2, 1, 1, 1);

        btnDelete = new QPushButton(GroupsDialog);
        btnDelete->setObjectName("btnDelete");

        gridLayout->addWidget(btnDelete, 2, 3, 1, 1);

        btnEdit = new QPushButton(GroupsDialog);
        btnEdit->setObjectName("btnEdit");

        gridLayout->addWidget(btnEdit, 2, 2, 1, 1);

        tableGroups = new QTableWidget(GroupsDialog);
        if (tableGroups->columnCount() < 1)
            tableGroups->setColumnCount(1);
        tableGroups->setObjectName("tableGroups");
        tableGroups->setColumnCount(1);

        gridLayout->addWidget(tableGroups, 0, 1, 1, 3);


        retranslateUi(GroupsDialog);

        QMetaObject::connectSlotsByName(GroupsDialog);
    } // setupUi

    void retranslateUi(QDialog *GroupsDialog)
    {
        GroupsDialog->setWindowTitle(QCoreApplication::translate("GroupsDialog", "Dialog", nullptr));
        btnAdd->setText(QCoreApplication::translate("GroupsDialog", "Prid\304\227ti", nullptr));
        btnDelete->setText(QCoreApplication::translate("GroupsDialog", "\305\240alinti", nullptr));
        btnEdit->setText(QCoreApplication::translate("GroupsDialog", "Redaguoti", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GroupsDialog: public Ui_GroupsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GROUPSDIALOG_H
