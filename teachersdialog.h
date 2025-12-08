#ifndef TEACHERSDIALOG_H
#define TEACHERSDIALOG_H

#include <QDialog>
#include <QVector>

namespace Ui {
class TeachersDialog;
}

struct TeacherRecord
{
    QString firstName;
    QString lastName;
    QString subject;
};

class TeachersDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TeachersDialog(const QString &role, QWidget *parent = nullptr);
    ~TeachersDialog();

private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();

private:
    Ui::TeachersDialog *ui;
    QString role_;

    QVector<TeacherRecord> teachers;

    int currentTeacherId() const;

    void refreshTable();
    void applyRolePermissions();
};

#endif // TEACHERSDIALOG_H
