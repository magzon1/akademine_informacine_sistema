/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionBaigti;
    QAction *actionApie;
    QAction *actionStudentai;
    QAction *actionDestytojai;
    QAction *actionGrupes;
    QAction *actionDalykai;
    QAction *actionPazymiai;
    QAction *actionDalykai_2;
    QWidget *centralwidget;
    QMenuBar *menubar;
    QMenu *menuFailas;
    QMenu *menuStudentai;
    QMenu *menuDestytojai;
    QMenu *menuPazymiai;
    QMenu *menuApie;
    QMenu *menuAdmin;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        actionBaigti = new QAction(MainWindow);
        actionBaigti->setObjectName("actionBaigti");
        actionApie = new QAction(MainWindow);
        actionApie->setObjectName("actionApie");
        actionStudentai = new QAction(MainWindow);
        actionStudentai->setObjectName("actionStudentai");
        actionStudentai->setMenuRole(QAction::MenuRole::NoRole);
        actionDestytojai = new QAction(MainWindow);
        actionDestytojai->setObjectName("actionDestytojai");
        actionDestytojai->setMenuRole(QAction::MenuRole::NoRole);
        actionGrupes = new QAction(MainWindow);
        actionGrupes->setObjectName("actionGrupes");
        actionGrupes->setMenuRole(QAction::MenuRole::NoRole);
        actionDalykai = new QAction(MainWindow);
        actionDalykai->setObjectName("actionDalykai");
        actionDalykai->setMenuRole(QAction::MenuRole::NoRole);
        actionPazymiai = new QAction(MainWindow);
        actionPazymiai->setObjectName("actionPazymiai");
        actionPazymiai->setMenuRole(QAction::MenuRole::NoRole);
        actionDalykai_2 = new QAction(MainWindow);
        actionDalykai_2->setObjectName("actionDalykai_2");
        actionDalykai_2->setMenuRole(QAction::MenuRole::NoRole);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 26));
        menuFailas = new QMenu(menubar);
        menuFailas->setObjectName("menuFailas");
        menuStudentai = new QMenu(menubar);
        menuStudentai->setObjectName("menuStudentai");
        menuDestytojai = new QMenu(menubar);
        menuDestytojai->setObjectName("menuDestytojai");
        menuPazymiai = new QMenu(menubar);
        menuPazymiai->setObjectName("menuPazymiai");
        menuApie = new QMenu(menubar);
        menuApie->setObjectName("menuApie");
        menuAdmin = new QMenu(menubar);
        menuAdmin->setObjectName("menuAdmin");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFailas->menuAction());
        menubar->addAction(menuStudentai->menuAction());
        menubar->addAction(menuDestytojai->menuAction());
        menubar->addAction(menuPazymiai->menuAction());
        menubar->addAction(menuAdmin->menuAction());
        menubar->addAction(menuApie->menuAction());
        menuFailas->addAction(actionBaigti);
        menuStudentai->addAction(actionStudentai);
        menuDestytojai->addAction(actionDestytojai);
        menuPazymiai->addAction(actionPazymiai);
        menuApie->addAction(actionApie);
        menuAdmin->addAction(actionGrupes);
        menuAdmin->addAction(actionDalykai);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionBaigti->setText(QCoreApplication::translate("MainWindow", "Baigti", nullptr));
        actionApie->setText(QCoreApplication::translate("MainWindow", "Apie program\304\205", nullptr));
        actionStudentai->setText(QCoreApplication::translate("MainWindow", "Studentai", nullptr));
        actionDestytojai->setText(QCoreApplication::translate("MainWindow", "D\304\227stytojai", nullptr));
        actionGrupes->setText(QCoreApplication::translate("MainWindow", "Grup\304\227s", nullptr));
        actionDalykai->setText(QCoreApplication::translate("MainWindow", "Dalykai", nullptr));
        actionPazymiai->setText(QCoreApplication::translate("MainWindow", "Pa\305\276ymiai", nullptr));
        actionDalykai_2->setText(QCoreApplication::translate("MainWindow", "Dalykai", nullptr));
        menuFailas->setTitle(QCoreApplication::translate("MainWindow", "Failas", nullptr));
        menuStudentai->setTitle(QCoreApplication::translate("MainWindow", "Studentai", nullptr));
        menuDestytojai->setTitle(QCoreApplication::translate("MainWindow", "D\304\227stytojai", nullptr));
        menuPazymiai->setTitle(QCoreApplication::translate("MainWindow", "Pa\305\276ymiai", nullptr));
        menuApie->setTitle(QCoreApplication::translate("MainWindow", "Apie", nullptr));
        menuAdmin->setTitle(QCoreApplication::translate("MainWindow", "Adminas", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
