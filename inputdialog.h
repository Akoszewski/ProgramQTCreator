#ifndef ADDDIALOG_H
#define ADDDIALOG_H

#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QDialogButtonBox>
#include "record.h"

class InputDialog : public QDialog
{
    Q_OBJECT
public:
    InputDialog(QString title);
    QStringList getFormData() const;
    void setFormData(Record record);
private:
    QFormLayout* form;
    QDialogButtonBox* btnBox;
    QLineEdit* editMarka;
    QLineEdit* editModel;
    QLineEdit* editRej;
    QLineEdit* editDystans;
    QLineEdit* editSpalanie;
    QLineEdit* editKoszt;
    QLineEdit* editImie;
    QLineEdit* editNazwisko;
private slots:
    void checkFilled();
};

#endif // ADDDIALOG_H
