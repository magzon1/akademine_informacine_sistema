#ifndef GRADESDIALOG_H
#define GRADESDIALOG_H

#include "graderecord.h"
#include <QDialog>
#include <QVector>

namespace Ui {
class GradesDialog;
}

class GradesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GradesDialog(const QString &role,
                          const QString &userName,
                          QWidget *parent = nullptr);
    ~GradesDialog();

public slots:
    void onFilterChanged();

private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();
    void onSearchTextChanged();


private:
    Ui::GradesDialog *ui;

    QString role_;
    QString userName_;

    QVector<GradeRecord> grades;

    void refreshTable();
};

#endif // GRADESDIALOG_H
