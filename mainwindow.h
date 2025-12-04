#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &userName,
                        const QString &role,
                        QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QString userName_;
    QString role_;

    void setupMenusForRole();

private slots:
    void on_actionStudentai_triggered();
    void on_actionDestytojai_triggered();
    void on_actionGrupes_triggered();
    void on_actionDalykai_triggered();
    void on_actionPazymiai_triggered();
    void on_actionBaigti_triggered();
    void on_actionApie_triggered();
};

#endif // MAINWINDOW_H
