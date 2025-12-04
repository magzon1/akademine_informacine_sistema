#ifndef SUBJECTSDIALOG_H
#define SUBJECTSDIALOG_H

#include <QDialog>
#include <QStringList>

namespace Ui {
class SubjectsDialog;
}

class SubjectsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SubjectsDialog(const QString &role, QWidget *parent = nullptr);
     ~SubjectsDialog();


private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();

private:
    Ui::SubjectsDialog *ui;
     QString role_;

    struct Subject {
        QString name;
        QString teacher;
        QString group;
    };

    QList<Subject> subjects_;

    QStringList teachersList_;

    void refreshTable();
};

#endif // SUBJECTSDIALOG_H
