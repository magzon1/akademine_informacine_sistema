#ifndef STUDENTSDIALOG_H
#define STUDENTSDIALOG_H

#include <QDialog>
#include <QVector>

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>


namespace Ui {
class StudentsDialog;
}


struct StudentRecord
{
    QString firstName;
    QString lastName;
    QString group;
};

class StudentsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit StudentsDialog(const QString &role,
                            QWidget *parent);
    ~StudentsDialog();

private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();
    void onSearchTextChanged();

private:
    Ui::StudentsDialog *ui;
    QString role_;
    QString userName_;

    void refreshTable();
    int currentStudentId() const;
    void applyRolePermissions();
};

#endif // STUDENTSDIALOG_H
