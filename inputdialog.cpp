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
    authorEdit = new QLineEdit;
    titleEdit = new QLineEdit;
    yearEdit = new QLineEdit;
    form = new QFormLayout;
    form->addRow(tr("Author: "), authorEdit);
    form->addRow(tr("Title: "), titleEdit);
    form->addRow(tr("Year: "), yearEdit);
    form->setSpacing(20);
    connect(authorEdit, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(titleEdit, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));
    connect(yearEdit, SIGNAL(textChanged(const QString&)), this, SLOT(checkFilled()));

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
    if (authorEdit->text().isEmpty() || titleEdit->text().isEmpty() || yearEdit->text().isEmpty()) {
        return list;
    } else {
        list.append(authorEdit->text());
        list.append(titleEdit->text());
        list.append(yearEdit->text());
    }
    return list;
}

void InputDialog::setFormData(Record record)
{
    authorEdit->setText(record.getAuthor());
    titleEdit->setText(record.getTitle());
    yearEdit->setText(record.getYear());
}
