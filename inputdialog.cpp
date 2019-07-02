#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QDebug>
#include <QItemSelectionModel>
#include "serializer.h"

#include "inputdialog.h"

InputDialog::InputDialog(QString title)
  : QDialog()
{
    editMarka = new QLineEdit;
    editModel = new QLineEdit;
    editRej = new QLineEdit;
    editDystans = new QLineEdit;
    editSpalanie = new QLineEdit;
    editImie = new QLineEdit;
    editNazwisko = new QLineEdit;
    form = new QFormLayout;
    form->addRow(tr("Marka: "), editMarka);
    form->addRow(tr("Model: "), editModel);
    form->addRow(tr("Nr rejestracyjny: "), editRej);
    form->addRow(tr("Dystans: "), editDystans);
    form->addRow(tr("Spalanie: "), editSpalanie);
    form->addRow(tr("Imie: "), editImie);
    form->addRow(tr("Nazwisko: "), editNazwisko);
    form->setSpacing(20);
    connect(editMarka, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editModel, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editRej, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editDystans, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editSpalanie, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editImie, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(editNazwisko, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));

    btnBox = new QDialogButtonBox;
    btnBox->setStandardButtons(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    btnBox->button(QDialogButtonBox::Save)->setEnabled(false);
    connect(btnBox, SIGNAL(accepted()), this, SLOT(accept()));
    connect(btnBox, SIGNAL(rejected()), this, SLOT(reject()));

    QVBoxLayout* verticalLayout = new QVBoxLayout;
    verticalLayout->addItem(form);
    verticalLayout->addWidget(btnBox);
    setLayout(verticalLayout);
    setWindowTitle(title);
    setMinimumSize(QSize(300, 300));
}

void InputDialog::checkFilled()
{
    btnBox->button(QDialogButtonBox::Save)->setDisabled(getFormData().isEmpty());
}

QStringList InputDialog::getFormData() const
{
    QStringList list;
    if (editMarka->text().isEmpty() || editModel->text().isEmpty() || editRej->text().isEmpty()
            || editDystans->text().isEmpty() || editSpalanie->text().isEmpty() || editImie->text().isEmpty() || editNazwisko->text().isEmpty()) {
        return list;
    } else {
        list.append(editMarka->text());
        list.append(editModel->text());
        list.append(editRej->text());
        list.append(editDystans->text());
        list.append(editSpalanie->text());
        list.append(editImie->text());
        list.append(editNazwisko->text());
    }
    return list;
}

void InputDialog::setFormData(Record record)
{
    editMarka->setText(record.marka);
    editModel->setText(record.model);
    editRej->setText(record.nrRej);
    editDystans->setText(QString::number(record.dystans));
    editSpalanie->setText(QString::number(record.spalanie));
    editImie->setText(record.imie);
    editNazwisko->setText(record.nazwisko);
}
