#ifndef GROUPSDIALOG_H
#define GROUPSDIALOG_H

#include <QDialog>
#include <QString>
#include <QStringList>

namespace Ui {
class GroupsDialog;
}

class GroupsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GroupsDialog(const QString &role, QWidget *parent = nullptr);
    ~GroupsDialog();

private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();

private:
    Ui::GroupsDialog *ui;

    QStringList groups_;
    QString role_;
    void refreshTable();
};

#endif // GROUPSDIALOG_H
